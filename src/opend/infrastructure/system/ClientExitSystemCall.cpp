#include "ClientExitSystemCall.h"

#include <sysapp/launch.h>

void ClientExitSystemCall::clientExit()
{
    SYSLaunchMiiStudio(nullptr);
}

void ClientExitSystemCall::initDevice()
{
}

void ClientExitSystemCall::deinitDevice()
{
}
