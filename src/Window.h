// Window.h — a tiny "RAII" wrapper around raylib's window.
//
// RAII = "Resource Acquisition Is Initialization". The idea:
//   * the constructor ACQUIRES a resource (here: opens the window),
//   * the destructor RELEASES it (closes the window),
// so the resource's lifetime is tied to an object's lifetime. When the object
// goes out of scope, C++ calls the destructor automatically, even if we return
// early or an exception is thrown. You can never "forget" to clean up.
#pragma once  // only include this header once per .cpp file

#include <raylib.h>

#include <string_view>

class Window {
public:
    Window(int width, int height, std::string_view title, int targetFps) {
        // raylib wants a C string, so std::string_view's data() must point at
        // null-terminated text. Passing a string literal (as main.cpp does) is safe.
        InitWindow(width, height, title.data());
        SetTargetFPS(targetFps);
    }

    ~Window() { CloseWindow(); }

    // There is only ONE real window. Copying this object would mean two
    // destructors each try to close it, so we forbid copying (and moving).
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    Window(Window&&) = delete;
    Window& operator=(Window&&) = delete;

    // [[nodiscard]]: the compiler warns if you call this and ignore the answer.
    // const: calling this does not change the Window object.
    [[nodiscard]] bool shouldClose() const { return WindowShouldClose(); }
};
