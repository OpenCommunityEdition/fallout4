#pragma once
#include <windows.h>
#include "bsgraphics/bsgraphicstypes.h"
#include "game/savegame/bgssaveloaddefines.h"

class BGSSaveLoadFile;
class BGSSaveLoadFileEntry;
class NiTexture;
template <class T> class NiPointer;

class BGSSaveLoadHeader {
public:
    static void SaveHeader(BGSSaveLoadFile *apFile, NiPointer<NiTexture> aspScreenshot);
    static void LoadHeaderData(BGSSaveLoadFile *apFile, BGSSaveLoadFileEntry &arFileEntry);
    static void LoadScreenshot(NiPointer<NiTexture> &aspTexture, BGSSaveLoadFile *apFile, unsigned int aiOffset, unsigned int aiWidth,
                               unsigned int aiHeight, UI_SCREENSHOT_TYPE type, BSGraphics::Usage aeUsage);
    static void GetFileCreationDate(_FILETIME &aFileTime);
    static const int LAST_COMPATIBLE_MAJOR_VERSION;
    static const int CURRENT_MAJOR_VERSION;
    static const unsigned char CURRENT_MINOR_VERSION;
};
