#include <gui/containers/Files.hpp>
#include <texts/TextKeysAndLanguages.hpp>
int d=1000;
Files::Files()
{

}

void Files::initialize()
{
    FilesBase::initialize();
    textArea.setWildcard(textAreaBuffer);
}

void Files::setItem(const Unicode::UnicodeChar* filename)
{
    touchgfx::Unicode::strncpy(textAreaBuffer, filename, TEXTAREA_SIZE);
    textAreaBuffer[TEXTAREA_SIZE - 1] = '\0'; // Ensure null-termination
    textArea.invalidate();
}

//void Files::setItem(int index)
//{
//
//	switch(index){
//	case 0:
//		textArea.invalidate();
//		touchgfx::Unicode::snprintf(textAreaBuffer, TEXTAREA_SIZE, "%i", index);
//		textArea.invalidate();
//		break;
//
//	case 1:
//		textArea.invalidate();
//		touchgfx::Unicode::snprintf(textAreaBuffer, TEXTAREA_SIZE, "%i", index);
//		break;
//
//	case 2:
//		textArea.invalidate();
//		touchgfx::Unicode::snprintf(textAreaBuffer, TEXTAREA_SIZE, "%i", index);
//		break;
//
//	case 3:
//		textArea.invalidate();
//		touchgfx::Unicode::snprintf(textAreaBuffer, TEXTAREA_SIZE, "%i", index);
//		break;
//	}
//}


//void Files::setText(const Unicode::UnicodeChar* text)
//{
//    // Assuming 'textArea' is the TextArea widget in your container
//    textArea2.setWildcard(text);
//    textArea2.invalidate();
//}
