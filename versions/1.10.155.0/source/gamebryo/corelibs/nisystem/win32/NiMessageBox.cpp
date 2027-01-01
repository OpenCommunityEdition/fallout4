#include <windows.h>
#include "gamebryo/corelibs/nisystem/nimessagebox.h"

unsigned int NiMessageBox::DefaultMessageBox(const char *pcText, const char *pcCaption, void *__formal) {
    MessageBoxA(0, pcText, pcCaption, 0x40000);
    return 0;
}
