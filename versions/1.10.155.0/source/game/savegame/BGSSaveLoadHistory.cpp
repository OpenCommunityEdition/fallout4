#include <stdio.h>
#include <string.h>
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/savegame/bgssaveloadfile.h"
#include "game/savegame/bgssaveloadhistory.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "havok/common/base/math/vector/hkvector4f.h"

extern SettingT<INISettingCollection> bUseSaveGameHistory;

SettingT<INISettingCollection> bUseSaveGameHistory("bUseSaveGameHistory:SaveGame", false);

void BGSSaveLoadHistory::Clear(bool abFreeMemory) {
    ClearArrayOfArrays(Notes, abFreeMemory);
}

void BGSSaveLoadHistory::AddNoteVarArgs(const char *apNote, char *aVarList) {
    if (!bUseSaveGameHistory.uValue.b)
        return;
    char ptempString[1024];
    int isize = BSvsprintf(ptempString, apNote, aVarList);
    if (isize > 0) {
        char *pstring = new char[isize + 1];
        BSstrcpy(pstring, isize + 1, ptempString);
        Notes.Add(pstring);
    }
}

void BGSSaveLoadHistory::Save(BGSSaveLoadFile *apFile) {
    BGSSaveGameBuffer saveBuffer;
    unsigned int icount = Notes.QSize();
    if (4 == 4)
        saveBuffer.SaveData(&icount, 4, 0);
    else
        saveBuffer.SaveData(reinterpret_cast<const hkVector4f *>(&icount), 4, 0);
    for (unsigned int i = 0; i < icount; ++i)
        saveBuffer.SaveString((&Notes.GetFirst())[i], 0);
    saveBuffer.Save(apFile);
}

void BGSSaveLoadHistory::Rewind(unsigned int aiCount) {
    if (aiCount < Notes.QSize()) {
        unsigned int icount = Notes.QSize();
        for (unsigned int i = aiCount; i < icount; ++i) {
            char *pNote = Notes[i];
            delete[] pNote;
        }
        Notes.RemoveFast(aiCount, icount - aiCount);
    }
}
