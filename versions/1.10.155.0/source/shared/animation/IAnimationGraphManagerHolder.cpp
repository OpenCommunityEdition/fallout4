#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <atomic>

// @f4 0x14081cd00
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14081cd10 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14081cd10

// @f4 0x14081cd50
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14081cd60 {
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
}   // namespace f4m_14081cd60

// @f4 0x14081cda0
// IAnimationGraphManagerHolder::HasAnimationGraphManager   ianimationgraphmanagerholder.cpp:40
namespace f4m_14081cdb0 {
// src: reasoned name. A counted object handed back through an out parameter (count at +8, deleted at zero).
class HandedBackObject {
public:
    virtual ~HandedBackObject();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. The object asked (virtual slot 4 fills a counted pointer).
class AskedForObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Get(HandedBackObject** result);  // 04 (reasoned name)
};

// src: reasoned name. Whether virtual slot 4 hands an object back; the object itself is released at once.
bool IAnimationGraphManagerHolder_HasAnimationGraphManager(AskedForObject* object)
{
    HandedBackObject* result = 0;
    bool found = object->Get(&result);
    HandedBackObject* held = result;
    if (held) {
        held->DecRef();
    }
    return found;
}
}   // namespace f4m_14081cdb0

// @f4 0x14081cff0
// IAnimationGraphManagerHolder::SaveAnimationGraphManager   ianimationgraphmanagerholder.cpp:402
namespace f4m_14081d000 {
struct RefCounted_14081d000
{
    virtual void unk00(int flags) = 0;

    long refCount;      
};

struct Source_14081d000
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(RefCounted_14081d000** out);   
};

struct Target_14081d000
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(bool* flag);   
};

void BSAnimationGraphManager_Save(RefCounted_14081d000* object, Target_14081d000* target, uint8_t flag);

bool IAnimationGraphManagerHolder_SaveAnimationGraphManager(Source_14081d000* source, Target_14081d000* target, uint8_t flag)
{
    RefCounted_14081d000* object = 0;
    source->unk20(&object);

    bool result = false;
    if (object != 0)
    {
        bool setFlag = true;
        target->unk38(&setFlag);
        BSAnimationGraphManager_Save(object, target, flag);
        result = true;
    }
    else
    {
        bool setFlag = false;
        target->unk38(&setFlag);
    }

    RefCounted_14081d000* ref = object;
    if (ref != 0 && _InterlockedDecrement(&ref->refCount) == 0)
        ref->unk00(1);

    return result;
}
}   // namespace f4m_14081d000

// @f4 0x14081d090
// IAnimationGraphManagerHolder::SaveAnimationGraphManager   ianimationgraphmanagerholder.cpp:415
namespace f4m_14081d0a0 {
class IAnimationStreamWrite
{
public:
    virtual ~IAnimationStreamWrite();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void Write(const bool& abValue);   // 0x38
};

class BSAnimationGraphManager
{
public:
    bool Save(IAnimationStreamWrite& arWriteTo, bool abSaveClipInfo) const;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefPolicy> class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    static bool SaveAnimationGraphManager(IAnimationStreamWrite& arWriteTo, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aspGraphManagerToSave, bool abSaveClipInfo);
};

// src: PC_PDB_2019 0x14081d0a0
bool IAnimationGraphManagerHolder::SaveAnimationGraphManager(IAnimationStreamWrite& arWriteTo, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aspGraphManagerToSave, bool abSaveClipInfo)
{
    bool bResult = false;
    if (aspGraphManagerToSave)
    {
        arWriteTo.Write(true);
        aspGraphManagerToSave->Save(arWriteTo, abSaveClipInfo);
        bResult = true;
    }
    else
    {
        arWriteTo.Write(false);
    }
    return bResult;
}
}   // namespace f4m_14081d0a0

// @f4 0x14081d110
// IAnimationGraphManagerHolder::LoadAnimationGraphManager   ianimationgraphmanagerholder.cpp:430
namespace f4m_14081d120 {
struct Manager_14081d120 {
    virtual void Release(int flags) = 0;
    long refCount;
};

struct ManagerStorage_14081d120 {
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
};

struct Holder_14081d120 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18(bool value) = 0;
    virtual void unk20(Manager_14081d120** manager) = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0(Manager_14081d120** manager) = 0;
    virtual void unkc8(Manager_14081d120** manager) = 0;
};

struct Stream_14081d120 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40(bool* flag) = 0;
};

struct Functor_14081d120 {
    Holder_14081d120* holder;
    bool changed;
};

bool BSAnimationGraphManager_Load(Manager_14081d120* manager, Stream_14081d120* stream);
void BSAnimationGraphManager_ctor(Manager_14081d120* manager);
void BSAnimationGraphManager_dtor(Manager_14081d120* manager);
bool BSAnimationGraphManager_RevertManager(Manager_14081d120* manager);
void BSAnimationGraphManager_ForEachAnimationGraph(Manager_14081d120* manager, Functor_14081d120* functor);
bool BSAnimationGraphManager_Activate(Manager_14081d120* manager);

class IAnimationStreamRead;

class IAnimationGraphManagerHolder {
public:
    virtual void v00() = 0;
    bool LoadAnimationGraphManager(IAnimationStreamRead& arReadFrom);
};

// src: PC_PDB_2019 0x14081d120
bool IAnimationGraphManagerHolder::LoadAnimationGraphManager(IAnimationStreamRead& arReadFrom)
{
    Holder_14081d120* self = (Holder_14081d120*)this;
    Stream_14081d120* arRead = (Stream_14081d120*)&arReadFrom;
    Manager_14081d120* spmanager = 0;
    self->unk20(&spmanager);
    self->unkc0(&spmanager);

    bool flagOut = true;
    arRead->unk40(&flagOut);
    bool flag = flagOut;

    if (flag)
    {
        if (spmanager != 0)
        {
            BSAnimationGraphManager_Load(spmanager, arRead);
        }
        else
        {
            ManagerStorage_14081d120 manager;
            BSAnimationGraphManager_ctor((Manager_14081d120*)&manager);
            BSAnimationGraphManager_Load((Manager_14081d120*)&manager, arRead);
            BSAnimationGraphManager_dtor((Manager_14081d120*)&manager);
        }
        flag = flagOut;
    }

    self->unkc8(&spmanager);

    if (!flag)
    {
        if (spmanager != 0 && BSAnimationGraphManager_RevertManager(spmanager))
        {
            Functor_14081d120 functor;
            functor.holder = self;
            functor.changed = true;
            BSAnimationGraphManager_ForEachAnimationGraph(spmanager, &functor);
            if (functor.changed != flag && BSAnimationGraphManager_Activate(spmanager))
            {
                self->unkc0(&spmanager);
                self->unk18(true);
            }
        }
    }

    Manager_14081d120* sp = spmanager;
    if (sp)
    {
        if (_InterlockedDecrement(&sp->refCount) != 0)
            goto out;
        sp->Release(1);
        return flagOut;
    }
    return flag;
out:
    return flagOut;
}
}   // namespace f4m_14081d120

// @f4 0x14081d250
// IAnimationGraphManagerHolder::LoadAnimationGraphManager   ianimationgraphmanagerholder.cpp:445
namespace f4m_14081d260 {
struct Object_14081d260 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40(bool* flag) = 0;
};

struct Target_14081d260 {
    uint8_t unk00[0xE0];   
};

struct Holder_14081d260 {
    Target_14081d260* target;   
};

void BSAnimationGraphManager_Load(Target_14081d260* target, Object_14081d260* object);
void BSAnimationGraphManager_ctor(Target_14081d260* target);
void BSAnimationGraphManager_dtor(Target_14081d260* target);

bool IAnimationGraphManagerHolder_LoadAnimationGraphManager(Object_14081d260* object, Holder_14081d260* holder)
{
    bool flag = true;
    object->unk40(&flag);
    if (flag)
    {
        Target_14081d260* target = holder->target;
        if (target)
            BSAnimationGraphManager_Load(target, object);
        else
        {
            Target_14081d260 temp;
            BSAnimationGraphManager_ctor(&temp);
            BSAnimationGraphManager_Load(&temp, object);
            BSAnimationGraphManager_dtor(&temp);
        }
    }
    return flag;
}
}   // namespace f4m_14081d260

// @f4 0x14081d2e0
// IAnimationGraphManagerHolder::RevertAnimationGraphManager   ianimationgraphmanagerholder.cpp:491
namespace f4m_14081d2f0 {
// src: PC_PDB_2019 0x14081d2f0
// IAnimationGraphManagerHolder::RevertAnimationGraphManager impl

template <class T>
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    operator bool() const { return ptr != 0; }
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }
};

struct Obj_1607e40;
unsigned char target_141607e40(Obj_1607e40*);

class BSAnimationGraphManager {
public:
    long refCount_; // +0x8 (after the vtable pointer)
public:
    virtual void dtor(unsigned int) {}
    bool RevertManager();
    template <class F> void ForEachAnimationGraph(F& f);
};

struct ResetVariableFunctor {
    void* holder;
    bool result;
};

class IAnimationGraphManagerHolder {
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void SetGraphCanRevertToDefaults(const bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void vf60();
    virtual void vf68();
    virtual void vf70();
    virtual void vf78();
    virtual void vf80();
    virtual void vf88();
    virtual void vf90();
    virtual void vf98();
    virtual void vfa0();
    virtual void vfa8();
    virtual void vfb0();
    virtual void vfb8();
    virtual void SetAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    bool RevertAnimationGraphManager(const bool);
};

bool IAnimationGraphManagerHolder::RevertAnimationGraphManager(const bool abPerformModifyInitialAnimationStateC)
{
    bool bResult = true;
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spmanager;
    if (GetAnimationGraphManagerImpl(spmanager)) {
        if (spmanager) {
            if (spmanager->RevertManager()) {
                ResetVariableFunctor f;
                f.holder = this;
                f.result = bResult;
                spmanager->ForEachAnimationGraph<ResetVariableFunctor>(f);
                if (f.result) {
                    if (target_141607e40((Obj_1607e40*)spmanager.get())) {
                        if (abPerformModifyInitialAnimationStateC) {
                            SetAnimationGraphManager(spmanager);
                            SetGraphCanRevertToDefaults(true);
                        }
                    } else bResult = false;
                } else bResult = false;
            } else bResult = false;
        } else bResult = false;
    }
    BSAnimationGraphManager* p = spmanager.get();
    if (p) {
        if (_InterlockedDecrement(&p->refCount_) == 0)
            (*((void(__fastcall***)(BSAnimationGraphManager*, unsigned int))p))[0](p, 1);
    }
    return bResult;
}
}   // namespace f4m_14081d2f0

// @f4 0x14081d3b0
// IAnimationGraphManagerHolder::GetGraphVariable   ianimationgraphmanagerholder.cpp:268
namespace f4m_14081d3c0 {
void IAnimationGraphManagerHolder_GetGraphVariableHelper();

void IAnimationGraphManagerHolder_GetGraphVariable(void)
{
    IAnimationGraphManagerHolder_GetGraphVariableHelper();
    return;
}
}   // namespace f4m_14081d3c0

// @f4 0x14081d3c0
// IAnimationGraphManagerHolder::SetGraphVariable   ianimationgraphmanagerholder.cpp:276
namespace f4m_14081d3d0 {
void IAnimationGraphManagerHolder_SetGraphVariableHelper(void* first, void* second, const uint8_t* value);  // takes the value by address

// src: reasoned name (one instance of a template). Passes the value to 0x14081fbe0 by address.
void IAnimationGraphManagerHolder_SetGraphVariable(void* first, void* second, uint8_t value)
{
    IAnimationGraphManagerHolder_SetGraphVariableHelper(first, second, &value);
}
}   // namespace f4m_14081d3d0

// @f4 0x14081d3e0
// IAnimationGraphManagerHolder::SetGraphVariable   ianimationgraphmanagerholder.cpp:284
namespace f4m_14081d3f0 {
void IAnimationGraphManagerHolder_SetGraphVariableHelper_2(void* first, void* second, const uint32_t* value);  // takes the value by address

// src: reasoned name (one instance of a template). Passes the value to 0x14081f940 by address.
void IAnimationGraphManagerHolder_SetGraphVariable_2(void* first, void* second, uint32_t value)
{
    IAnimationGraphManagerHolder_SetGraphVariableHelper_2(first, second, &value);
}
}   // namespace f4m_14081d3f0

// @f4 0x14081d400
// IAnimationGraphManagerHolder::SetGraphVariable   ianimationgraphmanagerholder.cpp:292
namespace f4m_14081d410 {
void IAnimationGraphManagerHolder_SetGraphVariableHelper_3(void* first, void* second, const float* value);  // takes the value by address

// src: reasoned name (one instance of a template). Passes the value to 0x14081f9e0 by address.
void IAnimationGraphManagerHolder_SetGraphVariable_3(void* first, void* second, float value)
{
    IAnimationGraphManagerHolder_SetGraphVariableHelper_3(first, second, &value);
}
}   // namespace f4m_14081d410

// @f4 0x14081d420
// IAnimationGraphManagerHolder::SetGraphVariable   ianimationgraphmanagerholder.cpp:300
namespace f4m_14081d430 {
void IAnimationGraphManagerHolder_SetGraphVariableHelper_4();

void IAnimationGraphManagerHolder_SetGraphVariable_4(void)
{
    IAnimationGraphManagerHolder_SetGraphVariableHelper_4();
    return;
}
}   // namespace f4m_14081d430

// @f4 0x14081d430
// IAnimationGraphManagerHolder::SetGraphVariable   ianimationgraphmanagerholder.cpp:308
namespace f4m_14081d440 {
void IAnimationGraphManagerHolder_SetGraphVariableHelper_5();

void IAnimationGraphManagerHolder_SetGraphVariable_5(void)
{
    IAnimationGraphManagerHolder_SetGraphVariableHelper_5();
    return;
}
}   // namespace f4m_14081d440

// @f4 0x14081d440
// IAnimationGraphManagerHolder::Retarget3D   ianimationgraphmanagerholder.cpp:315
namespace f4m_14081d450 {
void IAnimationGraphManagerHolder_SetAnimationGraphTargets();

void IAnimationGraphManagerHolder_Retarget3D(void)
{
    IAnimationGraphManagerHolder_SetAnimationGraphTargets();
    return;
}
}   // namespace f4m_14081d450

// @f4 0x14081d450
// IAnimationGraphManagerHolder::IAnimationGraphManagerHolder   ianimationgraphmanagerholder.cpp:29
namespace f4m_14081d460 {
struct DispatchObject14081d460 { const void* dispatch; };
extern const char DAT_142d05d68[];

DispatchObject14081d460* IAnimationGraphManagerHolder_ctor(DispatchObject14081d460* self)
{
    self->dispatch = DAT_142d05d68;
    return self;
}
}   // namespace f4m_14081d460

// @f4 0x14081d470
// IAnimationGraphManagerHolder::~IAnimationGraphManagerHolder   ianimationgraphmanagerholder.cpp:34
namespace f4m_14081d480 {
// src: RTTI
class IAnimationGraphManagerHolder
{
public:
    IAnimationGraphManagerHolder() {}
    virtual ~IAnimationGraphManagerHolder();

    void IAnimationGraphManagerHolder_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_dtor()
{
    this->IAnimationGraphManagerHolder::IAnimationGraphManagerHolder();
}
}   // namespace f4m_14081d480

// @f4 0x14081d490
// IAnimationGraphManagerHolder::InitializeGraph   ianimationgraphmanagerholder.cpp:112
namespace f4m_14081d4a0 {
class UpdateArgument;

// src: reasoned name. An object updated through its virtuals at slots 8 and 9.
class TwoSlotObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Prepare();  // slot 0x8
    virtual void Apply(UpdateArgument* argument);  // slot 9

    void IAnimationGraphManagerHolder_InitializeGraph(UpdateArgument* argument);
};

// Prepares the object (slot 8), then applies the argument (slot 9).
void TwoSlotObject::IAnimationGraphManagerHolder_InitializeGraph(UpdateArgument* argument)
{
    Prepare();
    Apply(argument);
}
}   // namespace f4m_14081d4a0

// @f4 0x14081d4d0
// IAnimationGraphManagerHolder::InitializeGraphManager   ianimationgraphmanagerholder.cpp:122
namespace f4m_14081d4e0 {
class RefCounted_14081d4e0
{
public:
    virtual void Destroy(uint32_t flags);
    uint32_t refCount;              // 0x08
};

class BSScrapArrayAllocator
{
public:
    void* allocator;                // 0x00
    RefCounted_14081d4e0** data;    // 0x08
    uint32_t capacity;              // 0x10
};

struct ScrapArray_14081d4e0
{
    BSScrapArrayAllocator alloc;    // 0x00
    BSTArrayBase base;              // 0x18
};

struct Target_14081d4e0
{
    void* object;
};

class Owner_14081d4e0
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a();
    virtual bool Collect(ScrapArray_14081d4e0* out);    // 0x58
    virtual void Finish(Target_14081d4e0* target);      // 0x60

    void IAnimationGraphManagerHolder_InitializeGraphManager(Target_14081d4e0* target);
};

void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize) throw();
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* a) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSAnimationGraphManager_RegisterChannels(void* object, ScrapArray_14081d4e0* a);
void BSAnimationGraphManager_Activate(void* object);

void Owner_14081d4e0::IAnimationGraphManagerHolder_InitializeGraphManager(Target_14081d4e0* target)
{
    if (target->object)
    {
        ScrapArray_14081d4e0 arr;
        arr.alloc.allocator = 0;
        arr.alloc.data = 0;
        arr.alloc.capacity = 0;
        BSTArrayBase_ctor(&arr.base);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&arr.alloc);
        BSTArrayBase_InitialReserve(&arr.base, functor, 0x40, 8);
        if (Collect(&arr) && target->object)
            BSAnimationGraphManager_RegisterChannels(target->object, &arr);
        BSAnimationGraphManager_Activate(target->object);
        Finish(target);
        RefCounted_14081d4e0** p = arr.alloc.data;
        if (p)
        {
            uint32_t n = arr.base.size;
            if (n)
            {
                uint64_t k = n;
                do
                {
                    RefCounted_14081d4e0* o = *p;
                    if (o && _InterlockedDecrement((long*)&o->refCount) == 0)
                        o->Destroy(1);
                    ++p;
                    --k;
                } while (k);
            }
            BSScrapArrayAllocator_Deallocate(&arr.alloc);
            arr.base.size = 0;
        }
        BSTArrayBase_dtor(&arr.base);
    }
}
}   // namespace f4m_14081d4e0

// @f4 0x14081d790
// IAnimationGraphManagerHolder::CreateAnimationGraphManager   ianimationgraphmanagerholder.cpp:73
namespace f4m_14081d7a0 {
extern __declspec(thread) unsigned etMemContextS;
extern const char DAT_142c4bb83[];
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned next) : previous(etMemContextS) { etMemContextS = next; }
  ~MemoryContext() { etMemContextS = previous; }
};
template <unsigned N> class BSStaticStringT {
public:
  char buffer[N];
  char *data;
  unsigned short length, capacity;
  const char *c_str() const { return data ? data : DAT_142c4bb83; }
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  const T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};
class BShkbAnimationGraph {
public:
  virtual ~BShkbAnimationGraph();
  volatile long refCount;
  bool Init(const char *filename) { return InitImpl(filename); }

private:
  bool InitImpl(const char *);
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer(T *p = 0) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  BSTSmartPointer(const BSTSmartPointer &p) : ptr(p.ptr) {
    if (p.ptr)
      _InterlockedIncrement(&p.ptr->refCount);
  }
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
struct BSTObjectArenaScrapAllocBase {
  ScrapHeap *heap;
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const;
};
template <class T, class Alloc, unsigned N> class BSTObjectArena : public Alloc {
  struct Page {
    T values[N];
    Page *next;
  };
  Page *head;
  Page **appendLink;
  Page *tail;
  Page *freePages;
  T *back;
  T *front;

public:
  unsigned count;
  BSTObjectArena() : head(0), appendLink(&head), tail(0), freePages(0), back(0), front(0), count(0) {}
  ~BSTObjectArena();
  void Push(const T &value) {
    if (!tail || back == tail->values + N) {
      Page *page = freePages;
      if (page)
        freePages = page->next;
      else
        page = static_cast<Page *>(Allocate(sizeof(Page)));
      if (page) {
        page->next = 0;
        *appendLink = page;
        appendLink = &page->next;
      }
      tail = page;
      back = reinterpret_cast<T *>(page);
      if (!front)
        front = back;
    }
    ++count;
    T *entry = back++;
    new (entry) T(value);
  }
};
typedef BSTSmartPointer<BShkbAnimationGraph> GraphPointer;
typedef BSTObjectArena<GraphPointer, BSTObjectArenaScrapAlloc, 32> GraphArena;
class BSAnimationGraphManager {
public:
  virtual ~BSAnimationGraphManager();
  volatile long refCount;
  char managerState[0xd4];
  BSAnimationGraphManager(const GraphArena &, int);
  static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
};
typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPointer;
class BSFixedString;
class NiAVObject;
class BSAnimationGraphChannel;
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
  virtual bool NotifyAnimationGraphImpl(const BSFixedString &);
  virtual void EventSuccessfullyProcessed();
  virtual void ModifyInitialAnimationStateImpl(bool);
  virtual bool GetAnimationGraphManagerImpl(ManagerPointer &) const;
  virtual bool SetAnimationGraphManagerImpl(const ManagerPointer &);
  virtual bool PopulateGraphNodesToTarget(BSScrapArray<NiAVObject *> &) const;
  virtual bool ConstructAnimationGraph(GraphPointer &);
  virtual bool InitializeAnimationGraphVariables(const GraphPointer &) const;
  virtual bool SetupAnimEventSinks(const GraphPointer &);
  virtual void DoFailedToLoadGraph() const;
  virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel>> &);
  virtual void PostCreateAnimationGraphManager(ManagerPointer &);
  virtual void PostChangeAnimationManager(const ManagerPointer &, const ManagerPointer &);
  virtual bool ShouldUpdateAnimation();
  virtual unsigned GetGraphVariableCacheSize() const;

protected:
  void InitializeGraphManager(ManagerPointer &);
  bool CreateAnimationGraphManager(const BSScrapArray<BSStaticStringT<260>> &arProjectFilenameA) throw();
};
// src: PC_PDB_2019 0x14081d7a0
bool IAnimationGraphManagerHolder::CreateAnimationGraphManager(
    const BSScrapArray<BSStaticStringT<260>> &arProjectFilenameA) throw() {
  MemoryContext context(0x73);
  bool result = false;
  GraphArena spgraphA;
  bool initialized = false;
  for (unsigned i = 0; i < arProjectFilenameA.size; ++i) {
    const BSStaticStringT<260> &filename = arProjectFilenameA[i];
    GraphPointer spnewGraph;
    if (ConstructAnimationGraph(spnewGraph) && spnewGraph.ptr->Init(filename.c_str())) {
      InitializeAnimationGraphVariables(spnewGraph);
      SetupAnimEventSinks(spnewGraph);
      initialized = true;
    } else
      DoFailedToLoadGraph();
    if (spnewGraph.ptr)
      spgraphA.Push(spnewGraph);
  }
  if (initialized && spgraphA.count > 0) {
    ManagerPointer spnewAnimGraphManager(new BSAnimationGraphManager(spgraphA, GetGraphVariableCacheSize()));
    InitializeGraphManager(spnewAnimGraphManager);
    {
      ManagerPointer oldManager;
      GetAnimationGraphManagerImpl(oldManager);
      if (SetAnimationGraphManagerImpl(spnewAnimGraphManager) && spnewAnimGraphManager.ptr != oldManager.ptr)
        PostChangeAnimationManager(spnewAnimGraphManager, oldManager);
    }
    result = true;
  }
  return result;
}
}   // namespace f4m_14081d7a0

// @f4 0x14081da90
// IAnimationGraphManagerHolder::SetAnimationGraphTargets   ianimationgraphmanagerholder.cpp:142
namespace f4m_14081daa0 {
// addr: 0x14081daa0
// src: reasoned from disassembly; PC_PDB_2019 0x14081daa0 (IAnimationGraphManagerHolder_14081daa0::SetAnimationGraphTargets)

class NiAVObject;

extern __declspec(thread) int etMemContextS;

void BSTArrayBase_ctor(BSTArrayBase* self);
void BSTArrayBase_dtor(BSTArrayBase* self);

struct ContextGuard_14081daa0
{
    ContextGuard_14081daa0(int ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    void Leave() { etMemContextS = saved; }
    int saved;
};

class BSScrapArrayAllocator_14081daa0
{
public:
    // BSScrapArrayAllocator::Deallocate
    void BSScrapArrayAllocator_Deallocate();

    void* m_pHeap;
    void* m_pBlock;
    unsigned int m_uiCapacity;
};

template <class T>
class BSScrapArray_14081daa0
{
public:
    BSScrapArrayAllocator_14081daa0 m_allocator;
    BSTArrayBase m_base;
};

class NiRefObject_14081daa0
{
public:
    virtual ~NiRefObject_14081daa0();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            delete this;
    }

    volatile long m_uiRefCount;
};

class BSAnimationGraphManager_14081daa0 : public NiRefObject_14081daa0
{
public:
    // BSAnimationGraphManager::SetTargets
    bool BSAnimationGraphManager_SetTargets(const BSScrapArray_14081daa0<NiAVObject*>& aTargets, bool abMapBonesC);
};

class IAnimationGraphManagerHolder_14081daa0
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual bool GetAnimationGraphManager(BSAnimationGraphManager_14081daa0*& apManager);
    virtual void Unk_05();
    virtual bool GetNodesToAnimate(BSScrapArray_14081daa0<NiAVObject*>& aNodes);

    // IAnimationGraphManagerHolder::SetAnimationGraphTargets
    bool IAnimationGraphManagerHolder_SetAnimationGraphTargets(bool abMapBonesC);
};

bool IAnimationGraphManagerHolder_14081daa0::IAnimationGraphManagerHolder_SetAnimationGraphTargets(bool abMapBonesC)
{
    bool result = false;
    BSScrapArray_14081daa0<NiAVObject*> nodeToAnimateA;
    nodeToAnimateA.m_allocator.m_pHeap = 0;
    nodeToAnimateA.m_allocator.m_pBlock = 0;
    nodeToAnimateA.m_allocator.m_uiCapacity = 0;
    BSTArrayBase_ctor(&nodeToAnimateA.m_base);
    if (GetNodesToAnimate(nodeToAnimateA)) {
        ContextGuard_14081daa0 guard(0x73);
        BSAnimationGraphManager_14081daa0* spManager = 0;
        bool bSet = false;
        if (GetAnimationGraphManager(spManager))
            bSet = spManager->BSAnimationGraphManager_SetTargets(nodeToAnimateA, abMapBonesC);
        result = bSet;
        BSAnimationGraphManager_14081daa0* pManager = spManager;
        if (pManager)
            pManager->DecRefCount();
        guard.Leave();
    }
    if (nodeToAnimateA.m_allocator.m_pBlock) {
        nodeToAnimateA.m_allocator.BSScrapArrayAllocator_Deallocate();
        nodeToAnimateA.m_base.size = 0;
    }
    BSTArrayBase_dtor(&nodeToAnimateA.m_base);
    return result;
}
}   // namespace f4m_14081daa0

// @f4 0x14081dd00
// IAnimationGraphManagerHolder::SetAnimationGraphTargets   ianimationgraphmanagerholder.cpp:168
namespace f4m_14081dd10 {
// The per-thread flag this call raises.  src: reasoned name
extern "C" __declspec(thread) int32_t etMemContextS;

// The refcounted result object.  src: reasoned name
class RefObject
{
public:
    virtual void DeleteThis(uint32_t uiFlags);  // 0x00
    uint32_t m_uiRefCount;                      // 0x08
};

// Holds the saved thread flag.  src: reasoned name
struct FlagSave
{
    uint32_t m_uiSaved;
};

// The object that produces the result.  src: reasoned name
class ResultSource
{
public:
    virtual void Slot0();                       // 0x00
    virtual void Slot1();                       // 0x08
    virtual void Slot2();                       // 0x10
    virtual void Slot3();                       // 0x18
    virtual bool GetResult(void** ppResult);    // 0x20
};

// Processes the produced result.  src: reasoned name
extern "C" bool BSAnimationGraphManager_SetTargets(void* pResult, void* pArg, bool bFlag);

// Drops one reference to the result.  src: reasoned name
inline void ReleaseResult(RefObject* pResult)
{
    if (pResult != NULL && _InterlockedDecrement((long*)&pResult->m_uiRefCount) == 0)
        pResult->DeleteThis(1);
}

// Collects the result and runs the handler under the thread flag.  src: reasoned name
bool IAnimationGraphManagerHolder_SetAnimationGraphTargets_2(ResultSource* pThis, void* pArg, bool bFlag)
{
    bool bHandled = false;
    FlagSave kSave;
    kSave.m_uiSaved = etMemContextS;
    etMemContextS = 0x73;
    void* pResult = NULL;
    if (pThis->GetResult(&pResult))
        bHandled = BSAnimationGraphManager_SetTargets(pResult, pArg, bFlag);

    ReleaseResult((RefObject*)pResult);

    etMemContextS = kSave.m_uiSaved;
    return bHandled;
}
}   // namespace f4m_14081dd10

// @f4 0x14081ddb0
// IAnimationGraphManagerHolder::ClearAnimationGraphManager   ianimationgraphmanagerholder.cpp:320
namespace f4m_14081ddc0 {
struct RefCountedHandle_14081ddc0
{
    virtual void unk00(int flags);  
    long refCount;                     
};

struct DataSource_14081ddc0
{
    virtual void unk00();  
    virtual void unk08();  
    virtual void unk10();  
    virtual void unk18();  
    virtual void unk20(RefCountedHandle_14081ddc0** out);  
    virtual bool unk28(RefCountedHandle_14081ddc0** out);  
    virtual void unk30();  
    virtual void unk38();  
    virtual void unk40();  
    virtual void unk48();  
    virtual void unk50();  
    virtual void unk58();  
    virtual void unk60();  
    virtual void unk68(RefCountedHandle_14081ddc0** first, RefCountedHandle_14081ddc0** second);  
};

static inline void ReleaseHandle_14081ddc0(RefCountedHandle_14081ddc0* handle)
{
    if (handle && _InterlockedDecrement(&handle->refCount) == 0)
        handle->unk00(1);
}

void IAnimationGraphManagerHolder_ClearAnimationGraphManager(DataSource_14081ddc0* source)
{
    RefCountedHandle_14081ddc0* first;
    RefCountedHandle_14081ddc0* second;
    second = 0;
    first = 0;

    source->unk20(&first);

    if (source->unk28(&second) && second != first)
        source->unk68(&second, &first);

    ReleaseHandle_14081ddc0(first);
    ReleaseHandle_14081ddc0(second);
}
}   // namespace f4m_14081ddc0

// @f4 0x14081de50
// IAnimationGraphManagerHolder::SetAnimationGraphManager   ianimationgraphmanagerholder.cpp:353
namespace f4m_14081de60 {
// addr: 0x14081de60
// src: reasoned; PC_PDB_2019 0x14081de60 (IAnimationGraphManagerHolder::SetAnimationGraphManager)

struct BSAnimationGraphManager_14081de60
{
    virtual void DeleteThis(int flags);

    volatile long refCount;
};

class IAnimationGraphManagerHolder_14081de60
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager_14081de60*& aspOut);
    virtual bool SetAnimationGraphManagerImpl(BSAnimationGraphManager_14081de60*& aspIn);
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void PostChangeAnimationManager(BSAnimationGraphManager_14081de60*& aspNew, BSAnimationGraphManager_14081de60*& aspOld);

    bool IAnimationGraphManagerHolder_SetAnimationGraphManager(BSAnimationGraphManager_14081de60*& aspAnimGraphMgr);
};

bool IAnimationGraphManagerHolder_14081de60::IAnimationGraphManagerHolder_SetAnimationGraphManager(BSAnimationGraphManager_14081de60*& aspAnimGraphMgr)
{
    BSAnimationGraphManager_14081de60* spoldManager = 0;
    GetAnimationGraphManagerImpl(spoldManager);
    const bool result = SetAnimationGraphManagerImpl(aspAnimGraphMgr);
    if (result && aspAnimGraphMgr != spoldManager)
        PostChangeAnimationManager(aspAnimGraphMgr, spoldManager);
    if (BSAnimationGraphManager_14081de60* p = spoldManager)
    {
        if (_InterlockedDecrement(&p->refCount) == 0)
            p->DeleteThis(1);
    }
    return result;
}
}   // namespace f4m_14081de60

// @f4 0x14081e040
// IAnimationGraphManagerHolder::EventSuccessfullyProcessed   ianimationgraphmanagerholder.cpp:589
namespace f4m_14081e050 {
// Does nothing (an empty override or callback).
void IAnimationGraphManagerHolder_EventSuccessfullyProcessed()
{
}
}   // namespace f4m_14081e050

// @f4 0x14081e050
// IAnimationGraphManagerHolder::ModifyInitialAnimationStateImpl   ianimationgraphmanagerholder.cpp:583
namespace f4m_14081e060 {
// Does nothing (an empty override or callback).
void IAnimationGraphManagerHolder_ModifyInitialAnimationStateImpl()
{
}
}   // namespace f4m_14081e060

// @f4 0x14081e060
// IAnimationGraphManagerHolder::CreateAnimationGraph   ianimationgraphmanagerholder.cpp:506
namespace f4m_14081e070 {
class BShkbAnimationGraph;
class BSAnimationGraphManager;
class BSFixedString;
class NiAVObject;
template<class T> class BSScrapArray;
struct BSTSmartPointerIntrusiveRefCount;

template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

template<unsigned int Capacity>
class BSStaticStringT
{
public:
    const char* c_str() const { return data ? data : ""; }

private:
    char buffer[Capacity];
    const char* data;
};

class BShkbAnimationGraph
{
    friend class IAnimationGraphManagerHolder;
    bool InitImpl(const char* projectName);
};

class IAnimationGraphManagerHolder
{
    typedef BSTSmartPointer<BShkbAnimationGraph> GraphPtr;
    typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPtr;

protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& eventName);
    virtual void EventSuccessfullyProcessed();
    virtual void EventNotProcessed();
    virtual bool GetAnimationGraphManagerImpl(ManagerPtr& manager) const = 0;
    virtual bool SetAnimationGraphManagerImpl(const ManagerPtr& manager) = 0;
    virtual bool PopulateGraphNodesToTarget(BSScrapArray<NiAVObject*>& nodes) const;
    virtual bool ConstructAnimationGraph(GraphPtr& graph) = 0;
    virtual void PostCreateAnimationGraphManager(ManagerPtr& manager);
    virtual bool SetupAnimEventSinks(const GraphPtr& graph);
    virtual void OnAnimationGraphCreationFailed();

private:
    bool CreateAnimationGraph(const BSStaticStringT<260>& projectName, GraphPtr& graph);
};

// src: PC_PDB_2019 0x14081e070
bool IAnimationGraphManagerHolder::CreateAnimationGraph(const BSStaticStringT<260>& projectName, GraphPtr& graph)
{
    const bool initialized = ConstructAnimationGraph(graph) && graph->InitImpl(projectName.c_str());
    if (!initialized)
        OnAnimationGraphCreationFailed();
    return initialized;
}
}   // namespace f4m_14081e070

// @f4 0x14081e0e0
// IAnimationGraphManagerHolder::PopulateGraphNodesToTarget   ianimationgraphmanagerholder.cpp:522
namespace f4m_14081e0f0 {
class ExtraAnimGraphPreload;

bool IAnimationGraphManagerHolder_PopulateGraphNodesToTarget(const ExtraAnimGraphPreload*)
{
    return false;
}
}   // namespace f4m_14081e0f0

// @f4 0x14081e0f0
// IAnimationGraphManagerHolder::InitializeAnimationGraphVariables   ianimationgraphmanagerholder.cpp:531
namespace f4m_14081e100 {
class ExtraAnimGraphPreload;

bool IAnimationGraphManagerHolder_InitializeAnimationGraphVariables(const ExtraAnimGraphPreload*)
{
    return true;
}
}   // namespace f4m_14081e100

// @f4 0x14081e100
// IAnimationGraphManagerHolder::SetupAnimEventSinks   ianimationgraphmanagerholder.cpp:540
namespace f4m_14081e110 {
class ExtraAnimGraphPreload;

bool IAnimationGraphManagerHolder_SetupAnimEventSinks(const ExtraAnimGraphPreload*)
{
    return true;
}
}   // namespace f4m_14081e110

// @f4 0x14081e110
// IAnimationGraphManagerHolder::DoFailedToLoadGraph   ianimationgraphmanagerholder.cpp:547
namespace f4m_14081e120 {
// Does nothing (an empty override or callback).
void IAnimationGraphManagerHolder_DoFailedToLoadGraph()
{
}
}   // namespace f4m_14081e120

// @f4 0x14081e120
// IAnimationGraphManagerHolder::CreateAnimationChannels   ianimationgraphmanagerholder.cpp:554
namespace f4m_14081e130 {
class ExtraAnimGraphPreload;

bool IAnimationGraphManagerHolder_CreateAnimationChannels(const ExtraAnimGraphPreload*)
{
    return false;
}
}   // namespace f4m_14081e130

// @f4 0x14081e130
// IAnimationGraphManagerHolder::SetupAnimationChannels   ianimationgraphmanagerholder.cpp:563
namespace f4m_14081e140 {
class HeldTarget;

// src: reasoned name. A holder of a target object.
struct TargetHolder {
    HeldTarget* target;  // 00
};

bool BSAnimationGraphManager_RegisterChannels(HeldTarget* target, void* argument);  // the test on the target

// src: reasoned name (one instance of a functor template; the first parameter is unused). Runs the test on the held
// target with the argument; false without one.
bool IAnimationGraphManagerHolder_SetupAnimationChannels(void* owner, TargetHolder* holder, void* argument)
{
    if (holder->target) {
        return BSAnimationGraphManager_RegisterChannels(holder->target, argument);
    }
    return false;
}
}   // namespace f4m_14081e140

// @f4 0x14081e150
// IAnimationGraphManagerHolder::PostCreateAnimationGraphManager   ianimationgraphmanagerholder.cpp:576
namespace f4m_14081e160 {
// Does nothing (an empty override or callback).
void IAnimationGraphManagerHolder_PostCreateAnimationGraphManager()
{
}
}   // namespace f4m_14081e160

// @f4 0x14081e160
// IAnimationGraphManagerHolder::PostChangeAnimationManager   ianimationgraphmanagerholder.cpp:597
namespace f4m_14081e170 {
// Does nothing (an empty override or callback).
void IAnimationGraphManagerHolder_PostChangeAnimationManager()
{
}
}   // namespace f4m_14081e170

// @f4 0x14081e170
// IAnimationGraphManagerHolder::ShouldUpdateAnimation   ianimationgraphmanagerholder.cpp:604
namespace f4m_14081e180 {
class ExtraAnimGraphPreload;

bool IAnimationGraphManagerHolder_ShouldUpdateAnimation(const ExtraAnimGraphPreload*)
{
    return true;
}
}   // namespace f4m_14081e180

// @f4 0x14081e180
// IAnimationGraphManagerHolder::GetGraphVariableCacheSize   ianimationgraphmanagerholder.cpp:610
namespace f4m_14081e190 {
class TESObjectREFR;

int IAnimationGraphManagerHolder_GetGraphVariableCacheSize(const TESObjectREFR*)
{
    return 0;
}
}   // namespace f4m_14081e190

// @f4 0x14081e190
// IAnimationGraphManagerHolder::GetGraphVariableImpl   ianimationgraphmanagerholder.cpp:202
namespace f4m_14081e1a0 {
void IAnimationGraphManagerHolder_GetGraphVariableHelper_2();

void IAnimationGraphManagerHolder_GetGraphVariableImpl(void)
{
    IAnimationGraphManagerHolder_GetGraphVariableHelper_2();
    return;
}
}   // namespace f4m_14081e1a0

// @f4 0x14081e1a0
// IAnimationGraphManagerHolder::GetGraphVariableImpl   ianimationgraphmanagerholder.cpp:212
namespace f4m_14081e1b0 {
void IAnimationGraphManagerHolder_GetGraphVariableHelper_3();

void IAnimationGraphManagerHolder_GetGraphVariableImpl_2(void)
{
    IAnimationGraphManagerHolder_GetGraphVariableHelper_3();
    return;
}
}   // namespace f4m_14081e1b0

// @f4 0x14081e1b0
// IAnimationGraphManagerHolder::GetGraphVariableImpl   ianimationgraphmanagerholder.cpp:222
namespace f4m_14081e1c0 {
void IAnimationGraphManagerHolder_GetGraphVariableHelper_4();

void IAnimationGraphManagerHolder_GetGraphVariableImpl_3(void)
{
    IAnimationGraphManagerHolder_GetGraphVariableHelper_4();
    return;
}
}   // namespace f4m_14081e1c0

// @f4 0x14081e1c0
// IAnimationGraphManagerHolder::GetGraphVariableImpl   ianimationgraphmanagerholder.cpp:255
namespace f4m_14081e1d0 {
class ExtraAnimGraphPreload;

bool IAnimationGraphManagerHolder_GetGraphVariableImpl_4(const ExtraAnimGraphPreload*)
{
    return false;
}
}   // namespace f4m_14081e1d0

// @f4 0x14081e1d0
// IAnimationGraphManagerHolder::GetGraphVariableImpl   ianimationgraphmanagerholder.cpp:243
namespace f4m_14081e1e0 {
class ExtraAnimGraphPreload;

bool IAnimationGraphManagerHolder_GetGraphVariableImpl_5(const ExtraAnimGraphPreload*)
{
    return false;
}
}   // namespace f4m_14081e1e0

// @f4 0x14081e1e0
// IAnimationGraphManagerHolder::GetGraphVariableImpl   ianimationgraphmanagerholder.cpp:231
namespace f4m_14081e1f0 {
class ExtraAnimGraphPreload;

bool IAnimationGraphManagerHolder_GetGraphVariableImpl_6(const ExtraAnimGraphPreload*)
{
    return false;
}
}   // namespace f4m_14081e1f0

// @f4 0x14081e1f0
// IAnimationGraphManagerHolder::PreUpdateAnimationGraphManager   ianimationgraphmanagerholder.cpp:670
namespace f4m_14081e200 {
// Does nothing (an empty override or callback).
void IAnimationGraphManagerHolder_PreUpdateAnimationGraphManager()
{
}
}   // namespace f4m_14081e200

// @f4 0x14081e200
// IAnimationGraphManagerHolder::PostUpdateAnimationGraphManager   ianimationgraphmanagerholder.cpp:675
namespace f4m_14081e210 {
// Does nothing (an empty override or callback).
void IAnimationGraphManagerHolder_PostUpdateAnimationGraphManager()
{
}
}   // namespace f4m_14081e210

// @f4 0x14081e210
// IAnimationGraphManagerHolder::PreLoadAnimationGraphManager   ianimationgraphmanagerholder.cpp:680
namespace f4m_14081e220 {
// Does nothing (an empty override or callback).
void IAnimationGraphManagerHolder_PreLoadAnimationGraphManager()
{
}
}   // namespace f4m_14081e220

// @f4 0x14081e220
// IAnimationGraphManagerHolder::PostLoadAnimationGraphManager   ianimationgraphmanagerholder.cpp:685
namespace f4m_14081e230 {
// Does nothing (an empty override or callback).
void IAnimationGraphManagerHolder_PostLoadAnimationGraphManager()
{
}
}   // namespace f4m_14081e230

// @f4 0x14081e230
// IAnimationGraphManagerHolder::RevertAnimationGraphManager   ianimationgraphmanagerholder.cpp:692
namespace f4m_14081e240 {
// addr: 0x14081e240
// src: reasoned from disassembly; PC_PDB_2019 0x14081e240 (IAnimationGraphManagerHolder::RevertAnimationGraphManager)

class IAnimationGraphManagerHolder_14081e240;

// ResetVariableFunctor
struct ResetVariableFunctor_14081e240
{
    IAnimationGraphManagerHolder_14081e240* pHolder;
    bool bSuccess;
};

class BSAnimationGraphManager_14081e240
{
public:
    // BSAnimationGraphManager::RevertManager
    bool BSAnimationGraphManager_RevertManager();
    // BSAnimationGraphManager::ForEachAnimationGraph<ResetVariableFunctor>
    void BSAnimationGraphManager_ForEachAnimationGraph(ResetVariableFunctor_14081e240& arFunctor);
    // BSAnimationGraphManager::Activate
    bool BSAnimationGraphManager_Activate();
};

template <class T> class BSTSmartPointer_14081e240
{
public:
    T* pPtr;
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
};

class IAnimationGraphManagerHolder_14081e240
{
public:
    virtual ~IAnimationGraphManagerHolder_14081e240();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void SetAnimationGraphManagerActive(bool abActive);
    virtual void Unk_04(); virtual void Unk_05(); virtual void Unk_06(); virtual void Unk_07(); virtual void Unk_08();
    virtual void Unk_09(); virtual void Unk_10(); virtual void Unk_11(); virtual void Unk_12(); virtual void Unk_13();
    virtual void Unk_14(); virtual void Unk_15(); virtual void Unk_16(); virtual void Unk_17(); virtual void Unk_18();
    virtual void Unk_19(); virtual void Unk_20(); virtual void Unk_21(); virtual void Unk_22(); virtual void Unk_23();
    virtual void ModifyInitialAnimationState(BSTSmartPointer_14081e240<BSAnimationGraphManager_14081e240>& aspAnimGraphMgr);

    // IAnimationGraphManagerHolder::RevertAnimationGraphManager
    bool IAnimationGraphManagerHolder_RevertAnimationGraphManager(BSTSmartPointer_14081e240<BSAnimationGraphManager_14081e240>& aspAnimGraphMgr, bool abPerformModifyInitialAnimationStateC);
};

bool IAnimationGraphManagerHolder_14081e240::IAnimationGraphManagerHolder_RevertAnimationGraphManager(BSTSmartPointer_14081e240<BSAnimationGraphManager_14081e240>& aspAnimGraphMgr, bool abPerformModifyInitialAnimationStateC)
{
    bool bResult = aspAnimGraphMgr && aspAnimGraphMgr->BSAnimationGraphManager_RevertManager();
    if (bResult)
    {
        ResetVariableFunctor_14081e240 myresetFunctor = { this, true };
        aspAnimGraphMgr->BSAnimationGraphManager_ForEachAnimationGraph(myresetFunctor);
        bResult = myresetFunctor.bSuccess && aspAnimGraphMgr->BSAnimationGraphManager_Activate();
        if (bResult && abPerformModifyInitialAnimationStateC)
        {
            ModifyInitialAnimationState(aspAnimGraphMgr);
            SetAnimationGraphManagerActive(true);
        }
    }
    return bResult;
}
}   // namespace f4m_14081e240

// @f4 0x14081e2d0
// IAnimationGraphManagerLoadingTask::~IAnimationGraphManagerLoadingTask   ianimationgraphmanagerholder.cpp:716
namespace f4m_14081e2e0 {
extern "C" void* DAT_142d05e48;
extern "C" void* DAT_142d05f10;
extern "C" void BShkbHkxDB_QueuedHandles_dtor(void* self);

extern "C" void IAnimationGraphManagerLoadingTask_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142d05e48;
    *reinterpret_cast<void**>(p + 0x60) = &DAT_142d05f10;
    int32_t count = 1;
    uint8_t* q = p + 0x418;
    do {
        q -= 0x118;
        if (*reinterpret_cast<void**>(q) != nullptr) {
            *reinterpret_cast<void**>(q) = nullptr;
        }
        --count;
    } while (count >= 0);
    BShkbHkxDB_QueuedHandles_dtor(self);
}
}   // namespace f4m_14081e2e0

// @f4 0x14081e760
// IAnimationGraphManagerLoadingTask::CancelLoadingTask   ianimationgraphmanagerholder.cpp:818
namespace f4m_14081e770 {
extern "C" void* pIOManager;
extern "C" void IOManager_CancelTask(void* self, void* obj, uint32_t flags);

struct FUN_14081e770_Struct {
    uint8_t unk000[0x310];
    long unk310;
};

extern "C" void IAnimationGraphManagerLoadingTask_CancelLoadingTask(FUN_14081e770_Struct* self)
{
    if (self->unk310 == 0) {
        if (_InterlockedCompareExchange(&self->unk310, 4, 0) == 0) {
            IOManager_CancelTask(pIOManager, self, 0);
            return;
        }
    }
    if (self->unk310 == 1) {
        _InterlockedCompareExchange(&self->unk310, 4, 1);
    }
}
}   // namespace f4m_14081e770

// @f4 0x14081e7b0
// IAnimationGraphManagerLoadingTask::IAnimationGraphManagerLoadingTask   ianimationgraphmanagerholder.cpp:725
namespace f4m_14081e7c0 {
extern "C" {
extern uint8_t DAT_142d05e48;
extern uint8_t DAT_142d05f10;
void BShkbHkxDB_QueuedHandles_ctor(void* object, uint32_t value, uint32_t flags);
void BSStringT_Set(void* sub, void* context, uint32_t flags);
}

struct Sub_14081e7c0
{
    uint64_t unk000;  
    uint64_t unk008;  
    uint64_t unk010;  
    uint64_t unk018;  
    uint64_t unk020;  
    uint64_t unk028;  
    uint64_t unk030;  
    uint64_t unk038;  
    uint64_t unk040;  
    uint64_t unk048;  
    uint64_t unk050;  
    uint64_t unk058;  
    uint64_t unk060;  
    uint64_t unk068;  
    uint64_t unk070;  
    uint64_t unk078;  
    uint64_t unk080;  
    uint64_t unk088;  
    uint64_t unk090;  
    uint64_t unk098;  
    uint64_t unk0a0;  
    uint64_t unk0a8;  
    uint64_t unk0b0;  
    uint64_t unk0b8;  
    uint64_t unk0c0;  
    uint64_t unk0c8;  
    uint64_t unk0d0;  
    uint64_t unk0d8;  
    uint64_t unk0e0;  
    uint64_t unk0e8;  
    uint64_t unk0f0;  
    uint64_t unk0f8;  
    uint64_t unk100;  
    void* unk108;     
    uint32_t unk110;  
    uint32_t unk114;  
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
    void* unk220;     
    uint32_t unk228;  
    uint32_t unk22c;  
};

struct Task_14081e7c0
{
    void* unk000;             
    uint64_t unk008;          
    uint64_t unk010;          
    uint64_t unk018;          
    uint64_t unk020;          
    uint64_t unk028;          
    uint64_t unk030;          
    uint64_t unk038;          
    uint64_t unk040;          
    uint64_t unk048;          
    uint64_t unk050;          
    uint64_t unk058;          
    void* unk060;             
    uint64_t unk068;          
    uint64_t unk070;          
    uint64_t unk078;          
    uint64_t unk080;          
    uint64_t unk088;          
    uint64_t unk090;          
    uint64_t unk098;          
    uint64_t unk0a0;          
    uint64_t unk0a8;          
    uint64_t unk0b0;          
    uint64_t unk0b8;          
    uint64_t unk0c0;          
    uint64_t unk0c8;          
    uint64_t unk0d0;          
    uint64_t unk0d8;          
    Sub_14081e7c0 sub;        
    uint32_t unk310;          
};

Task_14081e7c0* IAnimationGraphManagerLoadingTask_ctor(Task_14081e7c0* task, void* context, uint32_t value)
{
    BShkbHkxDB_QueuedHandles_ctor(task, value, 0);
    Sub_14081e7c0* sub = &task->sub;
    task->unk000 = &DAT_142d05e48;
    task->unk060 = &DAT_142d05f10;
    sub->unk108 = 0;
    sub->unk110 = 0;
    sub->unk220 = 0;
    sub->unk228 = 0;
    task->unk310 = 0;
    BSStringT_Set(sub, context, 0);
    return task;
}
}   // namespace f4m_14081e7c0

// @f4 0x14081e830
// IAnimationGraphManagerLoadingTask::IAnimationGraphManagerLoadingTask   ianimationgraphmanagerholder.cpp:735
namespace f4m_14081e840 {
// addr: 0x14081e840
// src: RTTI, PC_PDB_2019 0x14081e840

extern const char DAT_142c4bb83[];
extern void* DAT_142d05e48[];
extern void* DAT_142d05f10[];

enum IO_TASK_PRIORITY_14081e840 {
    IO_TASK_PRIORITY_LOW = 0,
    IO_TASK_PRIORITY_NORMAL = 1,
    IO_TASK_PRIORITY_HIGH = 2
};

struct QueuedFile_14081e840;

struct BSStaticStringT260_14081e840 {
    char buffer[264];
    char* pString;
    uint32_t usLen;
    uint32_t pad;

    BSStaticStringT260_14081e840() throw() : pString(0), usLen(0) {}
    const char* c_str() const throw() { return pString ? pString : ""; }
};

bool BSStringT_Set(BSStaticStringT260_14081e840* apThis, const char* apText, size_t aLength) throw();

struct BSScrapArrayString_14081e840 {
    void* pAllocator;
    BSStaticStringT260_14081e840* pData;
    uint32_t uiCapacity;
    uint32_t pad14;
    uint32_t uiSize;

    uint32_t GetSize() const throw() { return uiSize; }
    const BSStaticStringT260_14081e840& operator[](uint32_t i) const throw() { return pData[i]; }
};

struct QueuedHandles_14081e840;
QueuedHandles_14081e840* BShkbHkxDB_QueuedHandles_ctor(QueuedHandles_14081e840* apThis, IO_TASK_PRIORITY_14081e840 aePriority, QueuedFile_14081e840* apFile) throw();

struct QueuedHandles_14081e840 {
    void** vftable;
    char pad08[0x58];
    void** vftablePostFlushNotify;
    char pad68[0x78];

    QueuedHandles_14081e840(IO_TASK_PRIORITY_14081e840 aePriority, QueuedFile_14081e840* apFile) throw() { BShkbHkxDB_QueuedHandles_ctor(this, aePriority, apFile); }
};

struct IAnimationGraphManagerLoadingTaskBase_14081e840 : QueuedHandles_14081e840 {
    IAnimationGraphManagerLoadingTaskBase_14081e840(IO_TASK_PRIORITY_14081e840 aePriority) throw() : QueuedHandles_14081e840(aePriority, 0)
    {
        vftable = DAT_142d05e48;
        vftablePostFlushNotify = DAT_142d05f10;
    }
};

struct IAnimationGraphManagerLoadingTask_14081e840 : IAnimationGraphManagerLoadingTaskBase_14081e840 {
    BSStaticStringT260_14081e840 ProjectFilenameA[2];
    uint32_t uiState;
    uint32_t pad314;

    IAnimationGraphManagerLoadingTask_14081e840(const BSScrapArrayString_14081e840& arProjectFilenameA, IO_TASK_PRIORITY_14081e840 aePriority) throw();
};

IAnimationGraphManagerLoadingTask_14081e840::IAnimationGraphManagerLoadingTask_14081e840(const BSScrapArrayString_14081e840& arProjectFilenameA, IO_TASK_PRIORITY_14081e840 aePriority) throw()
    : IAnimationGraphManagerLoadingTaskBase_14081e840(aePriority), uiState(0)
{
    uint32_t uiCount = 2;
    if (arProjectFilenameA.GetSize() < uiCount)
        uiCount = arProjectFilenameA.GetSize();
    for (uint32_t i = 0; i < uiCount; ++i)
        BSStringT_Set(&ProjectFilenameA[i], arProjectFilenameA[i].c_str(), 0);
}
}   // namespace f4m_14081e840

// @f4 0x14081e910
// IAnimationGraphManagerLoadingTask::IAnimationGraphManagerLoadingTask   ianimationgraphmanagerholder.cpp:750
namespace f4m_14081e920 {
// One graph name slot: a 0x118-byte record whose last fields are a name and a count.
struct GraphSlot_14081e920 {
    uint64_t unk00[33];
    const char* name;      // 0x108
    uint32_t count;        // 0x110
};

struct GraphLoadingTask_14081e920 {
    void* vtable;                  // 0x00
    uint8_t unk08[0x58];
    void* flushVtable;             // 0x60
    uint8_t unk68[0x78];
    GraphSlot_14081e920 slots[2];  // 0xe0
    uint32_t unk310;               // 0x310
};

extern void* DAT_142d05e48[];
extern void* DAT_142d05f10[];

void BShkbHkxDB_QueuedHandles_ctor(GraphLoadingTask_14081e920* task, uint32_t arg, uint32_t zero);
void BSStringT_Set(GraphSlot_14081e920* slot, const char* name, uint32_t zero);

// IAnimationGraphManagerLoadingTask constructor.  src: RTTI
GraphLoadingTask_14081e920* IAnimationGraphManagerLoadingTask_ctor_2(GraphLoadingTask_14081e920* task, GraphSlot_14081e920* source,
                                         uint32_t count, uint32_t arg)
{
    BShkbHkxDB_QueuedHandles_ctor(task, arg, 0);
    GraphSlot_14081e920* slot = task->slots;
    task->vtable = DAT_142d05e48;
    task->flushVtable = DAT_142d05f10;
    slot[0].name = 0;
    slot[0].count = 0;
    slot[1].name = 0;
    slot[1].count = 0;
    task->unk310 = 0;
    uint32_t n = count < 2 ? count : 2;
    for (uint32_t i = 0; i < n; ++i) {
        const char* name = source->name;
        BSStringT_Set(slot, name ? name : "", 0);
        ++slot;
        ++source;
    }
    return task;
}
}   // namespace f4m_14081e920

// @f4 0x14081e9e0
// IAnimationGraphManagerLoadingTask::SetDefaultTargets   ianimationgraphmanagerholder.cpp:758
namespace f4m_14081e9f0 {
void IAnimationGraphManagerHolder_SetAnimationGraphTargets(void* object, bool flag);  // the follow-up

// src: reasoned name. Gives virtual slot 22's answer.
class Slot22Source {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void* Get();  // 16 (reasoned name)
};

// src: reasoned name. Passes what virtual slot 22 gives to 0x14081daa0 with true.
void IAnimationGraphManagerLoadingTask_SetDefaultTargets(Slot22Source* source)
{
    IAnimationGraphManagerHolder_SetAnimationGraphTargets(source->Get(), true);
}
}   // namespace f4m_14081e9f0

// @f4 0x14081eac0
// IAnimationGraphManagerLoadingTask::DoOnCollectionFinished   ianimationgraphmanagerholder.cpp:834
namespace f4m_14081ead0 {
struct LockedObject_14081ead0
{
    uint8_t unk000[0x310];
    uint32_t lock;                  
};

extern void* DAT_1458cee90;

void BackgroundProcessThread_AddTask(void* manager, LockedObject_14081ead0* object);

void IAnimationGraphManagerLoadingTask_DoOnCollectionFinished(LockedObject_14081ead0* object)
{
    if (object->lock == 0 &&
        _InterlockedCompareExchange((long*)&object->lock, 1, 0) == 0)
    {
        void* manager = *(void**)((uint8_t*)DAT_1458cee90 + 0x1300);
        BackgroundProcessThread_AddTask(manager, object);
    }
}
}   // namespace f4m_14081ead0

// @f4 0x14081eb00
// IAnimationGraphManagerLoadingTask::ReportTaskFinished   ianimationgraphmanagerholder.cpp:843
namespace f4m_14081eb10 {
// Does nothing (an empty override or callback).
void IAnimationGraphManagerLoadingTask_ReportTaskFinished()
{
}
}   // namespace f4m_14081eb10

// @f4 0x14081eb10
// <lambda_181c3e484a88cdcd0ef4dba02adbde7c>::<lambda_181c3e484a88cdcd0ef4dba02adbde7c>   ianimationgraphmanagerholder.cpp:382
namespace f4m_14081eb20 {
void* lambda_181c3e48_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_14081eb20

// @f4 0x14081eb20
// <lambda_181c3e484a88cdcd0ef4dba02adbde7c>::operator()   ianimationgraphmanagerholder.cpp:379
namespace f4m_14081eb30 {
class Target_14081eb30
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void Begin();
    virtual void Apply(void* arg);
};

struct Wrapper_14081eb30
{
    Target_14081eb30* target;   // 0x00
};

int lambda_181c3e48_op_call(Wrapper_14081eb30* self, void* arg)
{
    Target_14081eb30* t = self->target;
    t->Begin();
    t->Apply(arg);
    return 1;
}
}   // namespace f4m_14081eb30

// @f4 0x14081eb70
// <lambda_f09aa8c38856ad524d396ea41d36b826>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14081eb80 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_f09aa8c3_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14081eb80

// @f4 0x14081ec00
// <lambda_f385ba4ea6d43e0a540d96719b18d68d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14081ec10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f385ba4e_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14081ec10

// @f4 0x14081ec50
// <lambda_f385ba4ea6d43e0a540d96719b18d68d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14081ec60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f385ba4e(ManagedObject* const& object)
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
}   // namespace f4m_14081ec60

// @f4 0x14081eee0
// BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::SetGraphVariableFunctor<NiPoint3> >   bsanimationgraphmanager.h:157
namespace f4m_14081eef0 {
// The thread's memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Takes the lock for the current thread (re-entrant).
void BSSpinLock_Lock(BSSpinLock* lock, const char* owner);

struct Point3 {
    float x;
    float y;
    float z;
};

// What each element is tested against, and whether any element passed.
struct ElementQuery {
    void* unk00;   // 00
    Point3 point;  // 08
    bool found;    // 14
};

struct Element;
// Tests one element against the query at the point.
bool BShkbAnimationGraph_SetVariableImpl(Element* element, ElementQuery* query, Point3* point);

struct ElementOwner {
    void* unk00;       // 00
    void* unk08;       // 08
    void* unk10;       // 10
    void* unk18;       // 18
    void* unk20;       // 20
    void* unk28;       // 28
    void* unk30;       // 30
    void* unk38;       // 38
    uint32_t elementCapacity;  // 40: the top bit is set while the elements are stored inline
    union {
        Element** heapElements;
        Element* localElements[1];
    } elementStorage;          // 48
    uint32_t elementCount;     // 50
    uint32_t unk54;            // 54
    void* unk58;       // 58
    void* unk60;       // 60
    void* unk68;       // 68
    void* unk70;       // 70
    void* unk78;       // 78
    void* unk80;       // 80
    void* unk88;       // 88
    void* unk90;       // 90
    void* unk98;       // 98
    void* unkA0;       // A0
    void* unkA8;       // A8
    void* unkB0;       // B0
    void* unkB8;       // B8
    void* unkC0;       // C0
    BSSpinLock elementLock;    // C8

    void BSAnimationGraphManager_ForEachAnimationGraph_2(ElementQuery* query);
};

// The memory context saved on entry, put back on exit.
struct MemoryContextScope {
    uint32_t savedContext;
};

// The lock held for the whole walk, released on exit.
struct SpinLockScope {
    BSSpinLock* lock;
};

// Tests every element against the query under the owner's lock; query->found becomes true if any element passes.
void ElementOwner::BSAnimationGraphManager_ForEachAnimationGraph_2(ElementQuery* query)
{
    MemoryContextScope contextScope = { etMemContextS };
    etMemContextS = 0x73;
    SpinLockScope locker = { &elementLock };
    BSSpinLock_Lock(locker.lock, NULL);
    for (uint32_t i = 0; i < elementCount; ++i) {
        Element** elements =
            (elementCapacity & 0x80000000) ? elementStorage.localElements : elementStorage.heapElements;
        Element* element = elements[i];
        if (element) {
            query->found = BShkbAnimationGraph_SetVariableImpl(element, query, &query->point) || query->found;
        }
    }
    // Releases the lock: the last release clears the owner before dropping the count.
    BSSpinLock* lock = locker.lock;
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    etMemContextS = contextScope.savedContext;
}
}   // namespace f4m_14081eef0

// @f4 0x14081eff0
// BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::SetGraphVariableFunctor<NiQuaternion> >   bsanimationgraphmanager.h:157
namespace f4m_14081f000 {
extern unsigned tls_index;                     // _tls_index
extern "C" __declspec(thread) int etMemContextS;   // thread-local allocation tag

extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const void* id);  // BSSpinLock::Lock  // src: PDB 1.10.155
extern "C" char BShkbAnimationGraph_SetVariableImpl_2(void* graph, const void* name, const void* value); // BShkbAnimationGraph::SetVariableImpl  // src: PDB 1.10.155

struct NiQuaternion {
    float x, y, z, w;
};

struct SetGraphVariableFunctor {       // src: PDB 1.10.155
    BSFixedString VariableName;        // 0x00
    NiQuaternion Variable;             // 0x08
    bool bSuccessful;                  // 0x18
};

struct GraphArray {
    uint32_t flags;                    // 0x00
    uint32_t pad;                      // 0x04
    union {
        void** pExternal;              // 0x08
        void* internal[1];             // 0x08
    } buffer;
    uint32_t size;                     // 0x10
};

struct BSAnimationGraphManager {       // src: PDB 1.10.155
    uint8_t pad0[0x40];
    GraphArray spGraphA;               // 0x40
    uint8_t pad1[0x70];                // 0x58 .. 0xc8
    BSSpinLock slUpdateLock;           // 0xc8
};

// Saves the thread-local allocation tag on entry.
struct TagGuard {
    int saved;
    TagGuard() : saved(etMemContextS) { etMemContextS = 0x73; }
};

// Holds the manager's update lock.
struct LockHolder {
    BSSpinLock* lock;
    LockHolder(BSAnimationGraphManager* manager) : lock(&manager->slUpdateLock) {}
};

// BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::SetGraphVariableFunctor<NiQuaternion> >  // src: PDB 1.10.155
void BSAnimationGraphManager_ForEachAnimationGraph_3(BSAnimationGraphManager* self, SetGraphVariableFunctor* functor)
{
    TagGuard guard;
    LockHolder holder(self);
    BSSpinLock_Lock(holder.lock, nullptr);

    for (unsigned int i = 0; i < self->spGraphA.size; ++i)
    {
        void** buffer = &self->spGraphA.buffer.internal[0];
        if (!(self->spGraphA.flags & 0x80000000u))
            buffer = self->spGraphA.buffer.pExternal;

        void* graph = buffer[i];
        if (graph != nullptr)
        {
            functor->bSuccessful = BShkbAnimationGraph_SetVariableImpl_2(graph, &functor->VariableName, &functor->Variable) || functor->bSuccessful;
        }
    }

    if (holder.lock != nullptr)
    {
        long lockCount = (long)holder.lock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            holder.lock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&holder.lock->lockCount, last, lockCount);
            etMemContextS = guard.saved;
            return;
        }
        _InterlockedDecrement((long*)&holder.lock->lockCount);
    }

    etMemContextS = guard.saved;
}
}   // namespace f4m_14081f000

// @f4 0x14081f100
// BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::SetGraphVariableFunctor<bool> >   bsanimationgraphmanager.h:157
namespace f4m_14081f110 {
extern unsigned tls_index;                     // _tls_index
extern "C" __declspec(thread) int etMemContextS;   // thread-local allocation tag

extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const void* id);  // BSSpinLock::Lock
extern "C" char BShkbAnimationGraph_SetVariableImpl_3(void* graph, const void* name, bool value); // BShkbAnimationGraph::SetVariableImpl

namespace AnimationSystemUtils {

template <class T>
struct SetGraphVariableFunctor {       // src: PDB 1.10.155
    BSFixedString VariableName;        // 0x00
    T Variable;                        // 0x08
    bool bSuccessful;                  // 0x09
};

}

struct GraphArray {
    uint32_t flags;                    // 0x00
    uint32_t pad;                      // 0x04
    union {
        void** pExternal;              // 0x08
        void* internal[1];             // 0x08
    } buffer;
    uint32_t size;                     // 0x10
};

// Saves the thread-local allocation tag on entry.
struct TagGuard {
    int saved;
    TagGuard() : saved(etMemContextS) { etMemContextS = 0x73; }
};

// Holds the manager's update lock.
struct LockHolder {
    BSSpinLock* lock;
    LockHolder(BSSpinLock* p) : lock(p) {}
};

struct BSAnimationGraphManager {       // src: PDB 1.10.155
    uint8_t pad0[0x40];
    GraphArray spGraphA;               // 0x40
    uint8_t pad1[0x70];                // 0x58 .. 0xc8
    BSSpinLock slUpdateLock;           // 0xc8

    // BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::SetGraphVariableFunctor<bool> >  // src: PC_PDB_2019 0x14081f110
    template <class T>
    void ForEachAnimationGraph(AnimationSystemUtils::SetGraphVariableFunctor<T>& arFunctor)
    {
        TagGuard guard;
        LockHolder holder(&slUpdateLock);
        BSSpinLock_Lock(holder.lock, nullptr);

        for (unsigned int i = 0; i < spGraphA.size; ++i)
        {
            void** buffer = &spGraphA.buffer.internal[0];
            if (!(spGraphA.flags & 0x80000000u))
                buffer = spGraphA.buffer.pExternal;

            void* graph = buffer[i];
            if (graph != nullptr)
            {
                arFunctor.bSuccessful = BShkbAnimationGraph_SetVariableImpl_3(graph, &arFunctor.VariableName, arFunctor.Variable) || arFunctor.bSuccessful;
            }
        }

        if (holder.lock != nullptr)
        {
            long lockCount = (long)holder.lock->lockCount;
            long last = lockCount - 1;
            if (last == 0)
            {
                holder.lock->owningThread = (unsigned)last;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&holder.lock->lockCount, last, lockCount);
                etMemContextS = guard.saved;
                return;
            }
            _InterlockedDecrement((long*)&holder.lock->lockCount);
        }

        etMemContextS = guard.saved;
    }
};

template void BSAnimationGraphManager::ForEachAnimationGraph<bool>(AnimationSystemUtils::SetGraphVariableFunctor<bool>& arFunctor);
}   // namespace f4m_14081f110

// @f4 0x14081f210
// BSAnimationGraphManager::ForEachAnimationGraph<ResetVariableFunctor>   bsanimationgraphmanager.h:157
namespace f4m_14081f220 {
// src: PC_PDB_2019 0x14081f220
// BSAnimationGraphManager::ForEachAnimationGraph<ResetVariableFunctor> (Shared/Animation/IAnimationGraphManagerHolder.cpp):
// under the update lock and the animation memory context, re-initialises the variables of every behaviour graph and
// records whether all of them succeeded.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BShkbAnimationGraph;
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PC_PDB_2019 (IAnimationGraphManagerHolder; slot 8 re-initialises a graph's variables)
class IAnimationGraphManagerHolder
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual bool InitializeAnimationGraphVariables(const BSTSmartPointer<BShkbAnimationGraph>& arspGraph) const;
};

// src: PC_PDB_2019 (ResetVariableFunctor)
struct ResetVariableFunctor
{
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph>& arspGraph)
    {
        bSuccessful = rHolder.InitializeAnimationGraphVariables(arspGraph) && bSuccessful;
        return BSContainer::kContinue;
    }

    const IAnimationGraphManagerHolder& rHolder;   // 00
    bool bSuccessful;                              // 08

private:
    ResetVariableFunctor& operator=(const ResetVariableFunctor&);
};

// src: PC_PDB_2019 (BSAnimationGraphManager)
class BSAnimationGraphManager
{
public:
    // ForEachAnimationGraph<ResetVariableFunctor>
    void BSAnimationGraphManager_ForEachAnimationGraph(ResetVariableFunctor& arFunctor) throw();

    uint64_t vtable;                    // 00 BSTEventSink<BSAnimationGraphEvent>
    uint32_t refCount;                  // 08 BSIntrusiveRefCounted
    uint32_t pad0C;
    uint8_t spBoundChannelA[0x18];      // 10
    uint8_t spBumpedChannelA[0x18];     // 28
    uint32_t spGraphCapacity;           // 40 BSTSmallArray: high bit set = local storage
    uint32_t pad44;
    BSTSmartPointer<BShkbAnimationGraph>* spGraphData;   // 48 heap pointer, or the local element
    uint32_t spGraphSize;               // 50
    uint32_t pad54;
    uint8_t spSubManagersA[0x18];       // 58
    uint8_t EventQueueA[0x18];          // 70
    uint8_t VariableCache[0x40];        // 88
    BSSpinLock slUpdateLock;            // c8
    BSSpinLock slDependentManagerLock;  // d0
    uint32_t uiActiveGraph;             // d8
    uint32_t uiGenerateDepth;           // dc
};

void BSAnimationGraphManager::BSAnimationGraphManager_ForEachAnimationGraph(ResetVariableFunctor& arFunctor) throw()
{
    MemoryContextScope context(0x73);
    BSAutoLock<BSSpinLock> locker(slUpdateLock);
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; i < spGraphSize && result == BSContainer::kContinue; ++i)
    {
        BSTSmartPointer<BShkbAnimationGraph>* graphs = (spGraphCapacity & 0x80000000)
            ? reinterpret_cast<BSTSmartPointer<BShkbAnimationGraph>*>(&spGraphData) : spGraphData;
        result = arFunctor(graphs[i]);
    }
}
}   // namespace f4m_14081f220

// @f4 0x14081f310
// BSAnimationGraphManager::ForEachAnimationGraph<<lambda_181c3e484a88cdcd0ef4dba02adbde7c> >   bsanimationgraphmanager.h:170
namespace f4m_14081f320 {
extern unsigned tls_index;                     // _tls_index
extern "C" __declspec(thread) int etMemContextS;   // thread-local allocation tag

extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const void* id);  // BSSpinLock::Lock  // src: PDB 1.10.155

class BShkbAnimationGraph;
class BSFixedString;
class NiAVObject;
struct BSAnimationGraphManager;
class BSAnimationGraphChannel;
template <class T> class BSTSmartPointer;
template <class T> class BSScrapArray;

// The animation-graph half of TESObjectREFR; slot 0x11 reads a graph variable as bool.  src: CommonLibF4 (TESObjectREFRs.h)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();                                                                       // 00
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& a_eventName);                                       // 01
    virtual void EventSuccessfullyProcessed();                                                                     // 02
    virtual void ModifyInitialAnimationStateImpl(const bool a_bModify);                                            // 03
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& a_animGraphMgr) const;     // 04
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager>& a_animGraphMgr);     // 05
    virtual bool PopulateGraphNodesToTarget(BSScrapArray<NiAVObject*>& a_nodesToAnimate) const;                    // 06
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph>& a_animGraph);                       // 07
    virtual bool InitializeAnimationGraphVariables(const BSTSmartPointer<BShkbAnimationGraph>& a_newGraph) const;  // 08
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph>& a_newGraph);                      // 09
    virtual void DoFailedToLoadGraph() const;                                                                      // 0A
    virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel>>& a_channels);      // 0B
    virtual void PostCreateAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& a_animGraphMgr);        // 0C
    virtual void PostChangeAnimationManager(const BSTSmartPointer<BSAnimationGraphManager>& a_newAnimGraphMgr,
        const BSTSmartPointer<BSAnimationGraphManager>& a_oldAnimGraphMgr);                                        // 0D
    virtual bool ShouldUpdateAnimation();                                                                          // 0E
    virtual unsigned int GetGraphVariableCacheSize() const;                                                        // 0F
    virtual bool GetGraphVariableImpl(unsigned int a_graphVarID, bool& a_out) const;                               // 11
    virtual bool GetGraphVariableImpl(unsigned int a_graphVarID, float& a_out) const;                              // 10
};

template <class T>
class BSTSmartPointer
{
public:
    T* pObject;  // 0x00
};

// The graphs of one manager, as a small array with one inline slot.  src: PDB 1.10.155
struct SpGraphArray
{
    uint32_t flags;                                                  // 0x00
    uint32_t pad;                                                    // 0x04
    union {
        void** pExternal;             // 0x08
        void* internal[1];            // 0x08
    } buffer;
    uint32_t size;                                                   // 0x10
    uint32_t pad2;                                                   // 0x14
};

struct BSAnimationGraphManager        // src: PDB 1.10.155
{
    uint8_t pad0[0x40];
    SpGraphArray spGraphA;           // 0x40
    uint8_t pad1[0x70];              // 0x58 .. 0xc8
    BSSpinLock slUpdateLock;         // 0xc8
};

// ForEachAnimationGraph's functor: captures the holder whose graphs are re-initialized.  src: PC_PDB_2019
struct SetAndReinitializeGraphManagerFunctor
{
    IAnimationGraphManagerHolder* holder;  // 0x00
};

// Saves the thread-local allocation tag on entry.
struct TagGuard
{
    int saved;
    TagGuard() : saved(etMemContextS) { etMemContextS = 0x73; }
};

// Holds the manager's update lock.
struct LockHolder
{
    BSSpinLock* lock;
    LockHolder(BSAnimationGraphManager* manager) : lock(&manager->slUpdateLock) {}
};

void BSAnimationGraphManager_ForEachAnimationGraph_4(BSAnimationGraphManager* self, const SetAndReinitializeGraphManagerFunctor* arFunctorC)
{
    TagGuard guard;
    LockHolder holder(self);
    BSSpinLock_Lock(holder.lock, nullptr);

    for (unsigned int i = 0; i < self->spGraphA.size; ++i)
    {
        BSTSmartPointer<BShkbAnimationGraph>* graphs =
            (BSTSmartPointer<BShkbAnimationGraph>*)self->spGraphA.buffer.internal;
        if (!(self->spGraphA.flags & 0x80000000u))
            graphs = (BSTSmartPointer<BShkbAnimationGraph>*)self->spGraphA.buffer.pExternal;

        IAnimationGraphManagerHolder* graphHolder = arFunctorC->holder;
        graphHolder->InitializeAnimationGraphVariables(graphs[i]);
        graphHolder->SetupAnimEventSinks(graphs[i]);
    }

    if (holder.lock != nullptr)
    {
        long lockCount = (long)holder.lock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            holder.lock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&holder.lock->lockCount, last, lockCount);
            etMemContextS = guard.saved;
            return;
        }
        _InterlockedDecrement((long*)&holder.lock->lockCount);
    }

    etMemContextS = guard.saved;
}
}   // namespace f4m_14081f320

// @f4 0x14081f430
// IAnimationGraphManagerHolder::GetGraphVariableHelper<int>   ianimationgraphmanagerholder.cpp:641
namespace f4m_14081f440 {
// src: reasoned name from the shape (a reference-counted engine object whose release is
// inlined; slot 0 of its vtable frees the object when the count reaches zero).

class NiRefObject
{
public:
    virtual void Delete(int flags); // 0x00

    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            Delete(1);
    }

private:
    long m_uiRefCount; // 0x08
};

struct VisitArgs
{
    void* target;  // 0x00
    void* data;    // 0x08
    bool result;   // 0x10
};

void BSAnimationGraphManager_VisitActiveGraph(void* object, VisitArgs* args);

class Getter
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual bool Get(NiRefObject** out);
};

bool IAnimationGraphManagerHolder_GetGraphVariableHelper_3(Getter* self, void* target, void* data)
{
    bool result = false;
    NiRefObject* object = 0;
    if (self->Get(&object))
    {
        VisitArgs args = { target, data, false };
        BSAnimationGraphManager_VisitActiveGraph(object, &args);
        result = args.result;
    }
    if (object)
        object->DecRefCount();
    return result;
}
}   // namespace f4m_14081f440

// @f4 0x14081f4b0
// IAnimationGraphManagerHolder::GetGraphVariableHelper<float>   ianimationgraphmanagerholder.cpp:641
namespace f4m_14081f4c0 {
// Forward declarations
struct BSFixedString;

struct IAnimationGraphManagerHolder
{
    void* _vftable;
};

struct BSAnimationGraphManager
{
    void* _vftable;
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    BSAnimationGraphManager* pPtr;
};

struct GetGraphVariableFunctor_float
{
    const BSFixedString* rVariableName;
    float* rVariable;
    char bSuccessful;
};

// VisitActiveGraph<GetGraphVariableFunctor<float>> // src: PDB 1.10.155
void BSAnimationGraphManager_VisitActiveGraph_2(BSAnimationGraphManager* pManager, GetGraphVariableFunctor_float* pFunctor);

// IAnimationGraphManagerHolder::GetGraphVariableHelper<float> // src: PDB 1.10.155
char __fastcall IAnimationGraphManagerHolder_GetGraphVariableHelper_4(
    IAnimationGraphManagerHolder* thisPtr,
    const BSFixedString* arVariable,
    float* arOut)
{
    void** vftable = (void**)thisPtr->_vftable;
    char bSuccessful = 0;
    BSTSmartPointerIntrusiveRefCount spmanager;
    spmanager.pPtr = nullptr;

    if (((char(*)(IAnimationGraphManagerHolder*, BSTSmartPointerIntrusiveRefCount*))vftable[0x20 / 8])(thisPtr, &spmanager))
    {
        GetGraphVariableFunctor_float getVariableFunctor;
        getVariableFunctor.rVariableName = arVariable;
        getVariableFunctor.rVariable = arOut;
        getVariableFunctor.bSuccessful = 0;
        BSAnimationGraphManager_VisitActiveGraph_2(spmanager.pPtr, &getVariableFunctor);
        bSuccessful = getVariableFunctor.bSuccessful;
    }

    BSAnimationGraphManager* pPtr = spmanager.pPtr;
    if (pPtr != nullptr && _InterlockedDecrement(&pPtr->refCount) == 0)
    {
        void** pVtbl = (void**)pPtr->_vftable;
        ((void(*)(BSAnimationGraphManager*, int))pVtbl[0])(pPtr, 1);
    }

    return bSuccessful;
}
}   // namespace f4m_14081f4c0

// @f4 0x14081f530
// IAnimationGraphManagerHolder::GetGraphVariableHelper<NiPoint3>   ianimationgraphmanagerholder.cpp:641
namespace f4m_14081f540 {
// src: reasoned name from the shape (a reference-counted engine object whose release is
// inlined; slot 0 of its vtable frees the object when the count reaches zero).

class NiRefObject
{
public:
    virtual void Delete(int flags); // 0x00

    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            Delete(1);
    }

private:
    long m_uiRefCount; // 0x08
};

struct VisitArgs
{
    void* target;  // 0x00
    void* data;    // 0x08
    bool result;   // 0x10
};

void BSAnimationGraphManager_VisitActiveGraph_3(void* object, VisitArgs* args);

class Getter
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual bool Get(NiRefObject** out);
};

bool IAnimationGraphManagerHolder_GetGraphVariableHelper(Getter* self, void* target, void* data)
{
    bool result = false;
    NiRefObject* object = 0;
    if (self->Get(&object))
    {
        VisitArgs args = { target, data, false };
        BSAnimationGraphManager_VisitActiveGraph_3(object, &args);
        result = args.result;
    }
    if (object)
        object->DecRefCount();
    return result;
}
}   // namespace f4m_14081f540

// @f4 0x14081f5b0
// IAnimationGraphManagerHolder::GetGraphVariableHelper<bool>   ianimationgraphmanagerholder.cpp:641
namespace f4m_14081f5c0 {
// src: reasoned name from the shape (a reference-counted engine object whose release is
// inlined; slot 0 of its vtable frees the object when the count reaches zero).

class NiRefObject
{
public:
    virtual void Delete(int flags); // 0x00

    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            Delete(1);
    }

private:
    long m_uiRefCount; // 0x08
};

struct VisitArgs
{
    void* target;  // 0x00
    void* data;    // 0x08
    bool result;   // 0x10
};

void BSAnimationGraphManager_VisitActiveGraph_4(void* object, VisitArgs* args);

class Getter
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual bool Get(NiRefObject** out);
};

bool IAnimationGraphManagerHolder_GetGraphVariableHelper_2(Getter* self, void* target, void* data)
{
    bool result = false;
    NiRefObject* object = 0;
    if (self->Get(&object))
    {
        VisitArgs args = { target, data, false };
        BSAnimationGraphManager_VisitActiveGraph_4(object, &args);
        result = args.result;
    }
    if (object)
        object->DecRefCount();
    return result;
}
}   // namespace f4m_14081f5c0

// @f4 0x14081f710
// BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>::ProcessBusyHandles<<lambda_f09aa8c38856ad524d396ea41d36b826> >   bsqueuedresourcecollection.h:192
namespace f4m_14081f720 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void BSResource_Streamer_RescheduleEntry_2(void*, void*, uint32_t);
}
extern void* DAT_1438ccfd0;

struct Element141c9e280 {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item141c9e280 {
    char pad[0xc];
    uint32_t state;
};

struct Group141c9e280 {
    char pad1[0x78];
    uint32_t count;
    char pad2[0xc];
    uint32_t flags;
    void* array;
    char pad3[0x30];
    uint32_t index;
};

uint32_t BSQueuedResourceCollection_ProcessBusyHandles(Group141c9e280* self, uint32_t* value)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element141c9e280* d1 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item141c9e280*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d2 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd0 + 0x200, item2, *value);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d3 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element141c9e280* d4 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace f4m_14081f720

// @f4 0x14081f830
// BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>::ProcessBusyHandles<<lambda_f385ba4ea6d43e0a540d96719b18d68d> >   bsqueuedresourcecollection.h:192
namespace f4m_14081f840 {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

struct Slot {
    RefTarget* target;
    uint32_t field_08;
    uint32_t field_0c;
    uint32_t next;
    uint32_t field_14;
};

struct SlotArray {
    uint32_t capacity;
    Slot* heapSlots;

    Slot* at(uint32_t index)
    {
        Slot* base = (capacity & 0x80000000) ? reinterpret_cast<Slot*>(&heapSlots) : heapSlots;
        return base + index;
    }
};

struct SlotTable {
    uint8_t field_00[0x78];
    int32_t count;
    uint8_t field_7c[0xc];
    SlotArray slots;
    uint8_t field_98[0x30];
    uint32_t firstUsed;
};

extern char* DAT_1438ccfd0;
void BSResource_EntryDBBase_ForceLoadEntry_2(void* owner, RefTarget* target);

// Releases every used slot of the table in chain order and returns the remaining count.
int BSQueuedResourceCollection_ProcessBusyHandles_2(SlotTable* table)
{
    uint32_t& head = table->firstUsed;
    uint32_t index = head;
    if (index != 0xffffffff) {
        do {
            RefTarget* first = table->slots.at(index)->target;
            if (first) {
                uint32_t firstKind = first->flags & 0x70000000;
                if (firstKind == 0x10000000 || firstKind == 0x20000000) {
                    RefTarget* target = table->slots.at(index)->target;
                    char* owner = DAT_1438ccfd0;
                    uint32_t kind = target->flags & 0x70000000;
                    if (kind == 0x10000000 || kind == 0x20000000) {
                        BSResource_EntryDBBase_ForceLoadEntry_2(owner + 0x100, target);
                        target->flags;
                    }
                }
            }
            index = table->slots.at(index)->next;
            head = index;
            --table->count;
        } while (index != 0xffffffff);
    }
    return table->count;
}
}   // namespace f4m_14081f840

// @f4 0x14081f930
// IAnimationGraphManagerHolder::SetGraphVariableHelper<int>   ianimationgraphmanagerholder.cpp:657
namespace f4m_14081f940 {
struct DataStore
{
    virtual ~DataStore();
    long references;
};

struct StoreHandle
{
    DataStore* store;

    StoreHandle() : store(0) {}

    void Release()
    {
        DataStore* object = store;
        if (object && _InterlockedDecrement(&object->references) == 0)
        {
            delete object;
        }
    }
};

struct NameLookup
{
    const void* name;
    uint32_t key;
    bool found;
};

void BSFixedString_ctor(const void** name, const char* text);
void BSFixedString_dtor(const void** name);
void BSAnimationGraphManager_ForEachAnimationGraph_5(DataStore* store, NameLookup* lookup);

struct StoreProvider
{
    virtual ~StoreProvider();
    virtual void Read();
    virtual void Write();
    virtual void Flush();
    virtual bool GetStore(StoreHandle& handle);

    bool IAnimationGraphManagerHolder_SetGraphVariableHelper_2(const char* name, const uint32_t& key);
};

bool StoreProvider::IAnimationGraphManagerHolder_SetGraphVariableHelper_2(const char* name, const uint32_t& key)
{
    bool found = false;
    StoreHandle handle;
    if (GetStore(handle))
    {
        NameLookup lookup;
        BSFixedString_ctor(&lookup.name, name);
        lookup.key = key;
        lookup.found = true;
        BSAnimationGraphManager_ForEachAnimationGraph_5(handle.store, &lookup);
        found = lookup.found;
        BSFixedString_dtor(&lookup.name);
    }
    handle.Release();
    return found;
}
}   // namespace f4m_14081f940

// @f4 0x14081fc80
// BSAnimationGraphManager::VisitActiveGraph<`anonymous namespace'::GetGraphVariableFunctor<int> >   bsanimationgraphmanager.h:183
namespace f4m_14081fc90 {
struct SceneObject;
struct ObjectQuery;

struct QueryState
{
    ObjectQuery* query;
    void* arguments;
    bool found;
};

struct QueryLock
{
    uint32_t owner;
    volatile long depth;
};

struct ObjectArray
{
    uint32_t capacity;
    union
    {
        SceneObject** heap;
        SceneObject* local[1];
    } storage;
    uint32_t size;

    SceneObject* Get(uint32_t index) const
    {
        if (index >= size)
            return 0;
        SceneObject* const* entries = capacity & 0x80000000 ? storage.local : storage.heap;
        return entries[index];
    }
};

struct Scene
{
    uint8_t sceneHeader[0x40];
    ObjectArray objects;
    uint8_t sceneState[0x70];
    QueryLock lock;
    uint64_t queryGeneration;
    uint32_t currentIndex;
};

extern __declspec(thread) int32_t etMemContextS;

void BSSpinLock_Lock(QueryLock* lock, uint32_t spinCount);
bool BShkbAnimationGraph_GetVariableImpl(SceneObject* object, ObjectQuery* query, void* arguments);

struct AllocationScope
{
    int32_t previous;

    void Enter(int32_t next)
    {
        previous = etMemContextS;
        etMemContextS = next;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

struct QueryLockScope
{
    QueryLock* lock;

    void Enter(QueryLock* target)
    {
        lock = target;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            long depth = lock->depth;
            long remaining = depth - 1;
            if (remaining == 0)
            {
                lock->owner = remaining;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->depth, remaining, depth);
            }
            else
                _InterlockedDecrement(&lock->depth);
        }
    }
};

void BSAnimationGraphManager_VisitActiveGraph(Scene* scene, QueryState* state)
{
    AllocationScope allocation;
    allocation.Enter(0x73);
    QueryLockScope scope;
    scope.Enter(&scene->lock);
    SceneObject* object = scene->objects.Get(scene->currentIndex);
    if (object)
        state->found = BShkbAnimationGraph_GetVariableImpl(object, state->query, state->arguments);
    scope.Leave();
    allocation.Leave();
}
}   // namespace f4m_14081fc90

// @f4 0x140820090
// BSScrapArray<NiAVObject *>::BSScrapArray<NiAVObject *>   bsscraparray.inl:35
namespace f4m_1408200a0 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSScrapArray_ctor(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_1408200a0

// @f4 0x140820100
// BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount> >::BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount> >   bsscraparray.inl:35
namespace f4m_140820110 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSScrapArray_ctor_2(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_140820110

// @f4 0x140820170
// BSTArray<NiAVObject *,BSScrapArrayAllocator>::BSTArray<NiAVObject *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_140820180 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSTArray_ctor(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_140820180

// @f4 0x1408201e0
// BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSScrapArr   bstarray.inl:56
namespace f4m_1408201f0 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSTArray_ctor_2(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_1408201f0

// @f4 0x140820250
// BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,   bstobjectarena.h:145
namespace f4m_140820260 {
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
}   // namespace f4m_140820260

// @f4 0x140820320
// AnimationSystemUtils::SetGraphVariableFunctor<int>::SetGraphVariableFunctor<int>   animationsystemutils.h:208
namespace f4m_140820330 {
// src: reasoned name. A named value: the name part, then an optional 32-bit value (+0x8, flag +0xc).
struct NamedOptionalValue_8 {
    char name[0x8];   // 00
    uint32_t value;    // 8
    bool present;      // c
};

void BSFixedString_ctor(void* name, const void* source);  // builds the name part

// src: reasoned name (a constructor, written out). Builds the name and takes the value; returns the object.
NamedOptionalValue_8* AnimationSystemUtils_SetGraphVariableFunctor_ctor(NamedOptionalValue_8* object, const void* source, const uint32_t* value)
{
    BSFixedString_ctor(object->name, source);
    uint32_t taken = *value;
    object->present = true;
    object->value = taken;
    return object;
}
}   // namespace f4m_140820330

// @f4 0x140820350
// AnimationSystemUtils::SetGraphVariableFunctor<float>::SetGraphVariableFunctor<float>   animationsystemutils.h:208
namespace f4m_140820360 {
// src: reasoned name. A named value: the name part, then an optional 32-bit value (+0x8, flag +0xc).
struct NamedOptionalValue_8 {
    char name[0x8];   // 00
    uint32_t value;    // 8
    bool present;      // c
};

void BSFixedString_ctor(void* name, const void* source);  // builds the name part

// src: reasoned name (a constructor, written out). Builds the name and takes the value; returns the object.
NamedOptionalValue_8* AnimationSystemUtils_SetGraphVariableFunctor_ctor_2(NamedOptionalValue_8* object, const void* source, const uint32_t* value)
{
    BSFixedString_ctor(object->name, source);
    uint32_t taken = *value;
    object->present = true;
    object->value = taken;
    return object;
}
}   // namespace f4m_140820360

// @f4 0x140820380
// AnimationSystemUtils::SetGraphVariableFunctor<NiPoint3>::SetGraphVariableFunctor<NiPoint3>   animationsystemutils.h:208
namespace f4m_140820390 {
extern "C" void BSFixedString_ctor(void* self, const void* other);

struct BSFixedString_140820390 {
    void* data;
};

struct Result_140820390 {
    BSFixedString_140820390 str;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint8_t unk14;
};

extern "C" Result_140820390* AnimationSystemUtils_SetGraphVariableFunctor_ctor_3(Result_140820390* self, const void* src, const uint32_t* extra)
{
    BSFixedString_ctor(&self->str, src);
    self->unk08 = extra[0];
    self->unk0c = extra[1];
    self->unk10 = extra[2];
    self->unk14 = 1;
    return self;
}
}   // namespace f4m_140820390

// @f4 0x1408203c0
// AnimationSystemUtils::SetGraphVariableFunctor<NiQuaternion>::SetGraphVariableFunctor<NiQuaternion>   animationsystemutils.h:208
namespace f4m_1408203d0 {
extern "C" void BSFixedString_ctor(void* self, const void* other);

struct FUN_1408203d0_Struct {
    BSFixedString name;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" FUN_1408203d0_Struct* AnimationSystemUtils_SetGraphVariableFunctor_ctor_4(FUN_1408203d0_Struct* self, const BSFixedString* name, const uint32_t* src)
{
    BSFixedString_ctor(&self->name, name);
    self->unk08 = src[0];
    self->unk0c = src[1];
    self->unk10 = src[2];
    self->unk14 = src[3];
    self->unk18 = 1;
    return self;
}
}   // namespace f4m_1408203d0

// @f4 0x140820400
// AnimationSystemUtils::SetGraphVariableFunctor<bool>::SetGraphVariableFunctor<bool>   animationsystemutils.h:208
namespace f4m_140820410 {
// src: reasoned name. A name followed by an optional byte (+8, flag +9).
struct NamedOptionalByte {
    void* name;    // 00
    uint8_t value; // 08
    bool present;  // 09
};

void BSFixedString_ctor(void* name, const void* source);  // builds the name

// src: reasoned name (a constructor, written out). Builds the name and takes the byte; returns the object.
NamedOptionalByte* AnimationSystemUtils_SetGraphVariableFunctor_ctor_5(NamedOptionalByte* object, const void* source, const uint8_t* value)
{
    BSFixedString_ctor(&object->name, source);
    uint8_t taken = *value;
    object->present = true;
    object->value = taken;
    return object;
}
}   // namespace f4m_140820410

// @f4 0x140820480
// BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::~BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSScrapAr   bstarray.inl:155
namespace f4m_140820490 {
// A refcounted object: vtable at +0, refcount at +8.
struct RefObject {
    virtual void Release(int flags);
    long refCount;
};

// The owning structure: an 8-byte lock, then the heap allocator block, then the element count.
struct BSTRefArray {
    BSSpinLock lock;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern void BSScrapArrayAllocator_Deallocate(BSTRefArray* array);
extern void* BSTArrayBase_dtor(void* sizeField);

void* BSTArray_dtor(BSTRefArray* self)
{
    RefObject** data = static_cast<RefObject**>(self->allocator.data);
    if (data) {
        unsigned int count = self->base.size;
        if (count != 0) {
            RefObject** it = data;
            size_t n = count;
            do {
                RefObject* object = *it;
                if (object && _InterlockedDecrement(&object->refCount) == 0) {
                    object->Release(1);
                }
                ++it;
            } while (--n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        self->base.size = 0;
    }
    return BSTArrayBase_dtor(&self->base.size);
}
}   // namespace f4m_140820490

// @f4 0x1408204f0
// BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>   bstobjectarena.h:149
namespace f4m_140820500 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct RefObj_140820500 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct Item_140820500 {
    RefObj_140820500* ptr;

    ~Item_140820500() {
        RefObj_140820500* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct Page_140820500 {
    Item_140820500 items[32];
    Page_140820500* next;
};

struct ChunkQueue_140820500 {
    uint64_t unk00;
    Page_140820500* head;
    Page_140820500** tailNext;
    Page_140820500* tail;
    Page_140820500* freeList;
    Item_140820500* headPtr;
    Item_140820500* curItem;
    uint32_t count;

    void PopFrontPage(Page_140820500* cur, Page_140820500* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue_140820500();
};

// Releases queued reference-counted object pointers and frees active and free-list pages.
// src: reasoned name
ChunkQueue_140820500::~ChunkQueue_140820500() {
    while (count != 0) {
        curItem->~Item_140820500();
        Page_140820500* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_140820500* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_140820500

// @f4 0x1408206c0
// `anonymous namespace'::GetGraphVariableFunctor<int>::operator()   ianimationgraphmanagerholder.cpp:623
namespace f4m_1408206d0 {
class TestedObject;

// src: reasoned name. A functor holding two arguments and the last answer.
struct TestWithArgsFunctor {
    void* first;   // 00
    void* second;  // 08
    bool result;   // 10
};

bool BShkbAnimationGraph_GetVariableImpl(TestedObject* object, void* first, void* second);  // the test

// src: reasoned name (one instance of a functor template). Tests the object with the stored arguments when there
// is one and keeps the answer.
void GetGraphVariableFunctor_op_call(TestWithArgsFunctor* functor, TestedObject** object)
{
    if (*object) {
        functor->result = BShkbAnimationGraph_GetVariableImpl(*object, functor->first, functor->second);
    }
}
}   // namespace f4m_1408206d0

// @f4 0x1408206f0
// `anonymous namespace'::GetGraphVariableFunctor<float>::operator()   ianimationgraphmanagerholder.cpp:623
namespace f4m_140820700 {
class TestedObject;

// src: reasoned name. A functor holding two arguments and the last answer.
struct TestWithArgsFunctor {
    void* first;   // 00
    void* second;  // 08
    bool result;   // 10
};

bool BShkbAnimationGraph_GetVariableImpl_2(TestedObject* object, void* first, void* second);  // the test

// src: reasoned name (one instance of a functor template). Tests the object with the stored arguments when there
// is one and keeps the answer.
void GetGraphVariableFunctor_op_call_2(TestWithArgsFunctor* functor, TestedObject** object)
{
    if (*object) {
        functor->result = BShkbAnimationGraph_GetVariableImpl_2(*object, functor->first, functor->second);
    }
}
}   // namespace f4m_140820700

// @f4 0x140820720
// `anonymous namespace'::GetGraphVariableFunctor<NiPoint3>::operator()   ianimationgraphmanagerholder.cpp:623
namespace f4m_140820730 {
class TestedObject;

// src: reasoned name. A functor holding two arguments and the last answer.
struct TestWithArgsFunctor {
    void* first;   // 00
    void* second;  // 08
    bool result;   // 10
};

bool BShkbAnimationGraph_GetVariableImpl_3(TestedObject* object, void* first, void* second);  // the test

// src: reasoned name (one instance of a functor template). Tests the object with the stored arguments when there
// is one and keeps the answer.
void GetGraphVariableFunctor_op_call_3(TestWithArgsFunctor* functor, TestedObject** object)
{
    if (*object) {
        functor->result = BShkbAnimationGraph_GetVariableImpl_3(*object, functor->first, functor->second);
    }
}
}   // namespace f4m_140820730

// @f4 0x140820750
// `anonymous namespace'::GetGraphVariableFunctor<bool>::operator()   ianimationgraphmanagerholder.cpp:623
namespace f4m_140820760 {
class TestedObject;

// src: reasoned name. A functor holding two arguments and the last answer.
struct TestWithArgsFunctor {
    void* first;   // 00
    void* second;  // 08
    bool result;   // 10
};

bool BShkbAnimationGraph_GetVariableImpl_4(TestedObject* object, void* first, void* second);  // the test

// src: reasoned name (one instance of a functor template). Tests the object with the stored arguments when there
// is one and keeps the answer.
void GetGraphVariableFunctor_op_call_4(TestWithArgsFunctor* functor, TestedObject** object)
{
    if (*object) {
        functor->result = BShkbAnimationGraph_GetVariableImpl_4(*object, functor->first, functor->second);
    }
}
}   // namespace f4m_140820760

// @f4 0x140820780
// AnimationSystemUtils::SetGraphVariableFunctor<int>::operator()   animationsystemutils.h:211
namespace f4m_140820790 {
struct Source_140820790;
struct Check_140820790;

bool BShkbAnimationGraph_SetVariableImpl_4(Source_140820790* source, Check_140820790* check, uint32_t value); // tests the source

struct Check_140820790
{
    uint32_t AnimationSystemUtils_SetGraphVariableFunctor_op_call(Source_140820790* const* source);

    uint64_t unk00;
    uint32_t value;  // 0x08
    bool     passed; // 0x0C
};

// Records whether any source passed so far; always returns 1.
uint32_t Check_140820790::AnimationSystemUtils_SetGraphVariableFunctor_op_call(Source_140820790* const* source)
{
    if (*source)
    {
        passed = BShkbAnimationGraph_SetVariableImpl_4(*source, this, value) || passed;
    }
    return 1;
}
}   // namespace f4m_140820790

// @f4 0x1408207d0
// AnimationSystemUtils::SetGraphVariableFunctor<float>::operator()   animationsystemutils.h:211
namespace f4m_1408207e0 {
struct Target;
struct TargetCheck;
bool BShkbAnimationGraph_SetVariableImpl_5(Target* target, TargetCheck* check, float range);

struct TargetCheck {
    uint32_t AnimationSystemUtils_SetGraphVariableFunctor_op_call_2(Target** target);

    uint64_t unk00;
    float range;
    bool found;
};

// Updates the found flag for the target; always continues.
uint32_t TargetCheck::AnimationSystemUtils_SetGraphVariableFunctor_op_call_2(Target** target) {
    Target* current = *target;
    if (current) {
        found = BShkbAnimationGraph_SetVariableImpl_5(current, this, range) || found;
    }
    return 1;
}
}   // namespace f4m_1408207e0

// @f4 0x140820820
// AnimationSystemUtils::SetGraphVariableFunctor<NiPoint3>::operator()   animationsystemutils.h:211
namespace f4m_140820830 {
class TestedElement;

// src: reasoned name. A visitor: what the test fills at +8 and whether any element passed, at +0x14.
struct AccumulatingVisitor {
    void* unk00;      // 00
    char result[0xc]; // 08
    bool any;         // 14
};

bool BShkbAnimationGraph_SetVariableImpl(TestedElement* element, AccumulatingVisitor* visitor, void* result);  // the test

// src: reasoned name (one instance of a visitor template). Runs the test on every element and remembers whether any
// passed; always asks for the next one.
uint32_t AnimationSystemUtils_SetGraphVariableFunctor_op_call_3(AccumulatingVisitor* visitor, TestedElement** element)
{
    if (*element) {
        visitor->any = BShkbAnimationGraph_SetVariableImpl(*element, visitor, visitor->result) || visitor->any;
    }
    return 1;
}
}   // namespace f4m_140820830

// @f4 0x140820870
// AnimationSystemUtils::SetGraphVariableFunctor<NiQuaternion>::operator()   animationsystemutils.h:211
namespace f4m_140820880 {
extern "C" bool BShkbAnimationGraph_SetVariableImpl_2(void* a1, void* a2, void* a3);

struct WorkItem
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    bool flag18;
};

int AnimationSystemUtils_SetGraphVariableFunctor_op_call_4(WorkItem* item, void** handle)
{
    if (*handle)
        item->flag18 = BShkbAnimationGraph_SetVariableImpl_2(*handle, item, &item->unk08) || item->flag18;
    return 1;
}
}   // namespace f4m_140820880

// @f4 0x1408208c0
// AnimationSystemUtils::SetGraphVariableFunctor<bool>::operator()   animationsystemutils.h:211
namespace f4m_1408208d0 {
struct AnimationGraph;

struct FixedString
{
    const char* data;
};

bool BShkbAnimationGraph_SetVariableImpl_3(AnimationGraph* graph, const FixedString& eventName, bool immediate);

struct AnimationEventVisitor
{
    FixedString eventName;
    bool immediate;
    bool handled;

    uint32_t AnimationSystemUtils_SetGraphVariableFunctor_op_call_5(AnimationGraph* const& graph);
};

uint32_t AnimationEventVisitor::AnimationSystemUtils_SetGraphVariableFunctor_op_call_5(AnimationGraph* const& graph)
{
    if (graph)
        handled = BShkbAnimationGraph_SetVariableImpl_3(graph, eventName, immediate) || handled;
    return 1;
}
}   // namespace f4m_1408208d0

// @f4 0x140820910
// ResetVariableFunctor::operator()   ianimationgraphmanagerholder.cpp:471
namespace f4m_140820920 {
// src: reasoned name. An object asked a yes/no question (vtable slot 8).
class AskedObject {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual bool Ask();  // 40
};

// src: reasoned name. A visitor: the object asked and a running "all" answer.
struct AllAnswersVisitor {
    AskedObject* object;  // 00
    bool all;             // 08
};

// src: reasoned name (one instance of a visitor template). Keeps the answer true only while the object says yes;
// always asks for the next one.
uint32_t ResetVariableFunctor_op_call(AllAnswersVisitor* visitor)
{
    visitor->all = visitor->object->Ask() && visitor->all;
    return 1;
}
}   // namespace f4m_140820920

// @f4 0x140820960
// BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_140820970 {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: modding community (BSTSmartPointer with the intrusive reference count: one counted reference)
struct IntrusiveCountedPointer {
    IntrusiveCountedObject* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one intrusively counted
// reference, written out). Drops the reference, deleting the object when it was the last, and returns the holder's
// memory to the engine heap when bit 0 of flags is set.
IntrusiveCountedPointer* BSTSmartPointer_scalar_deleting_destructor(IntrusiveCountedPointer* holder, uint32_t flags)
{
    IntrusiveCountedObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_140820970

// @f4 0x1408209d0
// BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_1408209e0 {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: modding community (BSTSmartPointer with the intrusive reference count: one counted reference)
struct IntrusiveCountedPointer {
    IntrusiveCountedObject* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one intrusively counted
// reference, written out). Drops the reference, deleting the object when it was the last, and returns the holder's
// memory to the engine heap when bit 0 of flags is set.
IntrusiveCountedPointer* BSTSmartPointer_scalar_deleting_destructor_2(IntrusiveCountedPointer* holder, uint32_t flags)
{
    IntrusiveCountedObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_1408209e0

// @f4 0x140820a40
// IAnimationGraphManagerHolder::`scalar deleting destructor'
namespace f4m_140820a50 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d05d68;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IAnimationGraphManagerHolder_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d05d68;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140820a50

// @f4 0x140820a90
// IAnimationGraphManagerLoadingTask::`scalar deleting destructor'
namespace f4m_140820aa0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    void* m60; // +0x60
    uint8_t pad68[0x3b0];
    unsigned char m418; // +0x418
};

struct Object2
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d05e48[];
extern unsigned char DAT_142d05f10[];
extern unsigned char DAT_1438cc980[];
void* BShkbHkxDB_QueuedHandles_dtor(void*, int, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* IAnimationGraphManagerLoadingTask_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d05e48;
    apArg1->m60 = DAT_142d05f10;
    int cur = 1;
    void* cur2 = &apArg1->m418;
    do
    {
        Object2* sub = (Object2*)((uint8_t*)cur2 - 0x118);
        if (sub->m0 != 0)
        {
            sub->m0 = 0;
        }
        cur = cur - 1;
        cur2 = sub;
    } while ((cur) >= 0);
    BShkbHkxDB_QueuedHandles_dtor(apArg1, apArg2, cur);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140820aa0

// @f4 0x140820b30
// BSTArray<NiAVObject *,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_140820b40 {
// One stored element: a single pointer.
struct PointerEntry
{
    void* value;
};

// The allocator state of a scrap-heap array: the heap, the block and how many elements fit.
class BSScrapArrayAllocator
{
public:
    void* scratchHeap;       // 0x00
    PointerEntry* entries;   // 0x08
    uint32_t capacity;       // 0x10
};

// The array object: the allocator state followed by the element count.
struct PointerArray
{
    BSScrapArrayAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x18
};

// Appends a copy of `entry`, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Add(PointerArray* array, const PointerEntry& entry)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(entry));
    PointerEntry* slot = array->storage.entries + index;
    new (slot) PointerEntry(entry);
    return index;
}
}   // namespace f4m_140820b40

// @f4 0x140820b90
// BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_140820ba0 {
char* BSTObjectArena_Reserve();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_Add(char* arg0, char* arg1)
{
    char* result1 = BSTObjectArena_Reserve();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arg1);
        if (value3 != 0) {
            long value4 = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
        }
    }
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg0 + 0x38));
    uint32_t value7 = value6 - 1;
    return value7;
}
}   // namespace f4m_140820ba0

// @f4 0x140820bd0
// BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140820be0 {
// The block of a BSTArray on the scrap heap: the heap, then the data.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : scrapHeap(0), data(0), capacity(0) {}

    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

// A reference-counted object deleted through its virtual destructor.
class ScrapArrayRefObject {
public:
    virtual ~ScrapArrayRefObject();

    volatile long refCount;
};

// A BSTArray of smart pointers on the scrap heap.
struct RefObjectScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSScrapArrayAllocator_Deallocate(RefObjectScrapArray* array);  // frees the allocator's block

// src: reasoned name (releases every item, optionally frees the block, and empties the array)
void BSTArray_Clear(RefObjectScrapArray* array, bool freeMemory)
{
    ScrapArrayRefObject** entry = static_cast<ScrapArrayRefObject**>(array->allocator.data);
    if (entry) {
        if (array->base.size) {
            uint64_t remaining = array->base.size;
            do {
                ScrapArrayRefObject* object = *entry;
                if (object && _InterlockedDecrement(&object->refCount) == 0)
                    delete object;
                ++entry;
            } while (--remaining);
        }
        if (freeMemory)
            BSScrapArrayAllocator_Deallocate(array);
        array->base.size = 0;
    }
}
}   // namespace f4m_140820be0

// @f4 0x140820c50
// BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_140820c60 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct RefObj_140820c60 {
    virtual ~RefObj_140820c60();
    long refCount;

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct Item_140820c60 {
    RefObj_140820c60* ptr;

    ~Item_140820c60() {
        RefObj_140820c60* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page_140820c60 {
    Item_140820c60 items[32];
    Page_140820c60* next;
};

struct ChunkQueue_140820c60 {
    uint64_t unk00;
    Page_140820c60* head;
    Page_140820c60** tailNext;
    Page_140820c60* tail;
    Page_140820c60* freeList;
    Item_140820c60* headPtr;
    Item_140820c60* curItem;
    uint32_t count;

    void PopFrontPage(Page_140820c60* cur, Page_140820c60* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining smart-pointer items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_140820c60::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_140820c60();
        Page_140820c60* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_140820c60* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_140820c60

// @f4 0x140820db0
// BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140820dc0 {
// src: reasoned name. A counted object (count at +8), deleted through its virtual destructor at zero.
class StackedCounted0 {
public:
    virtual ~StackedCounted0();
    long refCount;  // 08
};

// src: reasoned name. A stack of counted pointers kept in 0x100-byte blocks: the block at +8, the top at +0x30 and
// the count at +0x38.
struct CountedPointerStack0 {
    void* unk00;                  // 00
    char* block;                  // 08
    char unk10[0x20];
    StackedCounted0** top;  // 30
    uint32_t count;               // 38
};

void BSTObjectArena_RemoveHeadPage(CountedPointerStack0* stack, bool flag);  // moves to the next block

// src: reasoned name (one instance of a pop template). Drops the top pointer's reference, steps past it (moving to
// the next block at the end of this one) and counts one entry less.
void BSTObjectArena_ClearFront(CountedPointerStack0* stack, bool flag)
{
    StackedCounted0* object = *stack->top;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    ++stack->top;
    if (reinterpret_cast<char*>(stack->top) >= stack->block + 0x100) {
        BSTObjectArena_RemoveHeadPage(stack, flag);
    }
    --stack->count;
}
}   // namespace f4m_140820dc0

// @f4 0x140820e10
// BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140820e20 {
// src: modding community (NiRefObject: virtual destructor, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08
};

// src: modding community (NiPointer: drops its reference when it goes away)
class NiPointer {
public:
    ~NiPointer()
    {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    NiRefObject* object;
};

// src: reasoned name. An array of NiPointers whose block sits at +8.
class NiPointerArray {
public:
    void BSTArray_DestructItems(uint32_t start, uint32_t count);

    void* unk00;      // 00
    NiPointer* data;  // 08
};

// Destroys count pointers from index start, dropping their references.
void NiPointerArray::BSTArray_DestructItems(uint32_t start, uint32_t count)
{
    NiPointer* item = data + start;
    for (uint32_t i = 0; i < count; ++i) {
        item[i].~NiPointer();
    }
}
}   // namespace f4m_140820e20

// @f4 0x140820e70
// BSTArray<NiAVObject *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140820e80 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140820e80 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140820e80::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140820e80

// @f4 0x140820eb0
// BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140820ec0 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140820ec0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_2(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140820ec0::BSTArray_InitialReserve_2(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140820ec0

// @f4 0x140820f50
// BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140820f60 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_140820f60

// @f4 0x140820fd0
// BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_140820fe0 {
// src: reasoned name. The allocator embedded at the start of the pool; 0x141b138a0 is its Allocate(size).
class EmbeddedPoolHeap {
public:
    void* BSTObjectArenaScrapAlloc_Allocate(size_t size);

    void* unk00;  // 00
};

// src: reasoned name. One pool block: 32 items of 8 bytes, then the link to the next block.
struct PoolBlock8 {
    char items[0x100];  // 000
    PoolBlock8* next;   // 100
};

// src: reasoned name. A pool of 8-byte items carved out of linked blocks.
struct ItemPool8 {
    EmbeddedPoolHeap heap;    // 00
    void* unk08;              // 08
    PoolBlock8** tail;        // 10  link field of the last block
    PoolBlock8* current;      // 18  block items are taken from
    PoolBlock8* freeBlocks;   // 20  blocks to reuse
    char* cursor;             // 28  next free item in the current block
    PoolBlock8* first;        // 30
    uint32_t count;           // 38
};

// src: reasoned name (one instance of a block-pool template). Returns room for one more item, starting a new
// block (reused or from the embedded allocator) when the current one is full.
void* BSTObjectArena_Reserve(ItemPool8* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 0x100) {
        PoolBlock8* block = pool->freeBlocks;
        if (block) {
            pool->freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock8*>(pool->heap.BSTObjectArenaScrapAlloc_Allocate(sizeof(PoolBlock8)));
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    char* item = pool->cursor;
    ++pool->count;
    pool->cursor = item + 8;
    return item;
}
}   // namespace f4m_140820fe0

// @f4 0x142a6ca40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a6ca50 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a6ca50

// @f4 0x142a6ca50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a6ca60 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a6ca60

// @f4 0x142a6ca60
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a6ca70 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a6ca70

// @f4 0x142bc2ae0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc2af0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bc2af0

// @f4 0x142bc2af0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc2b00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc2b00
