#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class ActorCause;
class BSTArrayHeapAllocator;
class FOCollisionListener;
class NiPoint3A;
class TESObjectREFR;
class bhkNPCollisionObject;
struct hknpContactImpulseEvent;
struct hknpEvent;
struct hknpEventHandlerInput;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class FOCollisionListener : public BSTSingletonSDM<FOCollisionListener, BSTSingletonSDMOpStaticBuffer> {
public:
    struct ObjectDamageImpactData {
        ObjectDamageImpactData();
        ~ObjectDamageImpactData();
        NiPointer<bhkNPCollisionObject> spBody;  // 0x0
        float fDamage;  // 0x8
        NiPointer<ActorCause> spCause;  // 0x10
    };
    typedef BSTArray<FOCollisionListener::ObjectDamageImpactData, BSTArrayHeapAllocator> ObjectDamageImpactDataArray;
    virtual ~FOCollisionListener();
    FOCollisionListener();
    void OnContactImpulseEvent(const hknpEventHandlerInput & input, const hknpEvent & event);
    void DealObjectDamage();
    void ClearDamageImpacts();
protected:
    void ReportProjectileImpact(TESObjectREFR * apCollidingRef, const hknpContactImpulseEvent & arEvent, const NiPoint3A & arContactPoint, const NiPoint3A & arContactNormal);
    void StoreObjectDamage(float afProjectedVelocity, bhkNPCollisionObject * apBodyA, bhkNPCollisionObject * apBodyB, TESObjectREFR * apRefA, TESObjectREFR * apRefB);
    void StoreObjectDamageHelper(float fvelocity, bhkNPCollisionObject * apBodyA, bhkNPCollisionObject * apBodyB, TESObjectREFR * apRefA, TESObjectREFR * apRefB);
    BSTArray<FOCollisionListener::ObjectDamageImpactData, BSTArrayHeapAllocator> DamageImpactA;  // 0x10
};
