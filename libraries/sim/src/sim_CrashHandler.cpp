#include "simulator/sim_CrashHandler.hpp"

#include <nitro/types.h>

#ifdef SDK_BUILD_WIN64
#include <windows.h>
#endif
#ifdef SDK_BUILD_LINUX
#include <signal.h>
#endif

#include <string>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <SDL2/SDL.h>
#if SIM_LIBBACKTRACE_SUPPORT
#include <backtrace.h>
#endif

#include "simulator/sim.h"

namespace SIM {

static std::string sBacktraceString = "";

#if SIM_LIBBACKTRACE_SUPPORT
static void BacktraceErrorCallback(void *data, const char *msg, int errnum) {
    fprintf(stderr, "Backtrace error: %s (errnum: %d)\n", msg, errnum);
}

static int BacktraceFrameCallback(void *data, uintptr_t pc, const char *filename, int lineno, const char *function) {
    char backtraceLine[2048] = {0};
    snprintf(backtraceLine, 2047, "0x%016llx : %s (%s:%d)\n",
           pc,
           function ? function : "???",
           filename ? filename : "???",
           lineno);
        
    sBacktraceString += std::string(backtraceLine);
    return 0;
}
#endif

static void GetBacktrace() {
#if SIM_LIBBACKTRACE_SUPPORT
    sBacktraceString = "";
    struct backtrace_state *state = backtrace_create_state(NULL, 1, BacktraceErrorCallback, NULL);
    if (state) {
        backtrace_full(state, 1, BacktraceFrameCallback, BacktraceErrorCallback, NULL);
    }
#endif
}

static void WriteCrashReportFile() {
    FILE * crashReportFile = fopen("crash_report.txt", "w");

    if(crashReportFile) {
        fwrite(sBacktraceString.c_str(), 1, sBacktraceString.size(), crashReportFile);
        fclose(crashReportFile);
    }
}

static void ShowErrorMessage() {
    std::string errorMessageString = "";

    errorMessageString += std::string(SIM_GetExeName()) + " has crashed.\n";
#if SIM_LIBBACKTRACE_SUPPORT
    errorMessageString += std::string("A crash log was saved to 'crash_report.txt'.");
#endif

    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", errorMessageString.c_str(), NULL);
}

#ifdef SDK_BUILD_LINUX
static void CrashHandlerLinux(int signal) {
    GetBacktrace();
    WriteCrashReportFile();
    ShowErrorMessage();

    exit(-1);
}
#endif
#ifdef SDK_BUILD_WIN64
static LONG WINAPI CrashHandlerWindows(EXCEPTION_POINTERS *ExceptionInfo) {
    GetBacktrace();
    WriteCrashReportFile();
    ShowErrorMessage();

    return EXCEPTION_EXECUTE_HANDLER;
}
#endif

void InitCrashHandler() {
#ifdef SDK_BUILD_LINUX
    struct sigaction myAction;
    myAction.sa_handler = CrashHandlerLinux;
    sigemptyset(&myAction.sa_mask);
    myAction.sa_flags = 0;

    sigaction(SIGSEGV, &myAction, NULL);
    sigaction(SIGFPE, &myAction, NULL);
    sigaction(SIGILL, &myAction, NULL);
    sigaction(SIGPIPE, &myAction, NULL);
    sigaction(SIGBUS, &myAction, NULL);
    sigaction(SIGABRT, &myAction, NULL);
#endif
#ifdef SDK_BUILD_WIN64
    SetUnhandledExceptionFilter(CrashHandlerWindows);
#endif
}


}