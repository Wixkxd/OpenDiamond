#include <coreinit/cache.h>
#include <coreinit/debug.h>
#include <coreinit/filesystem.h>
#include <coreinit/thread.h>
#include <coreinit/title.h>
#include <malloc.h>
#include <map>
#include <stdint.h>
#include <string.h>
#include <sysapp/launch.h>
#include <wups.h>

#include "libs/hook/DataProvider.h"
#include "libs/hook/ReplaceFunc.hpp"

#include "tcpgecko/title.h"
#include "utils/CThread.h"
#include "utils/exceptions.h"
#include <utils/logger.h>

#include "opend/opend_main.h"

#include "OpenDiamondConfig.h"

/**
    Mandatory plugin information.
    If not set correctly, the loader will refuse to use the plugin.
**/

#define PLUGIN_NAME "OpenDiamond"
#define PLUGIN_AUTHOR "Katope"

WUPS_PLUGIN_NAME(PLUGIN_NAME);
WUPS_PLUGIN_DESCRIPTION("Open-source Minecraft: Wii U Edition utility plugin");
WUPS_PLUGIN_VERSION(OPEND_VER_STRING);
WUPS_PLUGIN_AUTHOR(PLUGIN_AUTHOR);
WUPS_PLUGIN_LICENSE("GPL-3.0-or-later");

/**
    All of this defines can be used in ANY file.
    It's possible to split it up into multiple files.

**/

WUPS_USE_WUT_DEVOPTAB();                // Use the wut devoptabs
WUPS_USE_STORAGE("OpenDiamond_plugin"); // Unique id for the storage api

CThread *client_thread = NULL;

bool isInstallClient = false;

bool isMinecraft = false;

bool ReloadPluginFlag = false;

extern bool gUseMinecraftAllocator;
extern bool gAllocatorTitleChecked;
extern bool gMinecraftAllocatorEnabled;

extern "C" void __init();

static void LogPluginTextAddress(const char *stage)
{
    const uint32_t textAddress = (uint32_t) reinterpret_cast<uintptr_t>(&__init);
    const uint32_t anchorAddress = (uint32_t) reinterpret_cast<uintptr_t>(&LogPluginTextAddress);

    OSReport("[OpenDiamond] Start Section: textAddress[%08X] anchor[%08X] %s\n",
             textAddress, anchorAddress, stage ? stage : "");
    DEBUG_FUNCTION_LINE("Start Section: textAddress[%08X] anchor[%08X] %s",
                        textAddress, anchorAddress, stage ? stage : "");
}

/**
    Gets called ONCE when the plugin was loaded.
**/
INITIALIZE_PLUGIN()
{
    // Logging only works when compiled with `make DEBUG=1`. See the README for more information.
    initLogging();
    DEBUG_FUNCTION_LINE("INITIALIZE_PLUGIN of OpenDiamond_plugin!");
    LogPluginTextAddress("INITIALIZE_PLUGIN");

    deinitLogging();
}

/**
    Gets called when the plugin will be unloaded.
**/
DEINITIALIZE_PLUGIN()
{
    DEBUG_FUNCTION_LINE("DEINITIALIZE_PLUGIN of OpenDiamond_plugin!");
}

/**
    Gets called when an application starts.
**/

void Client_Install();
void Client_Uninstall();

ON_APPLICATION_START()
{
    gMinecraftAllocatorEnabled = false;
    gUseMinecraftAllocator = false;
    gAllocatorTitleChecked = false;

    InstallExceptionHandlers();
    initLogging();
    DEBUG_FUNCTION_LINE("ON_APPLICATION_START of OpenDiamond_plugin!");
    LogPluginTextAddress("ON_APPLICATION_START");
    
    unsigned long long int title_id = OSGetTitleID();
    DEBUG_FUNCTION_LINE("OSGetTitleID()...");
    if (
            title_id != 0x00050000101dbe00 &&
            title_id != 0x00050000101d9d00 &&
            title_id != 0x00050000101d7500)
    {
        DEBUG_FUNCTION_LINE("Client installation canceled...");
        isMinecraft = false;
        gUseMinecraftAllocator = false;
        gAllocatorTitleChecked = true;
        return;
    }
    else
    {
        isMinecraft = true;
        gUseMinecraftAllocator = true;
        gAllocatorTitleChecked = true;
    }

    Client_Install();
}

/**
 * Gets called when an application actually ends
 */
ON_APPLICATION_ENDS()
{
    deinitLogging();
}

/**
    Gets called when an application request to exit.
**/
ON_APPLICATION_REQUESTS_EXIT()
{
    DEBUG_FUNCTION_LINE_INFO("ON_APPLICATION_REQUESTS_EXIT of OpenDiamond_plugin!");
    if (!isMinecraft)
        return;
    Client_Uninstall();
    DEBUG_FUNCTION_LINE("uninstall Client...");
}

/**
 * Callback that will be called if the config has been changed
 */

void Client_Install()
{
    DEBUG_FUNCTION_LINE("Client Install...");

    gMinecraftAllocatorEnabled = true;

    client_thread = CThread::create(OpenD_PluginThread, nullptr, CThread::eAttributeNone, 31);
    client_thread->resumeThread();

    isInstallClient = true;

    DEBUG_FUNCTION_LINE("Client Install end");
}

void Client_Uninstall()
{
    DEBUG_FUNCTION_LINE("Client Uninstall...");
    if (isInstallClient)
    {
        isInstallClient = false;
    }
    gMinecraftAllocatorEnabled = false;
    gUseMinecraftAllocator = false;
    gAllocatorTitleChecked = false;
    DEBUG_FUNCTION_LINE("Client Uninstall end");
}
/*
#include <utils/VPadInput.h>

DECL_FUNCTION(uint32_t, GetPrincipalId__Q2_2nn3actFv, void) {
    if(VPadInputHold() & VPAD_BUTTON_TV) {
        DEBUG_FUNCTION_LINE("GetPrincipalId called with L pressed");
        return 0x61F4FA02;
    }
    else return real_GetPrincipalId__Q2_2nn3actFv();
}

DECL_FUNCTION(int, GetPrincipalIdEx__Q2_2nn3actFPUiUc, uint32_t principalId, uint8_t slot) {
    if(VPadInputHold() & VPAD_BUTTON_TV) {
        DEBUG_FUNCTION_LINE("GetPrincipalIdEx called");
        *(uint32_t*)principalId = 0x61F4FA02; 
        return 0;
    }
    else return real_GetPrincipalIdEx__Q2_2nn3actFPUiUc(principalId, slot);
    
}

WUPS_MUST_REPLACE(GetPrincipalId__Q2_2nn3actFv, WUPS_LOADER_LIBRARY_NN_ACT, GetPrincipalId__Q2_2nn3actFv);
WUPS_MUST_REPLACE(GetPrincipalIdEx__Q2_2nn3actFPUiUc, WUPS_LOADER_LIBRARY_NN_ACT, GetPrincipalIdEx__Q2_2nn3actFPUiUc);
*/
