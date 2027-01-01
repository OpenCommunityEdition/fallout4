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
    BGSProjectile * pProjectile;  // 0x0
    unsigned int uiHealth;  // 0x8
    unsigned char cFlags;  // 0xc
    float fDamage;  // 0x10
};

struct AMMO_SAVE_DATA {
    AMMO_SAVE_DATA(const AMMO_DATA & arData);
    AMMO_SAVE_DATA();
    unsigned int uiProjectile;  // 0x0
    unsigned char cFlags;  // 0x4
    float fDamage;  // 0x8
    unsigned int uiHealth;  // 0xc
};

class TESAmmo : public TESBoundObject, public TESFullName, public BGSModelMaterialSwap, public TESIcon, public BGSMessageIcon, public TESValueForm, public BGSDestructibleObjectForm, public BGSPickupPutdownSounds, public TESDescription, public BGSKeywordForm, public TESWeightForm {
public:
    TESAmmo();
    virtual ~TESAmmo();
    virtual void InitializeData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual void Clone3D(TESObjectREFR * apRequester, NiPointer<NiAVObject> & arsp3d, bool aDeepCopy);
    virtual BGSKeyword * GetDefaultKeyword() const;
    BGSProjectile * GetProjectile() const;
    void SetProjectile(BGSProjectile * apProjectile);
    float QDamage() const;
    void SetDamage(float);
    bool GetIgnoreResist();
    void SetIgnoreResist(bool);
    virtual bool GetPlayable(const TBO_InstanceData *) const;
    bool GetIsPlayable() const;
    void SetIsPlayable(bool);
    bool HasCountBased3D() const;
    void SetHasCountBased3D(bool);
    virtual bool QSupportsCountPerInstance() const;
    unsigned int QHealth() const;
    void SetHealth(unsigned int);
    const char * GetShortDesc();
    void SetShortDesc(const char *);
    TESModel & QShellCasing();
    static unsigned int GetInventoryAmmoTotal(TESObjectREFR & arRef, TESAmmo * apAmmo);
    static bool GetReloadsWithAmmoRef(const TESAmmo * apAmmo);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void HandleRemoveItemFromContainer(TESObjectREFR * apOwnerRef);
    virtual unsigned int GetFilledSlotsImpl() const;
    virtual float GetDesirability(TBO_InstanceData *, const TESForm *) const;
protected:
    AMMO_DATA * GetData();
    virtual void ClearData();
public:
    static const unsigned int uiTypeID;
private:
    AMMO_DATA data;  // 0x160
    BGSLocalizedString ShortDesc;  // 0x178
    TESModel ShellCasing;  // 0x180
};
