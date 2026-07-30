#pragma once

//! Wii U GamePad buttons.
typedef enum Buttons
{
   //! The A button.
   BUTTON_A                 = 0x8000,
   //! The B button.
   BUTTON_B                 = 0x4000,
   //! The X button.
   BUTTON_X                 = 0x2000,
   //! The Y button.
   BUTTON_Y                 = 0x1000,
   //! The left button of the D-pad.
   BUTTON_LEFT              = 0x0800,
   //! The right button of the D-pad.
   BUTTON_RIGHT             = 0x0400,
   //! The up button of the D-pad.
   BUTTON_UP                = 0x0200,
   //! The down button of the D-pad.
   BUTTON_DOWN              = 0x0100,
   //! The ZL button.
   BUTTON_ZL                = 0x0080,
   //! The ZR button.
   BUTTON_ZR                = 0x0040,
   //! The L button.
   BUTTON_L                 = 0x0020,
   //! The R button.
   BUTTON_R                 = 0x0010,
   //! The + button.
   BUTTON_PLUS              = 0x0008,
   //! The - button.
   BUTTON_MINUS             = 0x0004,
   //! The HOME button.
   BUTTON_HOME              = 0x0002,
   //! The SYNC button.
   BUTTON_SYNC              = 0x0001,
   //! The right stick button.
   BUTTON_STICK_R           = 0x00020000,
   //! The left stick button.
   BUTTON_STICK_L           = 0x00040000,
   //! The TV button.
   BUTTON_TV                = 0x00010000,
   //! The emulated left button on the right stick.
   BUTTON_STICK_R_EMULATION_LEFT   = 0x04000000,
   //! The emulated right button on the right stick.
   BUTTON_STICK_R_EMULATION_RIGHT  = 0x02000000,
   //! The emulated up button on the right stick.
   BUTTON_STICK_R_EMULATION_UP     = 0x01000000,
   //! The emulated down button on the right stick.
   BUTTON_STICK_R_EMULATION_DOWN   = 0x00800000,
   //! The emulated left button on the left stick.
   BUTTON_STICK_L_EMULATION_LEFT   = 0x40000000,
   //! The emulated right button on the left stick.
   BUTTON_STICK_L_EMULATION_RIGHT  = 0x20000000,
   //! The emulated up button on the left stick.
   BUTTON_STICK_L_EMULATION_UP     = 0x10000000,
   //! The emulated down button on the left stick.
   BUTTON_STICK_L_EMULATION_DOWN   = 0x08000000,
} Buttons;

extern void VPadInputRead();
extern unsigned int VPadInputHold();
extern float VPadInputLeftStickX();
extern float VPadInputLeftStickY();
extern float VPadInputRightStickX();
extern float VPadInputRightStickY();
extern float VPadInputTouchPosX();
extern float VPadInputTouchPosY();
extern bool VPadInputTouched();