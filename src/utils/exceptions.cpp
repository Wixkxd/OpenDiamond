#include "exceptions.h"

#include "OpenDiamondConfig.h"

#include <cstring>
#include <cstdio>
#include <string>
#include <thread>

#include <coreinit/debug.h>
#include <coreinit/ios.h>
#include <coreinit/screen.h>
#include <coreinit/thread.h>
#include <coreinit/title.h>

#include <sysapp/launch.h>

#include "logger.h"
#include "IOSUReboot.h"

#define IOCTL_SVC 0x02

#define ALIGN(align) __attribute__((aligned(align)))
#define ALIGN_0x40 ALIGN(0x40)

#ifdef __COMPILE_WUPS__
extern "C" void __init();
#endif

namespace
{
    constexpr size_t CRASH_REPORT_BUFFER_SIZE = 2048;
    constexpr size_t CRASH_THREAD_NAME_SIZE = 64;

    volatile bool gPendingClientCrashReport = false;
    char gPendingCrashThreadName[CRASH_THREAD_NAME_SIZE] = {};
    char gPendingCrashReport[CRASH_REPORT_BUFFER_SIZE] = {};

    const char *GetThreadName(OSThread *thread)
    {
        if (!thread || !thread->name)
            return "(null)";
        return thread->name;
    }

    void AppendText(char *dst, unsigned int dstSize, const char *text)
    {
        if (!dst || dstSize == 0 || !text)
            return;

        unsigned int pos = 0;
        while (pos + 1 < dstSize && dst[pos])
            pos++;
        for (unsigned int i = 0; pos + 1 < dstSize && text[i]; i++)
            dst[pos++] = text[i];
        dst[pos] = '\0';
    }

    void AppendHex32(char *dst, unsigned int dstSize, const char *label, unsigned int value)
    {
        static const char HEX[] = "0123456789ABCDEF";
        AppendText(dst, dstSize, label);
        char tmp[9];
        for (int i = 7; i >= 0; i--)
        {
            tmp[7 - i] = HEX[(value >> (i * 4)) & 0xF];
        }
        tmp[8] = '\0';
        AppendText(dst, dstSize, tmp);
    }

    bool IsDefaultCore1Thread(OSThread *thread)
    {
        return std::strcmp(GetThreadName(thread), "Default Core 1") == 0;
    }

    void QueueClientCrashReport(const char *threadName, const char *report)
    {
        if (gPendingClientCrashReport)
            return;

        std::snprintf(gPendingCrashThreadName, CRASH_THREAD_NAME_SIZE, "%s", threadName ? threadName : "(null)");
        std::snprintf(gPendingCrashReport, CRASH_REPORT_BUFFER_SIZE, "%s", report ? report : "");
        gPendingClientCrashReport = true;
    }

    bool HandleNonDefaultCoreException(OSThread *currentThread, const char *buffer)
    {
        if (IsDefaultCore1Thread(currentThread))
            return false;

        QueueClientCrashReport(GetThreadName(currentThread), buffer);
        OSExitThread(-1);
        return true;
    }
}

bool ConsumePendingCrashReport(std::string &threadName, std::string &report)
{
    if (!gPendingClientCrashReport)
        return false;

    threadName = gPendingCrashThreadName;
    report = gPendingCrashReport;
    gPendingCrashReport[0] = '\0';
    gPendingCrashThreadName[0] = '\0';
    gPendingClientCrashReport = false;
    return true;
}

void DumpContext(OSContext *context, const char *excType_)
{
    auto currentThread = OSGetCurrentThread();

    char buffer[CRASH_REPORT_BUFFER_SIZE];
    snprintf(buffer, CRASH_REPORT_BUFFER_SIZE,
        "\n\n[OpenDiamond exception handler]\n\n%s exception occurred!\n"
        "Exception Thread: %s\n"
#ifdef __COMPILE_WUPS__
        "Start Section: textAddress[%08X]\n"
#endif
#ifdef __COMPILE_ELF__
        "Start Section: textAddress[0x00802000]\n"
#endif
        "r0 :%08X r1 :%08X r2 :%08X r3 :%08X r4 :%08X\n"
        "r5 :%08X r6 :%08X r7 :%08X r8 :%08X r9 :%08X\n"
        "r10:%08X r11:%08X r12:%08X r13:%08X r14:%08X\n"
        "r15:%08X r16:%08X r17:%08X r18:%08X r19:%08X\n"
        "r20:%08X r21:%08X r22:%08X r23:%08X r24:%08X\n"
        "r25:%08X r26:%08X r27:%08X r28:%08X r29:%08X\n"
        "r30:%08X r31:%08X LR :%08X CTR:%08X XER:%08X\n"
        "\n"
        "SRR0:%08X SRR1:%08X DSISR:%08X DAR:%08X\n",
        excType_,
        GetThreadName(currentThread),
#ifdef __COMPILE_WUPS__
        (unsigned int) __init,
#endif
        context->gpr[0], context->gpr[1], context->gpr[2], context->gpr[3],
        context->gpr[4], context->gpr[5], context->gpr[6], context->gpr[7],
        context->gpr[8], context->gpr[9], context->gpr[10], context->gpr[11],
        context->gpr[12], context->gpr[13], context->gpr[14], context->gpr[15],
        context->gpr[16], context->gpr[17], context->gpr[18], context->gpr[19],
        context->gpr[20], context->gpr[21], context->gpr[22], context->gpr[23],
        context->gpr[24], context->gpr[25], context->gpr[26], context->gpr[27],
        context->gpr[28], context->gpr[29], context->gpr[30], context->gpr[31],
        context->lr, context->ctr, context->xer, context->srr0, context->srr1,
        context->dsisr, context->dar);

    if (HandleNonDefaultCoreException(currentThread, buffer))
    {
        return;
    }

    std::mutex mtx;

    mtx.lock();

    OSScreenInit();
    OSScreenEnableEx(SCREEN_TV, 1);
    OSScreenEnableEx(SCREEN_DRC, 1);
    uint32_t tvSize = OSScreenGetBufferSizeEx(SCREEN_TV);
    OSScreenSetBufferEx(SCREEN_TV, (unsigned char *) 0xf4000000);
    OSScreenSetBufferEx(SCREEN_DRC, (unsigned char *) 0xf4000000 + tvSize);
    OSScreenClearBufferEx(SCREEN_TV, 0x610046ff);
    OSScreenClearBufferEx(SCREEN_DRC, 0x610046ff);

#ifdef COMPILE_DEBUG_MODE_ENABLED
    DEBUG_FUNCTION_LINE("%s", buffer);
    OSScreenClearBufferEx(SCREEN_TV, 0x610046ff);
    OSScreenClearBufferEx(SCREEN_DRC, 0x610046ff);
    OSScreenPutFontEx(SCREEN_TV, 0, 0, buffer);
    OSScreenPutFontEx(SCREEN_DRC, 0, 0, buffer);
    OSScreenFlipBuffersEx(SCREEN_TV);
    OSScreenFlipBuffersEx(SCREEN_DRC);
#else
    OSScreenClearBufferEx(SCREEN_TV, 0x610046ff);
    OSScreenClearBufferEx(SCREEN_DRC, 0x610046ff);
    OSScreenPutFontEx(SCREEN_TV, 0, 0, "[OpenDiamond exception handler]\n\nMinecraft or OpenDiamond has crashed.\nThe report is available in local logs.");
    OSScreenPutFontEx(SCREEN_DRC, 0, 0, "[OpenDiamond exception handler]\n\nMinecraft or OpenDiamond has crashed.\nThe report is available in local logs.");
    OSScreenFlipBuffersEx(SCREEN_TV);
    OSScreenFlipBuffersEx(SCREEN_DRC);
#endif
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    IOSUReboot();
    OSFatal("Uncaught exception");
    OSExitThread(-1);
    mtx.unlock();
}

BOOL DSIHandler(OSContext *context)
{
    DumpContext(context, "A DSI");
    return true;
}

BOOL ISIHandler(OSContext *context)
{
    DumpContext(context, "An ISI");
    return true;
}

BOOL ProgramHandler(OSContext *context)
{
    DumpContext(context, "A program");
    return true;
}

void handle_sigabrt(int signum)
{
    char msg[100];
    snprintf(msg, 100, "abort called %d", signum);
}

#ifndef __COMPILE_WUPS__
extern "C" void abort(void)
{
    auto currentThread = OSGetCurrentThread();
    OSContext *context = OSGetCurrentContext();

    char buffer[CRASH_REPORT_BUFFER_SIZE] = {};
    AppendText(buffer, CRASH_REPORT_BUFFER_SIZE, "\n\n[OpenDiamond exception handler]\n\nabort Abort called. Uncaught exception?\n");
    AppendText(buffer, CRASH_REPORT_BUFFER_SIZE, "Abort Thread: ");
    AppendText(buffer, CRASH_REPORT_BUFFER_SIZE, GetThreadName(currentThread));
    AppendText(buffer, CRASH_REPORT_BUFFER_SIZE, "\n");
#ifdef __COMPILE_WUPS__
    AppendHex32(buffer, CRASH_REPORT_BUFFER_SIZE, "Start Section: textAddress[", (unsigned int) __init);
    AppendText(buffer, CRASH_REPORT_BUFFER_SIZE, "]\n");
#endif
#ifdef __COMPILE_ELF__
    AppendText(buffer, CRASH_REPORT_BUFFER_SIZE, "Start Section: textAddress[0x00802000]\n");
#endif
    if (context)
    {
        for (int i = 0; i < 32; i++)
        {
            AppendText(buffer, CRASH_REPORT_BUFFER_SIZE, "r");
            if (i < 10)
                AppendText(buffer, CRASH_REPORT_BUFFER_SIZE, "0");
            char index[] = {static_cast<char>('0' + (i / 10)), static_cast<char>('0' + (i % 10)), ':', '\0'};
            AppendText(buffer, CRASH_REPORT_BUFFER_SIZE, index);
            AppendHex32(buffer, CRASH_REPORT_BUFFER_SIZE, "", context->gpr[i]);
            AppendText(buffer, CRASH_REPORT_BUFFER_SIZE, (i % 4) == 3 ? "\n" : " ");
        }
        AppendHex32(buffer, CRASH_REPORT_BUFFER_SIZE, "LR :", context->lr);
        AppendText(buffer, CRASH_REPORT_BUFFER_SIZE, " ");
        AppendHex32(buffer, CRASH_REPORT_BUFFER_SIZE, "CTR:", context->ctr);
        AppendText(buffer, CRASH_REPORT_BUFFER_SIZE, " ");
        AppendHex32(buffer, CRASH_REPORT_BUFFER_SIZE, "XER:", context->xer);
        AppendText(buffer, CRASH_REPORT_BUFFER_SIZE, "\n");
        AppendHex32(buffer, CRASH_REPORT_BUFFER_SIZE, "SRR0:", context->srr0);
        AppendText(buffer, CRASH_REPORT_BUFFER_SIZE, " ");
        AppendHex32(buffer, CRASH_REPORT_BUFFER_SIZE, "SRR1:", context->srr1);
        AppendText(buffer, CRASH_REPORT_BUFFER_SIZE, " ");
        AppendHex32(buffer, CRASH_REPORT_BUFFER_SIZE, "DSISR:", context->dsisr);
        AppendText(buffer, CRASH_REPORT_BUFFER_SIZE, " ");
        AppendHex32(buffer, CRASH_REPORT_BUFFER_SIZE, "DAR:", context->dar);
        AppendText(buffer, CRASH_REPORT_BUFFER_SIZE, "\n");
    }

    if (HandleNonDefaultCoreException(currentThread, buffer))
    {
        while (true)
        {
        }
    }

    std::mutex mtx;

    mtx.lock();

    OSScreenInit();
    OSScreenEnableEx(SCREEN_TV, 1);
    OSScreenEnableEx(SCREEN_DRC, 1);
    uint32_t tvSize = OSScreenGetBufferSizeEx(SCREEN_TV);
    OSScreenSetBufferEx(SCREEN_TV, (unsigned char *) 0xf4000000);
    OSScreenSetBufferEx(SCREEN_DRC, (unsigned char *) 0xf4000000 + tvSize);
    OSScreenClearBufferEx(SCREEN_TV, 0x610046ff);
    OSScreenClearBufferEx(SCREEN_DRC, 0x610046ff);

#ifdef COMPILE_DEBUG_MODE_ENABLED
    DEBUG_FUNCTION_LINE("%s", buffer);
    OSScreenClearBufferEx(SCREEN_TV, 0x610046ff);
    OSScreenClearBufferEx(SCREEN_DRC, 0x610046ff);
    OSScreenPutFontEx(SCREEN_TV, 0, 0, buffer);
    OSScreenPutFontEx(SCREEN_DRC, 0, 0, buffer);
    OSScreenFlipBuffersEx(SCREEN_TV);
    OSScreenFlipBuffersEx(SCREEN_DRC);
#else
    OSScreenClearBufferEx(SCREEN_TV, 0x610046ff);
    OSScreenClearBufferEx(SCREEN_DRC, 0x610046ff);
    OSScreenPutFontEx(SCREEN_TV, 0, 0, "[OpenDiamond exception handler]\n\nOpenDiamond has crashed.\nThe report is available in local logs.");
    OSScreenPutFontEx(SCREEN_DRC, 0, 0, "[OpenDiamond exception handler]\n\nOpenDiamond has crashed.\nThe report is available in local logs.");
    OSScreenFlipBuffersEx(SCREEN_TV);
    OSScreenFlipBuffersEx(SCREEN_DRC);
#endif
    IOSUReboot();
    OSFatal("Uncaught exception");
    while (true)
    {
        
    }
}
#endif


void InstallExceptionHandlers()
{
    IOSUReboot_Init();
    OSSetExceptionCallbackEx(OS_EXCEPTION_MODE_GLOBAL_ALL_CORES, OS_EXCEPTION_TYPE_DSI, DSIHandler);
    OSSetExceptionCallbackEx(OS_EXCEPTION_MODE_GLOBAL_ALL_CORES, OS_EXCEPTION_TYPE_ISI, ISIHandler);
    OSSetExceptionCallbackEx(OS_EXCEPTION_MODE_GLOBAL_ALL_CORES, OS_EXCEPTION_TYPE_PROGRAM, ProgramHandler);
}
