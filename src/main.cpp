// velocity-roblox-script - external overlay core (sample)
#include <Windows.h>
#include <thread>
#include <string>
#include <vector>

namespace overlay {
    constexpr int TOGGLE_VK = VK_INSERT;
    constexpr int PANIC_VK  = VK_END;

    bool g_running = true;
    bool g_visible = false;

    void render_frame() {
        if (!g_visible) return;
    }

    void input_thread() {
        while (g_running) {
            if (GetAsyncKeyState(TOGGLE_VK) & 1) {
                g_visible = !g_visible;
            }
            if (GetAsyncKeyState(PANIC_VK) & 1) {
                g_running = false;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
    }

    int main_loop() {
        std::thread t(input_thread);
        t.detach();
        while (g_running) {
            render_frame();
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
        return 0;
    }
}

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    return overlay::main_loop();
}
