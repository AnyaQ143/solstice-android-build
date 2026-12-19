#include <jni.h>
#include <android/log.h>
#include <GLES3/gl3.h>
#include <memory>
#include <mutex>
#include <deque>
#include <cmath>
#include "imgui.h"
#include "imgui_impl_opengl3.h"
#include <Features/FeatureManager.hpp>
#include <Features/Modules/ModuleManager.hpp>
#include <Features/Modules/Visual/ClickGui.hpp>
#include <Features/Modules/Visual/Arraylist.hpp>
#include <Features/Events/RenderEvent.hpp>
#include <Features/Events/WindowResizeEvent.hpp>
#include <Utils/FontHelper.hpp>
#include <Utils/MiscUtils/MathUtils.hpp>

#define LOG(...) __android_log_print(ANDROID_LOG_INFO, "Solstice", __VA_ARGS__)

static ImVec2 g_size = {0, 0};
static bool g_inited = false;
static bool g_sentResize = false;

struct TouchEvent {
    enum Type { LEFT_DOWN, LEFT_UP, RIGHT_DOWN, RIGHT_UP, MOVE, WHEEL } type;
    float x, y, delta;
};
static std::mutex g_mutex;
static std::deque<TouchEvent> g_events;
static bool g_dragging = false;
static float g_downX = 0, g_downY = 0;
static const float TOUCH_SLOP = 16.0f;

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_Init(JNIEnv*, jclass) {
    if (g_inited) {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui::DestroyContext();
        g_inited = false;
    }
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.MouseDragThreshold = 16.0f;
    ImGui::StyleColorsDark();
    ImGui_ImplOpenGL3_Init("#version 300 es");
    FontHelper::load();
    gFeatureManager = std::make_shared<FeatureManager>();
    gFeatureManager->init();
    g_sentResize = false;
    g_inited = true;
    LOG("Solstice UI init ok");
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_Resize(JNIEnv*, jclass, jint w, jint h) {
    g_size = ImVec2((float)w, (float)h);
    MathUtils::displaySize = glm::vec2((float)w, (float)h);
    MathUtils::fov = glm::vec2((float)w, (float)h);
    if (g_inited) ImGui::GetIO().DisplaySize = g_size;
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_Render(JNIEnv*, jclass) {
    if (!g_inited || g_size.x <= 0 || g_size.y <= 0) return;

    glViewport(0, 0, (int)g_size.x, (int)g_size.y);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = g_size;
    MathUtils::displaySize = glm::vec2(g_size.x, g_size.y);

    {
        std::lock_guard<std::mutex> lk(g_mutex);
        float wheelAccum = 0.0f;
        while (!g_events.empty()) {
            TouchEvent ev = g_events.front();
            if (ev.type == TouchEvent::WHEEL) {
                wheelAccum += ev.delta;
                g_events.pop_front();
                continue;
            }
            g_events.pop_front();
            if (ev.type == TouchEvent::MOVE) {
                io.AddMousePosEvent(ev.x, ev.y);
                continue;
            }
            if (ev.type == TouchEvent::LEFT_DOWN) {
                io.AddMousePosEvent(ev.x, ev.y);
                io.AddMouseButtonEvent(0, true);
            } else if (ev.type == TouchEvent::LEFT_UP) {
                io.AddMousePosEvent(ev.x, ev.y);
                io.AddMouseButtonEvent(0, false);
            } else if (ev.type == TouchEvent::RIGHT_DOWN) {
                io.AddMousePosEvent(ev.x, ev.y);
                io.AddMouseButtonEvent(1, true);
            } else if (ev.type == TouchEvent::RIGHT_UP) {
                io.AddMousePosEvent(ev.x, ev.y);
                io.AddMouseButtonEvent(1, false);
            }
            break;
        }
        if (std::fabs(wheelAccum) > 0.001f) {
            io.AddMouseWheelEvent(0.0f, wheelAccum);
        }
    }

    ImGui_ImplOpenGL3_NewFrame();
    ImGui::NewFrame();

    if (gFeatureManager && gFeatureManager->mModuleManager) {
        gFeatureManager->mModuleManager->onClientTick();

        auto cg = gFeatureManager->mModuleManager->getModule<ClickGui>();
        if (cg) {
            if (!g_sentResize) {
                g_sentResize = true;
                WindowResizeEvent wrev((int)g_size.x, (int)g_size.y);
                cg->onWindowResizeEvent(wrev);
            }
            RenderEvent ev;
            cg->onRenderEvent(ev);
        }
        auto al = gFeatureManager->mModuleManager->getModule<Arraylist>();
        if (al) {
            RenderEvent ev2;
            al->onRenderEvent(ev2);
        }
    }

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_Shutdown(JNIEnv*, jclass) {
    if (g_inited) {
        if (gFeatureManager) gFeatureManager->shutdown();
        ImGui_ImplOpenGL3_Shutdown();
        ImGui::DestroyContext();
        g_inited = false;
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_TouchDown(JNIEnv*, jclass, jfloat x, jfloat y) {
    std::lock_guard<std::mutex> lk(g_mutex);
    g_downX = x; g_downY = y; g_dragging = false;
    g_events.push_back({TouchEvent::LEFT_DOWN, x, y, 0});
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_TouchMove(JNIEnv*, jclass, jfloat x, jfloat y) {
    std::lock_guard<std::mutex> lk(g_mutex);
    if (!g_dragging) {
        if (std::fabs(x - g_downX) + std::fabs(y - g_downY) > TOUCH_SLOP)
            g_dragging = true;
        else
            return;
    }
    g_events.push_back({TouchEvent::MOVE, x, y, 0});
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_TouchUp(JNIEnv*, jclass, jfloat x, jfloat y) {
    std::lock_guard<std::mutex> lk(g_mutex);
    g_dragging = false;
    g_events.push_back({TouchEvent::LEFT_UP, x, y, 0});
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_RightClick(JNIEnv*, jclass, jfloat x, jfloat y) {
    std::lock_guard<std::mutex> lk(g_mutex);
    g_events.push_back({TouchEvent::RIGHT_DOWN, x, y, 0});
    g_events.push_back({TouchEvent::RIGHT_UP, x, y, 0});
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_Wheel(JNIEnv*, jclass, jfloat delta) {
    std::lock_guard<std::mutex> lk(g_mutex);
    g_events.push_back({TouchEvent::WHEEL, 0, 0, delta * 0.5f});
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_ToggleGui(JNIEnv*, jclass) {
    if (gFeatureManager && gFeatureManager->mModuleManager) {
        auto cg = gFeatureManager->mModuleManager->getModule<ClickGui>();
        if (cg) cg->toggle();
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_SetGuiOpen(JNIEnv*, jclass, jboolean open) {
    if (gFeatureManager && gFeatureManager->mModuleManager) {
        auto cg = gFeatureManager->mModuleManager->getModule<ClickGui>();
        if (cg) cg->setEnabled(open == JNI_TRUE);
    }
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_mlxingc_solstice_SolsticeUI_IsGuiOpen(JNIEnv*, jclass) {
    if (gFeatureManager && gFeatureManager->mModuleManager) {
        auto cg = gFeatureManager->mModuleManager->getModule<ClickGui>();
        if (cg) return cg->mEnabled ? JNI_TRUE : JNI_FALSE;
    }
    return JNI_TRUE;
}

extern "C" JNIEXPORT void JNICALL Java_com_mlxingc_solstice_SolsticeUI_KeyEvent(JNIEnv*, jclass, jint, jboolean) {}
extern "C" JNIEXPORT jfloat JNICALL Java_com_mlxingc_solstice_SolsticeUI_GetUiScale(JNIEnv*, jclass) { return 1.0f; }
extern "C" JNIEXPORT void JNICALL Java_com_mlxingc_solstice_SolsticeUI_SetDisplay(JNIEnv*, jclass, jint) {}
extern "C" JNIEXPORT void JNICALL Java_com_mlxingc_solstice_SolsticeUI_SetFontSize(JNIEnv*, jclass, jfloat) {}
extern "C" JNIEXPORT void JNICALL Java_com_mlxingc_solstice_SolsticeUI_SetWatermarkText(JNIEnv*, jclass, jstring) {}
extern "C" JNIEXPORT void JNICALL Java_com_mlxingc_solstice_SolsticeUI_SetTheme(JNIEnv*, jclass, jint) {}
extern "C" JNIEXPORT void JNICALL Java_com_mlxingc_solstice_SolsticeUI_SetConfigPath(JNIEnv*, jclass, jstring) {}
extern "C" JNIEXPORT void JNICALL Java_com_mlxingc_solstice_SolsticeUI_SaveConfig(JNIEnv*, jclass) {}
extern "C" JNIEXPORT void JNICALL Java_com_mlxingc_solstice_SolsticeUI_LoadConfig(JNIEnv*, jclass) {}
extern "C" JNIEXPORT void JNICALL Java_com_mlxingc_solstice_SolsticeUI_Notify(JNIEnv*, jclass, jstring, jint, jfloat) {}
extern "C" JNIEXPORT jint JNICALL Java_com_mlxingc_solstice_SolsticeUI_DebugStateHash(JNIEnv*, jclass) { return 0; }
extern "C" JNIEXPORT jint JNI_OnLoad(JavaVM*, void*) { return JNI_VERSION_1_6; }
