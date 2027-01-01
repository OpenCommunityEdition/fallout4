#pragma once
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/tesforms/objects/tesobjectstat.h"

class BGSSoundDescriptorForm;
class TESFile;
struct MOVABLE_STATIC_DATA;

struct MOVABLE_STATIC_DATA {
    MOVABLE_STATIC_DATA();
    void Copy(MOVABLE_STATIC_DATA &);
    bool Compare(MOVABLE_STATIC_DATA &);
    void Endian();
    unsigned char cFlags;  // 0x0
};

class BGSMovableStatic : public TESObjectSTAT, public BGSDestructibleObjectForm, public BGSKeywordForm {
public:
    BGSMovableStatic();
    virtual ~BGSMovableStatic();
    virtual void InitializeData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    BGSSoundDescriptorForm * GetLoopingSound();
    void SetLoopingSound(BGSSoundDescriptorForm * apSound);
    bool CanBeAmmo() const;
    void SetCanBeAmmo(bool);
    static const unsigned int uiTypeID;
protected:
    BGSSoundDescriptorForm * pSoundLoop;  // 0x118
    MOVABLE_STATIC_DATA data;  // 0x120
};
