#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "Setting.h"
#include <atomic>
#include "BSTArray.h"

// @f4 0x140c84770
// <lambda_f5375c30379fee5690e2c52ecf036df0>::operator()   stimpakeffect.cpp:149
namespace f4m_140c84780 {
void ValueModifierEffect_ModifyActorValue(void* a, void* b, float value, void* extra);

struct Capture_140c84780
{
    void* first;       // 0x00
    void** second;     // 0x08
    float* value;       // 0x10
};

int lambda_f5375c30_op_call(Capture_140c84780* self, void* extra)
{
    ValueModifierEffect_ModifyActorValue(self->first, *self->second, *self->value, extra);
    return 1;
}
}   // namespace f4m_140c84780

// @f4 0x140c84a00
// <lambda_f958ac1b9a50e8ca60b992ac0668e1d6>::operator()   actorvalue.h:345
namespace f4m_140c84a10 {
uint64_t ValueModifierEffect_ModifyActorValue(uint64_t, uint64_t, float, uint64_t);

uint32_t lambda_f958ac1b_op_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1);
        if (!(value2 == 10)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x170);
            if (!(value3 != value2)) {
                const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x16c);
                if (!((static_cast<uint8_t>((value4 >> 1)) & 1) != 0)) {
                    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + 0x8);
                    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value5 + 0x10);
                    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value5);
                    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value6);
                    const float value10 = *reinterpret_cast<const float*>(value7);
                    const uint64_t callResult1 = ValueModifierEffect_ModifyActorValue(value8, value9, value10, arg2);
                    return 1;
                }
                return 1;
            }
            return 1;
        }
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x16c);
        if (!((static_cast<uint8_t>((value3 >> 1)) & 1) != 0)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0x8);
            const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value4 + 0x10);
            const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value4);
            const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value5);
            const float value9 = *reinterpret_cast<const float*>(value6);
            const uint64_t callResult1 = ValueModifierEffect_ModifyActorValue(value7, value8, value9, arg2);
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_140c84a10

// @f4 0x140c84a60
// ActorValue::ForEachActorValue<<lambda_f5375c30379fee5690e2c52ecf036df0> >   actorvalue.h:330
namespace f4m_140c84a70 {
// A forward iterator over an array.
template <class T>
class ArrayIterator {
public:
    explicit ArrayIterator(T* position) : position(position) {}
    bool operator!=(const ArrayIterator& other) const { return position != other.position; }
    ArrayIterator& operator++() { ++position; return *this; }
    T& operator*() const { return *position; }

    T* position;
};

template <class T>
struct PointerArray {
    T** data;
    uint64_t unk08;
    uint32_t size;

    ArrayIterator<T*> begin() { return ArrayIterator<T*>(!size ? 0 : data); }
    ArrayIterator<T*> end() { return ArrayIterator<T*>(!size ? 0 : data + size); }
};

struct CombatGroup {
    uint8_t unk00[0x16c];
    uint32_t groupFlags;
    int32_t type;

    bool IsInactive() const { return ((groupFlags >> 1) & 1) != 0; }
};

struct GroupSource {
    uint8_t unk00[0x438];
    PointerArray<CombatGroup> groups;
};

struct GroupManager {
    uint8_t unk00[0x998];
    PointerArray<CombatGroup> groups;
};

extern GroupManager* DAT_1458cf080;
GroupSource* BSTSingletonImplicit_QInstance();
void ValueModifierEffect_ModifyActorValue(void* target, void* source, float strength, CombatGroup* group);

// The arguments every visited group is updated with.
struct GroupUpdate {
    void* target;
    void** source;
    float* strength;
};

// Updates the groups of the given type (5: the source's own groups; 10: all active groups).
void ActorValue_ForEachActorValue(GroupUpdate* update, int32_t type) {
    if (type == 5) {
        PointerArray<CombatGroup>& groups = BSTSingletonImplicit_QInstance()->groups;
        for (ArrayIterator<CombatGroup*> it = groups.begin(), end = groups.end(); it != end; ++it) {
            if (*it) {
                ValueModifierEffect_ModifyActorValue(update->target, *update->source, *update->strength, *it);
            }
        }
    } else {
        PointerArray<CombatGroup>& groups = DAT_1458cf080->groups;
        for (ArrayIterator<CombatGroup*> it = groups.begin(), end = groups.end(); it != end; ++it) {
            CombatGroup* group = *it;
            if (group && (type == 10 || group->type == type) && !group->IsInactive()) {
                ValueModifierEffect_ModifyActorValue(update->target, *update->source, *update->strength, group);
            }
        }
    }
}
}   // namespace f4m_140c84a70

// @f4 0x140c84b60
// TESDataHandler::ForEachFormOfType<<lambda_f958ac1b9a50e8ca60b992ac0668e1d6> >   tesdatahandler.h:413
namespace f4m_140c84b70 {
// TESDataHandler::ForEachFormOfType<<lambda_f958ac1b9a50e8ca60b992ac0668e1d6> >
// src: PC_PDB_2019 0x140c84b70
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }
enum ENUM_FORM_ID { kNONE = 0 };

class Actor;
class ActorValueInfo
{
public:
    char pad[0x16c];
    unsigned int uiFlags;   // +0x16c
    int iType;              // +0x170
    bool IsFlag1() const { return (uiFlags >> 1) & 1; }
};
class TESForm;

class ValueModifierEffect
{
public:
    virtual ~ValueModifierEffect();
protected:
    virtual void ModifyActorValue(Actor* apTarget, float afValue, const ActorValueInfo* apInfo);
    friend struct Lambda_140c84b70;
};

// outer lambda captures [this, &pTarget, &fValue]
struct OuterLambda_140c84b70
{
    ValueModifierEffect* pThis;
    Actor*& rpTarget;
    float& rfValue;
};

// inner lambda captures [&iType, &outer]
struct Lambda_140c84b70
{
    const int& riType;
    const OuterLambda_140c84b70& rOuter;
    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        ActorValueInfo* pInfo = (ActorValueInfo*)apForm;
        if (pInfo)
        {
            int iType = riType;
            if ((iType == 10 || pInfo->iType == iType) && !pInfo->IsFlag1())
                rOuter.pThis->ValueModifierEffect::ModifyActorValue(rOuter.rpTarget, rOuter.rfValue, pInfo);
        }
        return BSContainer::kContinue;
    }
};

struct FormArray_140c84b70
{
    TESForm** pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    TESForm** begin() { return uiSize == 0 ? NULL : pData; }
    TESForm** end() { return uiSize == 0 ? NULL : pData + uiSize; }
};

class TESDataHandler
{
public:
    char pad[0x68];
    FormArray_140c84b70 formArrays[200]; // +0x68

    void TESDataHandler_ForEachFormOfType(ENUM_FORM_ID aeType, const Lambda_140c84b70& arFunc);
};

void TESDataHandler::TESDataHandler_ForEachFormOfType(ENUM_FORM_ID aeType, const Lambda_140c84b70& arFunc)
{
    FormArray_140c84b70& kArray = formArrays[aeType];
    for (TESForm** it = kArray.begin(), **last = kArray.end(); it != last; ++it)
    {
        if (arFunc(*it) == BSContainer::kStop)
            break;
    }
}
}   // namespace f4m_140c84b70

// @f4 0x140c84c00
// StimpakEffect::StimpakEffect   stimpakeffect.cpp:80
namespace f4m_140c84c10 {
struct Object;
struct Result1;

struct Object
{
	void** pVtable;
	char pad08[0x90];
	unsigned __int64 u98;
	char pada0[0x18];
	unsigned char ub8;
};

struct Result1
{
	char pad00[0xd8];
	unsigned __int64 ud8;
};

extern void* DAT_142d328a8[];
void DualValueModifierEffect_ctor();
Result1* BSTSingletonImplicit_QInstance();

Object* StimpakEffect_ctor(Object* apThis)
{
	DualValueModifierEffect_ctor();
	apThis->pVtable = DAT_142d328a8;
	apThis->ub8 = 0;
	Result1* r1 = BSTSingletonImplicit_QInstance();
	apThis->u98 = r1->ud8;
	return apThis;
}
}   // namespace f4m_140c84c10

// @f4 0x140c84c50
// StimpakEffect::`scalar deleting destructor'
namespace f4m_140c84c60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class StimpakEffect;

void ActiveEffect_dtor(StimpakEffect* object);  // StimpakEffect's destructor

// src: RTTI (slot 0 of StimpakEffect's vtable, .?AVStimpakEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(StimpakEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c84c60

// @f4 0x140c84cc0
// StimpakEffect::GetAdditionalActorValue   stimpakeffect.cpp:48
namespace f4m_140c84cd0 {
extern const uint64_t* BSTSingletonImplicit_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlotD8() {
    return BSTSingletonImplicit_QInstance()[27];
}
}   // namespace f4m_140c84cd0

// @f4 0x140c84ce0
// StimpakEffect::Instantiate   stimpakeffect.cpp:39
namespace f4m_140c84cf0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_140c84cf0
{
    explicit ScopedMemoryContext_140c84cf0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140c84cf0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Globals_140c84cf0
{
    char pad[0xd8];
    void* value;        // 0xd8
};

Globals_140c84cf0* BSTSingletonImplicit_QInstance() throw();

class ActiveEffect_FUN_140c5ca40
{
public:
    ActiveEffect_FUN_140c5ca40(void* a, void* b, void* c) throw();
    virtual ~ActiveEffect_FUN_140c5ca40();
    char pad[0x98 - 8];
    void* value;        // 0x98
    char pad2[0x18];
    bool flag;          // 0xb8
    char pad3[7];
};

class StimpakEffect : public ActiveEffect_FUN_140c5ca40
{
public:
    StimpakEffect(void* a, void* b, void* c) throw() : ActiveEffect_FUN_140c5ca40(a, b, c)
    {
        flag = false;
        value = BSTSingletonImplicit_QInstance()->value;
    }
    virtual ~StimpakEffect();
};

StimpakEffect* StimpakEffect_Instantiate(void* a, void* b, void* c)
{
    ScopedMemoryContext_140c84cf0 memoryContext(0x5c);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0xc0, 0, false);
    StimpakEffect* effect = memory ? new (memory) StimpakEffect(a, b, c) : 0;
    return effect;
}
}   // namespace f4m_140c84cf0

// @f4 0x140c84e10
// StimpakEffect::ModifyActorValue   stimpakeffect.cpp:136
namespace f4m_140c84e20 {
// addr: 0x140c84e20
// src: PC_PDB_2019 0x140c84e20
// src: public symbol name, PC_PDB_2019 0x140c84e20

class Actor;
class ActorValueInfo;

struct ActorValueInfoArray_140c84e20
{
    const ActorValueInfo** data;     // 0x00
    uint32_t capacity;                         // 0x08
    uint32_t pad0c;
    uint32_t size;                             // 0x10

    const ActorValueInfo** begin() { return size == 0 ? 0 : data; }
    const ActorValueInfo** end() { return size == 0 ? 0 : data + size; }
};

struct SingletonTag_140c84e20
{
};

template <class T>
class BSTSingletonImplicit : public SingletonTag_140c84e20
{
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    char pad000[0xd8];
    const ActorValueInfo* pHealth;            // 0xd8
    char pad0e0[0x438 - 0xe0];
    ActorValueInfoArray_140c84e20 SecondaryValues;      // 0x438
};

class ActiveEffect_140c84e20
{
public:
    virtual ~ActiveEffect_140c84e20();
    virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08();
    virtual void V09(); virtual void V10(); virtual void V11(); virtual void V12();
    virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16();
    virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20();
    virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28();
    virtual void V29(); virtual void V30(); virtual void V31(); virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual float GetSecondaryMagnitude();      // slot 35

    char pad08[0x90];
    const ActorValueInfo* pWhichActorValue;   // 0x98
    char pad0a0[0xb8 - 0xa0];
};

class ValueModifierEffect : public ActiveEffect_140c84e20
{
protected:
    virtual void ModifyActorValue(Actor* apActor, float afModifier, const ActorValueInfo* apOverrideActorValue);   // slot 33
};

class DualValueModifierEffect : public ValueModifierEffect
{
protected:
    virtual void ModifyActorValue(Actor* apActor, float afModifier, const ActorValueInfo* apOverrideActorValue);
};

class StimpakEffect_140c84e20 : public DualValueModifierEffect
{
public:
    bool EssentialTeammate;                     // 0xb8
    friend struct ApplySecondary_140c84e20;
    void StimpakEffect_ModifyActorValue(Actor* apActor, float afModifier, const ActorValueInfo* apOverrideActorValue);
};

// Applies the secondary magnitude to one value through the base effect.
struct ApplySecondary_140c84e20
{
    StimpakEffect_140c84e20* pEffect;
    Actor*& rActor;
    float& rMagnitude;
    ApplySecondary_140c84e20(StimpakEffect_140c84e20* e, Actor*& a, float& m) : pEffect(e), rActor(a), rMagnitude(m) {}
    void operator()(const ActorValueInfo* av) const { pEffect->ValueModifierEffect::ModifyActorValue(rActor, rMagnitude, av); }
};

template <class F>
inline void ForEachValue_140c84e20(ActorValueInfoArray_140c84e20& values, F f)
{
    const ActorValueInfo** it = values.begin();
    const ActorValueInfo** last = values.end();
    for (; it != last; ++it)
    {
        if (*it)
            f(*it);
    }
}

// StimpakEffect::ModifyActorValue
void StimpakEffect_140c84e20::StimpakEffect_ModifyActorValue(Actor* apActor, float afModifier, const ActorValueInfo* apOverrideActorValue)
{
    if (!apActor)
        return;
    if (EssentialTeammate)
        return;
    if (pWhichActorValue == BSTSingletonImplicit<ActorValue>::QInstance().pHealth)
    {
        ValueModifierEffect::ModifyActorValue(apActor, afModifier, 0);
        float fsecondaryMagnitude = GetSecondaryMagnitude() * afModifier;
        ForEachValue_140c84e20(BSTSingletonImplicit<ActorValue>::QInstance().SecondaryValues, ApplySecondary_140c84e20(this, apActor, fsecondaryMagnitude));
    }
    else
    {
        DualValueModifierEffect::ModifyActorValue(apActor, afModifier, 0);
    }
}
}   // namespace f4m_140c84e20

// @f4 0x140c84f00
// StimpakEffect::SaveGame   stimpakeffect.cpp:58
namespace f4m_140c84f10 {
extern "C" void DualValueModifierEffect_SaveGame(void* self);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Cls_140c84f10 {
    uint8_t unk00[0xb8];
    uint8_t b0b8;
};

struct Vec_140c84f10 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void StimpakEffect_SaveGame(Cls_140c84f10* self, Vec_140c84f10* vec)
{
    DualValueModifierEffect_SaveGame(self);
    uint8_t value = self->b0b8;
    uint32_t newSize = vec->size + 1;
    if (newSize > vec->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(vec, newSize);
    }
    vec->data[vec->size] = value;
    vec->size = newSize;
}
}   // namespace f4m_140c84f10

// @f4 0x142a98b00
// `dynamic initializer for 'StimpakEffect::stimpakRegistrar''   stimpakeffect.cpp:159
namespace f4m_142a98b10 {
extern unsigned char StimpakEffect_stimpakRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void StimpakEffect_Instantiate();
void ValueModifierEffect_CheckTarget();

void init_stimpakRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(StimpakEffect_stimpakRegistrar, 31, StimpakEffect_Instantiate, 0, ValueModifierEffect_CheckTarget);
}
}   // namespace f4m_142a98b10
