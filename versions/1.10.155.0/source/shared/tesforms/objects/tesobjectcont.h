#pragma once
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgsforcedlocreftype.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/bgsnativeterminalform.h"
#include "shared/formcomponents/bgsopencloseform.h"
#include "shared/formcomponents/bgspropertysheet.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesweightform.h"
#include "shared/magic/tesmagiccasterform.h"
#include "shared/magic/tesmagictargetform.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/objects/tesobject.h"

class Actor;
class BGSListForm;
class BGSSoundDescriptorForm;
class TESBoundObject;
class TESFile;
class TESObjectREFR;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;

struct CONT_DATA {
    void Endian();
    char cContFlags;
};

class TESObjectCONT : public TESBoundAnimObject, public TESContainer, public TESFullName, public BGSModelMaterialSwap, public TESWeightForm, public TESMagicCasterForm, public TESMagicTargetForm, public BGSDestructibleObjectForm, public BGSOpenCloseForm, public BGSKeywordForm, public BGSForcedLocRefType, public BGSPropertySheet, public BGSNativeTerminalForm {
public:
    enum Flags {
        RESPAWN = 2,
        SHOW_OWNER = 4,
    };
    TESObjectCONT();
    virtual ~TESObjectCONT();
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    char *GetFlags();
    void SetFlags(char);
    bool GetRespawn() const { return (Data.cContFlags & 0x2) ? true : false; }
    void SetRespawn(bool);
    bool QShowOwner() const { return (Data.cContFlags & 0x4) != 0; }
    void SetShowOwner(bool);
    BGSSoundDescriptorForm *GetOpenSound() const { return pOpenSound; }
    void SetOpenSound(BGSSoundDescriptorForm *apSound) { pOpenSound = apSound; }
    BGSSoundDescriptorForm *GetCloseSound() const { return pCloseSound; }
    void SetCloseSound(BGSSoundDescriptorForm *apSound) { pCloseSound = apSound; }
    BGSSoundDescriptorForm *GetTakeAllSound() const;
    void SetTakeAllSound(BGSSoundDescriptorForm *apSound) { pTakeAllSound = apSound; }
    BGSListForm *QContainsOnlyList() const { return pContainsOnlyList; }
    void SetContainsOnlyList(BGSListForm *);
    bool CanActivate(TESObjectREFR *apItemActivated, TESObjectREFR *apActionRef, bool abAllowLockpicking);
    virtual bool Activate(TESObjectREFR *apItemActivated, TESObjectREFR *apActionRef, TESBoundObject *apObjecttoGet, int aicount);
    virtual bool GetActivateText(TESObjectREFR *apItemActivated, BSStringT<char, -1, DynamicMemoryManagementPol> &arstrResultString);
    virtual void HandleOpenStart(TESObjectREFR *, TESObjectREFR *, bool);
    virtual void HandleCloseStart(TESObjectREFR *, TESObjectREFR *, bool);
    virtual void HandleOpenFinish(TESObjectREFR *apItemActivated, TESObjectREFR *apActionRef);
    virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor *apActor, bool abOwned, TESObjectREFR *apItemActivated, float afMoralityMult) const;
    static const unsigned int uiTypeID = CONT_ID;
private:
    CONT_DATA Data;
    BGSSoundDescriptorForm *pOpenSound;
    BGSSoundDescriptorForm *pCloseSound;
    BGSSoundDescriptorForm *pTakeAllSound;
    BGSListForm *pContainsOnlyList;
};
