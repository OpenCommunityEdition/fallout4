#include "f4_common.h"
#include "BSExtraData.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <atomic>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1400599c0
// BGSMotorAction::Add   bgsmotoraction.cpp:418
namespace f4m_1400599c0 {
struct ExtraInitActions;
struct InitActionI;
struct FanMotor;
struct ActionTemp;

struct ExtraData
{
    uint8_t pad0[0x20];
    volatile uint8_t flags;
};

struct FanMotor
{
    void* volatile vtable;
    void* m8;
    FanMotor* m10;
    BSFixedString mTarget;
    hkVector4f mVelForce;
    uint8_t mOn;
};

struct FanMotorVTable
{
    void* vf0;
    void (__fastcall* vf1)(FanMotor*, TESObjectREFR*);
};

struct ActionTemp
{
    void* action;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_142c4ca58[];

ExtraInitActions* ExtraInitActions_GetOrCreate(TESObjectREFR&);
InitActionI* ExtraInitActions_Find(ExtraInitActions*, unsigned int);
void ExtraInitActions_Append(ExtraInitActions*, ActionTemp&);
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void BSFixedString_ctor(void*, void*);
void BSFixedString_op_assign(void*, void*);

static inline void Help_1(FanMotor*& action)
{
    (&action->vtable)[0] = DAT_142c4ca58;
    action->m10 = 0;
}

static inline void Help_2(const hkVector4f& arVelForce, FanMotor*& existing)
{
    FanMotor* linked = existing->m10;
    hkVector4f vel = arVelForce;
    (&existing->mVelForce)[0] = vel;
    if (linked)
        (&linked->mVelForce)[0] = vel;
}

int BGSMotorAction_Add(TESObjectREFR& arReference, const BSFixedString& arTarget, const hkVector4f& arVelForce, bool abOn)
{
    int ret_p2;

    ExtraInitActions* actions;
    FanMotor* action;
    actions = ExtraInitActions_GetOrCreate(arReference);
    InitActionI* found = ExtraInitActions_Find(actions, 1);

    if (!found)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        action = (FanMotor*)MemoryManager_Allocate(DAT_1438cc980, 0x40, 0, 0);
        if (action)
        {
            action->m8 = 0;
            Help_1(action);
            BSFixedString_ctor(&action->mTarget, (void*)(&arTarget));
            (&action->mVelForce)[0] = arVelForce;
            (&action->mOn)[0] = static_cast<uint8_t>(abOn);
        }
        else
        {
            action = 0;
        }
        ExtraData* extra = (ExtraData*)arReference.pLoadedData;
        uint8_t flag = 0;
        if (extra)
        {
            flag = extra->flags;
            flag = static_cast<uint8_t>(flag & 1);
        }
        if (flag) {
                ((FanMotorVTable*)((&action->vtable)[0]))->vf1(action, &arReference);
            }
        {
            ActionTemp temp;
            (&temp.action)[0] = action;
            ExtraInitActions_Append(actions, temp);
        }
        { ret_p2 = 0; goto exit_p2; }
    }
    FanMotor* existing = (FanMotor*)found;
    BSFixedString_op_assign(&existing->mTarget, (void*)(&arTarget));
    Help_2(arVelForce, existing);
    if ((&existing->mOn)[0] != static_cast<uint8_t>(abOn))
    {
        (&existing->mOn)[0] = static_cast<uint8_t>(abOn);
        if ((&existing->m10)[0])
            existing->m10->mOn = static_cast<uint8_t>(abOn);
    }
    ret_p2 = 4;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_1400599c0

// @f4 0x140059b10
// BGSMotorAction::Remove   bgsmotoraction.cpp:455
namespace f4m_140059b10 {
struct LockHolder;
struct Record;
struct Handle;
struct Owner;
struct DataList
{
    void* head;
};

struct LockedObject
{
    void* vtable;
    DataList list;
    void* unknown10;
    void* unknown18;
    uint8_t lock[0x20];
};

struct Owner
{
    uint8_t unknown00[0x100];
    LockedObject* target;
};

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
Record* BaseExtraList_GetExtraData(DataList* list, uint8_t type);
Handle* ExtraInitActions_Find(Record* record, uint32_t flags);
int32_t BGSMotorAction_FanMotor_Remove(Handle* handle, Owner* owner);
void ExtraInitActions_RemoveAction(Owner* owner, Handle* handle);

// Holds a lock for the length of a lookup; releases it only when it exists.
struct LockScope
{
    void* lock;

    void Enter(void* newLock)
    {
        lock = newLock;
        BSReadWriteLock_LockForRead(newLock);
    }
    void Leave()
    {
        if (lock)
        {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

int32_t BGSMotorAction_Remove(Owner* owner)
{
    LockedObject* target = owner->target;
    LockScope scope;
    scope.Enter(target->lock);
    Record* record = BaseExtraList_GetExtraData(&target->list, 0x16);
    scope.Leave();
    if (record)
    {
        Handle* handle = ExtraInitActions_Find(record, 1);
        if (handle)
        {
            int32_t result = BGSMotorAction_FanMotor_Remove(handle, owner);
            ExtraInitActions_RemoveAction(owner, handle);
            return result;
        }
    }
    return 5;
}
}   // namespace f4m_140059b10

// @f4 0x140059bb0
// BGSMotorAction::HasMotorAction   bgsmotoraction.cpp:478
namespace f4m_140059bb0 {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(uint8_t aeType) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

class ExtraDataList
{
public:
    uint64_t unk00;
    BaseExtraList baseExtraList;
    BSReadWriteLock lock;
};

class InitActionI;

class ExtraInitActions : public BSExtraData
{
public:
    InitActionI* Find(unsigned int aeType) const;
};

class TESObjectREFR
{
public:
    uint8_t unk000[0x100];
    ExtraDataList* spExtraList;
};

struct LockHolder
{
    BSReadWriteLock* pLock;
};

namespace BGSMotorAction
{
// src: PC_PDB_2019 0x140059bb0
// Whether the reference carries the motor action init data.
bool HasMotorAction(TESObjectREFR& arReference)
{
    ExtraDataList* pExtraList = arReference.spExtraList;
    LockHolder holder;
    holder.pLock = &pExtraList->lock;
    holder.pLock->LockForRead();
    BSExtraData* pExtraData = pExtraList->baseExtraList.GetExtraData(0x16);
    if (holder.pLock)
        holder.pLock->UnlockRead();
    if (pExtraData)
        return static_cast<ExtraInitActions*>(pExtraData)->Find(1) != 0;
    return false;
}
}  // namespace BGSMotorAction
}   // namespace f4m_140059bb0

// @f4 0x140059cb0
// BGSMotorAction::SetVelForce   bgsmotoraction.cpp:517
namespace f4m_140059cb0 {
void BSReadWriteLock_LockForRead(void* lock) throw(); // locks for reading
void BSReadWriteLock_UnlockRead(void* lock) throw(); // unlocks

// Holds a read lock for its scope.
struct ReadLocker_140059cb0
{
    ReadLocker_140059cb0(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLocker_140059cb0()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

    void* lock;
};

// src: reasoned (a node holding a 16-byte value, with an optional linked copy)
struct ValueNode_140059cb0
{
    uint8_t              unk00[0x10];
    ValueNode_140059cb0* linked; // 0x10
    uint64_t             unk18;
    __m128               value;  // 0x20
};

void*                BaseExtraList_GetExtraData(void* table, uint8_t type) throw();
ValueNode_140059cb0* ExtraInitActions_Find(void* object, uint32_t index) throw();

// src: reasoned
struct Data_140059cb0
{
    uint64_t unk00;
    uint8_t  table[0x18]; // 0x08
    uint8_t  lock[0x10];  // 0x20
};

// src: reasoned
struct Owner_140059cb0
{
    bool BGSMotorAction_SetVelForce(const __m128* value);

    uint8_t         unk000[0x100];
    Data_140059cb0* data; // 0x100
};

// Sets the value on the type-0x16 entry's first node (and its linked copy); false when there is none.
bool Owner_140059cb0::BGSMotorAction_SetVelForce(const __m128* value)
{
    Data_140059cb0* d = data;
    void* object;
    {
        ReadLocker_140059cb0 locker(d->lock);
        object = BaseExtraList_GetExtraData(d->table, 0x16);
    }
    if (object)
    {
        ValueNode_140059cb0* node = ExtraInitActions_Find(object, 1);
        if (node)
        {
            __m128 v = *value;
            node->value = v;
            if (node->linked)
                node->linked->value = v;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140059cb0

// @f4 0x140059d50
// BGSMotorAction::SetOn   bgsmotoraction.cpp:539
namespace f4m_140059d50 {
struct BSReadWriteLock
{
    void LockForRead() throw();
    void UnlockRead() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoReadLock_140059d50
{
    explicit BSAutoReadLock_140059d50(BSReadWriteLock* l) throw() : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock_140059d50() throw()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

class InitActionI
{
public:
    char pad00[0x10];
    InitActionI* linked;    // 0x10
    char pad18[0x18];
    bool enabled;           // 0x30
};

class ExtraInitActions : public BSExtraData
{
public:
    InitActionI* Find(uint32_t index) const throw();
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(uint8_t type) const throw();
};

class ExtraDataList
{
public:
    char pad00[8];
    BaseExtraList list;         // 0x08
    char pad09[0x17];
    BSReadWriteLock lock;       // 0x20
};

class TESObjectREFR
{
public:
    char pad00[0x100];
    ExtraDataList* extraList;   // 0x100
};

namespace BGSMotorAction
{
    // src: PC_PDB_2019 0x140059d50
    bool SetOn(TESObjectREFR& arReference, bool abOn);
}

bool BGSMotorAction::SetOn(TESObjectREFR& arReference, bool abOn)
{
    BSExtraData* extra;
    {
        ExtraDataList* extraList = arReference.extraList;
        BSAutoReadLock_140059d50 guard(&extraList->lock);
        extra = extraList->list.GetExtraData(0x16);
    }
    if (extra)
    {
        InitActionI* action = static_cast<ExtraInitActions*>(extra)->Find(1);
        if (action)
        {
            if (action->enabled != abOn)
            {
                InitActionI* linked = action->linked;
                action->enabled = abOn;
                if (linked)
                    linked->enabled = abOn;
            }
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140059d50

// @f4 0x140059e80
// <lambda_571b29cce525793f60236fb2e657d688>::operator()   extrainitactions.h:136
namespace f4m_140059e80 {
struct VT_140059e80 { char pad[8]; void (*fn1)(void*, void*); };
struct Obj_140059e80 { VT_140059e80* vt; };

bool lambda_571b29cc_op_call(void* a, Obj_140059e80* b)
{
    b->vt->fn1(b, *(void**)a);
    return true;
}
}   // namespace f4m_140059e80

// @f4 0x140059eb0
// <lambda_3d8b973192413179e5a45e56f686d5d5>::operator()   extrainitactions.h:139
namespace f4m_140059eb0 {
struct VT_140059eb0 { char pad[0x10]; void (*fn)(void*, void*); };
struct Obj_140059eb0 { VT_140059eb0* vt; };

bool lambda_3d8b9731_op_call(void* a, Obj_140059eb0* b)
{
    b->vt->fn(b, *(void**)a);
    return true;
}
}   // namespace f4m_140059eb0

// @f4 0x140059ee0
// <lambda_21e5af7234b6d5c03daf925837569167>::operator()   extrainitactions.h:150
namespace f4m_140059ee0 {
struct VT_140059ee0 { char pad[0x28]; void (*fn)(void*, void*); };
struct Obj_140059ee0 { VT_140059ee0* vt; };

bool lambda_21e5af72_op_call(void* a, Obj_140059ee0* b)
{
    b->vt->fn(b, *(void**)a);
    return true;
}
}   // namespace f4m_140059ee0

// @f4 0x140059f10
// <lambda_58efd480dcf4e5ac2de32b706979db51>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140059f10 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_58efd480_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140059f10

// @f4 0x140059f90
// <lambda_c9bc311e96cb03bdf990b362f81133a3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140059f90 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_c9bc311e_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140059f90

// @f4 0x14005a020
// <lambda_0c283921fe23ebb0abd1762c79a17239>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14005a020 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0c283921_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14005a020

// @f4 0x14005a070
// <lambda_0c283921fe23ebb0abd1762c79a17239>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14005a070 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0c283921(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14005a070

// @f4 0x14005a0f0
// <lambda_5d2e33e9e77c5f72d9f9f1bdd69d706a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14005a0f0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_5d2e33e9_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14005a0f0

// @f4 0x14005a110
// <lambda_5d2e33e9e77c5f72d9f9f1bdd69d706a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14005a110 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_5d2e33e9(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14005a110

// @f4 0x14005a160
// AutoRegisterCreator<BGSMotorAction::FanMotor,BSTCreateFactoryManager<unsigned int,InitActionI,16> >::AutoRegisterCreator<BGSMotorAction::FanMotor,BSTCreateFactoryManager<unsigned int,InitActionI,16> >   bstcreatefactory.h:124
namespace f4m_14005a160 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSMotorAction::FanMotor, InitActionI>, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
extern const void* const DAT_142c4cab8;
// vtable of AutoRegisterCreator<BGSMotorAction::FanMotor, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
extern const void* const DAT_142c4cad8;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSMotorAction::FanMotor, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the InitActionI
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSMotorActionFanMotor(const void** creator, const unsigned int& key)
{
    *creator = &DAT_142c4cab8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    *creator = &DAT_142c4cad8;
    return creator;
}
}   // namespace f4m_14005a160

// @f4 0x14005a1b0
// AutoRegisterFactory<BSTDerivedCreator<BGSMotorAction::FanMotor,InitActionI>,BSTCreateFactoryManager<unsigned int,InitActionI,16> >::AutoRegisterFactory<BSTDerivedCreator<BGSMotorAction::FanMotor,InitA   bstfactory.h:205
namespace f4m_14005a1b0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSMotorAction::FanMotor, InitActionI>, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
extern const void* const DAT_142c4cab8;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSMotorAction::FanMotor, InitActionI>, BSTCreateFactoryManager<unsigned int, InitActionI, 16>>
// (constructor): registers the creator under its key with the InitActionI factory manager.
const void** AutoRegisterFactory_BGSMotorActionFanMotor(const void** creator, const unsigned int& key)
{
    *creator = &DAT_142c4cab8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_14005a1b0

// @f4 0x14005a2b0
// BGSMotorAction::FanMotor::FanMotor   bgsmotoraction.cpp:167
namespace f4m_14005a2b0 {
// FanMotor vtable.  src: RTTI (??_7FanMotor@BGSMotorAction@@6B@)
extern "C" char DAT_142c4ca58[];

// The initial 16-byte vector.  src: literal data
extern "C" __m128 DAT_142c4cb10;

// The BSFixedString default constructor.  src: traced callee
extern "C" void BSFixedString_ctor_2(void* pString);

// The fan-motor action.  src: RTTI (FanMotor@BGSMotorAction)
struct FanMotor {
    void* m_pVTable;       // +0x00
    void* m_pField08;      // +0x08
    void* m_pField10;      // +0x10
    uint64_t m_string18;   // +0x18
    __m128 m_vField20;     // +0x20
    uint8_t m_ucField30;   // +0x30
};

// Constructs the fan-motor action.  src: RTTI (FanMotor@BGSMotorAction)
FanMotor* BGSMotorAction_FanMotor_ctor(FanMotor* self)
{
    void** pVTable = &self->m_pVTable;
    self->m_pField08 = 0;
    *pVTable = DAT_142c4ca58;
    self->m_pField10 = 0;

    BSFixedString_ctor_2(&self->m_string18);

    __m128* pVector = &self->m_vField20;
    *pVector = DAT_142c4cb10;
    self->m_ucField30 = 0;
    return self;
}
}   // namespace f4m_14005a2b0

// @f4 0x14005a390
// hkRefPtr<BGSMotorAction::Action>::~hkRefPtr<BGSMotorAction::Action>   hkrefptr.inl:61
namespace f4m_14005a390 {
class hkClass;

class hkReferencedObject14005a390 {
public:
    virtual ~hkReferencedObject14005a390();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields14005a390 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields14005a390 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_14005a390(hkReferencedObject14005a390*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject14005a390* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_14005a390

// @f4 0x14005a400
// BGSMotorAction::FanMotor::~FanMotor
namespace f4m_14005a400 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
namespace BGSMotorAction
{
struct FanMotor;
struct Object2_14005a400;

struct FanMotor
{
    ~FanMotor();
    void* m0; // +0x0
    Object2_14005a400* m8; // +0x8
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object2_14005a400
{
    virtual void vf0(int);
};


extern unsigned char DAT_142c4c6a8[];
void* BSFixedString_dtor(void*);

struct HkReferencedObject_14005a400
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference_14005a400(void* p)
{
    HkReferencedObject_14005a400* o = (HkReferencedObject_14005a400*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

// src: PC_PDB_2019 0x14005a400
FanMotor::~FanMotor()
{
    BSFixedString_dtor(&this->m18);
    if (this->m10 != 0)
    {
        HkRemoveReference_14005a400(this->m10);
    }
    this->m10 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    (&this->m0)[0] = DAT_142c4c6a8;
    if (this->m8 != 0)
    {
        this->m8->vf0(1);
        return;
    }
}
}
}   // namespace f4m_14005a400

// @f4 0x14005a4c0
// BGSMotorAction::Action::operator new   bgsmotoraction.cpp:48
namespace f4m_14005a4c0 {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* (*__imp_TlsGetValue)(uint32_t index);

struct I { virtual void f1(uint32_t) = 0; virtual void f2(uint32_t) = 0; };

void BGSMotorAction_Action_op_new(uint64_t a)
{
    void* tls = __imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    I* p = *(I**)((char*)tls + 0x58);
    p->f2((uint32_t)a);
}
}   // namespace f4m_14005a4c0

// @f4 0x14005a4f0
// BGSMotorAction::Action::operator delete   bgsmotoraction.cpp:48
namespace f4m_14005a4f0 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_14005a4f0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls14005a4f0 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void BGSMotorAction_Action_op_delete(uint64_t a2);
};

void Cls14005a4f0::BGSMotorAction_Action_op_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget_14005a4f0* tgt = *(DispatchTarget_14005a4f0**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_14005a4f0

// @f4 0x14005a540
// hkReferencedObject::operator delete   hkreferencedobject.h:29
namespace f4m_14005a540 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_14005a540 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls14005a540 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hkReferencedObject_op_delete(uint64_t a2);
};

void Cls14005a540::hkReferencedObject_op_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget_14005a540* tgt = *(DispatchTarget_14005a540**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_14005a540

// @f4 0x14005a590
// hknpAction::operator delete   hknpaction.h:33
namespace f4m_14005a590 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_14005a590 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls14005a590 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpAction_op_delete(uint64_t a2);
};

void Cls14005a590::hknpAction_op_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget_14005a590* tgt = *(DispatchTarget_14005a590**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_14005a590

// @f4 0x14005a5e0
// hknpUnaryAction::operator delete   hknpaction.h:81
namespace f4m_14005a5e0 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_14005a5e0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls14005a5e0 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpUnaryAction_op_delete(uint64_t a2);
};

void Cls14005a5e0::hknpUnaryAction_op_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget_14005a5e0* tgt = *(DispatchTarget_14005a5e0**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_14005a5e0

// @f4 0x14005a630
// hkRefPtr<BGSMotorAction::Action>::operator=   hkrefptr.inl:109
namespace f4m_14005a630 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_14005a630

// @f4 0x14005a700
// AutoRegisterCreator<BGSMotorAction::FanMotor,BSTCreateFactoryManager<unsigned int,InitActionI,16> >::`scalar deleting destructor'
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_14005a700 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class InitActionI;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<InitActionI>* AutoRegisterCreator_scalar_deleting_destructor(IBSTCreator<InitActionI>* object, unsigned int flags)
{
    object->IBSTCreator<InitActionI>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14005a700
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x14005a750
// AutoRegisterFactory<BSTDerivedCreator<BGSMotorAction::FanMotor,InitActionI>,BSTCreateFactoryManager<unsigned int,InitActionI,16> >::`scalar deleting destructor'
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_14005a750 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class InitActionI;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<InitActionI>* AutoRegisterFactory_scalar_deleting_destructor(IBSTCreator<InitActionI>* object, unsigned int flags)
{
    object->IBSTCreator<InitActionI>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14005a750
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x14005a7a0
// BSTDerivedCreator<BGSMotorAction::FanMotor,InitActionI>::`scalar deleting destructor'
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_14005a7a0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class InitActionI;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<InitActionI>* BSTDerivedCreator_scalar_deleting_destructor(IBSTCreator<InitActionI>* object, unsigned int flags)
{
    object->IBSTCreator<InitActionI>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14005a7a0
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x14005a7f0
// BGSMotorAction::Action::`scalar deleting destructor'
namespace f4m_14005a7f0 {
extern "C" char DAT_142c4a7c0[];
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* (*__imp_TlsGetValue)(uint32_t index);

struct Self { void* vtbl; char pad[2]; uint16_t idx; };
struct I { virtual void f1() = 0; virtual void f2() = 0; virtual void f3(Self*, uint32_t) = 0; };

Self* BGSMotorAction_Action_scalar_deleting_destructor(Self* self, uint32_t flag)
{
    self->vtbl = DAT_142c4a7c0;
    if (flag & 1) {
        uint32_t key = 0x40;
        uint16_t idx = self->idx;
        if (idx != 0xffff)
            key = idx;
        void* tls = __imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
        I* p = *(I**)((char*)tls + 0x58);
        p->f3(self, key);
    }
    return self;
}
}   // namespace f4m_14005a7f0

// @f4 0x14005a850
// BGSMotorAction::FanMotor::`scalar deleting destructor'
namespace f4m_14005a850 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSMotorAction_FanMotor_dtor(void* object);

void* BGSMotorAction_FanMotor_scalar_deleting_destructor(void* object, unsigned int flags)
{
    BGSMotorAction_FanMotor_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14005a850

// @f4 0x14005a8b0
// hkReferencedObject::`scalar deleting destructor'
namespace f4m_14005a8b0 {
// The hkBaseObject vtable installed while the object is torn down.
extern char DAT_142c4a7c0[];

// The Havok memory router's TLS index.
extern unsigned int hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// The allocator interface used by the memory router.
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// Per-thread Havok memory router; only the heap allocator at 0x58 is used here.
struct hkMemoryRouter
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap; // 0x58
};

// A Havok reference-counted object: vtable at 0, packed memory size in the
// high half of m_memSizeAndRefCount.
struct hkReferencedObject
{
    void* vtable;                      // 0x00
    unsigned int m_memSizeAndRefCount; // 0x08

    void* hkReferencedObject_scalar_deleting_destructor(unsigned int flags);
};

// src: PC_PDB_2019 0x14005a8b0
void* hkReferencedObject::hkReferencedObject_scalar_deleting_destructor(unsigned int flags)
{
    vtable = DAT_142c4a7c0;

    if (flags & 1)
    {
        int size = sizeof(hkReferencedObject);
        uint16_t memSize = (uint16_t)(m_memSizeAndRefCount >> 16);
        if (memSize != 0xFFFF)
            size = memSize;

        hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->m_heap->blockFree(this, size);
    }
    return this;
}
}   // namespace f4m_14005a8b0

// @f4 0x14005a910
// hknpAction::`scalar deleting destructor'
namespace f4m_14005a910 {
// The hkBaseObject vtable installed while the object is torn down.
extern char DAT_142c4a7c0[];

// The Havok memory router's TLS index.
extern unsigned int hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// The allocator interface used by the memory router.
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// Per-thread Havok memory router; only the heap allocator at 0x58 is used here.
struct hkMemoryRouter
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap; // 0x58
};

// A Havok action: vtable at 0, packed memory size in the high half of
// m_memSizeAndRefCount, and the action's user data at 0x10.
struct hknpAction
{
    void* vtable;                      // 0x00
    unsigned int m_memSizeAndRefCount; // 0x08
    unsigned __int64 m_userData;       // 0x10

    void* hknpAction_scalar_deleting_destructor(unsigned int flags);
};

// src: PC_PDB_2019 0x14005a910
void* hknpAction::hknpAction_scalar_deleting_destructor(unsigned int flags)
{
    vtable = DAT_142c4a7c0;

    if (flags & 1)
    {
        int size = sizeof(hknpAction);
        uint16_t memSize = (uint16_t)(m_memSizeAndRefCount >> 16);
        if (memSize != 0xFFFF)
            size = memSize;

        hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->m_heap->blockFree(this, size);
    }
    return this;
}
}   // namespace f4m_14005a910

// @f4 0x14005a970
// hknpUnaryAction::`scalar deleting destructor'
namespace f4m_14005a970 {
// The hkBaseObject vtable installed while the object is torn down.
extern char DAT_142c4a7c0[];

// The Havok memory router's TLS index.
extern unsigned int hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// The allocator interface used by the memory router.
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// Per-thread Havok memory router; only the heap allocator at 0x58 is used here.
struct hkMemoryRouter
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap; // 0x58
};

// A Havok reference-counted object: vtable at 0, packed memory size in the
// high half of m_memSizeAndRefCount.
struct hkReferencedObject
{
    void* vtable;                      // 0x00
    unsigned int m_memSizeAndRefCount; // 0x08
};

// A Havok action: the base reference-counted object plus user data.
struct hknpAction : hkReferencedObject
{
    unsigned __int64 m_userData; // 0x10
};

// The body identifier attached to a unary action.
struct hknpBodyId
{
    unsigned int m_value;
};

// A unary action: the action plus the body it applies to.
struct hknpUnaryAction : hknpAction
{
    hknpBodyId m_bodyId; // 0x18

    void* hknpUnaryAction_scalar_deleting_destructor(unsigned int flags);
};

// src: PC_PDB_2019 0x14005a970
void* hknpUnaryAction::hknpUnaryAction_scalar_deleting_destructor(unsigned int flags)
{
    vtable = DAT_142c4a7c0;

    if (flags & 1)
    {
        int size = sizeof(hknpUnaryAction);
        uint16_t memSize = (uint16_t)(m_memSizeAndRefCount >> 16);
        if (memSize != 0xFFFF)
            size = memSize;

        hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->m_heap->blockFree(this, size);
    }
    return this;
}
}   // namespace f4m_14005a970

// @f4 0x14005a9d0
// BGSMotorAction::Action::Attach   bgsmotoraction.cpp:123
namespace f4m_14005a9d0 {
extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;
void hknpActionManager_addAction(__int64, __int64, __int64);
__int64 hknpBSWorld_getActionManager(__int64);
void hknpBSWorld_markForWrite(__int64);
void hknpBSWorld_unmarkForWrite(__int64);
void hknpBSWorld_unmarkForRead(__int64);

int BGSMotorAction_Action_Attach(__int64 obj, __int64 value)
{
    unsigned char flag;
    __int64 value2;
    unsigned int value3;
    __int64 value4;
    __int64 value5;
    flag = *(unsigned char*)((char*)obj + 0x31) == 0;
    if (flag != 0) {
        value2 = value;
        value3 = 1;
        if (bhkAutoWorldMark_UseEmptyMarks == 0) {
            if (value == 0) goto done;
            hknpBSWorld_markForWrite(value);
            goto done;
        }
        value2 = 0;
        value3 = (unsigned int)value2 + 2;
        done:
        hknpActionManager_addAction(hknpBSWorld_getActionManager(value), (__int64)&value4, obj);
        *(unsigned char*)((char*)obj + 0x31) = 1;
        if (value2 != 0) {
            value5 = value2;
            if (value3 == 0) {
                hknpBSWorld_unmarkForRead(value5);
                goto done2;
            }
            hknpBSWorld_unmarkForWrite(value5);
        }
        done2:;
    }
    return (unsigned int)flag;
}
}   // namespace f4m_14005a9d0

// @f4 0x14005ab30
// BSTDerivedCreator<BGSMotorAction::FanMotor,InitActionI>::Destroy   bstcreatefactory.h:111
#pragma push_macro("InitActionI_DESTRUCTOR_DECLARED")
namespace f4m_14005ab30 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef InitActionI_DESTRUCTOR_DECLARED
#define InitActionI_DESTRUCTOR_DECLARED
class InitActionI {
public:
    virtual ~InitActionI();
};
#endif

void BSTDerivedCreator_Destroy(void*, InitActionI* product)
{
    delete product;
}
}   // namespace f4m_14005ab30
#pragma pop_macro("InitActionI_DESTRUCTOR_DECLARED")

// @f4 0x14005ab50
// BGSMotorAction::Action::Detach   bgsmotoraction.cpp:138
namespace f4m_14005ab50 {
// src: PC_PDB_2019 0x14005ab50
// Shared/Havok/BGSMotorAction.cpp

class hknpBSWorld;
class hknpAction;

struct hkVector4f
{
    float x;
    float y;
    float z;
    float w;
};

// Havok returns its result object through a hidden pointer.
struct hkResult
{
    int m_enum;

    hkResult(int aeResult) : m_enum(aeResult) {}
    hkResult(const hkResult& arResult) : m_enum(arResult.m_enum) {}
};

class hknpAction
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class hknpUnaryAction : public hknpAction
{
};

class hknpActionManager
{
public:
    hkResult removeAction(hknpAction* apAction); // 0x1414d5440
};

hknpActionManager* hknpBSWorld_getActionManager(hknpBSWorld* apWorld); // 0x141d6d880: the world's action manager
void hknpBSWorld_markForWrite(hknpBSWorld* apWorld);               // 0x141d6d890: lock the world for write
void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld);               // 0x141d6d8b0: unlock the world write lock
void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld);               // 0x141d6d8f0: unlock the world read lock

extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks; // the thread's world-mark guard flag

namespace BGSMotorAction
{
    class Action : public hknpUnaryAction
    {
    public:
        bool Detach(hknpBSWorld* apWorld);

        hkVector4f VelForce; // 0x20
        bool bOn;            // 0x30
        bool bAttached;      // 0x31
    };
}

bool BGSMotorAction::Action::Detach(hknpBSWorld* apWorld)
{
    bool bAttached = this->bAttached;
    if (bAttached)
    {
        hknpBSWorld* pLockedWorld = apWorld;
        int eMarkType = 1;
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pLockedWorld)
            {
                hknpBSWorld_markForWrite(pLockedWorld);
            }
        }
        else
        {
            pLockedWorld = 0;
            eMarkType = 2;
        }

        hknpBSWorld_getActionManager(apWorld)->removeAction(this);
        this->bAttached = false;

        if (pLockedWorld)
        {
            if (eMarkType == 0)
            {
                hknpBSWorld_unmarkForRead(pLockedWorld);
            }
            else
            {
                hknpBSWorld_unmarkForWrite(pLockedWorld);
            }
        }
    }
    return bAttached;
}
}   // namespace f4m_14005ab50

// @f4 0x14005ac00
// BGSMotorAction::FanMotor::GetType   bgsmotoraction.cpp:402
namespace f4m_14005ac00 {
// BGSMotorAction_FanMotor_GetType: returns the constant 1.
// src: reasoned â€” immediate-return shape.
int BGSMotorAction_FanMotor_GetType(void* self) { return 1; }
}   // namespace f4m_14005ac00

// @f4 0x14005ac10
// BGSMotorAction::FanMotor::LoadGame   bgsmotoraction.cpp:389
namespace f4m_14005ac10 {
// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    void BGSLoadGameBuffer_LoadStringA(BSFixedString& string);     // loads a pooled string

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
public:
    uint8_t pad28[0x50 - 0x28];
};

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    void set(float x, float y, float z, float w) { m_quad = _mm_setr_ps(x, y, z, w); }

    __m128 m_quad;
};

class ExtraInitActions;

// src: RTTI (InitActionI)
class InitActionI
{
public:
    virtual ~InitActionI();
    virtual void vf01();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, ExtraInitActions& arActions);   // slot 2

    uint8_t pad08[0x10 - 0x08];
};

// src: PC_PDB_2019 (ExtraInitActions)
class ExtraInitActions
{
public:
    uint8_t pad00[0x18];
    InitActionI* upHead;    // 18
};

namespace BGSMotorAction
{
    class Action;

    // src: PC_PDB_2019 (BGSMotorAction::FanMotor)
    class FanMotor : public InitActionI
    {
    public:
        virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, ExtraInitActions& arActions);

        Action* spAction;       // 10
        BSFixedString Target;   // 18
        hkVector4f VelForce;    // 20
        bool bOn;               // 30
    };
}

// src: PC_PDB_2019 0x14005ac10
void BGSMotorAction::FanMotor::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, ExtraInitActions& arActions)
{
    apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA(Target);
    float z, x, y, w;
    apLoadGameBuffer->LoadDataEndian(&x, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&y, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&z, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&w, 4, 4);
    VelForce.set(x, y, z, w);
    apLoadGameBuffer->LoadDataEndian(&bOn, 1, 1);
}
}   // namespace f4m_14005ac10

// @f4 0x14005b140
// BGSMotorAction::FanMotor::SaveGame   bgsmotoraction.cpp:367
namespace f4m_14005b140 {
class TESForm;

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    template <int I>
    float getComponent() const { return _mm_cvtss_f32(_mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(I, I, I, I))); }

    __m128 m_quad;
};

// src: RTTI (InitActionI)
class InitActionI
{
public:
    virtual ~InitActionI();
    virtual void vf01();
    virtual void vf02();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;    // slot 3

    uint8_t pad08[0x10 - 0x08];
};

namespace BGSMotorAction
{
    class Action;

    // src: PC_PDB_2019 (BGSMotorAction::FanMotor)
    class FanMotor : public InitActionI
    {
    public:
        virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

        Action* spAction;       // 10
        BSFixedString Target;   // 18
        hkVector4f VelForce;    // 20
        bool bOn;               // 30
    };
}

// src: PC_PDB_2019 0x14005b140
void BGSMotorAction::FanMotor::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    InitActionI::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveString(Target.QString(), 0);
    float x = VelForce.getComponent<0>();
    float y = VelForce.getComponent<1>();
    float z = VelForce.getComponent<2>();
    float w = VelForce.getComponent<3>();
    apSaveGameBuffer->Write(x);
    apSaveGameBuffer->Write(y);
    apSaveGameBuffer->Write(z);
    apSaveGameBuffer->Write(w);
    apSaveGameBuffer->Write(bOn);
}
}   // namespace f4m_14005b140

// @f4 0x14005b4f0
// hknpUnaryAction::getBodies   hknpaction.h:95
namespace f4m_14005b4f0 {
class hknpBodyId
{
public:
    unsigned int m_value;
};

class hknpAction
{
public:
    virtual ~hknpAction();

    int m_unk08;
    int m_unk0C;
    int m_unk10;
    int m_unk14;
};

class hknpUnaryAction : public hknpAction
{
public:
    hknpBodyId m_bodyId;

    virtual void getBodies(hknpBodyId const*& bodiesOut, int& numBodiesOut) const;
};

// src: PC_PDB_2019 0x14005b4f0
void hknpUnaryAction::getBodies(hknpBodyId const*& bodiesOut, int& numBodiesOut) const
{
    bodiesOut = &m_bodyId;
    numBodiesOut = 1;
}
}   // namespace f4m_14005b4f0

// @f4 0x14005b500
// hknpWorld::getBodyUnchecked   hknpworld.inl:118
namespace f4m_14005b500 {
// addr: 0x14005b500
// src: PC_PDB_2019 0x14005b500
// src: public symbol name, PC_PDB_2019 0x14005b500
// hknpWorld::getBodyUnchecked(bodyId): read-locked body lookup by body id

struct hknpBody_14005b500 {
    char pad[0x90];
};

struct hknpBodyId_14005b500 {
    int32_t value;
};

struct hknpThreadSafetyCheck_14005b500 {
    char pad[1];
};

extern "C" {
// acquireReadAccess
void hknpThreadSafetyCheck_acquireReadAccess(hknpThreadSafetyCheck_14005b500* check) throw();
// releaseReadAccess
void hknpThreadSafetyCheck_releaseReadAccess(hknpThreadSafetyCheck_14005b500* check) throw();
}

struct ReadAccessGuard_14005b500 {
    hknpThreadSafetyCheck_14005b500& check;

    ReadAccessGuard_14005b500(hknpThreadSafetyCheck_14005b500& c) : check(c)
    {
        hknpThreadSafetyCheck_acquireReadAccess(&check);
    }

    ~ReadAccessGuard_14005b500()
    {
        hknpThreadSafetyCheck_releaseReadAccess(&check);
    }

private:
    ReadAccessGuard_14005b500& operator=(const ReadAccessGuard_14005b500&);
};

struct hknpWorld_14005b500 {
    char pad000[0x20];
    hknpBody_14005b500* bodies;
    char pad028[0x690 - 0x28];
    mutable hknpThreadSafetyCheck_14005b500 safetyCheck;

    const hknpBody_14005b500& hknpWorld_getBodyUnchecked(hknpBodyId_14005b500 bodyId) const;
};

const hknpBody_14005b500& hknpWorld_14005b500::hknpWorld_getBodyUnchecked(hknpBodyId_14005b500 bodyId) const
{
    ReadAccessGuard_14005b500 guard(safetyCheck);
    return bodies[bodyId.value];
}
}   // namespace f4m_14005b500

// @f4 0x14005b5c0
// hknpWorld::isBodyValid   hknpworld.inl:86
namespace f4m_14005b5c0 {
// src: PC_PDB_2019 0x14005b5c0

typedef int hkBool;

// Handle to a body in the world, invalid value 0x7fffffff.
struct hknpBodyId
{
    unsigned int m_value;

    bool isValid() const { return m_value != 0x7fffffff; }
    unsigned int getValue() const { return m_value; }
};

// One body slot, 144 bytes; the low flag bits mark a live slot.
class hknpBody
{
public:
    int unk000;
    int unk004;
    int unk008;
    int unk00c;
    int unk010;
    int unk014;
    int unk018;
    int unk01c;
    int unk020;
    int unk024;
    int unk028;
    int unk02c;
    int unk030;
    int unk034;
    int unk038;
    int unk03c;
    unsigned char m_flags;      // 0x40
    unsigned char unk041;
    unsigned char unk042;
    unsigned char unk043;
    int unk044;
    int unk048;
    int unk04c;
    int unk050;
    int unk054;
    int unk058;
    int unk05c;
    int unk060;
    int unk064;
    int unk068;
    int unk06c;
    int unk070;
    int unk074;
    int unk078;
    int unk07c;
    int unk080;
    int unk084;
    int unk088;
    int unk08c;

    bool isValid() const { return (m_flags & 3) != 0; }
};

// The body pool: a buffer of hknpBody plus its capacity.
class hknpBodyManager
{
public:
    int unk000;
    int unk004;
    int unk008;
    int unk00c;
    hknpBody* m_bodies;              // 0x10
    int m_numBodies;                 // 0x18
    unsigned int m_capacityAndFlags; // 0x1c
    int unk020;
    int unk024;
    int unk028;
    int unk02c;
    int unk030;
    int unk034;
    int unk038;
    int unk03c;
    int unk040;
    int unk044;
    int unk048;
    int unk04c;
    int unk050;
    int unk054;
    int unk058;
    int unk05c;
    int unk060;
    int unk064;
    int unk068;
    int unk06c;
    int unk070;
    int unk074;
    int unk078;
    int unk07c;
    int unk080;
    int unk084;
    int unk088;
    int unk08c;
    int unk090;
    int unk094;
    int unk098;
    int unk09c;
    int unk0a0;
    int unk0a4;
    int unk0a8;
    int unk0ac;
    int unk0b0;
    int unk0b4;
    int unk0b8;
    int unk0bc;
    int unk0c0;
    int unk0c4;

    unsigned int getBodyCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    hkBool isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.isValid()
            && bodyId.getValue() < getBodyCapacity()
            && m_bodies[(int)bodyId.getValue()].isValid();
    }
};

// Read lock around a query on the world.
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    class ReadAccess
    {
    public:
        explicit ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };
};

class hknpWorld
{
public:
    int unk000;
    int unk004;
    int unk008;
    int unk00c;
    hknpBodyManager m_bodyManager;   // 0x10
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690

    unsigned int isBodyValid(hknpBodyId bodyId) const;
};

unsigned int hknpWorld::isBodyValid(hknpBodyId bodyId) const
{
    hknpThreadSafetyCheck::ReadAccess lock(m_threadSafetyCheck);
    return bodyId.isValid()
        && bodyId.getValue() < (m_bodyManager.m_capacityAndFlags & 0x3fffffff)
        && m_bodyManager.m_bodies[(int)bodyId.getValue()].isValid();
}
}   // namespace f4m_14005b5c0

// @f4 0x14005b660
// hknpAction::onActionAdded   hknpaction.h:58
namespace f4m_14005b660 {
class hknpActionManager;

class hknpAction
{
public:
    virtual void onActionAdded(hknpActionManager* manager);
};

// src: PC_PDB_2019 0x14005b660
void hknpAction::onActionAdded(hknpActionManager* manager)
{
}
}   // namespace f4m_14005b660

// @f4 0x14005b670
// hknpAction::onActionRemoved   hknpaction.h:61
namespace f4m_14005b670 {
class hknpActionManager;

class hknpAction {
public:
    virtual void __stdcall onActionRemoved(hknpActionManager* manager);
};

// src: PC_PDB_2019 0x14005b670
void __stdcall hknpAction::onActionRemoved(hknpActionManager* manager) {}
}   // namespace f4m_14005b670

// @f4 0x14005b680
// hknpAction::onWorldShifted   hknpaction.h:65
namespace f4m_14005b680 {
class hkVector4f;

class hknpAction
{
public:
    virtual void onWorldShifted(hkVector4f const& offset);
};

// src: PC_PDB_2019 0x14005b680
void hknpAction::onWorldShifted(hkVector4f const& offset)
{
}
}   // namespace f4m_14005b680

// @f4 0x14005b690
// hknpAction::removeBody   hknpaction.h:51
namespace f4m_14005b690 {
struct hknpBodyId
{
    unsigned int m_uiId;   // 0x00
};

class hknpAction
{
public:
    virtual void removeBody(hknpBodyId bodyId);
};

// src: PC_PDB_2019 0x14005b690
void hknpAction::removeBody(hknpBodyId bodyId)
{
}
}   // namespace f4m_14005b690

// @f4 0x14005b6a0
// hknpUnaryAction::removeBody   hknpaction.h:101
namespace f4m_14005b6a0 {
// src: PC_PDB_2019 0x14005b6a0

// The Havok physics action classes are not part of the shared headers, so the pieces this
// override needs are declared here.

// A body id: the id value. The engine keeps the top value of the id space for "no body".
class hknpBodyId
{
public:
    bool operator==(const hknpBodyId& other) const
    {
        return m_value == other.m_value;
    }

    unsigned int m_value;
};

// The base action: its virtual table and the world it was registered with.
class hknpAction
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();

    void* m_pWorld;           // 0x08
    unsigned int m_flags;     // 0x10
    unsigned int m_type;      // 0x14
};

// An action that drives exactly one body.
class hknpUnaryAction : public hknpAction
{
public:
    virtual void removeBody(hknpBodyId bodyId);

    hknpBodyId m_bodyId;      // 0x18
};

// Forgets the driven body when the action is asked to remove it.
void hknpUnaryAction::removeBody(hknpBodyId bodyId)
{
    if (m_bodyId == bodyId)
        m_bodyId.m_value = 0x7fffffffu;
}
}   // namespace f4m_14005b6a0

// @f4 0x14005b6b0
// hkVector4f::setAbs   hkssevector4.inl:367
namespace f4m_14005b6b0 {
void hkVector4f_setAbs(void* dst, const void* src)
{
    __m128i v = _mm_load_si128((const __m128i*)src);
    v = _mm_srli_epi32(_mm_slli_epi32(v, 1), 1);
    _mm_store_ps((float*)dst, _mm_castsi128_ps(v));
}
}   // namespace f4m_14005b6b0

// @f4 0x14005b6d0
// hkVector4f::setMul   hkssevector4.inl:151
namespace f4m_14005b6d0 {
void hkVector4f_setMul(__m128* result, const __m128* a, const __m128* b)
{
    *result = _mm_mul_ps(*a, *b);
}
}   // namespace f4m_14005b6d0

// @f4 0x14005b6e0
// hkVector4f::setSelect   hkssevector4.inl:245
namespace f4m_14005b6e0 {
struct SimdVector_14005b6e0
{
    __m128 quad;

    void SetSelect(const SimdVector_14005b6e0& mask, const SimdVector_14005b6e0& trueValue, const SimdVector_14005b6e0& falseValue);
};

// src: reasoned name (bitwise select: mask ? trueValue : falseValue per lane)
void SimdVector_14005b6e0::SetSelect(const SimdVector_14005b6e0& mask, const SimdVector_14005b6e0& trueValue, const SimdVector_14005b6e0& falseValue)
{
    quad = _mm_or_ps(_mm_and_ps(trueValue.quad, mask.quad), _mm_andnot_ps(mask.quad, falseValue.quad));
}
}   // namespace f4m_14005b6e0

// @f4 0x14005b700
// hkRefPtr<BGSMotorAction::Action>::val   hkrefptr.inl:127
namespace f4m_14005b700 {
// Returns the pointer held at the start of the object.
void* hkRefPtr_val(void** object)
{
    return *object;
}
}   // namespace f4m_14005b700

// @f4 0x14005b710
// hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>::value   hkhandle.h:67
namespace f4m_14005b710 {
// Reads the 32-bit value stored at the address passed in.
int hkHandle_value(int *pValue)
{
    return *pValue;
}
}   // namespace f4m_14005b710

// @f4 0x1429a2c40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429a2c50 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429a2c50

// @f4 0x1429a2c50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429a2c60 {
void destroy_MaxKeyValue_2();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_2()
{
    return atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429a2c60

// @f4 0x1429a2c60
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429a2c70 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429a2c70

// @f4 0x1429a2c70
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429a2c80 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429a2c80

// @f4 0x1429a2c90
// BGSMotorAction::`dynamic initializer for 'registerFanMotor''   bgsmotoraction.cpp:414
namespace f4m_1429a2ca0 {
struct BSTScatterTable_1429a2ca0 {
    uint8_t pad[0x198];
    void* entries;
};

struct BSTFactoryManager_1429a2ca0 {
    uint64_t pad;
    BSTScatterTable_1429a2ca0 table;
};

struct NoOpPreviousValueFunctor_1429a2ca0 {};

extern "C" {
    extern void* BGSMotorAction_registerFanMotor;
    extern const uint32_t BGSMotorAction_FanMotor_TypeC;
    extern const void* DAT_142c4cad8[];
    void BGSMotorAction_destroy_registerFanMotor();
    int atexit(void (*func)(void));
    BSTFactoryManager_1429a2ca0& BSTSingletonImplicit_QInstance();
    void BSCRC32_GenerateCRC(uint32_t& outHash, uint32_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt(BSTScatterTable_1429a2ca0* tbl, void* entries, uint32_t hash, const uint32_t& key, void* const& val, NoOpPreviousValueFunctor_1429a2ca0& functor);
    void BSTScatterTableBase_Rehash(BSTScatterTable_1429a2ca0* tbl);
}

static inline void InsertEntry_1429a2ca0(BSTScatterTable_1429a2ca0* table, uint32_t keyVal, const uint32_t& keyRef, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, keyVal, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor_1429a2ca0 functor;
    if (!BSTScatterTableKernel_SetAt(table, table->entries, hh, keyRef, value, functor)) {
        do {
            BSTScatterTableBase_Rehash(table);
        } while (!BSTScatterTableKernel_SetAt(table, table->entries, hh, keyRef, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x1429a2ca0
int InitCreator_1429a2ca0() {
    {
        void* creator = &BGSMotorAction_registerFanMotor;
        BSTFactoryManager_1429a2ca0& mgr = BSTSingletonImplicit_QInstance();
        InsertEntry_1429a2ca0(&mgr.table, 1, BGSMotorAction_FanMotor_TypeC, creator);
        BGSMotorAction_registerFanMotor = const_cast<void*>(static_cast<const void*>(DAT_142c4cad8));
    }
    return atexit(BGSMotorAction_destroy_registerFanMotor);
}
}   // namespace f4m_1429a2ca0

// @f4 0x1429a2d60
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429a2d70 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458cf134;
extern "C" float DAT_1458cf138;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458cf134 = v;
    DAT_1458cf138 = v;
}
}   // namespace f4m_1429a2d70

// @f4 0x1429a2d90
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429a2da0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458cf124;
extern "C" float DAT_1458cf128;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458cf124 = v;
    DAT_1458cf128 = v;
}
}   // namespace f4m_1429a2da0

// @f4 0x142b529d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b529e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b529e0

// @f4 0x142b529e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b529f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b529f0

// @f4 0x142b529f0
// BGSMotorAction::`dynamic atexit destructor for 'registerFanMotor''
namespace f4m_142b52a00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c4c728;
extern void* BGSMotorAction_registerFanMotor;

void BGSMotorAction_destroy_registerFanMotor()
{
    BGSMotorAction_registerFanMotor = &DAT_142c4c728;
}
}   // namespace f4m_142b52a00
