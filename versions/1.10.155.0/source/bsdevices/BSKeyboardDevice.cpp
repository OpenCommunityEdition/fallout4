#include <stdio.h>
#include <string.h>
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsdevices/bsinputdevice.h"
#include "bsdevices/bskeyboarddevice.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

void BSKeyboardDevice::LoadLocaleDiffsFromStream(NiBinaryStream &arStream) {
    if (!arStream)
        return;
    char pbufferA[1024] = {'\0'};
    char tempString[1024];
    while (arStream.GetLine(pbufferA, 1024)) {
        char *pcontext = 0;
        BSFixedStringCS localeButtonName;
        unsigned int uihardwareVal = 0;
        strncpy_s(tempString, 1024, pbufferA, 1023);
        tempString[1023] = '\0';
        localeButtonName = BSFixedStringCS(BSstrtok(tempString, "\t\r", &pcontext));
        sscanf_s(BSstrtok(0, "\t\r", &pcontext), "%x", &uihardwareVal);
        BSInputDevice::InputButton *pbutton;
        if (DeviceButtons.GetAt(uihardwareVal, pbutton))
            pbutton->strName = localeButtonName;
    }
}
