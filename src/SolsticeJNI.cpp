#include <jni.h>
#include <android/log.h>
#include <GLES3/gl3.h>
#include <memory>
#include <mutex>
#include <deque>
#include <chrono>
#include <cmath>
#include <algorithm>
#include "imgui.h"
#include "imgui_impl_opengl3.h"
#include <Features/FeatureManager.hpp>
#include <Features/Modules/ModuleManager.hpp>
#include <Features/Modules/Visual/ClickGui.hpp>
#include <Features/Modules/Visual/Arraylist.hpp>
#include <Features/Modules/Visual/Notifications.hpp>
#include <Features/Modules/Visual/Watermark.hpp>
#include <Features/Modules/Visual/Interface.hpp>
#include <Features/Events/RenderEvent.hpp>
#include <Features/Events/WindowResizeEvent.hpp>
#include <Utils/FontHelper.hpp>
#include <Utils/MiscUtils/MathUtils.hpp>
#include <Utils/MiscUtils/ColorUtils.hpp>
#include <Utils/Keyboard.hpp>

#define LOG(...) __android_log_print(ANDROID_LOG_INFO, "SolsticeUI", __VA_ARGS__)

static int gFramebufferWidth = 0;
static int gFramebufferHeight = 0;
static float gEffectiveScale = 1.0f;
static double gLastTime = 0.0;
static bool gContextCreated = false;
static bool gGLInitialized = false;
static bool gSentResize = false;
static int gRightClickFrames = 0;

struct InputEvent {
    int type = 0;
    float x = 0, y = 0;
    float delta = 0;
    int key = 0;
    bool down = false;
};

static std::mutex gInputMutex;
static std::deque<InputEvent> gPendingInput;

static void queueInput(const InputEvent& e) {
    std::lock_guard<std::mutex> lk(gInputMutex);
    gPendingInput.push_back(e);
}

static double nowSeconds() {
    using namespace std::chrono;
    return duration<double>(steady_clock::now().time_since_epoch()).count();
}

struct FloatingButtonState {
    float x = 0, y = 0;
    bool dragging = false;
    bool moved = false;
    double downTime = 0;
    float downX = 0, downY = 0;
};

static FloatingButtonState gFloatBtn;
static ImVec4 gFloatBtnRect = ImVec4(0, 0, 0, 0);

static void drawFloatingButton(ClickGui* cg) {
    if (!cg) return;
    ImGuiIO& io = ImGui::GetIO();
    ImVec2 screen = io.DisplaySize;
    if (screen.x <= 0 || screen.y <= 0) return;

    if (gFloatBtn.x <= 0 || gFloatBtn.y <= 0) {
        gFloatBtn.x = 56.0f;
        gFloatBtn.y = screen.y - 86.0f;
    }

    gFloatBtn.x = std::clamp(gFloatBtn.x, 39.0f, screen.x - 39.0f);
    gFloatBtn.y = std::clamp(gFloatBtn.y, 39.0f, screen.y - 39.0f);

    const float radius = 31.0f;
    ImVec2 center(gFloatBtn.x, gFloatBtn.y);
    ImVec2 mouse = io.MousePos;
    bool over = (mouse.x >= center.x - radius && mouse.x <= center.x + radius &&
                 mouse.y >= center.y - radius && mouse.y <= center.y + radius);

    if (over && ImGui::IsMouseClicked(0)) {
        gFloatBtn.dragging = true;
        gFloatBtn.moved = false;
        gFloatBtn.downTime = ImGui::GetTime();
        gFloatBtn.downX = mouse.x;
        gFloatBtn.downY = mouse.y;
    }

    if (gFloatBtn.dragging) {
        if (ImGui::IsMouseDown(0)) {
            if (!gFloatBtn.moved) {
                double elapsed = ImGui::GetTime() - gFloatBtn.downTime;
                float dist = std::fabs(mouse.x - gFloatBtn.downX) + std::fabs(mouse.y - gFloatBtn.downY);
                if (elapsed > 0.3 || dist > 22.0f) gFloatBtn.moved = true;
            }
            if (gFloatBtn.moved) {
                gFloatBtn.x = std::clamp(mouse.x, 39.0f, screen.x - 39.0f);
                gFloatBtn.y = std::clamp(mouse.y, 39.0f, screen.y - 39.0f);
                center = ImVec2(gFloatBtn.x, gFloatBtn.y);
                over = (mouse.x >= center.x - radius && mouse.x <= center.x + radius &&
                        mouse.y >= center.y - radius && mouse.y <= center.y + radius);
            }
        } else {
            if (!gFloatBtn.moved && over) {
                cg->toggle();
            }
            gFloatBtn.dragging = false;
            gFloatBtn.moved = false;
        }
    }

    ImDrawList* dl = ImGui::GetForegroundDrawList();

    dl->AddCircleFilled(center, radius + 4.0f, IM_COL32(0, 0, 0, 90), 32);
    dl->AddCircleFilled(center, radius, IM_COL32(255, 255, 255, 255), 32);

    if (cg->mEnabled) {
        ImColor themed = ColorUtils::getThemedColor(center.y, 0);
        dl->AddCircle(center, radius + 5.0f, themed, 32, 2.0f);
    }

    const float half = 13.0f;
    dl->AddLine(ImVec2(center.x - half, center.y), ImVec2(center.x + half, center.y),
                IM_COL32(32, 30, 30, 255), 3.2f);
    if (!cg->mEnabled) {
        dl->AddLine(ImVec2(center.x, center.y - half), ImVec2(center.x, center.y + half),
                    IM_COL32(32, 30, 30, 255), 3.2f);
    }

    gFloatBtnRect = ImVec4(center.x - radius, center.y - radius,
                           center.x + radius, center.y + radius);
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_Init(JNIEnv*, jclass) {
    if (gContextCreated) {
        if (gGLInitialized) {
            ImGui_ImplOpenGL3_Shutdown();
            gGLInitialized = false;
        }
        gLastTime = nowSeconds();
        return;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    ImGui::StyleColorsDark();

    gContextCreated = true;
    FontHelper::load();
    gFeatureManager = std::make_shared<FeatureManager>();
    gFeatureManager->init();
    gLastTime = nowSeconds();
    LOG("Init context ok");
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_Resize(JNIEnv*, jclass, jint w, jint h) {
    if (w < 1 || h < 1) return;

    gFramebufferWidth = w;
    gFramebufferHeight = h;

    float userScale = 1.0f;
    float widthScale = (float)gFramebufferWidth / 1454.0f;
    widthScale = std::clamp(widthScale, 0.4f, 4.0f);
    userScale = std::max(userScale, 0.2f);
    gEffectiveScale = userScale * widthScale;

    if (gContextCreated) {
        ImGuiIO& io = ImGui::GetIO();
        io.DisplayFramebufferScale = ImVec2(gEffectiveScale, gEffectiveScale);
        io.DisplaySize = ImVec2((float)gFramebufferWidth / gEffectiveScale,
                                (float)gFramebufferHeight / gEffectiveScale);
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_Render(JNIEnv*, jclass) {
    if (!gContextCreated) return;

    if (!gGLInitialized) {
        ImGui_ImplOpenGL3_Init("#version 300 es");
        gGLInitialized = true;
        gLastTime = nowSeconds();
    }

    double now = nowSeconds();
    float dt = (float)(now - gLastTime);
    if (!(dt > 0.0f && dt <= 0.5f)) dt = 1.0f / 60.0f;
    gLastTime = now;

    ImGuiIO& io = ImGui::GetIO();
    io.DeltaTime = dt;

    std::deque<InputEvent> events;
    {
        std::lock_guard<std::mutex> lk(gInputMutex);
        events.swap(gPendingInput);
    }

    for (const auto& e : events) {
        switch (e.type) {
            case 0: io.AddMousePosEvent(e.x, e.y); break;
            case 1: io.AddMouseButtonEvent(e.key, e.down); break;
            case 2: io.AddMouseWheelEvent(0.0f, e.delta); break;
            case 3: Keyboard::mPressedKeys[e.key] = e.down; break;
            case 4:
                if (gFeatureManager && gFeatureManager->mModuleManager) {
                    auto cg = gFeatureManager->mModuleManager->getModule<ClickGui>();
                    if (cg) cg->toggle();
                }
                break;
            case 5:
                io.AddMousePosEvent(e.x, e.y);
                gRightClickFrames = 2;
                break;
            default: break;
        }
    }

    if (gRightClickFrames > 0) {
        bool down = (gRightClickFrames == 2);
        io.AddMouseButtonEvent(1, down);
        gRightClickFrames--;
    }

    ImGui_ImplOpenGL3_NewFrame();
    ImGui::NewFrame();

    if (gFeatureManager && gFeatureManager->mModuleManager) {
        gFeatureManager->mModuleManager->onClientTick();

        auto cg = gFeatureManager->mModuleManager->getModule<ClickGui>();
        if (cg) {
            if (!gSentResize) {
                gSentResize = true;
                WindowResizeEvent ev((int)gFramebufferWidth, (int)gFramebufferHeight);
                cg->onWindowResizeEvent(ev);
            }
            RenderEvent rev;
            cg->onRenderEvent(rev);

            drawFloatingButton(cg);
        }

        auto al = gFeatureManager->mModuleManager->getModule<Arraylist>();
        if (al) {
            RenderEvent rev2;
            al->onRenderEvent(rev2);
        }
        auto wm = gFeatureManager->mModuleManager->getModule<Watermark>();
        if (wm) {
            RenderEvent rev3;
            wm->onRenderEvent(rev3);
        }
        auto nt = gFeatureManager->mModuleManager->getModule<Notifications>();
        if (nt) {
            RenderEvent rev4;
            nt->onRenderEvent(rev4);
        }
    }

    ImGui::Render();

    glViewport(0, 0, gFramebufferWidth, gFramebufferHeight);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_Shutdown(JNIEnv*, jclass) {
    if (gGLInitialized) {
        ImGui_ImplOpenGL3_Shutdown();
        gGLInitialized = false;
    }
    if (gContextCreated) {
        if (gFeatureManager) gFeatureManager->shutdown();
        ImGui::DestroyContext();
        gContextCreated = false;
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_TouchDown(JNIEnv*, jclass, jfloat x, jfloat y) {
    if (!gContextCreated) return;
    InputEvent move;
    move.type = 0;
    move.x = x / gEffectiveScale;
    move.y = y / gEffectiveScale;
    queueInput(move);

    InputEvent down;
    down.type = 1;
    down.key = 0;
    down.down = true;
    queueInput(down);
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_TouchMove(JNIEnv*, jclass, jfloat x, jfloat y) {
    if (!gContextCreated) return;
    InputEvent e;
    e.type = 0;
    e.x = x / gEffectiveScale;
    e.y = y / gEffectiveScale;
    queueInput(e);
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_TouchUp(JNIEnv*, jclass, jfloat x, jfloat y) {
    if (!gContextCreated) return;
    InputEvent move;
    move.type = 0;
    move.x = x / gEffectiveScale;
    move.y = y / gEffectiveScale;
    queueInput(move);

    InputEvent up;
    up.type = 1;
    up.key = 0;
    up.down = false;
    queueInput(up);
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_RightClick(JNIEnv*, jclass, jfloat x, jfloat y) {
    if (!gContextCreated) return;
    InputEvent e;
    e.type = 5;
    e.x = x / gEffectiveScale;
    e.y = y / gEffectiveScale;
    queueInput(e);
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_Wheel(JNIEnv*, jclass, jfloat delta) {
    if (!gContextCreated) return;
    InputEvent e;
    e.type = 2;
    e.delta = delta;
    queueInput(e);
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_KeyEvent(JNIEnv*, jclass, jint key, jboolean down) {
    if (!gContextCreated) return;
    InputEvent e;
    e.type = 3;
    e.key = key;
    e.down = (down == JNI_TRUE);
    queueInput(e);
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_ToggleGui(JNIEnv*, jclass) {
    if (!gContextCreated) return;
    InputEvent e;
    e.type = 4;
    queueInput(e);
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_SetGuiOpen(JNIEnv*, jclass, jboolean open) {
    if (!gContextCreated) return;
    if (!gFeatureManager || !gFeatureManager->mModuleManager) return;
    auto cg = gFeatureManager->mModuleManager->getModule<ClickGui>();
    if (!cg) return;
    bool want = (open == JNI_TRUE);
    if (cg->mEnabled != want) {
        InputEvent e;
        e.type = 4;
        queueInput(e);
    }
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_mlxingc_solstice_SolsticeUI_IsGuiOpen(JNIEnv*, jclass) {
    if (gFeatureManager && gFeatureManager->mModuleManager) {
        auto cg = gFeatureManager->mModuleManager->getModule<ClickGui>();
        if (cg) return cg->mEnabled ? JNI_TRUE : JNI_FALSE;
    }
    return JNI_FALSE;
}

extern "C" JNIEXPORT jfloat JNICALL
Java_com_mlxingc_solstice_SolsticeUI_GetUiScale(JNIEnv*, jclass) {
    return gEffectiveScale;
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_SetDisplay(JNIEnv*, jclass, jint) {}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_SetFontSize(JNIEnv*, jclass, jfloat) {}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_SetWatermarkText(JNIEnv*, jclass, jstring) {}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_SetTheme(JNIEnv*, jclass, jint theme) {
    if (gFeatureManager && gFeatureManager->mModuleManager) {
        auto iface = gFeatureManager->mModuleManager->getModule<Interface>();
        if (iface) iface->mMode.mValue = (Interface::ColorTheme)theme;
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_SetConfigPath(JNIEnv*, jclass, jstring) {}
extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_SaveConfig(JNIEnv*, jclass) {}
extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_LoadConfig(JNIEnv*, jclass) {}
extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_Notify(JNIEnv*, jclass, jstring, jint, jfloat) {}
extern "C" JNIEXPORT jint JNICALL
Java_com_mlxingc_solstice_SolsticeUI_DebugStateHash(JNIEnv*, jclass) { return 0; }

extern "C" JNIEXPORT jint JNI_OnLoad(JavaVM*, void*) { return JNI_VERSION_1_6; }
