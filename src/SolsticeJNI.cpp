#include <cmath>
#include <jni.h>
#include <android/log.h>
#include <GLES3/gl3.h>
#include <memory>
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
static float g_downX = 0, g_downY = 0;
static bool g_downSent = false, g_moved = false;
static const float TOUCH_SLOP = 16.0f;
static bool g_inited = false;
static bool g_sentResize = false;
static bool g_guiOpen = true;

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

    ImGui::GetIO().DisplaySize = g_size;
    MathUtils::displaySize = glm::vec2(g_size.x, g_size.y);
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
            cg->mEnabled = g_guiOpen;
            RenderEvent ev;
            cg->onRenderEvent(ev);
        }
        auto al = gFeatureManager->mModuleManager->getModule<Arraylist>();
        if (al) {
            al->mEnabled = true;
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

extern "C" JNIEXPORT void JNICALL Java_com_mlxingc_solstice_SolsticeUI_TouchDown(JNIEnv*, jclass, jfloat x, jfloat y) {
    g_downX = x; g_downY = y; g_downSent = true; g_moved = false;
    ImGuiIO& io = ImGui::GetIO();
    io.AddMousePosEvent(x, y);
    io.AddMouseButtonEvent(0, true);
}
extern "C" JNIEXPORT void JNICALL Java_com_mlxingc_solstice_SolsticeUI_TouchMove(JNIEnv*, jclass, jfloat x, jfloat y) {
    if (g_downSent && !g_moved) {
        if (std::fabs(x - g_downX) + std::fabs(y - g_downY) > TOUCH_SLOP) g_moved = true;
        else return;
    }
    ImGui::GetIO().AddMousePosEvent(x, y);
}
extern "C" JNIEXPORT void JNICALL Java_com_mlxingc_solstice_SolsticeUI_TouchUp(JNIEnv*, jclass, jfloat x, jfloat y) {
    ImGuiIO& io = ImGui::GetIO();
    io.AddMousePosEvent(x, y);
    io.AddMouseButtonEvent(0, false);
    g_downSent = false;
    g_moved = false;
}
extern "C" JNIEXPORT void JNICALL Java_com_mlxingc_solstice_SolsticeUI_RightClick(JNIEnv*, jclass, jfloat x, jfloat y) {
    ImGuiIO& io = ImGui::GetIO();
    io.AddMousePosEvent(x, y);
    io.AddMouseButtonEvent(1, true);
    io.AddMouseButtonEvent(1, false);
}
extern "C" JNIEXPORT void JNICALL Java_com_mlxingc_solstice_SolsticeUI_Wheel(JNIEnv*, jclass, jfloat delta) {
    ImGui::GetIO().AddMouseWheelEvent(0.0f, delta * 0.5f);
}
extern "C" JNIEXPORT void JNICALL Java_com_mlxingc_solstice_SolsticeUI_KeyEvent(JNIEnv*, jclass, jint, jboolean) {}
extern "C" JNIEXPORT void JNICALL Java_com_mlxingc_solstice_SolsticeUI_ToggleGui(JNIEnv*, jclass) {
    g_guiOpen = !g_guiOpen;
    if (gFeatureManager && gFeatureManager->mModuleManager) {
        gFeatureManager->mModuleManager->onClientTick();
        auto cg = gFeatureManager->mModuleManager->getModule<ClickGui>();
        if (cg) cg->mEnabled = g_guiOpen;
    }
}
extern "C" JNIEXPORT void JNICALL Java_com_mlxingc_solstice_SolsticeUI_SetGuiOpen(JNIEnv*, jclass, jboolean open) {
    g_guiOpen = (open == JNI_TRUE);
    if (gFeatureManager && gFeatureManager->mModuleManager) {
        gFeatureManager->mModuleManager->onClientTick();
        auto cg = gFeatureManager->mModuleManager->getModule<ClickGui>();
        if (cg) cg->mEnabled = g_guiOpen;
    }
}
extern "C" JNIEXPORT jboolean JNICALL Java_com_mlxingc_solstice_SolsticeUI_IsGuiOpen(JNIEnv*, jclass) { return g_guiOpen ? JNI_TRUE : JNI_FALSE; }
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
