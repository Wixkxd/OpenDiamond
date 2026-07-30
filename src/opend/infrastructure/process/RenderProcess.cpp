#include "RenderProcess.h"

#include <thread>

std::mutex *RenderProcess::renderFuncsMtx = nullptr;
std::vector<std::function<void()>> RenderProcess::renderFuncs;
hook::ReplaceFunc<void, void *> RenderProcess::rendererGammaCorrectHook;
bool RenderProcess::isInit = false;

void RenderProcess::rendererProc(void *this__)
{
    for (auto func : renderFuncs) func();
    rendererGammaCorrectHook.real(this__);
}

RenderProcess::RenderProcess()
{
    if (isInit)
        return;
    renderFuncsMtx = new std::mutex;
    renderFuncs = std::vector<std::function<void()>>();
    rendererGammaCorrectHook.replace(0x03414b70, rendererProc);
    isInit = true;
}

void RenderProcess::registerProcRenderFunc(std::function<void()> renderFunc)
{
    std::lock_guard<std::mutex> guard(*renderFuncsMtx);
    if (!isInit)
        return;
    renderFuncs.emplace_back(renderFunc);
}

void RenderProcess::unregisterProcRenderFunc(std::function<void()> renderFunc)
{
    std::lock_guard<std::mutex> guard(*renderFuncsMtx);
    if (!isInit)
        return;
    renderFuncs.erase(
            std::remove_if(renderFuncs.begin(), renderFuncs.end(),
                           [&renderFunc](const std::function<void()> &func) {
                               return func.target<void()>() == renderFunc.target<void()>();
                           }),
            renderFuncs.end());
}

void RenderProcess::initDevice()
{
}

void RenderProcess::deinitDevice()
{
}