#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/actordef.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "havok/source/common/base/types/hkrefptr.h"

class Actor;
class NiAVObject;
class NiPoint3;
class TESObjectREFR;
class ViewCaster;
class ViewCasterUpdateEvent;
class bhkWorld;
class hknpSphereShape;
struct GrabObjectData;
struct ViewCasterData;
struct ViewCasterUpdateData;
template <class T, class U> class BSPointerHandle;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <int T, int U> class BSUntypedPointerHandle;

struct ViewCasterData {
    ViewCasterData();
    bool operator==(const ViewCasterData & arRHS) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActivatePickRef;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hMagnetismRef;  // 0x4
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTelekinesisPickRef;  // 0x8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDialoguePickRef;  // 0xc
    NiAVObject * pAVObject;  // 0x10
    NiAVObject * pShapeCastAVObject;  // 0x18
    unsigned int uiCollisionGroup;  // 0x20
};

struct ViewCasterUpdateData {
    ViewCasterUpdateData(const ViewCasterData & arVCData);
    bool operator==(const ViewCasterUpdateData & arRHS) const;
    const ViewCasterData & QCurrentVCData() const { return CurrentVCData; }
    bool QPlayerShouldActivate() const { return PlayerShouldActivate; }
private:
    ViewCasterData CurrentVCData;  // 0x0
    bool PlayerShouldActivate;  // 0x28
    BSTOptional<ACTOR_LIFE_STATE> eActorLifeState;  // 0x2c
};

class ViewCasterUpdateEvent : public BSTValueEvent<ViewCasterUpdateData> {
public:
    ViewCasterUpdateEvent(const ViewCasterUpdateData & arValue);
    ViewCasterUpdateEvent(BSTValueEventFlag arValue) {}
};

struct GrabObjectData {
    GrabObjectData()
        : PickContactPoint(NiPoint3::ZERO), hActivatePickRef(BSUntypedPointerHandle<>::hNull), pAVObject(0), pShapeCastAVObject(0) {}
    NiPoint3 PickContactPoint;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActivatePickRef;  // 0xc
    NiAVObject * pAVObject;  // 0x10
    NiAVObject * pShapeCastAVObject;  // 0x18
};

class ViewCasterBase {
public:
    ViewCasterBase();
    ~ViewCasterBase();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QActivatePickRef() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QMagnetismRef() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QTelekinesisPickRef() const;
    void ResetViewCaster();
    ViewCasterData GetViewCasterData() const;
    void GetGrabObjectData(GrabObjectData & arOutData) const;
protected:
    void SetViewCasterData(const ViewCasterData & arViewCasterData, const NiPoint3 & arPickContactPoint);
private:
    const ViewCasterData & GetViewCasterDataRef() const;
    BSTValueEventSource<ViewCasterUpdateEvent> ViewCasterEvent;  // 0x0
    BSTOptional<NiPoint3> PickContactPoint;  // 0x50
    BSReadWriteLock ViewCasterLock;  // 0x60
};

class ViewCaster : public ViewCasterBase, public BSTSingletonSDM<ViewCaster, BSTSingletonSDMOpStaticBuffer> {
public:
    ViewCaster();
    ~ViewCaster();
    void UpdatePickRef(bhkWorld * apWorld, const NiPoint3 & arOrigin, const NiPoint3 & arDirection, unsigned int aCollisionGroup);
private:
    bool IsActivatable(const TESObjectREFR * apRef) const;
    bool IsValidDialoguePickRef(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > & ahRef) const;
    bool IsCameraLookingAtTeammate(const Actor * apTeammate) const;
    bool TargetPositionIsWithinCommandCone(const NiPoint3 & arCameraPos, const NiPoint3 & arTargetPosition) const;
    hkRefPtr<hknpSphereShape> spCastShape;  // 0x70
};
