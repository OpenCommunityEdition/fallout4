#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "MagicTarget.h"
#include <math.h>
#include "TESForm.h"
#include "Actor.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140f62660
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f62670 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f62670

// @f4 0x140f626b0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f626c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f626c0

// @f4 0x140f62710
// <lambda_b3f7c57d365e276e58c72315d8ff38ea>::operator()   aiprocess.h:1380
namespace f4m_140f62720 {
void BSTArray_Add(void* target);

int32_t lambda_b3f7c57d_op_call(void** owner)
{
    BSTArray_Add(*owner);
    return true;
}
}   // namespace f4m_140f62720

// @f4 0x140f62740
// <lambda_fc91e28d1df257c910dcd65ee9a6df24>::operator()   aiprocess.h:1395
namespace f4m_140f62750 {
void BSTArray_Add_2(void* target);

int32_t lambda_fc91e28d_op_call(void** owner)
{
    BSTArray_Add_2(*owner);
    return true;
}
}   // namespace f4m_140f62750

// @f4 0x140f627c0
// ActorSpeedChannel<Actor,float>::ActorSpeedChannel<Actor,float>   actoranimationchannels.cpp:85
namespace f4m_140f627d0 {
struct Object
{
	unsigned int u0;
	unsigned int u4;
};


Object* ActorSpeedChannel_ctor(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u4 = 0x3f800000;
	return apThis;
}
}   // namespace f4m_140f627d0

// @f4 0x140f62a60
// ActorSpeedChannel<Actor,float>::Reset   actoranimationchannels.cpp:137
namespace f4m_140f62a70 {
extern char FixedStrings_strSpeed;


class IAnimationGraphManagerHolder
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void GetGraphVariableFloat(const void* asVariable, float& arValue) const;
};

class TESObjectREFR
{
public:
    char pad00[0x48];
    IAnimationGraphManagerHolder animGraph;     // 0x48

    float GetScale() const;
};

class Actor : public TESObjectREFR
{
};

template <class T, class V>
class ActorSpeedChannel
{
public:
    V LastSpeed;    // 0x00
    V fScale;       // 0x04

protected:
    void Reset(const T& arActorC);
};

// src: PC_PDB_2019 0x140f62a70
template <class T, class V>
void ActorSpeedChannel<T, V>::Reset(const T& arActorC)
{
    arActorC.animGraph.GetGraphVariableFloat(&FixedStrings_strSpeed, LastSpeed);
    V scale = arActorC.GetScale();
    fScale = scale;
    if (!(scale >= 1.192092896e-07F /* FLT_EPSILON */))
        fScale = 1.0f;
}

template class ActorSpeedChannel<Actor, float>;
}   // namespace f4m_140f62a70

// @f4 0x140f62ac0
// ActorPitchChannel<Actor,float>::operator()   actoranimationchannels.cpp:149
namespace f4m_140f62ad0 {
class ScaledValueSource;
extern float RAD_TO_DEG_f;                          // the scale
float Actor_GetPitch(ScaledValueSource* source);      // the value scaled

// src: the function's name is not known. Writes the fourth argument's value (Actor_GetPitch) times RAD_TO_DEG_f to the fifth.
void ActorPitchChannel_op_call(void* a, void* b, void* c, ScaledValueSource* source, float* result)
{
    *result = Actor_GetPitch(source) * RAD_TO_DEG_f;
}
}   // namespace f4m_140f62ad0

// @f4 0x140f62af0
// ActorRollChannel<Actor,float>::operator()   actoranimationchannels.cpp:158
namespace f4m_140f62b00 {
class ScaledValueSource;
extern float RAD_TO_DEG_f;                          // the scale
float Actor_GetRoll(ScaledValueSource* source);      // the value scaled

// src: the function's name is not known. Writes the fourth argument's value (Actor_GetRoll) times RAD_TO_DEG_f to the fifth.
void ActorRollChannel_op_call(void* a, void* b, void* c, ScaledValueSource* source, float* result)
{
    *result = Actor_GetRoll(source) * RAD_TO_DEG_f;
}
}   // namespace f4m_140f62b00

// @f4 0x140f62b20
// ActorTurnDeltaChannel<Actor,float>::ActorTurnDeltaChannel<Actor,float>   actoranimationchannels.cpp:164
namespace f4m_140f62b30 {
struct Integer {
    int value;
};

Integer* ActorTurnDeltaChannel_ctor(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace f4m_140f62b30

// @f4 0x140f62c90
// ActorTurnDeltaChannel<Actor,float>::Reset   actoranimationchannels.cpp:210
namespace f4m_140f62ca0 {
struct Callback
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098(const char* source, void* context);
};

struct Object
{
    uint8_t unknown000[0x48];
    Callback callback;
};

extern unsigned char FixedStrings_strTurnDelta[];

void ActorTurnDeltaChannel_Reset(void* context, Object* object)
{
    object->callback.unknown098((const char*)FixedStrings_strTurnDelta, context);
}
}   // namespace f4m_140f62ca0

// @f4 0x140f62cc0
// ActorPitchDeltaChannel<Actor,float>::operator()   actoranimationchannels.cpp:220
namespace f4m_140f62cd0 {
class ScaledValueSource;
extern float RAD_TO_DEG_f;                          // the scale
float Actor_GetPitchSpeed(ScaledValueSource* source);      // the value scaled

// src: the function's name is not known. Writes the fourth argument's value (Actor_GetPitchSpeed) times RAD_TO_DEG_f to the fifth.
void ActorPitchDeltaChannel_op_call(void* a, void* b, void* c, ScaledValueSource* source, float* result)
{
    *result = Actor_GetPitchSpeed(source) * RAD_TO_DEG_f;
}
}   // namespace f4m_140f62cd0

// @f4 0x140f62cf0
// ActorDirectionChannel<Actor,float>::ActorDirectionChannel<Actor,float>   actoranimationchannels.cpp:227
namespace f4m_140f62d00 {
struct Object
{
	unsigned int u0;
	unsigned char u4;
};


Object* ActorDirectionChannel_ctor(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u4 = 0;
	return apThis;
}
}   // namespace f4m_140f62d00

// @f4 0x140f62d10
// ActorDirectionChannel<Actor,float>::operator()   actoranimationchannels.cpp:236
namespace f4m_140f62d20 {
// src: PDB 1.10.155 (class BSFixedString)
class BSFixedString;

// src: PDB 1.10.155 (enumeration DEFAULT_OBJECT: the enumerators this function passes)
enum DEFAULT_OBJECT
{
    DO_ACTION_TURN_RIGHT = 0x60,
    DO_ACTION_TURN_LEFT = 0x61,
    DO_ACTION_TURN_STOP = 0x62,
    DO_ACTION_MOVE_FORWARD = 0x63,
    DO_ACTION_MOVE_BACKWARD = 0x64,
    DO_ACTION_MOVE_LEFT = 0x65,
    DO_ACTION_MOVE_RIGHT = 0x66
};

// src: PC_PDB_2019 0x140e39300 (QueueAnimationAction); src: PDB 1.10.155 (class, member and its parameter)
class AIProcess
{
public:
    void QueueAnimationAction(const DEFAULT_OBJECT& arAction);
};

class BSPathingLocation;

// src: PDB 1.10.155 (struct IMovementState: the virtual functions up to DoGetRotationSpeed in the PDB's order; the size, 0x8)
struct IMovementState
{
    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const;
    virtual void DoGetPathingLocation(BSPathingLocation&) const;
    virtual void DoGetLocation(NiPoint3&) const;
    virtual void DoGetEulerAngles(NiPoint3&) const;
    virtual float DoGetMovementSpeed() const;
    virtual float DoGetAnimationSpeed() const;
    virtual float DoGetCurrentSpeed() const;
    virtual void DoGetRotationSpeed(NiPoint3& arOutRotationSpeed) const;
};

// src: PDB 1.10.155 (class ActorState: base; the size, 0x10)
class ActorState : public IMovementState
{
public:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (class; the size, 0x490)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, bool& arOut) const;
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, int& arOut) const;

    bool GetFreezeGraphLocomotionChannel() const;  // src: PC_PDB_2019 0x140db79c0
    float GetDirection();                          // src: PC_PDB_2019 0x140db8860
    float GetDesiredSpeed() const;                 // src: PC_PDB_2019 0x140db8820

    uint8_t unknown138[0x1c8];
    AIProcess* pCurrentProcess;  // 300
    uint8_t unknown308[0x188];
};

// a float constant with no name in the shared map (src: PDB 1.10.155)
extern const float TWOPI;

// src: PDB 1.10.155 (class template and its members)
template <class TActor, class TChannelValue>
class ActorDirectionChannel
{
public:
    TChannelValue LastDirection;  // 00
    bool bLastFrozen;      // 04

protected:
    void operator()(const BSFixedString& __formal, const bool abAllowEventQueuesC, const TActor& arActorC,
                    TChannelValue& arfVal);
};

// src: PC_PDB_2019 0x140f62d20 (function name and the locals)
template <>
void ActorDirectionChannel<Actor, float>::operator()(const BSFixedString& __formal, const bool abAllowEventQueuesC,
                                                     const Actor& arActorC, float& arfVal)
{
    bool bfreezeDirection = false;
    arActorC.GetGraphVariableImpl(2, bfreezeDirection);
    if ((!bfreezeDirection && arActorC.GetFreezeGraphLocomotionChannel()) || (bfreezeDirection && bfreezeDirection == bLastFrozen))
    {
        arfVal = LastDirection;
        bLastFrozen = bfreezeDirection;
    }
    else
    {
        float fDir = const_cast<Actor&>(arActorC).GetDirection();  // Q14: the raw direction before wrapping, kept for the bytes (549 B with it, 549 B without but the bytes still differ; the PDB lists no such local)
        const float fTwoPi = TWOPI;  // Q14: the two-pi constant, kept for the bytes (549 B with it, 568 B without; the PDB lists no such local)
        arfVal = fDir;
        if (fTwoPi >= 0.0f)
        {
            if (fDir > fTwoPi)
                arfVal = fmodf(fDir, fTwoPi);
            else if (!(fDir >= 0.0f))
                arfVal = fmodf(fDir, fTwoPi) + fTwoPi;
        }
        arfVal /= fTwoPi;

        if (abAllowEventQueuesC)
        {
            int isyncForward = 0;
            if (arActorC.GetGraphVariableImpl(13, isyncForward))
            {
                bool bSyncForward = isyncForward == 0;  // Q14: whether the graph wants forward sync, kept for the bytes (549 B with it, 555 B without; the PDB lists no such local)
                float fSpeedFactor = (!bSyncForward && arActorC.GetDesiredSpeed() > 5.0f) ? -1.0f : 1.0f;  // Q14: the signed speed factor before scaling, kept for the bytes (549 B with it, 598 B without; the PDB lists no such local)
                fSpeedFactor *= 0.025f;
                bool bOutsideZone = !(arfVal >= fSpeedFactor + 0.25f) || arfVal + 1.1920928955078125e-07f >= 0.75f - fSpeedFactor;  // Q14: whether the wrapped direction lies in the turn zone, kept for the bytes (549 B with it, 586 B without; the PDB lists no such local)
                if (bSyncForward != bOutsideZone)
                {
                    DEFAULT_OBJECT eAction = bOutsideZone ? DO_ACTION_MOVE_FORWARD : DO_ACTION_MOVE_BACKWARD;  // Q14: the action to queue, kept for the bytes (549 B with it, 549 B without but the bytes still differ; the PDB lists no such local)
                    if (arActorC.pCurrentProcess)
                        arActorC.pCurrentProcess->QueueAnimationAction(eAction);
                }
            }

            bool bLastInHalf = LastDirection > 0.0f && !(LastDirection > 0.5f);  // Q14: whether the stored direction lies in the first half, kept for the bytes (with the next flag: 549 B with both, 568 B without both; the PDB lists no such local)
            bool bCurrInHalf = arfVal > 0.0f && !(arfVal > 0.5f);  // Q14: whether the new direction lies in the first half, kept for the bytes (with the previous flag: 549 B with both, 568 B without both; the PDB lists no such local)
            if (bLastInHalf != bCurrInHalf)
            {
                DEFAULT_OBJECT eAction = bCurrInHalf ? DO_ACTION_MOVE_RIGHT : DO_ACTION_MOVE_LEFT;  // Q14: the action to queue, kept for the bytes (549 B with it, 549 B without but the bytes still differ; the PDB lists no such local)
                if (arActorC.pCurrentProcess)
                    arActorC.pCurrentProcess->QueueAnimationAction(eAction);
            }
        }

        LastDirection = arfVal;
    }
    bLastFrozen = bfreezeDirection;
}
}   // namespace f4m_140f62d20

// @f4 0x140f62f40
// ActorDirectionChannel<Actor,float>::Reset   actoranimationchannels.cpp:276
namespace f4m_140f62f50 {
extern unsigned char FixedStrings_strDirection[];

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088(int count, uint32_t* values);
    virtual void unknown090();
    virtual void unknown098(void* source, uint32_t* values);
};

struct Container
{
    uint8_t unknown000[0x48];
    Object object;
};

void ActorDirectionChannel_Reset(uint32_t* target, Container* container)
{
    container->object.unknown098(FixedStrings_strDirection, target);
    container->object.unknown088(2, target + 1);
}
}   // namespace f4m_140f62f50

// @f4 0x140f62f90
// ActorDirectionDegreesChannel<Actor,float>::ActorDirectionDegreesChannel<Actor,float>   actoranimationchannels.cpp:283
namespace f4m_140f62fa0 {
struct Object
{
	unsigned int u0;
	unsigned char u4;
};


Object* ActorDirectionDegreesChannel_ctor(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u4 = 0;
	return apThis;
}
}   // namespace f4m_140f62fa0

// @f4 0x140f62fb0
// ActorDirectionDegreesChannel<Actor,float>::operator()   actoranimationchannels.cpp:290
namespace f4m_140f62fc0 {
// src: PC_PDB_2019 RAD_TO_DEG
extern const float RAD_TO_DEG_f;

class BSFixedString;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}

// src: RTTI and modding community
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

private:
    unsigned int refCount;
};

// src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// src: RTTI and PC_PDB_2019 0x140d4d1e0
class IAnimationGraphManagerHolder {
public:
    bool GetGraphVariable(unsigned int index, bool& value) const
    {
        return GetGraphVariableImpl(index, value);
    }

protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& eventName);
    // The unused virtual slots are named by their position in the interface.
    virtual void UnknownGraphOperation02();
    virtual void UnknownGraphOperation03();
    virtual void UnknownGraphOperation04();
    virtual void UnknownGraphOperation05();
    virtual void UnknownGraphOperation06();
    virtual void UnknownGraphOperation07();
    virtual void UnknownGraphOperation08();
    virtual void UnknownGraphOperation09();
    virtual void UnknownGraphOperation10();
    virtual void UnknownGraphOperation11();
    virtual void UnknownGraphOperation12();
    virtual void UnknownGraphOperation13();
    virtual void UnknownGraphOperation14();
    virtual void UnknownGraphOperation15();
    virtual void UnknownGraphOperation16();
    virtual bool GetGraphVariableImpl(unsigned int index, bool& value) const;
};

// src: RTTI
class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder {
};

// src: PC_PDB_2019 0x140db79c0 and 0x140db8860
class Actor : public TESObjectREFR {
public:
    bool GetFreezeGraphLocomotionChannel() const;
    float GetDirection();
};

// src: PC_PDB_2019 0x140f62fc0
template <class ActorType, class ValueType>
class ActorDirectionDegreesChannel {
protected:
    void operator()(const BSFixedString&, bool, const ActorType& actor, ValueType& direction);

private:
    float LastDirection;
    bool bLastFrozen;
};

// src: PC_PDB_2019 0x140f62fc0
template <class ActorType, class ValueType>
void ActorDirectionDegreesChannel<ActorType, ValueType>::operator()(
    const BSFixedString&, bool, const ActorType& actor, ValueType& direction)
{
    // src: reasoned name for the graph variable read by this channel
    const unsigned int freezeDirectionIndex = 2;
    bool frozen = false;
    actor.GetGraphVariable(freezeDirectionIndex, frozen);

    if ((!frozen && actor.GetFreezeGraphLocomotionChannel()) || (frozen && frozen == bLastFrozen)) {
        direction = LastDirection;
    } else {
        const float minDirection = -180.0f;
        const float maxDirection = 180.0f;
        const float fullTurn = 360.0f;
        direction = -(const_cast<ActorType&>(actor).GetDirection() * RAD_TO_DEG_f);

        if (direction > maxDirection) {
            direction = fmodf(direction - minDirection, fullTurn) - maxDirection;
        } else if (!(direction >= minDirection)) {
            direction = fmodf(direction - minDirection, fullTurn) + maxDirection;
        }

        LastDirection = direction;
    }
    bLastFrozen = frozen;
}

template void ActorDirectionDegreesChannel<Actor, float>::operator()(
    const BSFixedString&, bool, const Actor&, float&);
}   // namespace f4m_140f62fc0

// @f4 0x140f630b0
// ActorDirectionDegreesChannel<Actor,float>::Reset   actoranimationchannels.cpp:311
namespace f4m_140f630c0 {
extern unsigned char FixedStrings_strDirection[];

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088(int count, uint32_t* values);
    virtual void unknown090();
    virtual void unknown098(void* source, uint32_t* values);
};

struct Container
{
    uint8_t unknown000[0x48];
    Object object;
};

void ActorDirectionDegreesChannel_Reset(uint32_t* target, Container* container)
{
    container->object.unknown098(FixedStrings_strDirection, target);
    container->object.unknown088(2, target + 1);
}
}   // namespace f4m_140f630c0

// @f4 0x140f63100
// `anonymous namespace'::HandleWeaponSpeedChannel   actoranimationchannels.cpp:325
namespace f4m_140f63110 {
struct BGSEquipIndex
{
    uint32_t uiIndex;
};

struct TESObjectWEAP;

struct BGSObjectInstanceT
{
    uint8_t pad0[8];
    void* object;
};

struct CountedObject_140f63110
{
    virtual void Release(int flags) = 0;
    long refCount;
};

struct ParseContext_140f63110
{
    void* unk00;
    CountedObject_140f63110* object;
};

void Actor_GetCurrentWeapon(Actor const& actor, BGSObjectInstanceT* weapon, BGSEquipIndex equipIndex);
float CombatFormulas_CalcWeaponAnimationSpeed(Actor const& actor, BGSObjectInstanceT* weapon, BGSEquipIndex equipIndex);

// src: PC_PDB_2019 0x140f63110
void HandleWeaponSpeedChannel_f(BGSEquipIndex aEquipIndex, Actor const& arActorC, float& arfVal)
{
    BGSObjectInstanceT weapon;
    Actor_GetCurrentWeapon(arActorC, &weapon, aEquipIndex);
    float value = CombatFormulas_CalcWeaponAnimationSpeed(arActorC, &weapon, aEquipIndex);
    CountedObject_140f63110* counted = (CountedObject_140f63110 *)(weapon.object);
    arfVal = value;
    if (counted != 0 && _InterlockedDecrement(&counted->refCount) == 0)
        counted->Release(1);
}
}   // namespace f4m_140f63110

// @f4 0x140f63170
// ActorWeaponSpeedChannel<Actor,float>::operator()   actoranimationchannels.cpp:336
namespace f4m_140f63180 {
class Actor;

struct Counted_140f63180
{
    virtual void* Delete(uint32_t flags);
    volatile long refCount;                 // 0x08
};

struct WeaponInstance_140f63180
{
    void* object;                           // 0x00
    Counted_140f63180* extra;               // 0x08

    ~WeaponInstance_140f63180() throw()
    {
        Counted_140f63180* counted = extra;
        if (counted && _InterlockedDecrement(&counted->refCount) == 0)
            counted->Delete(1);
    }
};

struct EquipIndex_140f63180
{
    uint32_t index;
};

WeaponInstance_140f63180* Actor_GetCurrentWeapon(const Actor* actor, WeaponInstance_140f63180* result, EquipIndex_140f63180 slot) throw();
float CombatFormulas_CalcWeaponAnimationSpeed(const Actor* actor, const WeaponInstance_140f63180* weapon, EquipIndex_140f63180 slot) throw();

class Channel_140f63180
{
public:
    void ActorWeaponSpeedChannel_op_call(const void* animationName, bool flag, const Actor& actor, float& speed);
};

void Channel_140f63180::ActorWeaponSpeedChannel_op_call(const void* animationName, bool flag, const Actor& actor, float& speed)
{
    EquipIndex_140f63180 slot = { 0 };
    WeaponInstance_140f63180 weapon;
    Actor_GetCurrentWeapon(&actor, &weapon, slot);
    speed = CombatFormulas_CalcWeaponAnimationSpeed(&actor, &weapon, slot);
}
}   // namespace f4m_140f63180

// @f4 0x140f63230
// ActorWantBlockChannel<Actor,int>::operator()   actoranimationchannels.cpp:354
namespace f4m_140f63240 {
struct Arg3;
struct Arg4;

struct Arg3
{
	char pad00[0x134];
	unsigned int u134;
};

struct Arg4
{
	unsigned int u0;
};



Arg4* ActorWantBlockChannel_op_call(void*, void*, void*, Arg3* apArg3, Arg4* apArg4)
{
	apArg4->u0 = (apArg3->u134 >> 4) & 1;
	return apArg4;
}
}   // namespace f4m_140f63240

// @f4 0x140f63250
// ActorTimeDeltaChannel<Actor,float>::operator()   actoranimationchannels.cpp:363
namespace f4m_140f63260 {
float VATS_GetUpdateMult(uint64_t, uint64_t);

extern uint64_t DAT_1458e2a30;
extern float DAT_145b5b6d0;

uint64_t ActorTimeDeltaChannel_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const uint64_t value41 = DAT_1458e2a30;
    const float value191 = DAT_145b5b6d0;
    const float callResult271 = VATS_GetUpdateMult(value41, arg4);
    *reinterpret_cast<float*>(arg5) = (callResult271 * value191);
    return arg5;
}
}   // namespace f4m_140f63260

// @f4 0x140f63290
// ActorWardHealthChannel<Actor,float>::operator()   actoranimationchannels.cpp:374
namespace f4m_140f632a0 {
extern "C" {
float Actor_GetMaxWardPower(void* subject);
void* BSTSingletonImplicit_QInstance();
}

// Global service block; its context is passed to the subject's helper.
struct GlobalsBlock {
    unsigned char prefix[0x270];
    void* context;
};

// Polymorphic helper embedded in the subject.  Its scaling member produces the
// value that is divided by the subject's factor.
struct SubjectHelper {
    virtual void prepare() {}
    virtual float scale(void* context) { return 0.0f; }
};

struct Subject {
    unsigned char prefix[0x58];
    SubjectHelper helper;
};

void ActorWardHealthChannel_op_call(int category, int kind, int flags, Subject* subject, float* result)
{
    float factor = Actor_GetMaxWardPower(subject);
    float output = 0.0f;
    if (factor > 0.0f) {
        GlobalsBlock* globals = static_cast<GlobalsBlock*>(BSTSingletonImplicit_QInstance());
        float value = subject->helper.scale(globals->context);
        output = value / factor;
    }
    *result = output;
}
}   // namespace f4m_140f632a0

// @f4 0x140f63300
// ActorCopyGraphVariableChannel<Actor,float>::operator()   actoranimationchannels.cpp:386
namespace f4m_140f63310 {
// The interface at 0x48 of the target (virtual 0x98).
class FUN_140f63310_Interface
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
    virtual void Unk08(); virtual void Unk09(); virtual void Unk0A(); virtual void Unk0B();
    virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12();
    virtual void* Handle(void* a, void* b); // 0x98
};

struct FUN_140f63310_Target
{
    uint8_t                 unk00[0x48];
    FUN_140f63310_Interface handler; // 0x48
};

// Reasoned: a forwarding callback (the first and third arguments are not used).
void* ActorCopyGraphVariableChannel_op_call(void*, void* a, void*, FUN_140f63310_Target* target, void* b)
{
    return target->handler.Handle(a, b);
}
}   // namespace f4m_140f63310

// @f4 0x140f63320
// ActorCopyGraphVariableChannel<Actor,int>::operator()   actoranimationchannels.cpp:397
namespace f4m_140f63330 {
struct Slot48
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0(void*, void*);
};

struct Object
{
    uint8_t unknown000[0x48];
    Slot48 unknown048;
};

void ActorCopyGraphVariableChannel_op_call_2(void* first, void* second, void* third, Object* object, void* fourth)
{
    object->unknown048.unknown0a0(second, fourth);
}
}   // namespace f4m_140f63330

// @f4 0x140f63340
// ActorCCSuportChannel<Actor,bool>::operator()   actoranimationchannels.cpp:406
namespace f4m_140f63350 {
uint64_t Actor_GetCharController(uint64_t);

uint64_t ActorCCSuportChannel_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const uint64_t callResult1 = Actor_GetCharController(arg4);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x300);
        *reinterpret_cast<uint8_t*>(arg5) = (static_cast<uint8_t>((value2 >> 8)) & 1);
        return arg5;
    }
    *reinterpret_cast<uint8_t*>(arg5) = 0;
    return arg5;
}
}   // namespace f4m_140f63350

// @f4 0x140f63380
// ActorCCOnStairsChannel<Actor,bool>::operator()   actoranimationchannels.cpp:416
namespace f4m_140f63390 {
uint64_t Actor_GetCharController(uint64_t);

uint64_t ActorCCOnStairsChannel_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const uint64_t callResult1 = Actor_GetCharController(arg4);
    if (!(callResult1 == 0)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(callResult1 + 0x303);
        *reinterpret_cast<uint8_t*>(arg5) = (static_cast<uint8_t>(static_cast<uint32_t>(value2)) & 1);
        return arg5;
    }
    *reinterpret_cast<uint8_t*>(arg5) = 0;
    return arg5;
}
}   // namespace f4m_140f63390

// @f4 0x140f633c0
// ActorCCNormDotUpChannel<Actor,float>::operator()   actoranimationchannels.cpp:426
namespace f4m_140f633d0 {
extern __declspec(align(16)) float bhkCharacterController_UpVecSC[4];
extern float DAT_142c48d60;

void* Actor_GetCharController(void* object);

struct Transform_140f633d0
{
    uint8_t unk000[0x280];
    __declspec(align(16)) float components[4];
};

void ActorCCNormDotUpChannel_op_call(void* unused1, void* unused2, void* unused3, void* object, float* result)
{
    Transform_140f633d0* transform = (Transform_140f633d0*)Actor_GetCharController(object);
    if (transform)
    {
        __m128 scaled = _mm_mul_ps(*(__m128*)transform->components, *(__m128*)bhkCharacterController_UpVecSC);
        __m128 sumYX = _mm_add_ps(_mm_shuffle_ps(scaled, scaled, 0x55), _mm_shuffle_ps(scaled, scaled, 0));
        __m128 total = _mm_add_ps(sumYX, _mm_shuffle_ps(scaled, scaled, 0xaa));
        _mm_store_ss(result, total);
    }
    else
    {
        *result = DAT_142c48d60;
    }
}
}   // namespace f4m_140f633d0

// @f4 0x140f63610
// ActorMovementDeltaSmoothedChannel<Actor,float>::operator()   actoranimationchannels.cpp:495
namespace f4m_140f63620 {
extern const float DAT_142c48d60;

float RotationSpeedQuadraticSmoother(float current, float target, float* p0, float* p1, float a, float b, float c) throw();

struct Obj_140f63620
{
    virtual void v0();
    virtual float Compute(void* arg);
    float value;        // 0x08
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;

    void ActorMovementDeltaSmoothedChannel_op_call(void* unused1, void* unused2, void* arg, float* out);
};

void Obj_140f63620::ActorMovementDeltaSmoothedChannel_op_call(void* unused1, void* unused2, void* arg, float* out)
{
    float target = Compute(arg);
    float result = RotationSpeedQuadraticSmoother(value, target, &f0c, &f10, f14, f18, f1c);
    *out = result;
    float a = result < 0.0f ? -result : result;
    if (!(a >= DAT_142c48d60))
        *out = 0.0f;
    value = *out;
}
}   // namespace f4m_140f63620

// @f4 0x140f63690
// ActorMovementDeltaSmoothedChannel<Actor,float>::Reset   actoranimationchannels.cpp:506
namespace f4m_140f636a0 {
struct Object
{
    virtual void unknown000();
    virtual float unknown008();
    float value008;
    uint32_t unknown00c;
    uint32_t unknown010;
};

void ActorMovementDeltaSmoothedChannel_Reset(Object* object)
{
    float value = object->unknown008();
    object->unknown00c = 0;
    object->unknown010 = 0;
    object->value008 = value;
}
}   // namespace f4m_140f636a0

// @f4 0x140f636c0
// ActorSpeedSmoothedChannel<Actor,float>::ActorSpeedSmoothedChannel<Actor,float>   actoranimationchannels.cpp:513
namespace f4m_140f636d0 {
extern unsigned char DAT_142d4bba0[];
extern unsigned char DAT_142d4bbb8[];
extern float DAT_14379b5c8;
extern float DAT_14379b5e0;
extern float DAT_14379b5f8;

uint64_t ActorSpeedSmoothedChannel_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d4bba0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    const float value4 = DAT_14379b5c8;
    *reinterpret_cast<float*>(arg1 + 0x14) = value4;
    const float value6 = DAT_14379b5e0;
    *reinterpret_cast<float*>(arg1 + 0x18) = value6;
    const float value8 = DAT_14379b5f8;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d4bbb8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = 0x3f800000;
    *reinterpret_cast<float*>(arg1 + 0x1c) = value8;
    return arg1;
}
}   // namespace f4m_140f636d0

// @f4 0x140f63720
// ActorSpeedSmoothedChannel<Actor,float>::~ActorSpeedSmoothedChannel<Actor,float>   actoranimationchannels.cpp:518
namespace f4m_140f63730 {
// Object whose vtable is installed here (src: RTTI ActorMovementDeltaSmoothedChannel<Actor,float>).
struct ActorMovementDeltaSmoothedChannel_Actor_float {
    const void* const* vtable;
};

// vtable of ActorMovementDeltaSmoothedChannel<Actor,float> (src: RTTI .?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
extern const void* const DAT_142d4bba0[];

// src: RTTI (constructor of ActorMovementDeltaSmoothedChannel<Actor,float> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructActorMovementDeltaSmoothedChannel_Actor_float_140f63730(ActorMovementDeltaSmoothedChannel_Actor_float* object)
{
    object->vtable = DAT_142d4bba0;
}
}   // namespace f4m_140f63730

// @f4 0x140f63740
// ActorSpeedSmoothedChannel<Actor,float>::Reset   actoranimationchannels.cpp:522
namespace f4m_140f63750 {
float TESObjectREFR_GetScale(uint64_t);

float ActorSpeedSmoothedChannel_Reset(uint64_t arg1, uint64_t arg2)
{
    const float callResult121 = TESObjectREFR_GetScale(arg2);
    const float value171 = 1.1920929e-07f;
    *reinterpret_cast<float*>(arg1 + 0x20) = callResult121;
    if (!(callResult121 >= value171)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x20) = 0x3f800000;
    }
    return callResult121;
}
}   // namespace f4m_140f63750

// @f4 0x140f63780
// ActorSpeedSmoothedChannel<Actor,float>::GetCurrentMovementDelta   actoranimationchannels.cpp:532
namespace f4m_140f63790 {
struct ScaledResultOwner {
    uint8_t unk00[0x20];
    float scale;   // 20
};

class ScaledResultSource;
float Actor_GetDesiredSpeed(ScaledResultSource* source);   // the value scaled

// src: the function's name is not known. Returns Actor_GetDesiredSpeed(second argument) times the owner's +0x20 scale.
float ActorSpeedSmoothedChannel_GetCurrentMovementDelta(ScaledResultOwner* owner, ScaledResultSource* source)
{
    return Actor_GetDesiredSpeed(source) * owner->scale;
}
}   // namespace f4m_140f63790

// @f4 0x140f637b0
// PlayerFirstSpeedSmoothedChannel<Actor,float>::PlayerFirstSpeedSmoothedChannel<Actor,float>   actoranimationchannels.cpp:538
namespace f4m_140f637c0 {
// Smoothing parameters (the float values of three game settings).
extern float DAT_14379b610;
extern float DAT_14379b628;
extern float DAT_14379b640;

// vtable of PlayerFirstSpeedSmoothedChannel<Actor, float>
extern const void* DAT_142d4bbd0[];

// src: RTTI (??_7?$PlayerFirstSpeedSmoothedChannel@VActor@@M@@6B@ stored by this constructor)
struct PlayerFirstSpeedSmoothedChannel
{
    const void* const* vtable;  // 00
    uint64_t current;           // 08
    float value;                // 10
    float smoothRate;           // 14
    float minDelta;             // 18
    float maxDelta;             // 1C
    float scale;                // 20

    void InitSmoothing(float rate, float minimum, float maximum)
    {
        current = 0;
        value = 0.0f;
        smoothRate = rate;
        minDelta = minimum;
        maxDelta = maximum;
        scale = 1.0f;
    }

    PlayerFirstSpeedSmoothedChannel* PlayerFirstSpeedSmoothedChannel_ctor();
};

// Constructor: clears the running state and loads the smoothing parameters.
PlayerFirstSpeedSmoothedChannel* PlayerFirstSpeedSmoothedChannel::PlayerFirstSpeedSmoothedChannel_ctor()
{
    InitSmoothing(DAT_14379b610, DAT_14379b628, DAT_14379b640);
    vtable = DAT_142d4bbd0;
    return this;
}
}   // namespace f4m_140f637c0

// @f4 0x140f63800
// PlayerFirstSpeedSmoothedChannel<Actor,float>::~PlayerFirstSpeedSmoothedChannel<Actor,float>   actoranimationchannels.cpp:543
namespace f4m_140f63810 {
// Object whose vtable is installed here (src: RTTI ActorMovementDeltaSmoothedChannel<Actor,float>).
struct ActorMovementDeltaSmoothedChannel_Actor_float {
    const void* const* vtable;
};

// vtable of ActorMovementDeltaSmoothedChannel<Actor,float> (src: RTTI .?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
extern const void* const DAT_142d4bba0[];

// src: RTTI (constructor of ActorMovementDeltaSmoothedChannel<Actor,float> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructActorMovementDeltaSmoothedChannel_Actor_float_140f63810(ActorMovementDeltaSmoothedChannel_Actor_float* object)
{
    object->vtable = DAT_142d4bba0;
}
}   // namespace f4m_140f63810

// @f4 0x140f63820
// PlayerFirstSpeedSmoothedChannel<Actor,float>::Reset   actoranimationchannels.cpp:547
namespace f4m_140f63830 {
float TESObjectREFR_GetScale(uint64_t);

float PlayerFirstSpeedSmoothedChannel_Reset(uint64_t arg1, uint64_t arg2)
{
    const float callResult121 = TESObjectREFR_GetScale(arg2);
    const float value171 = 1.1920929e-07f;
    *reinterpret_cast<float*>(arg1 + 0x20) = callResult121;
    if (!(callResult121 >= value171)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x20) = 0x3f800000;
    }
    return callResult121;
}
}   // namespace f4m_140f63830

// @f4 0x140f63860
// PlayerFirstSpeedSmoothedChannel<Actor,float>::GetCurrentMovementDelta   actoranimationchannels.cpp:557
namespace f4m_140f63870 {
struct ScaledResultOwner {
    uint8_t unk00[0x20];
    float scale;   // 20
};

class ScaledResultSource;
float Actor_GetDesiredSpeed(ScaledResultSource* source);   // the value scaled

// src: the function's name is not known. Returns Actor_GetDesiredSpeed(second argument) times the owner's +0x20 scale.
float PlayerFirstSpeedSmoothedChannel_GetCurrentMovementDelta(ScaledResultOwner* owner, ScaledResultSource* source)
{
    return Actor_GetDesiredSpeed(source) * owner->scale;
}
}   // namespace f4m_140f63870

// @f4 0x140f63890
// ActorTurnDeltaSmoothedChannel<Actor,float>::ActorTurnDeltaSmoothedChannel<Actor,float>   actoranimationchannels.cpp:563
namespace f4m_140f638a0 {
extern unsigned char DAT_142d4bba0[];
extern unsigned char DAT_142d4bbe8[];
extern float DAT_14379b5c8;
extern float DAT_14379b5e0;
extern float DAT_14379b5f8;

uint64_t ActorTurnDeltaSmoothedChannel_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d4bba0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    const float value4 = DAT_14379b5c8;
    *reinterpret_cast<float*>(arg1 + 0x14) = value4;
    const float value6 = DAT_14379b5e0;
    *reinterpret_cast<float*>(arg1 + 0x18) = value6;
    const float value8 = DAT_14379b5f8;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d4bbe8);
    *reinterpret_cast<float*>(arg1 + 0x1c) = value8;
    return arg1;
}
}   // namespace f4m_140f638a0

// @f4 0x140f638e0
// ActorTurnDeltaSmoothedChannel<Actor,float>::~ActorTurnDeltaSmoothedChannel<Actor,float>   actoranimationchannels.cpp:568
namespace f4m_140f638f0 {
// Object whose vtable is installed here (src: RTTI ActorMovementDeltaSmoothedChannel<Actor,float>).
struct ActorMovementDeltaSmoothedChannel_Actor_float {
    const void* const* vtable;
};

// vtable of ActorMovementDeltaSmoothedChannel<Actor,float> (src: RTTI .?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
extern const void* const DAT_142d4bba0[];

// src: RTTI (constructor of ActorMovementDeltaSmoothedChannel<Actor,float> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructActorMovementDeltaSmoothedChannel_Actor_float_140f638f0(ActorMovementDeltaSmoothedChannel_Actor_float* object)
{
    object->vtable = DAT_142d4bba0;
}
}   // namespace f4m_140f638f0

// @f4 0x140f63900
// ActorTurnDeltaSmoothedChannel<Actor,float>::GetCurrentMovementDelta   actoranimationchannels.cpp:575
namespace f4m_140f63910 {
struct Result
{
    uint8_t unknown000[0x8];
    float value;
};

struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040(Result* result);
};

struct Outer
{
    uint8_t unknown000[0x128];
    SubObject subObject;
};

extern float RAD_TO_DEG_f;

float ActorTurnDeltaSmoothedChannel_GetCurrentMovementDelta(void* context, Outer* object)
{
    Result result;
    Result* resultPointer = &result;
    object->subObject.unknown040(resultPointer);
    return -(RAD_TO_DEG_f * result.value);
}
}   // namespace f4m_140f63910

// @f4 0x140f63940
// PlayerPitchDeltaSmoothedChannel<Actor,float>::PlayerPitchDeltaSmoothedChannel<Actor,float>   actoranimationchannels.cpp:583
namespace f4m_140f63950 {
extern unsigned char DAT_142d4bba0[];
extern unsigned char DAT_142d4bc00[];
extern float DAT_14379b5c8;
extern float DAT_14379b5e0;
extern float DAT_14379b5f8;

uint64_t PlayerPitchDeltaSmoothedChannel_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d4bba0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    const float value4 = DAT_14379b5c8;
    *reinterpret_cast<float*>(arg1 + 0x14) = value4;
    const float value6 = DAT_14379b5e0;
    *reinterpret_cast<float*>(arg1 + 0x18) = value6;
    const float value8 = DAT_14379b5f8;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d4bc00);
    *reinterpret_cast<float*>(arg1 + 0x1c) = value8;
    return arg1;
}
}   // namespace f4m_140f63950

// @f4 0x140f63990
// PlayerPitchDeltaSmoothedChannel<Actor,float>::~PlayerPitchDeltaSmoothedChannel<Actor,float>   actoranimationchannels.cpp:588
namespace f4m_140f639a0 {
// Object whose vtable is installed here (src: RTTI ActorMovementDeltaSmoothedChannel<Actor,float>).
struct ActorMovementDeltaSmoothedChannel_Actor_float {
    const void* const* vtable;
};

// vtable of ActorMovementDeltaSmoothedChannel<Actor,float> (src: RTTI .?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
extern const void* const DAT_142d4bba0[];

// src: RTTI (constructor of ActorMovementDeltaSmoothedChannel<Actor,float> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructActorMovementDeltaSmoothedChannel_Actor_float_140f639a0(ActorMovementDeltaSmoothedChannel_Actor_float* object)
{
    object->vtable = DAT_142d4bba0;
}
}   // namespace f4m_140f639a0

// @f4 0x140f639b0
// PlayerPitchDeltaSmoothedChannel<Actor,float>::GetCurrentMovementDelta   actoranimationchannels.cpp:595
namespace f4m_140f639c0 {
extern float RAD_TO_DEG_f;  // the scale

float Actor_GetPitchSpeed(void* object);  // the measured value

// src: reasoned name (the first parameter is the unused owner). Returns the object's value scaled by RAD_TO_DEG_f.
float PlayerPitchDeltaSmoothedChannel_GetCurrentMovementDelta(void* owner, void* object)
{
    return Actor_GetPitchSpeed(object) * RAD_TO_DEG_f;
}
}   // namespace f4m_140f639c0

// @f4 0x140f639d0
// PlayerDirectionSmoothedChannel<Actor,float>::PlayerDirectionSmoothedChannel<Actor,float>   actoranimationchannels.cpp:601
namespace f4m_140f639e0 {
struct Integer {
    int value;
};

Integer* PlayerDirectionSmoothedChannel_ctor(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace f4m_140f639e0

// @f4 0x140f63b60
// PlayerDirectionSmoothedChannel<Actor,float>::Reset   actoranimationchannels.cpp:636
namespace f4m_140f63b70 {
struct Object;

struct Object
{
	float f0;
};

unsigned __int64 Actor_GetDirection(unsigned __int64);

void PlayerDirectionSmoothedChannel_Reset(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = Actor_GetDirection(auiArg1);
	unsigned __int64 v0 = r0;
	float v1 = apThis->f0 / 6.2831855f;
	apThis->f0 = v1;
}
}   // namespace f4m_140f63b70

// @f4 0x140f63b90
// PlayerControllerXSumChannel<Actor,float>::PlayerControllerXSumChannel<Actor,float>   actoranimationchannels.cpp:646
namespace f4m_140f63ba0 {
struct Integer {
    int value;
};

Integer* PlayerControllerXSumChannel_ctor(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace f4m_140f63ba0

// @f4 0x140f63c70
// PlayerControllerXSumChannel<Actor,float>::Reset   actoranimationchannels.cpp:672
namespace f4m_140f63c80 {
struct Obj {
    int m_value;
};

void PlayerControllerXSumChannel_Reset(Obj* self) { self->m_value = 0; }
}   // namespace f4m_140f63c80

// @f4 0x140f63c80
// PlayerControllerYSumChannel<Actor,float>::PlayerControllerYSumChannel<Actor,float>   actoranimationchannels.cpp:681
namespace f4m_140f63c90 {
struct Integer {
    int value;
};

Integer* PlayerControllerYSumChannel_ctor(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace f4m_140f63c90

// @f4 0x140f63d70
// PlayerControllerYSumChannel<Actor,float>::Reset   actoranimationchannels.cpp:708
namespace f4m_140f63d80 {
struct Obj {
    int m_value;
};

void PlayerControllerYSumChannel_Reset(Obj* self) { self->m_value = 0; }
}   // namespace f4m_140f63d80

// @f4 0x140f63d80
// PlayerControllerYSmoothedChannel<Actor,float>::PlayerControllerYSmoothedChannel<Actor,float>   actoranimationchannels.cpp:720
namespace f4m_140f63d90 {
extern unsigned char DAT_142d4bba0[];
extern unsigned char DAT_142d4bc18[];
extern float DAT_14379b5c8;
extern float DAT_14379b5e0;
extern float DAT_14379b5f8;

uint64_t PlayerControllerYSmoothedChannel_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d4bba0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    const float value4 = DAT_14379b5c8;
    *reinterpret_cast<float*>(arg1 + 0x14) = value4;
    const float value6 = DAT_14379b5e0;
    *reinterpret_cast<float*>(arg1 + 0x18) = value6;
    const float value8 = DAT_14379b5f8;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d4bc18);
    *reinterpret_cast<float*>(arg1 + 0x1c) = value8;
    return arg1;
}
}   // namespace f4m_140f63d90

// @f4 0x140f63dd0
// PlayerControllerYSmoothedChannel<Actor,float>::~PlayerControllerYSmoothedChannel<Actor,float>   actoranimationchannels.cpp:725
namespace f4m_140f63de0 {
// Object whose vtable is installed here (src: RTTI ActorMovementDeltaSmoothedChannel<Actor,float>).
struct ActorMovementDeltaSmoothedChannel_Actor_float {
    const void* const* vtable;
};

// vtable of ActorMovementDeltaSmoothedChannel<Actor,float> (src: RTTI .?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
extern const void* const DAT_142d4bba0[];

// src: RTTI (constructor of ActorMovementDeltaSmoothedChannel<Actor,float> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructActorMovementDeltaSmoothedChannel_Actor_float_140f63de0(ActorMovementDeltaSmoothedChannel_Actor_float* object)
{
    object->vtable = DAT_142d4bba0;
}
}   // namespace f4m_140f63de0

// @f4 0x140f63df0
// PlayerControllerYSmoothedChannel<Actor,float>::GetCurrentMovementDelta   actoranimationchannels.cpp:732
namespace f4m_140f63e00 {
// src: PC_PDB_2019 (IAnimationGraphManagerHolder: the bool graph variable getter is slot 17)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, bool& arOut) const;   // slot 17 (+0x88)
};

// src: PC_PDB_2019 (TESObjectREFR: the bases before its IAnimationGraphManagerHolder, 0x48 bytes)
class TESObjectREFRHead
{
public:
    virtual ~TESObjectREFRHead();

    char cData08[0x48 - 8];
};

// src: PC_PDB_2019 (Actor: its IAnimationGraphManagerHolder at 0x48)
class Actor : public TESObjectREFRHead, public IAnimationGraphManagerHolder
{
};

// The absolute value of a float.
inline float NiAbs(float afValue)
{
    return afValue < 0.0f ? -afValue : afValue;
}

// src: PC_PDB_2019 (PlayerControls: this frame's look input, its vertical part at 0x50)
class PlayerControls
{
public:
    char cData00[0x50];
    float fLookInputY;   // 0x50
};

extern PlayerControls* DAT_1459da218;   // PlayerControls::GetSingleton()
extern const float DAT_142d4bc40;   // -180: the most the player looks down

// src: PC_PDB_2019 (ActorMovementDeltaSmoothedChannel<T, V>: the smoothed value at 0x08)
template <class T, class V>
class ActorMovementDeltaSmoothedChannel
{
public:
    virtual ~ActorMovementDeltaSmoothedChannel();

private:
    virtual V GetCurrentMovementDelta(const T& arActorC) = 0;

protected:
    V kValue;            // 0x08
    V kTarget;           // 0x0c
    unsigned int uiPad10;
};

// src: PC_PDB_2019 (PlayerControllerYSmoothedChannel<T, V>: the player's vertical look, in degrees)
template <class T, class V>
class PlayerControllerYSmoothedChannel : public ActorMovementDeltaSmoothedChannel<T, V>
{
private:
    virtual V GetCurrentMovementDelta(const T& arActorC);

    float fSmoothing[3];   // 0x14
};

// The vertical look the player asks for this frame (in degrees, added to the current value and kept within half a
// turn either way), while the actor's graph allows it; otherwise none.
// src: PC_PDB_2019 0x140f63e00
template <class T, class V>
V PlayerControllerYSmoothedChannel<T, V>::GetCurrentMovementDelta(const T& arActorC)
{
    float fResult = 0.0f;
    bool abacceptInput = false;
    arActorC.GetGraphVariableImpl(15, abacceptInput);
    if (abacceptInput)
    {
        const float fDelta = DAT_1459da218->fLookInputY * 180.0f;
        if (NiAbs(fDelta) > 1.0f)
        {
            fResult = fDelta + this->kValue;
            if (fResult > 180.0f)
                fResult = 180.0f;
            else if (!(fResult >= DAT_142d4bc40))
                fResult = DAT_142d4bc40;
        }
    }
    return fResult;
}

template class PlayerControllerYSmoothedChannel<Actor, float>;
}   // namespace f4m_140f63e00

// @f4 0x140f63e80
// PlayerControllerXSmoothedChannel<Actor,float>::PlayerControllerXSmoothedChannel<Actor,float>   actoranimationchannels.cpp:748
namespace f4m_140f63e90 {
extern unsigned char DAT_142d4bba0[];
extern unsigned char DAT_142d4bc30[];
extern float DAT_14379b5c8;
extern float DAT_14379b5e0;
extern float DAT_14379b5f8;

uint64_t PlayerControllerXSmoothedChannel_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d4bba0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    const float value4 = DAT_14379b5c8;
    *reinterpret_cast<float*>(arg1 + 0x14) = value4;
    const float value6 = DAT_14379b5e0;
    *reinterpret_cast<float*>(arg1 + 0x18) = value6;
    const float value8 = DAT_14379b5f8;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d4bc30);
    *reinterpret_cast<float*>(arg1 + 0x1c) = value8;
    return arg1;
}
}   // namespace f4m_140f63e90

// @f4 0x140f63ed0
// PlayerControllerXSmoothedChannel<Actor,float>::~PlayerControllerXSmoothedChannel<Actor,float>   actoranimationchannels.cpp:753
namespace f4m_140f63ee0 {
// Object whose vtable is installed here (src: RTTI ActorMovementDeltaSmoothedChannel<Actor,float>).
struct ActorMovementDeltaSmoothedChannel_Actor_float {
    const void* const* vtable;
};

// vtable of ActorMovementDeltaSmoothedChannel<Actor,float> (src: RTTI .?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
extern const void* const DAT_142d4bba0[];

// src: RTTI (constructor of ActorMovementDeltaSmoothedChannel<Actor,float> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructActorMovementDeltaSmoothedChannel_Actor_float_140f63ee0(ActorMovementDeltaSmoothedChannel_Actor_float* object)
{
    object->vtable = DAT_142d4bba0;
}
}   // namespace f4m_140f63ee0

// @f4 0x140f63f80
// PlayerControllerXRawChannel<Actor,float>::operator()   actoranimationchannels.cpp:784
namespace f4m_140f63f90 {
struct Type_1459da218;
struct Arg4;

struct Type_1459da218
{
	char pad00[0x54];
	float f54;
};

struct Arg4
{
	float f0;
};

extern Type_1459da218* DAT_1459da218;

Arg4* PlayerControllerXRawChannel_op_call(void*, void*, void*, void*, Arg4* apArg4)
{
	float v0 = DAT_1459da218->f54 * 100.0f;
	apArg4->f0 = v0;
	return apArg4;
}
}   // namespace f4m_140f63f90

// @f4 0x140f63fb0
// PlayerControllerYRawChannel<Actor,float>::operator()   actoranimationchannels.cpp:792
namespace f4m_140f63fc0 {
class Actor;
class BSFixedString;

struct NiPoint2
{
    float x;
    float y;
};

class PlayerControlsData
{
public:
    NiPoint2 moveInputVec;            // 00
    NiPoint2 lookInputVec;            // 08
    NiPoint2 lookInputVecNormalized;  // 10
};

class PlayerControls
{
public:
    uint8_t inputAndEventSinkBases[0x44];  // 00: BSInputEventReceiver, the event sinks, IMovementPlayerControls
    PlayerControlsData data;               // 44
};

extern PlayerControls* DAT_1459da218;  // PlayerControls singleton

// src: RTTI ".?AV?$PlayerControllerYRawChannel@VActor@@M@@"; operator() is the channel's value functor
template <class TOwner, class TValue>
class PlayerControllerYRawChannel
{
public:
    void operator()(BSFixedString& channelName, bool initial, TOwner& owner, TValue& value)
    {
        value = DAT_1459da218->data.lookInputVecNormalized.y * 100.0f;
    }
};

template class PlayerControllerYRawChannel<Actor, float>;
}   // namespace f4m_140f63fc0

// @f4 0x140f63fe0
// <lambda_d2ad92b6309f9854638061f8bdc8642a>::<lambda_d2ad92b6309f9854638061f8bdc8642a>   bsqueuedresourcecollection.h:216
namespace f4m_140f63ff0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_d2ad92b6_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140f63ff0

// @f4 0x140f63ff0
// <lambda_d2ad92b6309f9854638061f8bdc8642a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f64000 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d2ad92b6_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f64000

// @f4 0x140f64070
// <lambda_73380843453f6c667c288f124bca0f6a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f64080 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_73380843_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f64080

// @f4 0x140f64100
// <lambda_d682d955b77c9c74a2ffc5cbe631411f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f64110 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d682d955_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f64110

// @f4 0x140f64150
// <lambda_d682d955b77c9c74a2ffc5cbe631411f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f64160 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d682d955(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f64160

// @f4 0x140f641d0
// <lambda_9cc2ae15a98e4932ca73d521cf933c44>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f641e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_9cc2ae15_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f641e0

// @f4 0x140f641f0
// <lambda_9cc2ae15a98e4932ca73d521cf933c44>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f64200 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_9cc2ae15(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140f64200

// @f4 0x140f64260
// <lambda_779f9797fb974a618ed6172f8f4c6270>::operator()   aiprocess.h:1441
namespace f4m_140f64270 {
// src: modding community (TESForm_140f64270, formType at 0x1A)
struct TESForm_140f64270
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void BSTArray_Add(void* array, TESForm_140f64270* const& form);

struct FormTypeFilter_140f64270
{
    const uint8_t* formType;
    void** array;
};

uint32_t lambda_779f9797_op_call(const FormTypeFilter_140f64270* filter, TESForm_140f64270* const& form)
{
    if (form->formType == *filter->formType)
    {
        BSTArray_Add(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_140f64270

// @f4 0x140f642a0
// <lambda_302b879fa4b9b2bcff17cbddd679664c>::operator()   aiprocess.h:1453
namespace f4m_140f642b0 {
void BSTArray_Add_2(void* apArg1);

int lambda_302b879f_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140f642b0

// @f4 0x140f642e0
// <lambda_4b2399ff8bdf50e4a600fc7d640e9f44>::operator()   aiprocess.h:1441
namespace f4m_140f642f0 {
struct Form_140f642f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f642f0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140f642f0** form);

struct Functor_140f642f0
{
    const uint8_t* formType;
    Collector_140f642f0** collector;

    uint32_t operator()(Form_140f642f0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_4b2399ff_op_call(Functor_140f642f0* self, Form_140f642f0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f642f0

// @f4 0x140f64310
// BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment,BSTObjectArenaScrapAlloc,16>::BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment,BSTObjectArenaScrapAlloc,1   bstobjectarena.h:145
namespace f4m_140f64320 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140f64320

// @f4 0x140f64480
// ActorMovementDeltaSmoothedChannel<Actor,float>::`scalar deleting destructor'
namespace f4m_140f64490 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

template <class T0, class T1> class ActorMovementDeltaSmoothedChannel;

// src: RTTI (.?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
template <>
class ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorMovementDeltaSmoothedChannel() {}
};

// src: RTTI (slot 0 of ActorMovementDeltaSmoothedChannel<Actor, float>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActorMovementDeltaSmoothedChannel<Actor, float>* object, unsigned int flags)
{
    object->ActorMovementDeltaSmoothedChannel<Actor, float>::~ActorMovementDeltaSmoothedChannel();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f64490

// @f4 0x140f644d0
// ActorSpeedSmoothedChannel<Actor,float>::`scalar deleting destructor'
namespace f4m_140f644e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

template <class T0, class T1> class ActorMovementDeltaSmoothedChannel;

template <class T0, class T1> class ActorSpeedSmoothedChannel;

// src: RTTI (.?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
template <>
class ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorMovementDeltaSmoothedChannel() {}
};

// src: RTTI (.?AV?$ActorSpeedSmoothedChannel@VActor@@M@@)
template <>
class ActorSpeedSmoothedChannel<Actor, float> : public ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorSpeedSmoothedChannel() {}
};

// src: RTTI (slot 0 of ActorSpeedSmoothedChannel<Actor, float>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActorSpeedSmoothedChannel<Actor, float>* object, unsigned int flags)
{
    object->ActorSpeedSmoothedChannel<Actor, float>::~ActorSpeedSmoothedChannel();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f644e0

// @f4 0x140f64520
// ActorTurnDeltaSmoothedChannel<Actor,float>::`scalar deleting destructor'
namespace f4m_140f64530 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

template <class T0, class T1> class ActorMovementDeltaSmoothedChannel;

template <class T0, class T1> class ActorTurnDeltaSmoothedChannel;

// src: RTTI (.?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
template <>
class ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorMovementDeltaSmoothedChannel() {}
};

// src: RTTI (.?AV?$ActorTurnDeltaSmoothedChannel@VActor@@M@@)
template <>
class ActorTurnDeltaSmoothedChannel<Actor, float> : public ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorTurnDeltaSmoothedChannel() {}
};

// src: RTTI (slot 0 of ActorTurnDeltaSmoothedChannel<Actor, float>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActorTurnDeltaSmoothedChannel<Actor, float>* object, unsigned int flags)
{
    object->ActorTurnDeltaSmoothedChannel<Actor, float>::~ActorTurnDeltaSmoothedChannel();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f64530

// @f4 0x140f64570
// PlayerControllerXSmoothedChannel<Actor,float>::`scalar deleting destructor'
namespace f4m_140f64580 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

template <class T0, class T1> class ActorMovementDeltaSmoothedChannel;

template <class T0, class T1> class PlayerControllerXSmoothedChannel;

// src: RTTI (.?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
template <>
class ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorMovementDeltaSmoothedChannel() {}
};

// src: RTTI (.?AV?$PlayerControllerXSmoothedChannel@VActor@@M@@)
template <>
class PlayerControllerXSmoothedChannel<Actor, float> : public ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~PlayerControllerXSmoothedChannel() {}
};

// src: RTTI (slot 0 of PlayerControllerXSmoothedChannel<Actor, float>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerControllerXSmoothedChannel<Actor, float>* object, unsigned int flags)
{
    object->PlayerControllerXSmoothedChannel<Actor, float>::~PlayerControllerXSmoothedChannel();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f64580

// @f4 0x140f645c0
// PlayerControllerYSmoothedChannel<Actor,float>::`scalar deleting destructor'
namespace f4m_140f645d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

template <class T0, class T1> class ActorMovementDeltaSmoothedChannel;

template <class T0, class T1> class PlayerControllerYSmoothedChannel;

// src: RTTI (.?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
template <>
class ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorMovementDeltaSmoothedChannel() {}
};

// src: RTTI (.?AV?$PlayerControllerYSmoothedChannel@VActor@@M@@)
template <>
class PlayerControllerYSmoothedChannel<Actor, float> : public ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~PlayerControllerYSmoothedChannel() {}
};

// src: RTTI (slot 0 of PlayerControllerYSmoothedChannel<Actor, float>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerControllerYSmoothedChannel<Actor, float>* object, unsigned int flags)
{
    object->PlayerControllerYSmoothedChannel<Actor, float>::~PlayerControllerYSmoothedChannel();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f645d0

// @f4 0x140f64610
// PlayerFirstSpeedSmoothedChannel<Actor,float>::`scalar deleting destructor'
namespace f4m_140f64620 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

template <class T0, class T1> class ActorMovementDeltaSmoothedChannel;

template <class T0, class T1> class PlayerFirstSpeedSmoothedChannel;

// src: RTTI (.?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
template <>
class ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorMovementDeltaSmoothedChannel() {}
};

// src: RTTI (.?AV?$PlayerFirstSpeedSmoothedChannel@VActor@@M@@)
template <>
class PlayerFirstSpeedSmoothedChannel<Actor, float> : public ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~PlayerFirstSpeedSmoothedChannel() {}
};

// src: RTTI (slot 0 of PlayerFirstSpeedSmoothedChannel<Actor, float>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerFirstSpeedSmoothedChannel<Actor, float>* object, unsigned int flags)
{
    object->PlayerFirstSpeedSmoothedChannel<Actor, float>::~PlayerFirstSpeedSmoothedChannel();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f64620

// @f4 0x140f64660
// PlayerPitchDeltaSmoothedChannel<Actor,float>::`scalar deleting destructor'
namespace f4m_140f64670 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

template <class T0, class T1> class ActorMovementDeltaSmoothedChannel;

template <class T0, class T1> class PlayerPitchDeltaSmoothedChannel;

// src: RTTI (.?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
template <>
class ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorMovementDeltaSmoothedChannel() {}
};

// src: RTTI (.?AV?$PlayerPitchDeltaSmoothedChannel@VActor@@M@@)
template <>
class PlayerPitchDeltaSmoothedChannel<Actor, float> : public ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~PlayerPitchDeltaSmoothedChannel() {}
};

// src: RTTI (slot 0 of PlayerPitchDeltaSmoothedChannel<Actor, float>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerPitchDeltaSmoothedChannel<Actor, float>* object, unsigned int flags)
{
    object->PlayerPitchDeltaSmoothedChannel<Actor, float>::~PlayerPitchDeltaSmoothedChannel();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f64670

// @f4 0x142ab2a80
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab2a90 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142ab2a90

// @f4 0x142ab2ab0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab2ac0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab2ac0

// @f4 0x142ab2ac0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab2ad0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab2ad0

// @f4 0x142ab2ad0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab2ae0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab2ae0

// @f4 0x142ab2ae0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ab2af0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab2af0

// @f4 0x142ab2af0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab2b00 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ab2b00

// @f4 0x142ab2b00
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab2b10 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab2b10

// @f4 0x142ab2b20
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab2b30 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab2b30

// @f4 0x142ab2b40
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab2b50 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab2b50

// @f4 0x142ab2b50
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab2b60 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab2b60

// @f4 0x142ab2fd0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab2fe0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab2fe0

// @f4 0x142ab2ff0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ab3000 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ab3000

// @f4 0x142ab3080
// `anonymous namespace'::`dynamic initializer for 'fPlayerFirstSpeedDeltaSmoothedMaxAccelerationSC''   actoranimationchannels.cpp:41
namespace f4m_142ab3090 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_14379b620;
void DestroyINISetting_fPlayerFirstSpeedDeltaSmoothedMaxAcceleration_Animation();
int atexit_f(void (*apFunc)());

// src: STRING "fPlayerFirstSpeedDeltaSmoothedMaxAcceleration:Animation"
void InitINISetting_fPlayerFirstSpeedDeltaSmoothedMaxAcceleration_Animation()
{
    INISettingCollection::Register(&DAT_14379b620, 10.0f);
    atexit_f(DestroyINISetting_fPlayerFirstSpeedDeltaSmoothedMaxAcceleration_Animation);
}
}   // namespace f4m_142ab3090

// @f4 0x142ab31d0
// `anonymous namespace'::`dynamic initializer for 'fRotationSpeedDeltaSmoothedMaxAccelerationSC''   actoranimationchannels.cpp:38
namespace f4m_142ab31e0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_14379b5d8;
void DestroyINISetting_fRotationSpeedDeltaSmoothedMaxAcceleration_Animation();
int atexit_f(void (*apFunc)());

// src: STRING "fRotationSpeedDeltaSmoothedMaxAcceleration:Animation"
void InitINISetting_fRotationSpeedDeltaSmoothedMaxAcceleration_Animation()
{
    INISettingCollection::Register(&DAT_14379b5d8, 5.0f);
    atexit_f(DestroyINISetting_fRotationSpeedDeltaSmoothedMaxAcceleration_Animation);
}
}   // namespace f4m_142ab31e0

// @f4 0x142ab32b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab32c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab32c0

// @f4 0x142ab32d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab32e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab32e0

// @f4 0x142ab32f0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab3300 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad49c4;
extern float DAT_145ad49c8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad49c4 = fBS2HkScaleSC_f;
    DAT_145ad49c8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab3300

// @f4 0x142ab3320
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab3330 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad49b4;
extern float DAT_145ad49b8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad49b4 = fHk2BSScaleSC;
    DAT_145ad49b8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab3330

// @f4 0x142be6e30
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be6e40 {
struct HandleObject
{
    virtual ~HandleObject();
    virtual void DeleteThis();

    long countAndFlags;
};

struct HandleSlot
{
    HandleObject* object;
    uint32_t generation;

    void Release()
    {
        HandleObject* reference = object;
        if (reference && (_InterlockedDecrement(&reference->countAndFlags) & 0x3ff) == 0)
        {
            reference->DeleteThis();
        }
    }
};

const int32_t handleSlotCount = 1 << 21;
extern HandleSlot DAT_1438cd038[handleSlotCount];

void destroy_HandleEntries()
{
    int32_t index = handleSlotCount - 1;
    HandleSlot* slot = DAT_1438cd038 + handleSlotCount;
    for (; index >= 0; --index)
    {
        --slot;
        slot->Release();
    }
}
}   // namespace f4m_142be6e40

// @f4 0x142be6e90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be6ea0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be6ea0

// @f4 0x142be6ea0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be6eb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be6eb0

// @f4 0x142be6eb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142be6ec0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be6ec0

// @f4 0x142be6ec0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be6ed0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142be6ed0

// @f4 0x142be6ed0
// `anonymous namespace'::`dynamic atexit destructor for 'fControllerIronSightMultSC''
namespace f4m_142be6ee0 {
struct INISetting
{
    const void* vtable;
};

struct INISettingCollection
{
    virtual void Destroy();
    virtual void Register(INISetting* setting);
    virtual void Unregister(INISetting* setting);
};

extern const void* DAT_142c4a930[];
extern INISetting DAT_14379b6e0;
extern INISettingCollection* SettingT_pCollection;

void SettingT_InitCollection();
void Setting_dtor(INISetting* setting);

void destroy_fControllerIronSightMultSC()
{
    DAT_14379b6e0.vtable = DAT_142c4a930;
    SettingT_InitCollection();
    SettingT_pCollection->Unregister(&DAT_14379b6e0);
    Setting_dtor(&DAT_14379b6e0);
}
}   // namespace f4m_142be6ee0

// @f4 0x142be6f10
// `anonymous namespace'::`dynamic atexit destructor for 'fControllerXMaxSC''
namespace f4m_142be6f20 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_14379b680;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fControllerXMax:Animation" (the key of the setting at DAT_14379b680)
void DestroyINISetting_fControllerXMax_Animation()
{
	DAT_14379b680 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_14379b680));
	Setting_dtor(&DAT_14379b680);
}
}   // namespace f4m_142be6f20

// @f4 0x142be6f50
// `anonymous namespace'::`dynamic atexit destructor for 'fControllerXOffsetSC''
namespace f4m_142be6f60 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_14379b6f8;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fControllerXOffset:Animation" (the key of the setting at DAT_14379b6f8)
void DestroyINISetting_fControllerXOffset_Animation()
{
	DAT_14379b6f8 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_14379b6f8));
	Setting_dtor(&DAT_14379b6f8);
}
}   // namespace f4m_142be6f60

// @f4 0x142be6f90
// `anonymous namespace'::`dynamic atexit destructor for 'fControllerXSpeedSC''
namespace f4m_142be6fa0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_14379b6b0;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fControllerXSpeed:Animation" (the key of the setting at DAT_14379b6b0)
void DestroyINISetting_fControllerXSpeed_Animation()
{
	DAT_14379b6b0 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_14379b6b0));
	Setting_dtor(&DAT_14379b6b0);
}
}   // namespace f4m_142be6fa0

// @f4 0x142be6fd0
// `anonymous namespace'::`dynamic atexit destructor for 'fControllerYMaxSC''
namespace f4m_142be6fe0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_14379b698;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fControllerYMax:Animation" (the key of the setting at DAT_14379b698)
void DestroyINISetting_fControllerYMax_Animation()
{
	DAT_14379b698 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_14379b698));
	Setting_dtor(&DAT_14379b698);
}
}   // namespace f4m_142be6fe0

// @f4 0x142be7010
// `anonymous namespace'::`dynamic atexit destructor for 'fControllerYOffsetSC''
namespace f4m_142be7020 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_14379b710;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fControllerYOffset:Animation" (the key of the setting at DAT_14379b710)
void DestroyINISetting_fControllerYOffset_Animation()
{
	DAT_14379b710 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_14379b710));
	Setting_dtor(&DAT_14379b710);
}
}   // namespace f4m_142be7020

// @f4 0x142be7050
// `anonymous namespace'::`dynamic atexit destructor for 'fControllerYSpeedSC''
namespace f4m_142be7060 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_14379b6c8;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fControllerYSpeed:Animation" (the key of the setting at DAT_14379b6c8)
void DestroyINISetting_fControllerYSpeed_Animation()
{
	DAT_14379b6c8 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_14379b6c8));
	Setting_dtor(&DAT_14379b6c8);
}
}   // namespace f4m_142be7060

// @f4 0x142be7090
// `anonymous namespace'::`dynamic atexit destructor for 'fDirectionDeadZoneS''
namespace f4m_142be70a0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_14379b5a8;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDirectionDeadZone" (the key of the setting at DAT_14379b5a8)
void DestroyINISetting_fDirectionDeadZone()
{
	DAT_14379b5a8 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_14379b5a8));
	Setting_dtor(&DAT_14379b5a8);
}
}   // namespace f4m_142be70a0

// @f4 0x142be70d0
// `anonymous namespace'::`dynamic atexit destructor for 'fDirectionSmoothedAccelerationSC''
namespace f4m_142be70e0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_14379b668;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDirectionSmoothedAcceleration:Animation" (the key of the setting at DAT_14379b668)
void DestroyINISetting_fDirectionSmoothedAcceleration_Animation()
{
	DAT_14379b668 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_14379b668));
	Setting_dtor(&DAT_14379b668);
}
}   // namespace f4m_142be70e0

// @f4 0x142be7110
// `anonymous namespace'::`dynamic atexit destructor for 'fDirectionSmoothedMaxSpeedSC''
namespace f4m_142be7120 {
// A static INI setting: only its vtable pointer is touched here.
struct Setting {
    const void* const* vtable;
};

// src: RTTI (the vtable stored in the singleton is INISettingCollection's)
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void AddSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern INISettingCollection* SettingT_pCollection;
extern Setting DAT_14379b650;
extern const void* DAT_142c4a930[];

// Destroys the static setting at exit: restores its SettingT<INISettingCollection> vtable, removes it from the
// INI setting collection and runs the base Setting destructor.
void destroy_fDirectionSmoothedMaxSpeedSC()
{
    DAT_14379b650.vtable = DAT_142c4a930;
    SettingT_InitCollection();
    SettingT_pCollection->RemoveSetting(&DAT_14379b650);
    Setting_dtor(&DAT_14379b650);
}
}   // namespace f4m_142be7120

// @f4 0x142be7150
// `anonymous namespace'::`dynamic atexit destructor for 'fPlayerFirstSpeedBlendOutTimeSC''
namespace f4m_142be7160 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_14379b638;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fPlayerFirstSpeedBlendOutTime:Animation" (the key of the setting at DAT_14379b638)
void DestroyINISetting_fPlayerFirstSpeedBlendOutTime_Animation()
{
	DAT_14379b638 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_14379b638));
	Setting_dtor(&DAT_14379b638);
}
}   // namespace f4m_142be7160

// @f4 0x142be7190
// `anonymous namespace'::`dynamic atexit destructor for 'fPlayerFirstSpeedDeltaSmoothedMaxAccelerationSC''
namespace f4m_142be71a0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_14379b620;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fPlayerFirstSpeedDeltaSmoothedMaxAcceleration:Animation" (the key of the setting at DAT_14379b620)
void DestroyINISetting_fPlayerFirstSpeedDeltaSmoothedMaxAcceleration_Animation()
{
	DAT_14379b620 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_14379b620));
	Setting_dtor(&DAT_14379b620);
}
}   // namespace f4m_142be71a0

// @f4 0x142be71d0
// `anonymous namespace'::`dynamic atexit destructor for 'fPlayerFirstSpeedDeltaSmoothedMaxSpeedSC''
namespace f4m_142be71e0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_14379b608;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fPlayerFirstSpeedDeltaSmoothedMaxSpeed:Animation" (the key of the setting at DAT_14379b608)
void DestroyINISetting_fPlayerFirstSpeedDeltaSmoothedMaxSpeed_Animation()
{
	DAT_14379b608 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_14379b608));
	Setting_dtor(&DAT_14379b608);
}
}   // namespace f4m_142be71e0

// @f4 0x142be7210
// `anonymous namespace'::`dynamic atexit destructor for 'fRotationSpeedBlendOutTimeSC''
namespace f4m_142be7220 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_14379b5f0;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fRotationSpeedBlendOutTime:Animation" (the key of the setting at DAT_14379b5f0)
void DestroyINISetting_fRotationSpeedBlendOutTime_Animation()
{
	DAT_14379b5f0 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_14379b5f0));
	Setting_dtor(&DAT_14379b5f0);
}
}   // namespace f4m_142be7220

// @f4 0x142be7250
// `anonymous namespace'::`dynamic atexit destructor for 'fRotationSpeedDeltaSmoothedMaxAccelerationSC''
namespace f4m_142be7260 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_14379b5d8;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fRotationSpeedDeltaSmoothedMaxAcceleration:Animation" (the key of the setting at DAT_14379b5d8)
void DestroyINISetting_fRotationSpeedDeltaSmoothedMaxAcceleration_Animation()
{
	DAT_14379b5d8 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_14379b5d8));
	Setting_dtor(&DAT_14379b5d8);
}
}   // namespace f4m_142be7260

// @f4 0x142be7290
// `anonymous namespace'::`dynamic atexit destructor for 'fRotationSpeedDeltaSmoothedMaxSpeedSC''
namespace f4m_142be72a0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_14379b5c0;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fRotationSpeedDeltaSmoothedMaxSpeed:Animation" (the key of the setting at DAT_14379b5c0)
void DestroyINISetting_fRotationSpeedDeltaSmoothedMaxSpeed_Animation()
{
	DAT_14379b5c0 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_14379b5c0));
	Setting_dtor(&DAT_14379b5c0);
}
}   // namespace f4m_142be72a0
