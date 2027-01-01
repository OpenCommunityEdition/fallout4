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
    Event(const Actor * apLockpicker, const TESObjectDOOR * apDoor);
    const Actor * pLockpicker;  // 0x0
    const TESObjectDOOR * pDoor;  // 0x8
};

}  // namespace DoorLockpick

class TESObjectDOOR : public TESBoundAnimObject, public TESFullName, public BGSModelMaterialSwap, public TESMagicCasterForm, public TESMagicTargetForm, public BGSDestructibleObjectForm, public BGSOpenCloseForm, public BGSKeywordForm, public BGSNativeTerminalForm {
public:
    TESObjectDOOR();
    virtual ~TESObjectDOOR();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    BGSSoundDescriptorForm * QOpenSound();
    void SetOpenSound(BGSSoundDescriptorForm *);
    BGSSoundDescriptorForm * QCloseSound();
    void SetCloseSound(BGSSoundDescriptorForm *);
    BGSSoundDescriptorForm * QLoopSound();
    void SetLoopSound(BGSSoundDescriptorForm *);
    bool QAutomaticDoor() const;
    void SetAutomaticDoor(bool);
    bool QHidden() const;
    void SetHidden(bool);
    bool QMinimalUse() const;
    void SetMinimalUse(bool abVal);
    bool QSlidingDoor() const;
    void SetSlidingDoor(bool);
    bool QDoNotOpenInCombatSearch() const;
    void SetDoNotOpenInCombatSearch(bool);
    bool QHideToText() const;
    void SetHideToText(bool);
    virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int);
    virtual bool GetActivateText(TESObjectREFR * apItemActivated, BSStringT<char, -1, DynamicMemoryManagementPol> & arstrResultString);
    void HandlePlayerTeleport(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahActivatedDoor);
    virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor * apActor, bool abOwned, TESObjectREFR * apItemActivated, float afMoralityMult) const;
    virtual void HandleOpenStart(TESObjectREFR *, TESObjectREFR *, bool);
    virtual void HandleOpenFinish(TESObjectREFR * apItemActivated, TESObjectREFR * apActionRef);
    virtual void HandleCloseStart(TESObjectREFR *, TESObjectREFR *, bool);
    virtual void HandleCloseFinish(TESObjectREFR * apItemActivated, TESObjectREFR * apActionRef);
    static void DoorTeleportPlayerArrivalCallback(__int64 aiArrivalData);
    static void PlayerPullFollower();
    static bool CanActorIgnoreLock(TESObjectREFR * apDoorRef, Actor * apActor, bool abactivate, bool abmovement);
    static bool CanActorIgnoreLock(DoorLock * apDoorLock, Actor * apActor, TESObjectREFR * apDoorRef, bool abactivate, bool abmovement);
    static bool CanActorOpenDoor(TESObjectREFR * apDoorRef, Actor * apActor, bool & abOutMustPick);
    static bool CanActorOpenDoor(DoorLock * apDoorLock, TESObjectREFR * apDoorRef, Actor * apActor, bool & abOutMustPick);
    static void AutoDoorCallback(NiAVObject * apDoor3D, unsigned int auiThreshold, bool abThresholdEntered);
    static bool IsRefInTransitionCell(const TESObjectREFR & arRef, const TESObjectREFR & arLinkedDoor);
    static void AttachTransitionCell(TESObjectREFR & arDoorRef);
    static void RequestTransitionCell(TESObjectCELL & arCell);
    static void ReleaseTransitionCell(TESObjectCELL & arCell);
    virtual void Clone3D(TESObjectREFR * apRequester, NiPointer<NiAVObject> & arsp3d);
    static float GetNotifySphereSize(float afRefScale);
    bool IsRandomDoor();
    bool RandomlyTeleportsTo(TESForm * apSpace);
    void AddRandomTeleport(TESForm * apSpace);
    void RemoveRandomTeleport(TESForm * apSpace);
    void ClearRandomTeleportList();
    static bool CanBeRandomTeleport(TESForm * apForm);
    TESObjectREFR * FindRandomTeleportTarget(TESObjectREFR *, TESObjectREFR *);
    static void LinkRandomTeleportDoors(TESObjectREFR * apDoor1, TESObjectREFR * apDoor2);
    static void BreakTeleportLink(TESObjectREFR * apDoor);
    static const unsigned int uiTypeID;
private:
    static const unsigned int DOOR_AUTOMATIC;
    static const unsigned int DOOR_HIDDEN;
    static const unsigned int DOOR_MINIMALUSE;
    static const unsigned int DOOR_SLIDING;
    static const unsigned int DOOR_DONOTOPENINCOMBATSEARCH;
    static const unsigned int DOOR_NOTOTEXT;
    BGSLocalizedString AltOpenText;  // 0x108
    BGSLocalizedString AltCloseText;  // 0x110
    BGSSoundDescriptorForm * pOpenSound;  // 0x118
    BGSSoundDescriptorForm * pCloseSound;  // 0x120
    BGSSoundDescriptorForm * pLoopSound;  // 0x128
    unsigned char cFlags;  // 0x130
protected:
    BSTArray<TESForm *, BSTArrayHeapAllocator> RandomTeleports;  // 0x138
};
