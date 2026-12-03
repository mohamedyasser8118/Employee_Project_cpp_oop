#ifndef CONSOLE_UI_H
#define CONSOLE_UI_H

/**
 * @brief Interactive Windows console UI helper for menus, banners, and line editing.
 *
 * Replaces standalone procedural code from task8_menu.cpp and Dynamic_Line_Editor.cpp
 * with reusable object-oriented methods. Uses only C-strings (`const char*` / `char*`)
 * and `int` flags (`1` / `0`) — no `std::string` or `bool`.
 */
class ConsoleUI {
private:
    void* consoleHandle; // Stored as void* to keep <windows.h> out of the header

public:
    // Console color attribute constants (CLR_ prefix avoids <windows.h> COLOR_* macros)
    enum Color {
        CLR_DEFAULT = 7,
        CLR_MUTED = 8,
        CLR_SUCCESS = 10,
        CLR_HEADER = 11,
        CLR_ERROR = 12,
        CLR_INPUT = 14,
        CLR_HIGHLIGHT = 31
    };

    ConsoleUI();

    // --- Screen & Cursor Control ---
    void clearScreen() const;
    void gotoxy(int x, int y) const;
    void setColor(int color) const;
    void resetColor() const;
    void setCursorVisible(int visible) const;

    // --- Layout & Status Helpers ---
    void drawBanner(const char* title, const char* subtitle = nullptr) const;
    void drawDivider(int y, int width = 66) const;
    void showMessage(int y, const char* msg, int isError = 0) const;
    void waitForKey(const char* prompt = "Press any key to continue...") const;
    void waitForEsc(const char* prompt = "Press ESC to return...") const;

    // --- Interactive Arrow-Key Menu ---
    // Returns selected index (0 .. count - 1), or -1 if ESC is pressed.
    int showMenu(const char* title, const char* subtitle,
                 const char* items[], int count) const;

    // --- Dynamic Line Editor at Any (x, y) Coordinate ---
    // Supports Left/Right/Home/End, Insert/Overwrite toggle, Backspace, Delete.
    // Returns 1 if confirmed with Enter, or 0 if cancelled with ESC.
    int readLine(int x, int y, int maxLen, char* outBuf, int bufSize,
                 const char* initialValue = nullptr, int digitsOnly = 0,
                 int statusY = -1) const;

    // Numeric wrapper around readLine; returns 1 on valid integer input, 0 on ESC/empty.
    int readInt(int x, int y, int maxLen, int* outValue,
                int hasDefault = 0, int defaultVal = 0, int statusY = -1) const;
};

#endif
