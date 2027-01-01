#pragma once
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmessageicon.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/bgspickupputdownsounds.h"
#include "shared/formcomponents/tesdescription.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesicon.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/formcomponents/tesvalueform.h"
#include "shared/formcomponents/tesweightform.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/tesforms/objects/tesobject.h"

class BGSKeyword;
class BGSLoadFormBuffer;
class BGSProjectile;
class BGSSaveFormBuffer;
class NiAVObject;
class TBO_InstanceData;
class TESAmmo;
class TESFile;
class TESForm;
class TESObjectREFR;
struct AMMO_DATA;
template <class T> class NiPointer;

struct AMMO_DATA {
    BGSProjectile *pProjectile;
    unsigned int uiHealth;
    unsigned char cFlags;
    float fDamage;
};

struct AMMO_SAVE_DATA {
    AMMO_SAVE_DATA(const AMMO_DATA &arData);
    AMMO_SAVE_DATA() : uiProjectile(0), cFlags(0), fDamage(0.0f), uiHealth(0) {}
    unsigned int uiProjectile;
    unsigned char cFlags;
    float fDamage;
    unsigned int uiHealth;
};

class TESAmmo : public TESBoundObject, public TESFullName, public BGSModelMaterialSwap, public TESIcon, public BGSMessageIcon,
        public TESValueForm, public BGSDestructibleObjectForm, public BGSPickupPutdownSounds, public TESDescription,
        public BGSKeywordForm, public TESWeightForm {
public:
    TESAmmo();
    virtual ~TESAmmo();
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual void Clone3D(TESObjectREFR *apRequester, NiPointer<NiAVObject> &arsp3d, bool aDeepCopy);
    virtual BGSKeyword *GetDefaultKeyword() const;
    BGSProjectile *GetProjectile() const { return data.pProjectile; }
    void SetProjectile(BGSProjectile *apProjectile) { data.pProjectile = apProjectile; }
    float QDamage() const { return data.fDamage; }
    void SetDamage(float);
    bool GetIgnoreResist();
    void SetIgnoreResist(bool);
    virtual bool GetPlayable(const TBO_InstanceData *) const { return (data.cFlags & 0x2) ? false : true; }
    bool GetIsPlayable() const { return (data.cFlags & 0x2) ? false : true; }
    void SetIsPlayable(bool);
    bool HasCountBased3D() const { return (data.cFlags & 0x4) ? true : false; }
    void SetHasCountBased3D(bool);
    virtual bool QSupportsCountPerInstance() const { return true; }
    unsigned int QHealth() const { return data.uiHealth; }
    void SetHealth(unsigned int);
    const char *GetShortDesc() { return ShortDesc.QString(); }
    void SetShortDesc(const char *);
    TESModel &QShellCasing() { return ShellCasing; }
    static unsigned int GetInventoryAmmoTotal(TESObjectREFR &arRef, TESAmmo *apAmmo);
    static bool GetReloadsWithAmmoRef(const TESAmmo *apAmmo);
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void HandleRemoveItemFromContainer(TESObjectREFR *apOwnerRef);
    virtual unsigned int GetFilledSlotsImpl() const;
    virtual float GetDesirability(TBO_InstanceData *, const TESForm *) const;
protected:
    AMMO_DATA *GetData();
    virtual void ClearData();
public:
    static const unsigned int uiTypeID = AMMO_ID;
private:
    AMMO_DATA data;
    BGSLocalizedString ShortDesc;
    TESModel ShellCasing;
};
