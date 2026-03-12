#pragma once

//#include <windows.h>
typedef unsigned short WORD;

namespace RAWR {
    class ConsoleColor {
        WORD old;
        bool has;
    public:
        ConsoleColor(WORD color);
        void pop();
        void emplace(WORD color);
        ~ConsoleColor();
    };
} //namespace RAWR