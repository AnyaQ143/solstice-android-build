#include <jni.h>
#include <android/log.h>
#include <GLES3/gl3.h>
#include "imgui.h"
#include "imgui_impl_opengl3.h"

#define LOG(...) __android_log_print(ANDROID_LOG_INFO, "Solstice", __VA_ARGS__)

static ImVec2 g_size = {0, 0};
static bool g_inited = false;

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_Init(JNIEnv*, jclass) {
    if (!g_inited) {
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO();
        io.IniFilename = nullptr;
        ImGui::StyleColorsDark();
        g_inited = true;
    } else {
        // GL 上下文重建，清理旧的 GL 设备对象
        ImGui_ImplOpenGL3_Shutdown();
    }
    ImGui_ImplOpenGL3_Init("#version 300 es");
    LOG("ImGui init ok");
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_Resize(JNIEnv*, jclass, jint w, jint h) {
    g_size = ImVec2((float)w, (float)h);
    if (g_inited) {
        ImGui::GetIO().DisplaySize = g_size;
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_Render(JNIEnv*, jclass) {
    if (!g_inited || g_size.x <= 0 || g_size.y <= 0) return;

    ImGui::GetIO().DisplaySize = g_size;
    ImGui_ImplOpenGL3_NewFrame();
    ImGui::NewFrame();

    ImGui::SetNextWindowPos(ImVec2(100, 100), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(400, 300), ImGuiCond_FirstUseEver);
    ImGui::Begin("Solstice Test");
    ImGui::Text("Hello from my own SO");
    ImGui::End();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_Shutdown(JNIEnv*, jclass) {
    if (g_inited) {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui::DestroyContext();
        g_inited = false;
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_TouchDown(JNIEnv*, jclass, jfloat x, jfloat y) {
    ImGuiIO& io = ImGui::GetIO();
    io.AddMousePosEvent(x, y);
    io.AddMouseButtonEvent(0, true);
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_TouchMove(JNIEnv*, jclass, jfloat x, jfloat y) {
    ImGui::GetIO().AddMousePosEvent(x, y);
}

extern "C" JNIEXPORT void JNICALL
Java_com_mlxingc_solstice_SolsticeUI_TouchUp(JNIEnv*, jclass, jfloat x, jfloat y) {
    ImGuiIO& io = ImGui::GetIO();
    io.AddMousePosEvent(x, y);
    io.AddMouseButtonEvent(0, false);
}

extern "C" JNIEXPORT void JNICALL Java_com_mlxingc_solstice_SolsticeUI_RightClick(JNIEnv*, jclass, jfloat, jfloat) {}
extern "C" JNIEXPORT void JNICALL Java_com_mlxingc_solstice_SolsticeUI_Wheel(JNIEnv*, jclass, jfloat) {}
extern "C" JNIEXPORT void JNICALL Java_com_mlxingc_solstice_SolsticeUI_KeyEvent(JNIEnv*, jclass, jint, jboolean) {}
extern "C" JNIEXPORT void JNICALL Java_com_mlxingc_solstice_SolsticeUI_ToggleGui(JNIEnv*, jclass) {}
extern "C" JNIEXPORT void JNICALL Java_com_mlxingc_solstice_SolsticeUI_SetGuiOpen(JNIEnv*, jclass, jboolean) {}
extern "C" JNIEXPORT jboolean JNICALL Java_com_mlxingc_solstice_SolsticeUI_IsGuiOpen(JNIEnv*, jclass) { return JNI_TRUE; }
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
