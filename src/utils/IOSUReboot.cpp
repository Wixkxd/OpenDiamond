#include <coreinit/cache.h>
#include <coreinit/mcp.h>
#include <coreinit/ios.h>
#include <coreinit/thread.h>

#define IOCTL_SVC            0x02

#define ALIGN(align)                 __attribute__((aligned(align)))
#define ALIGN_0x40                   ALIGN(0x40)

int haxHandle;

void IOSUReboot()
{
    ALIGN_0x40 uint32_t arguments[0x40 >> 2];
    arguments[0] = 0x74;

    ALIGN_0x40 int result[0x40 >> 2];
    IOS_Ioctl(haxHandle, IOCTL_SVC, arguments, (1 + 0) * 4, result, 4);
}

void IOSUReboot_Init()
{
    //this ensures the reboot works by giving this plugin a direct iosuhax handle. idk why, but the one from libmocha sometimes seems to... vanish? by the time the reboot is attempted??
    haxHandle = IOS_Open((char *) ("/dev/iosuhax"), static_cast<IOSOpenMode>(0));
}