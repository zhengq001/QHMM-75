#include <gui/screenkeyboard_screen/ScreenKeyboardView.hpp>

extern Unicode::UnicodeChar nameBuf[18]; //Unicode buffer with filename

ScreenKeyboardView::ScreenKeyboardView()
{
	keyboard.setPosition(160,0,640,480);
	add(keyboard);
}

void ScreenKeyboardView::setupScreen()
{
    ScreenKeyboardViewBase::setupScreen();
}

void ScreenKeyboardView::tearDownScreen()
{
    ScreenKeyboardViewBase::tearDownScreen();
}

void ScreenKeyboardView::getBuffer()  //new keyboard function added
{
	Unicode::UnicodeChar* buff = keyboard.getBuffer();
	Unicode::strncpy(nameBuf, buff, Unicode::strlen(buff) + 1);
}
