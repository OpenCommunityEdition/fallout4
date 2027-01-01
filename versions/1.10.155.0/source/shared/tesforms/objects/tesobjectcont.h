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
    char cContFlags;  // 0x0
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
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    char * GetFlags();
    void SetFlags(char);
    bool GetRespawn() const;
    void SetRespawn(bool);
    bool QShowOwner() const;
    void SetShowOwner(bool);
    BGSSoundDescriptorForm * GetOpenSound() const;
    void SetOpenSound(BGSSoundDescriptorForm * apSound);
    BGSSoundDescriptorForm * GetCloseSound() const;
    void SetCloseSound(BGSSoundDescriptorForm * apSound);
    BGSSoundDescriptorForm * GetTakeAllSound() const;
    void SetTakeAllSound(BGSSoundDescriptorForm * apSound);
    BGSListForm * QContainsOnlyList() const;
    void SetContainsOnlyList(BGSListForm *);
    bool CanActivate(TESObjectREFR * apItemActivated, TESObjectREFR * apActionRef, bool abAllowLockpicking);
    virtual bool Activate(TESObjectREFR * apItemActivated, TESObjectREFR * apActionRef, TESBoundObject * apObjecttoGet, int aicount);
    virtual bool GetActivateText(TESObjectREFR * apItemActivated, BSStringT<char, -1, DynamicMemoryManagementPol> & arstrResultString);
    virtual void HandleOpenStart(TESObjectREFR *, TESObjectREFR *, bool);
    virtual void HandleCloseStart(TESObjectREFR *, TESObjectREFR *, bool);
    virtual void HandleOpenFinish(TESObjectREFR * apItemActivated, TESObjectREFR * apActionRef);
    virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor * apActor, bool abOwned, TESObjectREFR * apItemActivated, float afMoralityMult) const;
    static const unsigned int uiTypeID;
private:
    CONT_DATA Data;  // 0x149
    BGSSoundDescriptorForm * pOpenSound;  // 0x150
    BGSSoundDescriptorForm * pCloseSound;  // 0x158
    BGSSoundDescriptorForm * pTakeAllSound;  // 0x160
    BGSListForm * pContainsOnlyList;  // 0x168
};
