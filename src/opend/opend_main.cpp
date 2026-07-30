#include "opend_main.h"

#include <gx2/swap.h>

#include <OpenDiamondConfig.h>
#include <opend/grape_hyacinth/GHFW.h>
#include <opend/infrastructure/OpenD_Device.h>
#include <opend/ui/OpenD.h>
#include <opend/ui/minecraft/define/MCInWorldDraw.h>
#include <utils/logger.h>

#include <exception>

GHFW *ghfw = nullptr;
bool OpenDExceptionOccurred = false;

void OpenD_PluginThread(CThread *cThread, void *argv)
{
    (void)cThread;
    (void)argv;

    if(OpenDExceptionOccurred) return;
    try
    {
        DEBUG_FUNCTION_LINE("OpenD_PluginThread");
        ghfw = new GHFW(new OpenD_Device);
        ghfw->loadClient(new OpenD(ghfw));
        MinecraftInitProcess::setup(OpenD_MinecraftInit);
        ghfw->registerProcRenderFunc(OpenD_MinecraftUIProc);
    }
    catch (const std::exception &e)
    {
        OpenDExceptionOccurred = true;
        DEBUG_FUNCTION_LINE("ExceptionOccurred! %s", e.what());
    }
    catch (...)
    {
        OpenDExceptionOccurred = true;
        DEBUG_FUNCTION_LINE("Unknown Exception Occurred!");
    }
    
}

void OpenD_MinecraftInit()
{
    if (OpenDExceptionOccurred) return;
    try
    {
        DEBUG_FUNCTION_LINE("OpenD_MinecraftInit");
        ghfw->uiInit();
    }
    catch (const std::exception &e)
    {
        OpenDExceptionOccurred = true;
        DEBUG_FUNCTION_LINE("ExceptionOccurred! %s", e.what());
    }
    catch (...)
    {
        OpenDExceptionOccurred = true;
        DEBUG_FUNCTION_LINE("Unknown Exception Occurred!");
    }
}

void OpenD_MinecraftUIProc()
{
    if(OpenDExceptionOccurred) return;
    try
    {
        //static int updateCount = 0;
        static bool isUpdated = false;

        //if(GX2GetSwapInterval() || updateCount > (MC_IN_WORLD_DRAW ? 1 : 3))
        {
            ghfw->update();
            //updateCount = 0;
            isUpdated = true;
        }
        //else updateCount++;
        if (isUpdated)
            ghfw->draw();
    }
    catch (const std::exception &e)
    {
        OpenDExceptionOccurred = true;
        DEBUG_FUNCTION_LINE("ExceptionOccurred! %s", e.what());
    }
    catch (...)
    {
        OpenDExceptionOccurred = true;
        DEBUG_FUNCTION_LINE("Unknown Exception Occurred!");
    }
}

void OpenD_PluginEnds()
{
    if(OpenDExceptionOccurred) return;
    delete ghfw;
    ghfw = nullptr;
}
