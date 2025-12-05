/*
@*@ Made by @rtl_dispatch_exception
@*@ Hella useful for your internal projects or overall external projects, i will be making a better for internals soon!!
@*@ Enjoy using this ; made with loveee ;333
*/
#pragma once
#include <cstdio>
#include <ctime>
#include <cstdarg>

#ifdef _WIN32
#include <windows.h>
#endif

namespace Lib {
    class Logger {
    public:
        static void Debug(const char* fmt, ...) {
            va_list args;
            va_start(args, fmt);
            PrintLog("Debug", fmt, args, YELLOW);
            va_end(args);
        }

        static void Info(const char* fmt, ...) {
            va_list args;
            va_start(args, fmt);
            PrintLog("INFO", fmt, args, GREEN);
            va_end(args);
        }

        static void Warn(const char* fmt, ...) {
            va_list args;
            va_start(args, fmt);
            PrintLog("WARN", fmt, args, ORANGE);
            va_end(args);
        }

        static void Error(const char* fmt, ...) {
            va_list args;
            va_start(args, fmt);
            PrintLog("ERROR", fmt, args, RED);
            va_end(args);
        }

        static void Default(const char* fmt, ...) {
            va_list args;
            va_start(args, fmt);
            PrintLog("Default", fmt, args, GRAY);
            va_end(args);
        }

    private:
#ifdef _WIN32
        // Windows foreground colors
        static constexpr WORD YELLOW = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
        static constexpr WORD GREEN = FOREGROUND_GREEN | FOREGROUND_INTENSITY;
        static constexpr WORD ORANGE = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
        static constexpr WORD RED = FOREGROUND_RED | FOREGROUND_INTENSITY;
        static constexpr WORD GRAY = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;

        static void SetColor(WORD color) {
            static HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
            SetConsoleTextAttribute(hConsole, color);
        }
#else
        // Linux and MacOS ansi escape codes
        static constexpr const char* YELLOW = "\033[93m";
        static constexpr const char* GREEN = "\033[92m";
        static constexpr const char* ORANGE = "\033[33m";
        static constexpr const char* RED = "\033[91m";
        static constexpr const char* GRAY = "\033[37m";
        static constexpr const char* RESET = "\033[0m";

        static void SetColor(const char* color) {
            printf("%s", color);
        }

        static void ResetColor() {
            printf("%s", RESET);
        }
#endif

        static void PrintLog(const char* level, const char* fmt, va_list args,
#ifdef _WIN32
            WORD color
#else
            const char* color
#endif
        ) {
            time_t now = time(nullptr);
            struct tm local_time;
#ifdef _WIN32
            localtime_s(&local_time, &now);
#else
            localtime_r(&now, &local_time);
#endif
            char timebuf[16];
            strftime(timebuf, sizeof(timebuf), "%H:%M:%S", &local_time);

#ifdef _WIN32
            SetColor(GRAY);
            printf("%s ", timebuf);
            SetColor(color);
            printf("[%s] ", level);
            SetColor(GRAY);
            vprintf(fmt, args);
            printf("\n");
            SetColor(GRAY);
#else
            SetColor(GRAY);
            printf("%s ", timebuf);
            SetColor(color);
            printf("[%s] ", level);
            SetColor(GRAY);
            vprintf(fmt, args);
            printf("\n");
            ResetColor();
#endif
        }
    };
}
