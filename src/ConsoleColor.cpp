#include "RAWR/ConsoleColor.h"
#include "pch.h" // windows.h

namespace RAWR {
    ConsoleColor::ConsoleColor(WORD color) {
        HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_SCREEN_BUFFER_INFO cSBI{};
        GetConsoleScreenBufferInfo(console, &cSBI);
        this->old = cSBI.wAttributes;
        SetConsoleTextAttribute(console, color);
        this->has = true;
    }

    void ConsoleColor::pop() {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), this->old);
        this->has = false;
    }

    void ConsoleColor::emplace(WORD color) {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
    }

    ConsoleColor::~ConsoleColor() {
        if (this->has) this->pop();
    }
}