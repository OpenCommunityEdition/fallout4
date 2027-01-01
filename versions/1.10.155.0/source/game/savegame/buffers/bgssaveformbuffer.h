#pragma once
#include "game/savegame/bgssaveloadstructs.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/formcomponents/tesformdef.h"

class Actor;
class BGSChangeFlags;
class BGSSaveLoadFile;
class TESForm;
class TESObjectREFR;

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    BGSSaveFormBuffer();
    void Save(BGSSaveLoadFile *apFile, bool aCompress);
    void SetHeader(unsigned int aiFormID, BGSChangeFlags aiChangeFlags, ENUM_FORM_ID aeFormType, unsigned char acVersion);
    BGSChangeFlags GetChangeFlags() { return Header.iChangeFlags; }
    void SetChangeFlags(BGSChangeFlags aiChangeFlags) { Header.iChangeFlags = aiChangeFlags; }
    void AddChange(int);
    void RemoveChange(int aiFlags) { Header.iChangeFlags.RemoveFlags(aiFlags); }
    ENUM_FORM_ID GetFormType() { return Header.FormInfo.GetFormType(); }
    unsigned char GetVersion() { return Header.cVersion; }
    void SetForm(TESForm *apForm) { pForm = apForm; }
    virtual TESForm *GetForm() { return pForm; }
    virtual TESObjectREFR *GetReference();
    virtual Actor *GetActor();
    unsigned int GetOverhead();
protected:
    BGSSaveLoadFormHeader Header;
    TESForm *pForm;
};
