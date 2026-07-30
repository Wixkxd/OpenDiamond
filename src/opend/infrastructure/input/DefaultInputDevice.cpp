#include "DefaultInputDevice.h"

#include <opend/grape_hyacinth/EGHKeyType.h>
//外部レイヤー
#include <opend/infrastructure/input/ControllerInputDefined.h>
#include <opend/infrastructure/input/VPad.h>

unsigned int DefaultInputDevice::getPress()
{
    unsigned int result = 0;
    if (_BUTTON_HOME)
        result |= EGHKeyType::HOME;
    if (_BUTTON_SELECT)
        result |= EGHKeyType::SELECT;
    if (_BUTTON_START)
        result |= EGHKeyType::START;
    if (_BUTTON_R)
        result |= EGHKeyType::R;
    if (_BUTTON_L)
        result |= EGHKeyType::L;
    if (_BUTTON_ZR)
        result |= EGHKeyType::ZR;
    if (_BUTTON_ZL)
        result |= EGHKeyType::ZL;
    if (_BUTTON_DPAD_DOWN)
        result |= EGHKeyType::DPAD_DOWN;
    if (_BUTTON_DPAD_UP)
        result |= EGHKeyType::DPAD_UP;
    if (_BUTTON_DPAD_RIGHT)
        result |= EGHKeyType::DPAD_RIGHT;
    if (_BUTTON_DPAD_LEFT)
        result |= EGHKeyType::DPAD_LEFT;
    if (_BUTTON_Y)
        result |= EGHKeyType::Y;
    if (_BUTTON_X)
        result |= EGHKeyType::X;
    if (_BUTTON_B)
        result |= EGHKeyType::B;
    if (_BUTTON_A)
        result |= EGHKeyType::A;
    if (_BUTTON_TV)
        result |= EGHKeyType::TV;
    if (_BUTTON_SR)
        result |= EGHKeyType::SR;
    if (_BUTTON_SL)
        result |= EGHKeyType::SL;
    if (_BUTTON_SR_DOWN)
        result |= EGHKeyType::SR_DOWN;
    if (_BUTTON_SR_UP)
        result |= EGHKeyType::SR_UP;
    if (_BUTTON_SR_RIGHT)
        result |= EGHKeyType::SR_RIGHT;
    if (_BUTTON_SR_LEFT)
        result |= EGHKeyType::SR_LEFT;
    if (_BUTTON_SL_DOWN)
        result |= EGHKeyType::SL_DOWN;
    if (_BUTTON_SL_UP)
        result |= EGHKeyType::SL_UP;
    if (_BUTTON_SL_RIGHT)
        result |= EGHKeyType::SL_RIGHT;
    if (_BUTTON_SL_LEFT)
        result |= EGHKeyType::SL_LEFT;
    if (isVPadTp())
        result |= EGHKeyType::VPAD_TAP;
    return result;
}

float DefaultInputDevice::getTouchPosX()
{
    float x, y;
    getVPadTpPos(x, y);
    return x;
}

float DefaultInputDevice::getTouchPosY()
{
    float x, y;
    getVPadTpPos(x, y);
    return y;
}

void DefaultInputDevice::initDevice()
{
}

void DefaultInputDevice::deinitDevice()
{
}