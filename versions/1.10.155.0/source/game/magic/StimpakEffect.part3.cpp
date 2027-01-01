#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "Setting.h"
#include <atomic>
#include "BSTArray.h"

// @f4 0x140c846b0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c846c0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c846c0

// @f4 0x140c84700
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c84710 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c84710 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c84710 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c84710* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c84710* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140c84710** item)
{
    EntryManager140c84710* manager = DAT_1458cd0a0;
    Entry140c84710* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c84710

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

// @f4 0x140c847b0
// <lambda_7a3db82102827f3eff88d24fdccd7a9c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c847c0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_7a3db821_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c847c0

// @f4 0x140c84830
// <lambda_bdd7ab898d86b82c9e0ed06386c27fc4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c84840 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_bdd7ab89_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c84840

// @f4 0x140c848c0
// <lambda_0dfa0d65b605d95677c71290676ac7bd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c848d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_0dfa0d65_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c848d0

// @f4 0x140c848e0
// <lambda_0dfa0d65b605d95677c71290676ac7bd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c848f0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_0dfa0d65(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c848f0

// @f4 0x140c84930
// <lambda_4b888849fbac4c783be744dd69ea9cf2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c84940 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b888849_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c84940

// @f4 0x140c84980
// <lambda_4b888849fbac4c783be744dd69ea9cf2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c84990 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b888849(ManagedObject* const& object)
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
}   // namespace f4m_140c84990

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

// @f4 0x140c84cb0
// StimpakEffect::Finish   stimpakeffect.cpp:125
namespace f4m_140c84cc0 {
// Reasoned: runs the update only while the flag at 0xb8 is clear.
struct FUN_140c84cc0_Object
{
    void ValueModifierEffect_Finish();
    void StimpakEffect_Finish();

    uint8_t unk00[0xb8];
    bool    disabled; // 0xb8
};

void FUN_140c84cc0_Object::StimpakEffect_Finish()
{
    if (!disabled)
        ValueModifierEffect_Finish();
}
}   // namespace f4m_140c84cc0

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

// @f4 0x140c84dc0
// StimpakEffect::LoadGame   stimpakeffect.cpp:68
namespace f4m_140c84dd0 {
void DualValueModifierEffect_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(char*, char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void StimpakEffect_LoadGame(char* arg0, char* arg1)
{
    DualValueModifierEffect_LoadGame();
    char* value2 = *reinterpret_cast<char**>(arg1);
    uint8_t result3 = (*reinterpret_cast<uint8_t (***)(char*)>(arg1))[1](arg1);
    if (result3 >= 0x1D) {
        BGSLoadGameBuffer_LoadDataEndian(arg1, (arg0 + 0xB8), 1, 1);
    }
}
}   // namespace f4m_140c84dd0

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

// @f4 0x142a98a90
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a98aa0 {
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
}   // namespace f4m_142a98aa0

// @f4 0x142a98ac0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a98ad0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a98ad0

// @f4 0x142a98ad0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a98ae0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a98ae0

// @f4 0x142a98ae0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a98af0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a98af0

// @f4 0x142a98af0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a98b00 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a98b00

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

// @f4 0x142a98b30
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a98b40 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a98b40

// @f4 0x142a98b50
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a98b60 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a98b60

// @f4 0x142a98b70
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a98b80 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a98b80

// @f4 0x142a98b80
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a98b90 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a98b90

// @f4 0x142a98ba0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a98bb0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a98bb0

// @f4 0x142a98bc0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a98bd0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a98bd0

// @f4 0x142a98be0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a98bf0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a98bf0

// @f4 0x142a98c00
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a98c10 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6af04;
extern float DAT_145a6af08;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6af04 = fBS2HkScaleSC_f;
	DAT_145a6af08 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a98c10

// @f4 0x142a98c30
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a98c40 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6aef4;
extern float DAT_145a6aef8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6aef4 = fHk2BSScaleSC;
	DAT_145a6aef8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a98c40

// @f4 0x142bd6190
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd61a0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bd61a0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd61a0

// @f4 0x142bd61f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd6200 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd6200

// @f4 0x142bd6200
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd6210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd6210

// @f4 0x142bd6210
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd6220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd6220
