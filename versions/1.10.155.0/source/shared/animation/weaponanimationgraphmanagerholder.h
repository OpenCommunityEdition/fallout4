#pragma once
#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/animation/ianimationgraphmanagerholder.h"

class BSAnimationGraphManager;
class BShkbAnimationGraph;
class NiAVObject;
class TESObjectREFR;
struct BSAnimationGraphEvent;
struct BSAnimationUpdateData;
template <class T> class BSTEventSource;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

class WeaponAnimationGraphManagerHolder : public IAnimationGraphManagerHolder, public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
    virtual void SetManagerAsDependent(IAnimationGraphManagerHolder & arParentHolder);
    virtual void DetachWeaponManagerImpl(IAnimationGraphManagerHolder & arParentHolder);
public:
    WeaponAnimationGraphManagerHolder();
    virtual ~WeaponAnimationGraphManagerHolder();
    bool CreateWeaponManager(const char * apProjectPath, IAnimationGraphManagerHolder & arParentHolder, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwner);
    bool TargetWeaponManager(NiAVObject & ar3DToAnimate);
    void UpdateWeaponManager(const BSAnimationUpdateData & arUpdateData);
    void DetachWeaponManager(IAnimationGraphManagerHolder &arParentHolder) { DetachWeaponManagerImpl(arParentHolder); }
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent &, BSTEventSource<BSAnimationGraphEvent> *);
private:
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & arspAnimGraphMgr) const;
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & arspAnimGraphMgr);
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspAnimGraph);
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspNewGraph);
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spAnimationGraphManager;  // 0x18
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;  // 0x20
};
