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
