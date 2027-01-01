#pragma once
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/tesforms/objects/tesobjectstat.h"

class BGSSoundDescriptorForm;
class TESFile;
struct MOVABLE_STATIC_DATA;

struct MOVABLE_STATIC_DATA {
    MOVABLE_STATIC_DATA() : cFlags(0) {}
    void Copy(MOVABLE_STATIC_DATA &);
    bool Compare(MOVABLE_STATIC_DATA &);
    void Endian();
    unsigned char cFlags;
};

class BGSMovableStatic : public TESObjectSTAT, public BGSDestructibleObjectForm, public BGSKeywordForm {
public:
    BGSMovableStatic();
    virtual ~BGSMovableStatic();
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    BGSSoundDescriptorForm *GetLoopingSound() { return pSoundLoop; }
    void SetLoopingSound(BGSSoundDescriptorForm *apSound) { pSoundLoop = apSound; }
    bool CanBeAmmo() const;
    void SetCanBeAmmo(bool);
    static const unsigned int uiTypeID = MSTT_ID;
protected:
    BGSSoundDescriptorForm *pSoundLoop;
    MOVABLE_STATIC_DATA data;
};
