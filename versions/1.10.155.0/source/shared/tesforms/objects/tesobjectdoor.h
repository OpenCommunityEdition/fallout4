#pragma once
#include "bscore/bstarray.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/bgsnativeterminalform.h"
#include "shared/formcomponents/bgsopencloseform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/magic/tesmagiccasterform.h"
#include "shared/magic/tesmagictargetform.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/objects/tesobject.h"

class Actor;
class BGSSoundDescriptorForm;
class BSTArrayHeapAllocator;
class DoorLock;
class NiAVObject;
class TESBoundObject;
class TESFile;
class TESForm;
class TESObjectCELL;
class TESObjectDOOR;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> class NiPointer;
template <int T, int U> class BSUntypedPointerHandle;

namespace DoorLockpick {

struct Event {
    Event(const Actor *apLockpicker, const TESObjectDOOR *apDoor) : pLockpicker(apLockpicker), pDoor(apDoor) {}
    const Actor *pLockpicker;
    const TESObjectDOOR *pDoor;
};

}  // namespace DoorLockpick

class TESObjectDOOR : public TESBoundAnimObject, public TESFullName, public BGSModelMaterialSwap, public TESMagicCasterForm, public TESMagicTargetForm, public BGSDestructibleObjectForm, public BGSOpenCloseForm, public BGSKeywordForm, public BGSNativeTerminalForm {
public:
    TESObjectDOOR();
    virtual ~TESObjectDOOR();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    BGSSoundDescriptorForm *QOpenSound() { return pOpenSound; }
    void SetOpenSound(BGSSoundDescriptorForm *);
    BGSSoundDescriptorForm *QCloseSound() { return pCloseSound; }
    void SetCloseSound(BGSSoundDescriptorForm *);
    BGSSoundDescriptorForm *QLoopSound() { return pLoopSound; }
    void SetLoopSound(BGSSoundDescriptorForm *);
    bool QAutomaticDoor() const { return (cFlags >> 1) & 1; }
    void SetAutomaticDoor(bool);
    bool QHidden() const;
    void SetHidden(bool);
    bool QMinimalUse() const { return (cFlags >> 3) & 1; }
    void SetMinimalUse(bool abVal) {
        if (abVal)
            cFlags |= 0x8;
        else
            cFlags &= ~0x8;
    }
    bool QSlidingDoor() const { return (cFlags >> 4) & 1; }
    void SetSlidingDoor(bool);
    bool QDoNotOpenInCombatSearch() const { return (cFlags >> 5) & 1; }
    void SetDoNotOpenInCombatSearch(bool);
    bool QHideToText() const { return (cFlags >> 6) & 1; }
    void SetHideToText(bool);
    virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int);
    virtual bool GetActivateText(TESObjectREFR *apItemActivated, BSStringT<char, -1, DynamicMemoryManagementPol> &arstrResultString);
    void HandlePlayerTeleport(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahActivatedDoor);
    virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor *apActor, bool abOwned, TESObjectREFR *apItemActivated, float afMoralityMult) const;
    virtual void HandleOpenStart(TESObjectREFR *, TESObjectREFR *, bool);
    virtual void HandleOpenFinish(TESObjectREFR *apItemActivated, TESObjectREFR *apActionRef);
    virtual void HandleCloseStart(TESObjectREFR *, TESObjectREFR *, bool);
    virtual void HandleCloseFinish(TESObjectREFR *apItemActivated, TESObjectREFR *apActionRef);
    static void DoorTeleportPlayerArrivalCallback(__int64 aiArrivalData);
    static void PlayerPullFollower();
    static bool CanActorIgnoreLock(TESObjectREFR *apDoorRef, Actor *apActor, bool abactivate, bool abmovement);
    static bool CanActorIgnoreLock(DoorLock *apDoorLock, Actor *apActor, TESObjectREFR *apDoorRef, bool abactivate, bool abmovement);
    static bool CanActorOpenDoor(TESObjectREFR *apDoorRef, Actor *apActor, bool &abOutMustPick);
    static bool CanActorOpenDoor(DoorLock *apDoorLock, TESObjectREFR *apDoorRef, Actor *apActor, bool &abOutMustPick);
    static void AutoDoorCallback(NiAVObject *apDoor3D, unsigned int auiThreshold, bool abThresholdEntered);
    static bool IsRefInTransitionCell(const TESObjectREFR &arRef, const TESObjectREFR &arLinkedDoor);
    static void AttachTransitionCell(TESObjectREFR &arDoorRef);
    static void RequestTransitionCell(TESObjectCELL &arCell);
    static void ReleaseTransitionCell(TESObjectCELL &arCell);
    virtual void Clone3D(TESObjectREFR *apRequester, NiPointer<NiAVObject> &arsp3d);
    static float GetNotifySphereSize(float afRefScale);
    bool IsRandomDoor();
    bool RandomlyTeleportsTo(TESForm *apSpace);
    void AddRandomTeleport(TESForm *apSpace);
    void RemoveRandomTeleport(TESForm *apSpace);
    void ClearRandomTeleportList();
    static bool CanBeRandomTeleport(TESForm *apForm);
    TESObjectREFR *FindRandomTeleportTarget(TESObjectREFR *, TESObjectREFR *);
    static void LinkRandomTeleportDoors(TESObjectREFR *apDoor1, TESObjectREFR *apDoor2);
    static void BreakTeleportLink(TESObjectREFR *apDoor);
    static const unsigned int uiTypeID = DOOR_ID;
private:
    static const unsigned int DOOR_AUTOMATIC = 2;
    static const unsigned int DOOR_HIDDEN = 4;
    static const unsigned int DOOR_MINIMALUSE = 8;
    static const unsigned int DOOR_SLIDING = 16;
    static const unsigned int DOOR_DONOTOPENINCOMBATSEARCH = 32;
    static const unsigned int DOOR_NOTOTEXT = 64;
    BGSLocalizedString AltOpenText;
    BGSLocalizedString AltCloseText;
    BGSSoundDescriptorForm *pOpenSound;
    BGSSoundDescriptorForm *pCloseSound;
    BGSSoundDescriptorForm *pLoopSound;
    unsigned char cFlags;
protected:
    BSTArray<TESForm *, BSTArrayHeapAllocator> RandomTeleports;
};
