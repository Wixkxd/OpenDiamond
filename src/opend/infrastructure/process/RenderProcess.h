#pragma once

#include <algorithm>
#include <functional>
#include <mutex>
#include <vector>

#include <libs/hook/ReplaceFunc.hpp>
#include <opend/grape_hyacinth/devices/GHProcRenderDevice.h>

class RenderProcess : public GHProcRenderDevice
{
    static std::mutex *renderFuncsMtx;
    static std::vector<std::function<void()>> renderFuncs;
    static hook::ReplaceFunc<void, void *> rendererGammaCorrectHook;
    static void rendererProc(void *this__);
    static bool isInit;

public:
    RenderProcess();
    void registerProcRenderFunc(std::function<void()> renderFunc) override;
    void unregisterProcRenderFunc(std::function<void()> renderFunc) override;

    void initDevice() override;
    void deinitDevice() override;
};