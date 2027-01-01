#pragma once
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/bgspickupputdownsounds.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesicon.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/formcomponents/tesvalueform.h"
#include "shared/formcomponents/tesweightform.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/objects/tesobject.h"

class BGSLoadFormBuffer;
class BGSScene;
class BGSSoundDescriptorForm;
class BGSTerminal;
class TESFile;
class TESObjectREFR;

class BGSNote : public TESBoundObject, public TESWeightForm, public TESValueForm, public TESModel, public TESFullName,
        public TESIcon, public BGSPickupPutdownSounds {
public:
    BGSNote();
    virtual ~BGSNote();
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    NOTE_TYPE GetNoteType() const { return static_cast<NOTE_TYPE>(cType); }
    void SetNoteType(NOTE_TYPE aeVal);
    BGSSoundDescriptorForm *GetNoteSound() const;
    void SetNoteSound(BGSSoundDescriptorForm *apSound);
    BGSScene *GetNoteScene() const;
    const BSFixedString &GetNoteProgram() const;
    void SetNoteProgram(const BSFixedString &arName);
    BGSTerminal *GetNoteTerminal() const;
    bool QHasBeenRead() const;
    void SetHasBeenRead(bool abRead);
    virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
    static const unsigned int uiTypeID = NOTE_ID;
protected:
    BSFixedString ProgramFile;
    union {
        BGSSoundDescriptorForm *pNoteSound;
        unsigned __int64 uiNoteFormID;
    };
    char cType;
    bool bHasBeenRead;
};
