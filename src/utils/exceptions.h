#pragma once

#include <coreinit/exception.h>
#include <string>

void DumpContext(OSContext *context, const char *excType);
void InstallExceptionHandlers();
bool ConsumePendingCrashReport(std::string &threadName, std::string &report);
