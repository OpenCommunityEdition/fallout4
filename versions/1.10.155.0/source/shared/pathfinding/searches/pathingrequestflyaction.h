#pragma once
#include "bsmain/bspointerhandle.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"

class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class PathingRequestFlyAction;
class TESIdleForm;
class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;

class PathingRequestFlyAction : public PathingRequestFly {
public:
    PathingRequestFlyAction(const PathingRequestFlyAction & arRequest);
    PathingRequestFlyAction();
    PathingRequestFlyAction & operator=(const PathingRequestFlyAction & arRequest);
    virtual void CopyTo(BSPathingRequest * apDest) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
    void SetActionType(DEFAULT_OBJECT aeActionType);
    DEFAULT_OBJECT QActionType() const;
    void SetTarget(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > & ahTarget);
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > & QTarget() const;
    void SetTargetLocation(const NiPoint3 & arLocation);
    const NiPoint3 & QTargetLocation() const;
    void SetEntryIdle(const TESIdleForm * apIdle);
    const TESIdleForm * QEntryIdle() const;
    void SetActionIdle(const TESIdleForm * apIdle);
    const TESIdleForm * QActionIdle() const;
    void SetActionFailedIdle(const TESIdleForm * apIdle);
    const TESIdleForm * QActionFailedIdle() const;
    void SetDisableCollisionChecks(bool abDisableCollisionChecks);
    bool QDisableCollisionChecks() const;
    void SetTargetCollisionGroup(unsigned int auiTargetCollisionGroup);
    unsigned int QTargetCollisionGroup() const;
private:
    DEFAULT_OBJECT eActionType;  // 0x160
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x164
    NiPoint3 TargetLocation;  // 0x168
    const TESIdleForm * pFormEntry;  // 0x178
    const TESIdleForm * pFormAction;  // 0x180
    const TESIdleForm * pFormActionFailed;  // 0x188
    bool bDisableCollisionChecks;  // 0x190
    unsigned int uiTargetCollisionGroup;  // 0x194
};
