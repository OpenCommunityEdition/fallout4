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
    void Save(BGSSaveLoadFile * apFile, bool aCompress);
    void SetHeader(unsigned int aiFormID, BGSChangeFlags aiChangeFlags, ENUM_FORM_ID aeFormType, unsigned char acVersion);
    BGSChangeFlags GetChangeFlags();
    void SetChangeFlags(BGSChangeFlags aiChangeFlags);
    void AddChange(int);
    void RemoveChange(int aiFlags);
    ENUM_FORM_ID GetFormType();
    unsigned char GetVersion();
    void SetForm(TESForm * apForm);
    virtual TESForm * GetForm();
    virtual TESObjectREFR * GetReference();
    virtual Actor * GetActor();
    unsigned int GetOverhead();
protected:
    BGSSaveLoadFormHeader Header;  // 0x18
    TESForm * pForm;  // 0x28
};
