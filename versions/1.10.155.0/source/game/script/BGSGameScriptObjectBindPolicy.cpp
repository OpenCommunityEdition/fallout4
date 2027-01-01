#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <string.h>
#include "BSScrapArray.h"
#include "NiObject.h"
#include <atomic>

// @f4 0x14131be10
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_14131be20 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14131be20

// @f4 0x14131be30
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_14131be40 {
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy;
}

bool lambda_3763db3e_op_call(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace f4m_14131be40

// @f4 0x14131be70
// <lambda_fe69b2fa56aedfcab29c8a442030958c>::operator()   bgsbasealias.h:166
namespace f4m_14131be80 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_fe69b2fa_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14131be80

// @f4 0x14131bea0
// <lambda_fe69b2fa56aedfcab29c8a442030958c>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_14131beb0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_fe69b2fa(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14131beb0

// @f4 0x14131c300
// GameScript::ObjectBindPolicy::StartSaveLoad   bgsgamescriptobjectbindpolicy.cpp:692
namespace f4m_14131c310 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_14131c310 {
    uint8_t unk00[0x50];
    BSSpinLock lock;
    uint8_t flag58;
    uint8_t flag59;
};

void GameScript_ObjectBindPolicy_StartSaveLoad(Obj_14131c310* self) {
    LockGuard guard(&self->lock);
    self->flag58 = 0;
    self->flag59 = 1;
}
}   // namespace f4m_14131c310

// @f4 0x14131c360
// GameScript::ObjectBindPolicy::EndSaveLoad   bgsgamescriptobjectbindpolicy.cpp:703
namespace f4m_14131c370 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_14131c370 {
    uint8_t unk00[0x50];
    BSSpinLock lock;
    uint8_t flag58;
    uint8_t flag59;
};

extern "C" void GameScript_ObjectBindPolicy_ResolveScriptProperties(Obj_14131c370* self);

void GameScript_ObjectBindPolicy_EndSaveLoad(Obj_14131c370* self) {
    LockGuard guard(&self->lock);
    self->flag59 = 0;
    GameScript_ObjectBindPolicy_ResolveScriptProperties(self);
}
}   // namespace f4m_14131c370

// @f4 0x14131c3c0
// GameScript::ObjectBindPolicy::ResetAllScripts   bgsgamescriptobjectbindpolicy.cpp:711
namespace f4m_14131c3d0 {
// BSTScatterTableEntry<unsigned __int64, unsigned __int64, BSTSetKeyValuePolicy>  // src: PDB 1.10.155
struct ObjectBindEntry14031c3d0 {
    unsigned __int64 Item;                 // 00
    ObjectBindEntry14031c3d0* pNext;       // 08
};

// BSTSet<unsigned __int64, BSTScatterTableDefaultHashPolicy>  // src: PDB 1.10.155
struct InitiallyLoadedObjects14031c3d0 {
    char pad00[0x0C];
    unsigned int uiSize;                   // 0C
    char pad10[0x18];
    ObjectBindEntry14031c3d0* pTable;      // 28
};

// GameScript::ObjectBindPolicy::InitScripts  // src: PDB 1.10.155
extern void GameScript_ObjectBindPolicy_InitScripts(void* aThis, unsigned __int64 aItem) throw();

namespace GameScript {

// src: PC_PDB_2019 0x14131c3d0
class ObjectBindPolicy {
public:
    void ResetAllScripts();

private:
    char base00[0x50];
    BSSpinLock kQueueLock;                                  // 50
    bool bResolveCalled;                                    // 58
    bool bIgnoringClear;                                    // 59
    bool bInitialLoadDone;                                  // 5A
    char pad5B[5];
    char kQueuedObjects[0x30];                              // 60
    char kQueuedAliases[0x18];                              // 90
    InitiallyLoadedObjects14031c3d0 kInitiallyLoadedObjects; // A8
};

} // namespace GameScript

// src: PC_PDB_2019 0x14131c3d0
void GameScript::ObjectBindPolicy::ResetAllScripts()
{
    BSAutoLock<BSSpinLock> guard(kQueueLock);

    ObjectBindEntry14031c3d0* pTable = kInitiallyLoadedObjects.pTable;
    ObjectBindEntry14031c3d0* current = nullptr;
    ObjectBindEntry14031c3d0* scanEnd = nullptr;
    ObjectBindEntry14031c3d0* end;

    if (pTable != nullptr) {
        current = kInitiallyLoadedObjects.pTable;
        scanEnd = &pTable[kInitiallyLoadedObjects.uiSize];
        while (current < scanEnd ? current->pNext == nullptr : false)
            ++current;
    }
    if (kInitiallyLoadedObjects.pTable != nullptr)
        end = &pTable[kInitiallyLoadedObjects.uiSize];
    else
        end = nullptr;

    while (current != end) {
        GameScript_ObjectBindPolicy_InitScripts(this, current->Item);
        do
            ++current;
        while (current < scanEnd && current->pNext == nullptr);
    }
}
}   // namespace f4m_14131c3d0

// @f4 0x14131c570
// GameScript::ObjectBindPolicy::ResolveNPCTemplate   bgsgamescriptobjectbindpolicy.cpp:733
namespace f4m_14131c580 {
// BSScript::ObjectBindPolicy::ResolveNPCTemplate
// src: PDB 1.10.155

struct BSTSmartPointerIntrusiveRefCount;

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;

extern void* GameScript_GetScriptedNPCBase(void* a_form);
extern void MemoryManager_UpdateInitState(char* a_manager, unsigned int* a_flags);
extern void MemoryManager_Deallocate(void* a_manager, void* a_memory, bool a_flag);
extern void BSTArrayBase_ctor(void* a_base);
extern void BSTArrayBase_dtor(void* a_base);

class BSFixedString {
public:
    ~BSFixedString();

private:
    void* m_data;
};

class NamedEntryList1426ff320 {
public:
    void Clear();
};

class TESForm {
public:
    bool IsCreated() const;
};

class BSScrapArrayAllocator {
public:
    void Deallocate();
};

class LookupManager;

class ObjectLookup {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual LookupManager* GetLookupManager();
};

class LookupManager {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual uint64_t GetObjectHandle(uint32_t a_type, TESForm* a_form);
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual TESForm* LookupForm(uint32_t a_type, uint64_t a_handle);
};

namespace BSScript {

class BoundScript : public NamedEntryList1426ff320 {
public:
    long refCount;
    int32_t unk04;
    BSFixedString name;
};

}  // namespace BSScript

template <class T, class TRefCountPolicy>
class BSTSmartPointer {
public:
    T* m_ptr;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator {
public:
    BSScrapArray() : m_unk00(0), m_data(0), m_capacity(0) { BSTArrayBase_ctor(&m_base); }

    void* m_unk00;
    T* m_data;
    uint32_t m_capacity;
    uint32_t m_unk14;
    BSTArrayBase m_base;
};

namespace BSScript {

class ObjectBindPolicy {
public:
    void GetBoundInfoDiff(uint64_t a_handle,
        BSScrapArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>>& a_diff) const;
    void AddBoundInfo(uint64_t a_handle,
        const BSScrapArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>>& a_diff);

    void* m_unk00;
    void* m_unk08;
};

}  // namespace BSScript

void GameScript_ObjectBindPolicy_ResolveNPCTemplate(BSScript::ObjectBindPolicy* a_self, uint64_t a_handle)
{
    typedef BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> BoundScriptPointer;
    typedef BSScrapArray<BoundScriptPointer> BoundScriptArray;

    ObjectLookup* lookup = static_cast<ObjectLookup*>(a_self->m_unk08);
    LookupManager* manager = lookup->GetLookupManager();
    TESForm* form = manager->LookupForm(0x2D, a_handle);
    if (!form)
        return;
    if (form->IsCreated())
        return;
    TESForm* base = static_cast<TESForm*>(GameScript_GetScriptedNPCBase(form));
    if (!base)
        return;
    if (base == form)
        return;

    uint64_t baseHandle = manager->GetObjectHandle(0x2D, base);
    BoundScriptArray diff;
    a_self->GetBoundInfoDiff(baseHandle, diff);
    a_self->AddBoundInfo(a_handle, diff);

    BoundScriptPointer* p = diff.m_data;
    if (p) {
        if (diff.m_base.size) {
            uint64_t n = diff.m_base.size;
            do {
                BSScript::BoundScript* object = p->m_ptr;
                if (object) {
                    if (_InterlockedDecrement(&object->refCount) == 0) {
                        object->Clear();
                        object->name.~BSFixedString();
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
                    }
                }
                ++p;
            } while (--n);
        }
        diff.Deallocate();
        diff.m_base.size = 0;
    }
    BSTArrayBase_dtor(&diff.m_base);
}
}   // namespace f4m_14131c580

// @f4 0x14131c7b0
// GameScript::ObjectBindPolicy::EnsureBaseDataLoaded   bgsgamescriptobjectbindpolicy.cpp:769
namespace f4m_14131c7c0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager* self, void* apMem, bool abAlignmentRequired) throw();
extern void BSTArrayBase_ctor(BSTArrayBase* self) throw();
extern void BSTArrayBase_dtor(BSTArrayBase* self) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase* self, void* arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize) throw();
extern void BSScript_BoundScript_ClearProperties(void* self) throw();

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable.  src: RTTI
extern const void* DAT_142c49db8[];

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* data;
};

class BSScrapArrayAllocator {
public:
    void Deallocate() throw();
    void* pAllocator;
    void* data;
    uint32_t capacity;
};

struct ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() throw() {
        pAllocator = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    ~BSScrapArray() throw() {
        if (data) {
            T* p = static_cast<T*>(data);
            uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i)
                p[i].~T();
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    void reserve(uint32_t auiSize) {
        ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, &functor, auiSize, sizeof(T));
    }
    void push_back(const T& item) throw() {
        ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject) throw() { _InterlockedIncrement(&apObject->refCount); }
    template <class T>
    static void Release(T* apObject) throw() {
        if (apObject && _InterlockedDecrement(&apObject->refCount) == 0)
            delete apObject;
    }
};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pObject(other.pObject) {
        if (pObject)
            RefCount::Acquire(pObject);
    }
    ~BSTSmartPointer() throw() {
        RefCount::Release(pObject);
    }
    T* get() const { return pObject; }
    operator bool() const { return pObject != 0; }
    T* pObject;
};

namespace BSScript {
class BoundScript {
public:
    ~BoundScript() throw() { BSScript_BoundScript_ClearProperties(this); }
    static void operator delete(void* p) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, p, false);
    }
    volatile long refCount;
    BSFixedString sClassName;
};

class MergedBoundScript {
public:
    MergedBoundScript(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arChild) : spChildScript(arChild) {}
    ~MergedBoundScript() throw() {}
    BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> spChildScript;
    BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> spParentScript;
};

class IObjectHandlePolicy {
public:
    virtual void Unk00();
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle);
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
    virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 auiHandle);
};

class IVirtualMachine {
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
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

class ObjectBindPolicy {
public:
    virtual ~ObjectBindPolicy();
    IVirtualMachine* pVM;
};
}

class TESForm {
public:
    uint8_t pad00[0x14];
    uint32_t formID;
};

namespace GameScript {
class FragmentSystem {
public:
    bool GetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>& arBoundScript) const throw();
};

class ObjectBindPolicy : public BSScript::ObjectBindPolicy {
public:
    void InitScripts(unsigned __int64 auiCObjHandle) throw();
protected:
    virtual void EnsureBaseDataLoaded(unsigned __int64 auiCObjHandle);
private:
    void InitScriptsImpl(unsigned __int64 auiObject, const BSScrapArray<BSScript::MergedBoundScript>& aBoundInfoA, bool abCreateIfNecessary) throw();
};
}

class GameVM {
public:
    uint8_t pad00[0x368];
    GameScript::FragmentSystem fragmentSystem;
};
extern GameVM* DAT_1458d3308;

// src: PC_PDB_2019 0x14131c7c0
void GameScript::ObjectBindPolicy::EnsureBaseDataLoaded(unsigned __int64 auiCObjHandle)
{
    InitScripts(auiCObjHandle);
    BSScript::IObjectHandlePolicy* pHandlePolicy = pVM->GetObjectHandlePolicy();
    if (pHandlePolicy->HandleIsType(0, auiCObjHandle)) {
        TESForm* pForm = static_cast<TESForm*>(pHandlePolicy->GetObjectForHandle(0, auiCObjHandle));
        if (pForm) {
            BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> pfragmentBindInfo;
            if (DAT_1458d3308->fragmentSystem.GetFragmentBoundInfo(pForm->formID, pfragmentBindInfo) && pfragmentBindInfo) {
                BSScrapArray<BSScript::MergedBoundScript> fragmentScriptA;
                fragmentScriptA.reserve(1);
                fragmentScriptA.push_back(BSScript::MergedBoundScript(pfragmentBindInfo));
                InitScriptsImpl(auiCObjHandle, fragmentScriptA, false);
            }
        }
    }
}
}   // namespace f4m_14131c7c0

// @f4 0x14131c9b0
// GameScript::ObjectBindPolicy::ObjectNoLongerNeeded   bgsgamescriptobjectbindpolicy.cpp:798
namespace f4m_14131c9c0 {
// rewrite: w16 (insights R1880)

// src: PC_PDB_2019 0x14131c9c0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d8fcc8[];
extern uint8_t DAT_142d8fce0[];
bool GameScript_IsInContainer(uint8_t*);
uint8_t* GameScript_RefrOrInventoryObj_ctor(uint8_t*, uint64_t);
void TESForm_SetFormRetainsID(uint8_t*, bool);
void TESObjectREFR_FindAndWriteStackDataForInventoryItem(uint8_t*, uint8_t*, uint8_t*, bool);

void GameScript_ObjectBindPolicy_ObjectNoLongerNeeded(uint8_t* self, uint64_t a1)
{
    uint64_t l48[2];
    uint64_t l38[2];
    uint64_t l28[2];
    bool r0;
    uint64_t t1;
    GameScript_RefrOrInventoryObj_ctor(((uint8_t*)l28), a1);
    if ((*(uint64_t*)((uint8_t*)l28) != (uint64_t)0)) {
        TESForm_SetFormRetainsID((uint8_t*)*(uint64_t*)((uint8_t*)l28), false);
    }
    r0 = GameScript_IsInContainer(((uint8_t*)l28));
    if (((uint8_t)r0 != (uint8_t)0x0)) {
        t1 = *(uint64_t*)((uint8_t*)l28 + 0x8);
        *(uint64_t*)((uint8_t*)l38) = (uint64_t)DAT_142d8fcc8;
        *(uint16_t*)((uint8_t*)l38 + 0x8) = (uint16_t)*(uint16_t*)((uint8_t*)l28 + 0x10);
        *(uint64_t*)((uint8_t*)l48) = (uint64_t)DAT_142d8fce0;
        *(uint8_t*)((uint8_t*)l48 + 0x8) = (uint8_t)0x0; *(uint8_t*)(((uint8_t*)l48 + 0x8) + 1) = (uint8_t)0x0;
        TESObjectREFR_FindAndWriteStackDataForInventoryItem((uint8_t*)t1, ((uint8_t*)l38), ((uint8_t*)l48), false);
    }
}
}   // namespace f4m_14131c9c0

// @f4 0x14131d0a0
// GameScript::ObjectBindPolicy::PostBindObject   bgsgamescriptobjectbindpolicy.cpp:933
namespace f4m_14131d0b0 {
extern "C" void* TESForm_SetFormRetainsID(void* self, uint8_t flag);

struct VTable_14131d0b0 {
    uint64_t unk_field_1[12];
    void* (__fastcall* func60)(void* self, uint32_t size, void* arg);
};

struct VTable2_14131d0b0 {
    uint64_t unk_field_2[51];
    void* (__fastcall* func198)(void* self);
};

struct Obj_14131d0b0 {
    uint64_t unk00;
    void* inner;
};

extern "C" void* GameScript_ObjectBindPolicy_PostBindObject(Obj_14131d0b0* self, void* arg)
{
    void* inner = self->inner;
    VTable2_14131d0b0* vt2 = *reinterpret_cast<VTable2_14131d0b0**>(inner);
    void* obj = vt2->func198(inner);
    VTable_14131d0b0* vt = *reinterpret_cast<VTable_14131d0b0**>(obj);
    void* result = vt->func60(obj, 0x40, arg);
    if (result != nullptr) {
        return TESForm_SetFormRetainsID(result, 1);
    }
    return nullptr;
}
}   // namespace f4m_14131d0b0

// @f4 0x14131d0f0
// GameScript::ObjectBindPolicy::ReadExtraInfo   bgsgamescriptobjectbindpolicy.cpp:954
namespace f4m_14131d100 {
extern const char DAT_142d8fce8[];

// BSScript::IObjectHandlePolicy  // src: PDB 1.10.155
struct IObjectHandlePolicy
{
    virtual void pad0() = 0;
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) = 0;
    virtual void pad2() = 0;
    virtual void pad3() = 0;
    virtual void pad4() = 0;
    virtual void pad5() = 0;
    virtual void pad6() = 0;
    virtual void pad7() = 0;
    virtual void pad8() = 0;
    virtual void pad9() = 0;
    virtual void pad10() = 0;
    virtual void pad11() = 0;
    virtual const void *GetObjectForHandle(unsigned int auiType, unsigned __int64 auiHandle) = 0;
};

// BSScript::IVirtualMachine  // src: PDB 1.10.155
struct IVirtualMachine
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual IObjectHandlePolicy *GetObjectHandlePolicy() = 0;
};

// BSStorage  // src: PDB 1.10.155
struct BSStorage
{
    virtual void s0() = 0;
    virtual void s1() = 0;
    virtual void s2() = 0;
    virtual void s3() = 0;
    virtual int Read(unsigned int auiSize, unsigned char *apBuffer) = 0;
};

// GameScript::ObjectBindPolicy  // src: PDB 1.10.155
struct ObjectBindPolicy
{
    void *vftable;
    IVirtualMachine *pVM;
};

struct ObjectExtraData
{
    char pad00[0x14];
    unsigned int fragmentId;
    char pad18[2];
    unsigned char fragmentKind;
};

extern void GameScript_ObjectBindPolicy_ReadQuestFragmentExtraInfo(ObjectBindPolicy *, unsigned int, unsigned char, const void *, unsigned __int16, BSStorage *);
extern void GameScript_ObjectBindPolicy_ReadAliases(ObjectBindPolicy *, const void *, unsigned __int16, BSStorage *);
extern void GameScript_ObjectBindPolicy_ReadTopicInfoFragmentExtraInfo(ObjectBindPolicy *, unsigned int, unsigned char, const void *, unsigned __int16, BSStorage *);
extern void GameScript_ObjectBindPolicy_ReadSceneFragmentExtraInfo(ObjectBindPolicy *, unsigned int, unsigned char, const void *, unsigned __int16, BSStorage *);
extern void GameScript_ObjectBindPolicy_ReadPackageFragmentExtraInfo(ObjectBindPolicy *, unsigned int, unsigned char, const void *, unsigned __int16, BSStorage *);
extern void GameScript_ObjectBindPolicy_ReadPerkFragmentExtraInfo(ObjectBindPolicy *, unsigned int, unsigned char, const void *, unsigned __int16, BSStorage *);
extern void GameScript_ObjectBindPolicy_ReadTerminalFragmentExtraInfo(ObjectBindPolicy *, unsigned int, unsigned char, const void *, unsigned __int16, BSStorage *);
extern void BSScript_IVirtualMachine_PostErrorToLogger(IVirtualMachine *, const char *, unsigned int);

// GameScript::ObjectBindPolicy::ReadExtraInfo  // src: PDB 1.10.155
void GameScript_ObjectBindPolicy_ReadExtraInfo(ObjectBindPolicy *aThis, unsigned __int64 auiCObjHandle,
                   unsigned __int16 ausHandleVersion, const void *akHandleReaderWriter,
                   BSStorage *akStorage)
{
    IObjectHandlePolicy *policy = aThis->pVM->GetObjectHandlePolicy();
    if (!policy->HandleIsType(0, auiCObjHandle))
        return;

    const ObjectExtraData *object = (const ObjectExtraData *)policy->GetObjectForHandle(0, auiCObjHandle);
    if (!object)
        return;

    unsigned int fragmentId = object->fragmentId;
    unsigned char fragmentKind = object->fragmentKind;
    unsigned char version;

    if (fragmentKind == 'P')
    {
        if (akStorage->Read(1, &version) == 0 && version >= 2)
        {
            GameScript_ObjectBindPolicy_ReadQuestFragmentExtraInfo(aThis, fragmentId, version, akHandleReaderWriter, ausHandleVersion, akStorage);
            GameScript_ObjectBindPolicy_ReadAliases(aThis, akHandleReaderWriter, ausHandleVersion, akStorage);
        }
        else
            BSScript_IVirtualMachine_PostErrorToLogger(aThis->pVM, DAT_142d8fce8, 2);
    }
    else if (fragmentKind == 'O')
    {
        if (akStorage->Read(1, &version) == 0 && version >= 2)
            GameScript_ObjectBindPolicy_ReadTopicInfoFragmentExtraInfo(aThis, fragmentId, version, akHandleReaderWriter, ausHandleVersion, akStorage);
        else
            BSScript_IVirtualMachine_PostErrorToLogger(aThis->pVM, DAT_142d8fce8, 2);
    }
    else if (fragmentKind == '~')
    {
        if (akStorage->Read(1, &version) == 0 && version >= 2)
            GameScript_ObjectBindPolicy_ReadSceneFragmentExtraInfo(aThis, fragmentId, version, akHandleReaderWriter, ausHandleVersion, akStorage);
        else
            BSScript_IVirtualMachine_PostErrorToLogger(aThis->pVM, DAT_142d8fce8, 2);
    }
    else if (fragmentKind == 'R')
    {
        if (akStorage->Read(1, &version) == 0 && version >= 2)
            GameScript_ObjectBindPolicy_ReadPackageFragmentExtraInfo(aThis, fragmentId, version, akHandleReaderWriter, ausHandleVersion, akStorage);
        else
            BSScript_IVirtualMachine_PostErrorToLogger(aThis->pVM, DAT_142d8fce8, 2);
    }
    else if (fragmentKind == '_')
    {
        if (akStorage->Read(1, &version) == 0 && version >= 2)
            GameScript_ObjectBindPolicy_ReadPerkFragmentExtraInfo(aThis, fragmentId, version, akHandleReaderWriter, ausHandleVersion, akStorage);
        else
            BSScript_IVirtualMachine_PostErrorToLogger(aThis->pVM, DAT_142d8fce8, 2);
    }
    else if (fragmentKind == '7')
    {
        unsigned char terminalVersion = 0;
        if (akStorage->Read(1, &version) == 0)
            terminalVersion = version;
        GameScript_ObjectBindPolicy_ReadTerminalFragmentExtraInfo(aThis, fragmentId, terminalVersion, akHandleReaderWriter, ausHandleVersion, akStorage);
    }
}
}   // namespace f4m_14131d100

// @f4 0x14131d370
// GameScript::ObjectBindPolicy::IsIgnoringClear   bgsgamescriptobjectbindpolicy.cpp:1030
namespace f4m_14131d380 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_14131d380 {
    uint8_t unk00[0x50];
    BSSpinLock lock;
    uint8_t flag58;
    bool flag59;
};

bool GameScript_ObjectBindPolicy_IsIgnoringClear(Obj_14131d380* self) {
    LockGuard guard(&self->lock);
    return self->flag59;
}
}   // namespace f4m_14131d380

// @f4 0x14131d3d0
// GameScript::ObjectBindPolicy::ResolveProperties   bgsgamescriptobjectbindpolicy.cpp:1190
namespace f4m_14131d3e0 {
// src: PC_PDB_2019 0x14131d3e0

extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_14380e1f4;
void MemoryManager_UpdateInitState(void* allocator, uint32_t* initState);
void* MemoryManager_GetThreadScrapHeap(void* memoryManager);
void BSTScatterTableBase_dtor(void* table);
}

struct PropertyMap_14131d3e0
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* sentinel;
    void* scrapHeap;
    uint64_t entries;
};

struct ScriptObject_14131d3e0
{
    virtual void slot00();
    virtual void slot08();
    virtual void slot10();
    virtual void slot18();
    virtual void slot20();
    virtual void slot28();
    virtual void slot30();
    virtual void slot38();
    virtual void slot40();
    virtual void slot48();
    virtual void Resolve(void* object, PropertyMap_14131d3e0* properties, uint32_t nonConvertedCount, bool initValues);
};

struct ObjectBindPolicy_14131d3e0
{
    virtual void slot00();
    virtual void slot08();
    virtual void slot10();
    virtual void slot18();
    virtual void slot20();
    virtual void slot28();
    virtual void slot30();
    virtual void slot38();
    virtual void slot40();
    virtual void slot48();
    virtual void slot50();
    virtual void slot58();
    virtual void slot60();
    virtual void slot68();
    virtual void slot70();
    virtual void CollectProperties(uint64_t objTarget, void* boundScript, bool postSaveConstOnly, PropertyMap_14131d3e0* properties, uint32_t* nonConvertedCount);

    void* unk08;
    ScriptObject_14131d3e0* scriptObject;
};

void GameScript_ObjectBindPolicy_ResolveProperties(ObjectBindPolicy_14131d3e0* policy, uint64_t auiCObjTarget, void* akObject, void* akBoundScript, bool abPostSaveConstOnly)
{
    PropertyMap_14131d3e0 kproperties;
    uint32_t uinonConvertedProperties;

    kproperties.sentinel = &DAT_14380e1f4;
    kproperties.unk0c = 0;
    kproperties.unk10 = 0;
    kproperties.unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* scrapHeap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);

    kproperties.entries = 0;
    uinonConvertedProperties = 0;
    kproperties.scrapHeap = scrapHeap;

    policy->CollectProperties(auiCObjTarget, akBoundScript, abPostSaveConstOnly, &kproperties, &uinonConvertedProperties);

    policy->scriptObject->Resolve(akObject, &kproperties, uinonConvertedProperties, !abPostSaveConstOnly);
    BSTScatterTableBase_dtor(&kproperties.unk08);
}
}   // namespace f4m_14131d3e0

// @f4 0x14131d4c0
// GameScript::ObjectBindPolicy::ResolveProperties   bgsgamescriptobjectbindpolicy.cpp:1205
namespace f4m_14131d4d0 {
struct ScriptRequest;
struct ScriptContext;
struct ArgumentList;
struct ArgumentTable
{
    uint32_t entryLimit;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    void* chainEnd;
    void* allocator;
    void* entries;
};

struct PreparedArguments
{
    ArgumentTable* table;
};

struct ScriptDispatcher;
struct DispatcherOperations
{
    void (*reserved[10])();
    void (*dispatch)(ScriptDispatcher*, ScriptContext*, const PreparedArguments*, uint32_t, bool);
};

struct ScriptDispatcher
{
    const DispatcherOperations* operations;
};

struct ScriptCall;
struct ScriptCallOperations
{
    void (*reserved[14])();
    void (*prepare)(ScriptCall*, ScriptRequest*, const ArgumentList*, bool, PreparedArguments*, uint32_t*);
};

struct ScriptCall
{
    const ScriptCallOperations* operations;
    void* owner;
    ScriptDispatcher* dispatcher;

    void GameScript_ObjectBindPolicy_ResolveProperties_2(ScriptRequest* request, ScriptContext* context,
                       const ArgumentList* arguments, bool deferred);
};

uint32_t BSScript_MergedBoundScript_GetMaxPropertyCount(const ArgumentList* arguments);
void BSTScatterTableBase_ctor(ArgumentTable* table, uint32_t capacity);
void BSTScatterTableBase_dtor(ArgumentTable* table);

void ScriptCall::GameScript_ObjectBindPolicy_ResolveProperties_2(ScriptRequest* request, ScriptContext* context,
                              const ArgumentList* arguments, bool deferred)
{
    ArgumentTable table;
    BSTScatterTableBase_ctor(&table, BSScript_MergedBoundScript_GetMaxPropertyCount(arguments));
    PreparedArguments prepared;
    uint32_t argumentCount = 0;

    operations->prepare(this, request, arguments, deferred, &prepared, &argumentCount);
    dispatcher->operations->dispatch(dispatcher, context, &prepared, argumentCount, !deferred);
    BSTScatterTableBase_dtor(&table);
}
}   // namespace f4m_14131d4d0

// @f4 0x14131e450
// GameScript::ObjectBindPolicy::ReadAliases   bgsgamescriptobjectbindpolicy.cpp:1332
namespace f4m_14131e460 {
// A stream that saved data is read from.
class SaveReader {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual int32_t Read(uint32_t size, void* buffer);

    // Reads a 16-bit count; a failed read counts as nothing.
    uint16_t ReadCount()
    {
        uint16_t count = 0;
        uint16_t stored;
        if (Read(sizeof(stored), &stored) == 0) {
            count = stored;
        }
        return count;
    }
};

// Decides what object handles mean.
class HandlePolicy {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t EmptyHandle();
};

// The script machine; only the function that gives the handle policy is used here.
class ScriptMachine {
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
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual HandlePolicy* GetHandlePolicy();
};

struct LoadContext;

void BSScript_ObjectBindPolicy_ReadObjectHandle(SaveReader* reader, LoadContext* context, uint16_t version, uint64_t* handle);

// Loads saved objects into the script machine.
struct ObjectLoader {
    void GameScript_ObjectBindPolicy_ReadAliases(LoadContext* context, uint16_t version, SaveReader* reader);
    void BSScript_ObjectBindPolicy_LoadFromBoundInfoBuffer(uint64_t handle, LoadContext* context, SaveReader* reader);

    uint64_t unk00;
    ScriptMachine* machine;
};

// Reads a count, then that many handles, loading the object behind each one.
void ObjectLoader::GameScript_ObjectBindPolicy_ReadAliases(LoadContext* context, uint16_t version, SaveReader* reader)
{
    uint16_t count = reader->ReadCount();
    uint64_t handle = machine->GetHandlePolicy()->EmptyHandle();
    for (uint16_t i = 0; i < count; ++i) {
        BSScript_ObjectBindPolicy_ReadObjectHandle(reader, context, version, &handle);
        BSScript_ObjectBindPolicy_LoadFromBoundInfoBuffer(handle, context, reader);
    }
}
}   // namespace f4m_14131e460

// @f4 0x14131f0f0
// GameScript::ObjectBindPolicy::ReadFragment   bgsgamescriptobjectbindpolicy.cpp:1572
namespace f4m_14131f100 {
void BSScript_ObjectBindPolicy_ReadString(char*, char*);
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_ObjectBindPolicy_ReadFragment(char* arg0, char* arg1, char* arg2)
{
    uint64_t out1;
    uint32_t value1 = etMemContextS;
    etMemContextS = 0x16;
    char* value2 = *reinterpret_cast<char**>(arg0);
    (*reinterpret_cast<void (***)(char*, uint32_t, uint64_t*)>(arg0))[4](arg0, 1, &out1);
    BSScript_ObjectBindPolicy_ReadString(arg0, arg1);
    BSScript_ObjectBindPolicy_ReadString(arg0, arg2);
    etMemContextS = value1;
}
}   // namespace f4m_14131f100

// @f4 0x14131f180
// GameScript::ObjectBindPolicy::ResolveQueuedObjectFunctor::operator()   bgsgamescriptobjectbindpolicy.cpp:1585
namespace f4m_14131f190 {
struct FUN_14131f190_Source
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

struct FUN_14131f190_Target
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
    virtual void unknown060(uint64_t, FUN_14131f190_Source*, uint64_t*, bool);
};

struct FUN_14131f190_Object
{
    uint64_t unknown000;
    FUN_14131f190_Target* unknown008;
};

int ObjectBindPolicy_ResolveQueuedObjectFunctor_op_call(FUN_14131f190_Object* object, FUN_14131f190_Source* source)
{
    if (source->unknown000 != 0)
    {
        uint64_t* second = &source->unknown008;
        if (source->unknown008 != 0 || second[1] != 0)
        {
            FUN_14131f190_Target* target = object->unknown008;
            uint64_t firstArg = object->unknown000;
            target->unknown060(firstArg, source, second, false);
        }
    }
    return 1;
}
}   // namespace f4m_14131f190

// @f4 0x14131f1d0
// GameScript::ObjectBindPolicy::ResolveObjectListFunctor::operator()   bgsgamescriptobjectbindpolicy.cpp:1597
namespace f4m_14131f1e0 {
namespace BSScript { class Object; class BoundScript; }
struct BSTSmartPointerIntrusiveRefCount;

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pObject;
};

namespace BSScript
{
    struct MergedBoundScript
    {
        BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> spChildScript;
        BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> spParentScript;
        bool IsValid() const { return spChildScript.pObject || spParentScript.pObject; }
    };
}

namespace GameScript
{
    class ObjectBindPolicy
    {
    public:
        typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;
        typedef BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> ScriptPtr;

        struct QueuedObject
        {
            ObjectPtr spObject;         // 0x00
            BSScript::MergedBoundScript kScript;   // 0x08
        };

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
        virtual void Slot12(unsigned __int64 akHandle, const ObjectPtr& aspObject, const BSScript::MergedBoundScript& akScript, bool abFlag);

        class ResolveObjectListFunctor;
    };
}

template <class T>
class BSTSmallSharedArray
{
public:
    T* GetData() { return uiSize > 1 ? pExternalStorage : reinterpret_cast<T*>(InternalStorage); }

    uint32_t uiSize;    // 0x00
    union
    {
        T* pExternalStorage;            // 0x08
        unsigned char InternalStorage[24];
    };
};

class GameScript::ObjectBindPolicy::ResolveObjectListFunctor
{
public:
    BSContainer::ForEachResult operator()(unsigned __int64 akHandle, const BSTSmallSharedArray<QueuedObject>& akList);

    ObjectBindPolicy& rObjBindPolicy;
};

// src: PC_PDB_2019 0x14131f1e0
BSContainer::ForEachResult GameScript::ObjectBindPolicy::ResolveObjectListFunctor::operator()(unsigned __int64 akHandle, const BSTSmallSharedArray<QueuedObject>& akList)
{
    ObjectBindPolicy& policy = rObjBindPolicy;
    QueuedObject* data = const_cast<BSTSmallSharedArray<QueuedObject>&>(akList).GetData();
    for (uint32_t i = 0; i < akList.uiSize; ++i)
    {
        const QueuedObject& obj = data[i];
        if (obj.spObject.pObject && obj.kScript.IsValid())
            policy.Slot12(akHandle, obj.spObject, obj.kScript, false);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_14131f1e0

// @f4 0x14131f270
// GameScript::ObjectBindPolicy::InitQueuedObjects::operator()   bgsgamescriptobjectbindpolicy.cpp:1607
namespace f4m_14131f280 {
struct Target;
void GameScript_ObjectBindPolicy_InitScripts(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ObjectBindPolicy_InitQueuedObjects_op_call(Target** slot)
{
    GameScript_ObjectBindPolicy_InitScripts(*slot);
    return 1;
}
}   // namespace f4m_14131f280

// @f4 0x14131f290
// GameScript::ObjectBindPolicy::ClearQueuedObjects::operator()   bgsgamescriptobjectbindpolicy.cpp:1617
namespace f4m_14131f2a0 {
struct VariantValue_14131f2a0 {
    uint32_t type;        
    uint32_t unk04;       
    union {
        uint64_t raw;     
        void* pointer;    
    } payload;            
    uint64_t unk30;       
    uint64_t unk38;       
};

extern "C" void ObjectBindPolicy_QueuedObject_ctor(void* dest, void* source);
extern "C" void BSTSmallSharedArray_Clear(VariantValue_14131f2a0* value);
extern "C" void ObjectBindPolicy_QueuedObject_dtor(void* dest);

void ObjectBindPolicy_ClearQueuedObjects_op_call(void* unused1, void* unused2, VariantValue_14131f2a0* source)
{
    VariantValue_14131f2a0 value;
    value.type = source->type;
    if (source->type == 1)
        ObjectBindPolicy_QueuedObject_ctor(&value.payload, &source->payload);
    else
        value.payload.raw = source->payload.raw;
    BSTSmallSharedArray_Clear(&value);
    if (value.type == 1)
        ObjectBindPolicy_QueuedObject_dtor(&value.payload);
}
}   // namespace f4m_14131f2a0

// @f4 0x141320600
// <lambda_01a9aeccdae85e62e74f9dfdf482b3ee>::operator()   bgsgamescriptobjectbindpolicy.cpp:279
namespace f4m_141320610 {
struct DiagnosticText
{
    void* data;
};

struct ScriptDiagnosticRecord
{
    void* value;
    void* script;
    void* attachedObject;
};

struct ScriptDiagnosticContext
{
    ScriptDiagnosticRecord* record;
    const char** kind;
    void* memberName;
};

extern void BSFixedString_ctor(DiagnosticText* text);
extern const char* BSFixedString_QString(const void* text);
extern void BSFixedString_dtor(DiagnosticText* text);
extern void BSFixedString_op_shift_left(void* output, const char* text);
extern int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

// src: STRING "cannot be bound because an array could not be created".
void FormatScriptArrayCreationBindingError(ScriptDiagnosticContext* context, void* output)
{
    DiagnosticText attachedName;
    BSFixedString_ctor(&attachedName);
    typedef void* (*GetDescriptionService)(void*);
    void* object = context->record->attachedObject;
    void* service = ((GetDescriptionService)(*static_cast<void***>(object))[51])(object);
    typedef void (*DescribeValue)(void*, void*, DiagnosticText*);
    ((DescribeValue)(*static_cast<void***>(service))[15])(
        service, context->record->value, &attachedName);
    const char* attached = BSFixedString_QString(&attachedName);
    const char* script = BSFixedString_QString(
        static_cast<char*>(context->record->script) + 0x10);
    const char* member = BSFixedString_QString(context->memberName);
    char buffer[512];
    FormatTextBuffer(buffer, 512,
        "%s %s on script %s attached to %s cannot be bound because an array could not be created",
        *context->kind, member, script, attached);
    BSFixedString_op_shift_left(output, buffer);
    BSFixedString_dtor(&attachedName);
}
}   // namespace f4m_141320610

// @f4 0x141320700
// <lambda_bc875b062c58f48814969c4d09d76d9d>::operator()   bgsgamescriptobjectbindpolicy.cpp:333
namespace f4m_141320710 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...) throw();
extern const char DAT_142d8fa00[];

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string) throw();
    const char* data;
};

struct Name_141320710
{
    const char* data;
};
typedef Name_141320710 Name_FUN_141b41e60;
Name_FUN_141b41e60* BSFixedString_ctor(Name_FUN_141b41e60* self) throw();
void BSFixedString_dtor(Name_FUN_141b41e60* self) throw();
const char* BSFixedString_QString(const void* name) throw();

struct Key_141320710;

class Resolver_141320710
{
public:
    virtual void r0() throw();
    virtual void r1() throw();
    virtual void r2() throw();
    virtual void r3() throw();
    virtual void r4() throw();
    virtual void r5() throw();
    virtual void r6() throw();
    virtual void r7() throw();
    virtual void r8() throw();
    virtual void r9() throw();
    virtual void r10() throw();
    virtual void r11() throw();
    virtual void r12() throw();
    virtual void r13() throw();
    virtual void r14() throw();
    virtual void Resolve(Key_141320710* key, Name_FUN_141b41e60* out) throw();
};

class Provider_141320710
{
public:
    virtual void p0() throw();
    virtual void p1() throw();
    virtual void p2() throw();
    virtual void p3() throw();
    virtual void p4() throw();
    virtual void p5() throw();
    virtual void p6() throw();
    virtual void p7() throw();
    virtual void p8() throw();
    virtual void p9() throw();
    virtual void p10() throw();
    virtual void p11() throw();
    virtual void p12() throw();
    virtual void p13() throw();
    virtual void p14() throw();
    virtual void p15() throw();
    virtual void p16() throw();
    virtual void p17() throw();
    virtual void p18() throw();
    virtual void p19() throw();
    virtual void p20() throw();
    virtual void p21() throw();
    virtual void p22() throw();
    virtual void p23() throw();
    virtual void p24() throw();
    virtual void p25() throw();
    virtual void p26() throw();
    virtual void p27() throw();
    virtual void p28() throw();
    virtual void p29() throw();
    virtual void p30() throw();
    virtual void p31() throw();
    virtual void p32() throw();
    virtual void p33() throw();
    virtual void p34() throw();
    virtual void p35() throw();
    virtual void p36() throw();
    virtual void p37() throw();
    virtual void p38() throw();
    virtual void p39() throw();
    virtual void p40() throw();
    virtual void p41() throw();
    virtual void p42() throw();
    virtual void p43() throw();
    virtual void p44() throw();
    virtual void p45() throw();
    virtual void p46() throw();
    virtual void p47() throw();
    virtual void p48() throw();
    virtual void p49() throw();
    virtual void p50() throw();
    virtual Resolver_141320710* GetResolver() throw();
};


struct Entry_141320710
{
    Key_141320710* key;
    char* inner;
    Provider_141320710* provider;
};

struct Owner_141320710
{
    Entry_141320710* entry;     // 0x00
    void** extra;               // 0x08
    void* name;                 // 0x10

    void lambda_bc875b06_op_call(BSFixedString* out);
};

void Owner_141320710::lambda_bc875b06_op_call(BSFixedString* out)
{
    Name_FUN_141b41e60 temp;
    BSFixedString_ctor(&temp);
    Resolver_141320710* resolver = entry->provider->GetResolver();
    resolver->Resolve(entry->key, &temp);
    const char* a = BSFixedString_QString(&temp);
    const char* b = BSFixedString_QString(entry->inner + 0x10);
    const char* c = BSFixedString_QString(name);
    char buffer[0x200];
    FormatTextBuffer(buffer, 0x200, DAT_142d8fa00, *extra, c, b, a);
    *out = buffer;
    BSFixedString_dtor(&temp);
}
}   // namespace f4m_141320710

// @f4 0x141320810
// <lambda_323d95f833a4fd0c41efe4da9b9ca52e>::operator()   bgsgamescriptobjectbindpolicy.cpp:378
namespace f4m_141320820 {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142d8fa70[];
void BSFixedString_ctor(uint64_t);
uint64_t BSFixedString_QString(uint64_t);
void BSsprintf(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_op_shift_left(uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);

void lambda_323d95f8_op_call(uint64_t *argument1,uint64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint64_t value3;
  uint64_t value4;
  uint8_t auStackX_8 [8];
  uint8_t value5 [512];
  
  BSFixedString_ctor((uint64_t)(auStackX_8));
  (*reinterpret_cast<const StoredCallback1*>((*(int64_t *)*argument1 + 0x78)))((uint64_t)((int64_t *)*argument1), (uint64_t)(*(uint64_t *)argument1[1]), (uint64_t)(auStackX_8));
  value1 = BSFixedString_QString((uint64_t)(argument1[4]));
  value2 = BSFixedString_QString((uint64_t)(auStackX_8));
  value3 = BSFixedString_QString((uint64_t)(*(int64_t *)(argument1[1] + 8) + 0x10));
  value4 = BSFixedString_QString((uint64_t)(argument1[3]));
  BSsprintf((uint64_t)(value5),(uint64_t)(0x200),(uint64_t)(DAT_142d8fa70),(uint64_t)(*(uint64_t *)argument1[2]),(uint64_t)(value4),(uint64_t)(value3),(uint64_t)(value2),(uint64_t)(value1));
  BSFixedString_op_shift_left((uint64_t)(argument2),(uint64_t)(value5));
  BSFixedString_dtor((uint64_t)(auStackX_8));
  return;
}
}   // namespace f4m_141320820

// @f4 0x141320930
// <lambda_0b3fc351f45c8a0e2cc48827178e9ffc>::operator()   bgsgamescriptobjectbindpolicy.cpp:395
namespace f4m_141320940 {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142d8fae0[];
void BSFixedString_ctor(uint64_t);
uint64_t BSFixedString_QString(uint64_t);
void BSsprintf(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_op_shift_left(uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);

void lambda_0b3fc351_op_call(uint64_t *argument1,uint64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint64_t value3;
  uint64_t value4;
  uint8_t auStackX_8 [8];
  uint8_t auStackX_18 [8];
  uint8_t value5 [512];
  
  BSFixedString_ctor((uint64_t)(auStackX_18));
  (*reinterpret_cast<const StoredCallback1*>((*(int64_t *)*argument1 + 0x78)))((uint64_t)((int64_t *)*argument1), (uint64_t)(*(uint64_t *)argument1[1]), (uint64_t)(auStackX_18));
  BSFixedString_ctor((uint64_t)(auStackX_8));
  (*reinterpret_cast<const StoredCallback2*>((*(int64_t *)*argument1 + 0x78)))((uint64_t)((int64_t *)*argument1), (uint64_t)(*(uint64_t *)argument1[2]), (uint64_t)(auStackX_8));
  value1 = BSFixedString_QString((uint64_t)(auStackX_18));
  value2 = BSFixedString_QString((uint64_t)(auStackX_8));
  value3 = BSFixedString_QString((uint64_t)(*(int64_t *)(argument1[2] + 8) + 0x10));
  value4 = BSFixedString_QString((uint64_t)(argument1[4]));
  BSsprintf((uint64_t)(value5),(uint64_t)(0x200),(uint64_t)(DAT_142d8fae0),(uint64_t)(*(uint64_t *)argument1[3]),(uint64_t)(value4),(uint64_t)(value3),(uint64_t)(value2),(uint64_t)(value1));
  BSFixedString_op_shift_left((uint64_t)(argument2),(uint64_t)(value5));
  BSFixedString_dtor((uint64_t)(auStackX_8));
  BSFixedString_dtor((uint64_t)(auStackX_18));
  return;
}
}   // namespace f4m_141320940

// @f4 0x141320a80
// <lambda_6431ab121f50d37dcf41edb9deea62fc>::operator()   bgsgamescriptobjectbindpolicy.cpp:435
namespace f4m_141320a90 {
extern unsigned char DAT_142d8fe10[];
unsigned char GameScript_ConvertPropertyFunctor_ConvertSimpleValueToVar(__int64, __int64, __int64, __int64, __int64, __int64);
int BSScript_StructTypeInfo_GetVariableIndex(__int64);
void BSFixedString_ctor(__int64);
void BSFixedString_dtor(__int64);
void BSScript_Variable_Cleanup(__int64);
void BSScript_Variable_Assign(__int64, __int64);
void BSScript_ICachedErrorMessage_ctor(__int64);
void BSScript_ICachedErrorMessage_dtor(__int64);
void BSScript_StructTypeInfo_GetVariable(__int64, __int64, __int64, unsigned char);

static __forceinline void postError(void* obj, void* err)
{
    void** vt = *(void***)obj;
    ((void(*)(void*, void*, int))vt[0x1e8 / 8])(obj, err, 1);
}

int lambda_6431ab12_op_call(__int64 a0, __int64 a1, __int64 a2)
{
    struct { __int64 q[8]; } lframe;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    unsigned int v1015;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v1027;
    unsigned char v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1044;
    __int64 v1045;
    __int64 v1046;
    __int64 v1047;
    __int64 v1048;
    __int64 v1049;
    unsigned char v1054;
    __int64 v1063;
    __int64 v1064;
    __int64 v1065;
    __int64 v1066;
    __int64 v1067;
    __int64 v1068;
    __int64 v1069;
    __int64 v1083;
    __int64 v1097;
    __int64 v1098;
    __int64 v1099;
    __int64 v1100;
    __int64 v1101;
    __int64 v1102;
    __int64 v1103;
    __int64 v1117;
    __int64 v1118;
    __int64 v1119;
    __int64 v1150;
    __int64 v1164;
    __int64 v1178;
    __int64 v1179;
    __int64 v1180;
    __int64 v1181;
    unsigned int v1182;
    unsigned int v1183;
    __int64 v_lh0;
    __int64 v_l24;
    __int64 v_w_rsp;
    v1006 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1007 = (__int64)((__int64)(a0));
    v1008 = (__int64)((__int64)(a2));
    v1009 = (__int64)(*(__int64*)((char*)(v1006)));
    v1010 = (__int64)((__int64)(a1));
    v1015 = (int)BSScript_StructTypeInfo_GetVariableIndex((__int64)(v1009));
    v1024 = (unsigned int)((unsigned int)0);
    v1025 = (unsigned int)(v1015);
    if (v1015 != (unsigned int)(-1)) {
        v1026 = (__int64)(*(__int64*)((char*)(v1007)));
        v1027 = (__int64)((__int64)&v_lh0);
        v1028 = (unsigned char)((unsigned char)1);
        v1029 = (__int64)(*(__int64*)((char*)(v1026)));
        v1030 = (__int64)(v1010);
        BSScript_StructTypeInfo_GetVariable((__int64)(v1029), (__int64)(v1027), (__int64)(v1030), (unsigned char)(v1028));
        v1044 = (__int64)(*(__int64*)((char*)(v1007) + 24));
        v1045 = (__int64)(*(__int64*)((char*)(v1007) + 16));
        v1046 = (__int64)((__int64)&lframe);
        *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1024);
        v1047 = (__int64)((__int64)&v_lh0);
        v1048 = (__int64)"Struct variable of property";
        v1049 = (__int64)(v1008);
        *(int*)((char*)((__int64)&lframe)) = (int)((unsigned int)(v1024));
        *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1024);
        v1054 = (unsigned char)GameScript_ConvertPropertyFunctor_ConvertSimpleValueToVar((__int64)(v1045), (__int64)(v1049), (__int64)(v1047), (__int64)(v1044), (__int64)(v1048), (__int64)(v1046));
        v1063 = (__int64)(*(__int64*)((char*)(v1007) + 8));
        *(unsigned char*)((char*)(v1063)) = (unsigned char)(v1054);
        v1064 = (__int64)(*(__int64*)((char*)(v1007) + 8));
        if ((unsigned char)*(unsigned char*)((char*)(v1064)) != (unsigned char)(v1024)) {
            v1065 = (__int64)(*(__int64*)((char*)(v1007) + 32));
            v1066 = (__int64)(v1025 + (__int64)2);
            v1067 = (__int64)((__int64)&lframe);
            v1068 = (__int64)(v1066 << (unsigned char)4);
            v1069 = (__int64)(v1068 + (__int64)*(__int64*)((char*)(v1065)));
            BSScript_Variable_Assign((__int64)(v1069), (__int64)&lframe);
        }
        v1083 = (__int64)((__int64)&lframe);
        BSScript_Variable_Cleanup((__int64)(v1083));
    } else {
        v1097 = (__int64)(*(__int64*)((char*)(v1007) + 40));
        v1098 = (__int64)(v1007 + (__int64)16);
        *(__int64*)((char*)((__int64)&lframe) + 48) = (__int64)(v1010);
        *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1097);
        v1099 = (__int64)(*(__int64*)((char*)(v1007) + 24));
        *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1098);
        *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1099);
        v1100 = (__int64)(*(__int64*)((char*)(v1007)));
        *(__int64*)((char*)((__int64)&lframe) + 56) = (__int64)(v1100);
        v1101 = (__int64)(*(__int64*)((char*)(v1098)));
        v1102 = (__int64)((__int64)&lframe);
        v1103 = (__int64)(*(__int64*)((char*)(v1101) + 16));
        BSScript_ICachedErrorMessage_ctor((__int64)(v1102));
        v1117 = (__int64)((__int64)DAT_142d8fe10);
        *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1117);
        v1118 = (__int64)((__int64)&lframe + (__int64)24);
        v1119 = (__int64)((__int64)&lframe + (__int64)16);
        *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1118);
        BSFixedString_ctor((__int64)(v1119));
        postError((void*)v1103, (void*)&lframe);
        v1150 = (__int64)((__int64)&lframe + (__int64)16);
        BSFixedString_dtor((__int64)(v1150));
        v1164 = (__int64)((__int64)&lframe);
        BSScript_ICachedErrorMessage_dtor((__int64)(v1164));
    }
    v1178 = (__int64)(*(__int64*)((char*)(v1007) + 8));
    v1179 = (__int64)((__int64)&v_l24);
    v1180 = (__int64)(*(__int64*)((char*)(v1179) + 40));
    v1181 = (__int64)(*(__int64*)((char*)(v1179) + 48));
    v1182 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1178)) != (unsigned char)(v1024));
    v1183 = (unsigned int)(v1182);
    v_w_rsp = (__int64)(v1179);
    return (int)((int)(v1183));
}
}   // namespace f4m_141320a90

// @f4 0x141320d30
// <lambda_f0a0c1dca7c493c2251bfdee1e88ce67>::operator()   bgsgamescriptobjectbindpolicy.cpp:496
namespace f4m_141320d40 {
struct DiagnosticText
{
    void* data;
};

struct ScriptDiagnosticRecord
{
    void* value;
    void* script;
    void* attachedObject;
};

struct ScriptDiagnosticContext
{
    ScriptDiagnosticRecord* record;
    const char** kind;
    void* memberName;
};

extern void BSFixedString_ctor(DiagnosticText* text);
extern const char* BSFixedString_QString(const void* text);
extern void BSFixedString_dtor(DiagnosticText* text);
extern void BSFixedString_op_shift_left(void* output, const char* text);
extern int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

// src: STRING "cannot be initialized because the value is the incorrect type".
void FormatScriptInitializationTypeError(ScriptDiagnosticContext* context, void* output)
{
    DiagnosticText attachedName;
    BSFixedString_ctor(&attachedName);
    typedef void* (*GetDescriptionService)(void*);
    void* object = context->record->attachedObject;
    void* service = ((GetDescriptionService)(*static_cast<void***>(object))[51])(object);
    typedef void (*DescribeValue)(void*, void*, DiagnosticText*);
    ((DescribeValue)(*static_cast<void***>(service))[15])(
        service, context->record->value, &attachedName);
    const char* attached = BSFixedString_QString(&attachedName);
    const char* script = BSFixedString_QString(
        static_cast<char*>(context->record->script) + 0x10);
    const char* member = BSFixedString_QString(context->memberName);
    char buffer[512];
    FormatTextBuffer(buffer, 512,
        "%s %s on script %s attached to %s cannot be initialized because the value is the incorrect type",
        *context->kind, member, script, attached);
    BSFixedString_op_shift_left(output, buffer);
    BSFixedString_dtor(&attachedName);
}
}   // namespace f4m_141320d40

// @f4 0x141320f60
// GameScript::`anonymous namespace'::GetScriptedNPCBase   bgsgamescriptobjectbindpolicy.cpp:545
namespace f4m_141320f70 {
struct TESForm;

// A form component that holds other forms by slot.
struct SlotComponent {
    bool TESActorBaseData_GetTemplateUseFlag(uint32_t slot);
    TESForm* TESActorBaseData_GetTemplateForm(uint32_t slot);
};

struct TESForm {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    SlotComponent slots;
};

// Follows slot 9 from form to form for as long as it leads to another form of type 0x2D; returns the last one.
TESForm* GameScript_GetScriptedNPCBase(TESForm* form)
{
    TESForm* result = form;
    for (TESForm* current = form; current;) {
        SlotComponent* slots = &current->slots;
        current = slots->TESActorBaseData_GetTemplateUseFlag(9) ? slots->TESActorBaseData_GetTemplateForm(9) : 0;
        if (current && current->formType == 0x2D) {
            result = current;
        } else {
            current = 0;
        }
    }
    return result;
}
}   // namespace f4m_141320f70

// @f4 0x1413210f0
// <lambda_a06d8d10d7f13e50d15ea4ee477c3040>::operator()   bgsgamescriptobjectbindpolicy.cpp:1125
namespace f4m_141321100 {
char* BSScript_MergedBoundScript_GetType(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_a06d8d10_op_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* result2 = BSScript_MergedBoundScript_GetType(value1);
    char* result3 = BSScript_MergedBoundScript_GetType((arg1 + 0x8));
    char* value4 = *reinterpret_cast<char**>(result2);
    char* value5 = *reinterpret_cast<char**>(result3);
    char* value6 = *reinterpret_cast<char**>(arg0);
    bool value7 = value5 == value4;
    *reinterpret_cast<uint8_t*>(value6) = value7;
    char* value8 = *reinterpret_cast<char**>(arg0);
    uint8_t value9 = *reinterpret_cast<uint8_t*>(value8);
    bool value10 = value9 == 0;
    return value10;
}
}   // namespace f4m_141321100

// @f4 0x141321160
// <lambda_25004a508e88fa79b11446477fcd2a55>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141321170 {
struct Resource;
struct ResourcePriorityQueue;

struct ResourceManager
{
    unsigned char stateBeforePriorityQueue[0x200];

    ResourcePriorityQueue* PriorityQueue()
    {
        return reinterpret_cast<ResourcePriorityQueue*>(stateBeforePriorityQueue + sizeof(stateBeforePriorityQueue));
    }
};

extern ResourceManager* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(ResourcePriorityQueue* queue, Resource* resource, uint32_t priority);

struct SetResourcePriority
{
    uint32_t priority;

    bool lambda_25004a50_op_call(Resource* const& entry) const;
};

bool SetResourcePriority::lambda_25004a50_op_call(Resource* const& entry) const
{
    Resource* resource = entry;
    if (resource)
        BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0->PriorityQueue(), resource, priority);
    return false;
}
}   // namespace f4m_141321170

// @f4 0x1413211e0
// <lambda_8ba1992401ac2a3359800fb7ad8effc3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413211f0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_8ba19924_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1413211f0

// @f4 0x141321270
// <lambda_ffcece5737cdc8faee985e87fbebcb1b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141321280 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141321280 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141321280 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141321280* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry141321280* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_ffcece57_op_call(void* context, Entry141321280** item)
{
    EntryManager141321280* manager = DAT_1438ccfd0;
    Entry141321280* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141321280

// @f4 0x1413212c0
// <lambda_ffcece5737cdc8faee985e87fbebcb1b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413212d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ffcece57(ManagedObject* const& object)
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
}   // namespace f4m_1413212d0

// @f4 0x141321340
// <lambda_17ebe91c9f8c631e80e3586287637ada>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141321350 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_17ebe91c_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141321350

// @f4 0x141321360
// <lambda_17ebe91c9f8c631e80e3586287637ada>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141321370 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_17ebe91c(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_141321370

// @f4 0x1413213b0
// BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>::Add<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSScript::MergedBoundScript>   bstsmallsharedarray.h:386
namespace f4m_1413213c0 {
// One pending object bind: the script object plus its bound script info.  // src: PDB 1.10.155
struct MergedBoundScript
{
    char pad[16];
};

// A queued object bind.  // src: PDB 1.10.155
struct QueuedObject
{
    void* kCreatedObject;           // src: PDB 1.10.155
    MergedBoundScript kBoundInfo;   // src: PDB 1.10.155
};

// Small array that keeps one element inline and moves to the heap from two on.  // src: PDB 1.10.155
struct QueuedObjectArray
{
    unsigned int uiSize;   // src: PDB 1.10.155
    union
    {
        QueuedObject* pExternalStorage;   // src: PDB 1.10.155
        QueuedObject local;
    };
};

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void ObjectBindPolicy_QueuedObject_ctor_2(void* pItem, const void* arItemInitializer1, const void* arItemInitializer2);
void* MemoryManager_Allocate(void* aBuffer, size_t uiSize, void* pArg, unsigned char aFlag);
void MemoryManager_Deallocate(void* aBuffer, void* pBlock, unsigned char aFlag);
void MemoryManager_UpdateInitState(void* aBuffer, void* pState);

// Appends one element, growing the storage when a second element arrives.
// QueuedObjectArray::Add  // src: PDB 1.10.155
void BSTSmallSharedArray_Add(QueuedObjectArray* array, const void* arItemInitializer1, const void* arItemInitializer2)
{
    unsigned int uiSize = array->uiSize;
    if (uiSize == 0)
    {
        QueuedObject* pLocal = &array->local;
        if (pLocal != nullptr)
            ObjectBindPolicy_QueuedObject_ctor_2(pLocal, arItemInitializer1, arItemInitializer2);
        array->uiSize = 1;
        return;
    }

    size_t uiNewSize = uiSize + 1;
    array->uiSize = (unsigned int)uiNewSize;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    size_t uiByteSize = uiNewSize * sizeof(QueuedObject);
    QueuedObject* pNew = (QueuedObject*)MemoryManager_Allocate(DAT_1438cc980, uiByteSize, nullptr, false);
    if (uiSize == 1)
    {
        memcpy_s(pNew, uiByteSize, &array->local, sizeof(QueuedObject));
    }
    else
    {
        memcpy_s(pNew, uiByteSize, array->pExternalStorage, (size_t)uiSize * sizeof(QueuedObject));
        QueuedObject* pExternalStorage = array->pExternalStorage;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, pExternalStorage, false);
    }

    QueuedObject* pItem = &pNew[uiSize];
    if (pItem != nullptr)
        ObjectBindPolicy_QueuedObject_ctor_2(pItem, arItemInitializer1, arItemInitializer2);
    array->pExternalStorage = pNew;
}
}   // namespace f4m_1413213c0

// @f4 0x141321500
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned _   bstscattertable.h:606
namespace f4m_141321510 {
// src: PC_PDB_2019 0x141321510

namespace GameScript {
namespace ObjectBindPolicy {
struct QueuedObject {
    unsigned char pad[8];
    ~QueuedObject();
};
}
}

typedef GameScript::ObjectBindPolicy::QueuedObject QueuedObject;

template <class T>
class BSTSmallSharedArray {
public:
    unsigned int m_count;
    unsigned char _pad0[4];
    T m_elem;
    unsigned char _pad1[0x10];

    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& other);
};

static inline void releaseValue(BSTSmallSharedArray<QueuedObject>* p)
{
    if (p->m_count == 1)
        p->m_elem.~QueuedObject();
}

struct BSTScatterTableDefaultKVStorage {
    template <class K, class V>
    struct Storage { K key; V value; };
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class K, class V, class StoragePolicy>
struct BSTScatterTableEntry : public StoragePolicy::template Storage<K, V> {
    BSTScatterTableEntry* pNext;
};

template <class K, class V, class StoragePolicy, class HashPolicy, class Allocator, unsigned int T_SIZE>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, StoragePolicy> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchExtractValueFunctor {
        mapped_type* m_pDest;
        bool operator()(const entry_type& e) {
            *m_pDest = e.value;
            return true;
        }
    };

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;

    template <class Functor>
    bool ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, Functor& arFunctor) {
        bool bRemoved = false;
        if (apTable) {
            entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry->pNext) {
                entry_type* pPrev = 0;
                do {
                    if (pEntry->key == arKey && arFunctor(*pEntry)) {
                        bRemoved = true;
                        entry_type* pNext = pEntry->pNext;
                        if (pNext == pTerminator) {
                            if (pPrev)
                                pPrev->pNext = pTerminator;
                            pEntry->pNext = 0;
                            releaseValue(&pEntry->value);
                        } else {
                            pEntry->pNext = 0;
                            releaseValue(&pEntry->value);
                            memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                            pNext->pNext = 0;
                        }
                        ++uiFree;
                    } else {
                        pPrev = pEntry;
                        pEntry = pEntry->pNext;
                    }
                } while (!bRemoved && pEntry != pTerminator);
            }
        }
        return bRemoved;
    }
};

typedef BSTScatterTableTraits<
    unsigned __int64,
    BSTSmallSharedArray<QueuedObject>,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned __int64>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<QueuedObject>, BSTScatterTableDefaultKVStorage> >,
    8
> ObjectBindTraits;

typedef BSTScatterTableKernel<ObjectBindTraits> ObjectBindKernel;

template bool ObjectBindKernel::ConditionalRemoveAt<ObjectBindKernel::AlwaysMatchExtractValueFunctor>(
    BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<QueuedObject>, BSTScatterTableDefaultKVStorage>*,
    unsigned int,
    unsigned __int64 const&,
    ObjectBindKernel::AlwaysMatchExtractValueFunctor&
);
}   // namespace f4m_141321510

// @f4 0x141321660
// Find<unsigned __int64,ArrayEqualFunctor<unsigned __int64,unsigned __int64>,BSTArrayHeapAllocator,unsigned __int64>   bstarrayalg.h:197
namespace f4m_141321670 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141321670

// @f4 0x1413216b0
// Find<unsigned __int64,BSTArrayHeapAllocator,unsigned __int64>   bstarrayalg.h:220
namespace f4m_1413216c0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1413216c0

// @f4 0x141321860
// BSTArray<unsigned __int64,BSTArrayHeapAllocator>::ForEach<GameScript::ObjectBindPolicy::InitQueuedObjects>   bstarray.h:676
namespace f4m_141321870 {
class Node;

extern "C" void GameScript_ObjectBindPolicy_InitScripts(void* object, Node* element);

class NodeArray
{
public:
    uint32_t BSTArray_ForEach(NodeArray* target);

    Node** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t NodeArray::BSTArray_ForEach(NodeArray* target)
{
    Node** current = count == 0 ? 0 : items;
    Node** end = count == 0 ? 0 : items + count;
    for (; current != end; ++current)
        GameScript_ObjectBindPolicy_InitScripts(*(void**)target, *current);
    return 1;
}
}   // namespace f4m_141321870

// @f4 0x1413218c0
// BSTSetBase<BSTSetTraits<unsigned __int64,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<GameScript::ObjectBindPolicy::InitQueuedObjects>   bstset.h:95
namespace f4m_1413218d0 {
namespace GameScript {
struct ObjectBindPolicy { void InitScripts(uint64_t a_uiKey); };
struct InitQueuedObjects {
    ObjectBindPolicy& rObjBindPolicy;
    void operator()(uint64_t key) const { rObjBindPolicy.InitScripts(key); }
};
}

struct ScatterEntry { uint64_t key; uint64_t value; };
struct SetBase {
    char pad00[0xc];
    uint32_t count;
    char pad10[0x18];
    ScatterEntry* entries;
};

// src: PC_PDB_2019 0x1413218d0
void BSTSetBase_ForEach(SetBase const* _this, GameScript::InitQueuedObjects& arFunctor)
{
    ScatterEntry* p = 0;
    ScatterEntry* end1 = 0;
    if (_this->entries) {
        p = _this->entries;
        end1 = _this->entries + _this->count;
        bool done = false;
        do {
            if (p >= end1) { done = true; break; }
            if (p->value != 0) { done = true; break; }
            ++p;
        } while (!done);
    }
    ScatterEntry* end2 = _this->entries ? _this->entries + _this->count : 0;
    if (p != end2) {
        do {
            arFunctor(p->key);
            do { ++p; } while (p < end1 && p->value == 0);
        } while (p != end2);
    }
}
}   // namespace f4m_1413218d0

// @f4 0x141321960
// BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator>::ForEach<GameScript::`anonymous namespace'::RemoveDiskLoadedAliasFunctor>   bstarray.h:676
namespace f4m_141321970 {
struct BGSBaseAlias;
struct ObjectBindPolicy;

struct ObjectHandlePolicy {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual uint64_t GetHandleForObject(uint32_t auiTypeID, const void* apObject) const;
};

void BSScript_ObjectBindPolicy_ClearDiskLoadedBoundInfo(ObjectBindPolicy* apPolicy, uint64_t auiHandle);

struct RemoveDiskLoadedAliasFunctor {
    ObjectBindPolicy* pBindPolicy;
    ObjectHandlePolicy* pHandlePolicy;
};

struct AliasArray {
    BGSBaseAlias** pData;
    uint32_t uiCapacity;
    uint32_t uiPad0C;
    uint32_t uiSize;

    BGSBaseAlias** begin() const {
        return uiSize == 0 ? 0 : pData;
    }

    BGSBaseAlias** end() const {
        return uiSize == 0 ? 0 : pData + uiSize;
    }

    int32_t BSTArray_ForEach_2(RemoveDiskLoadedAliasFunctor& arFunctor);
};

int32_t AliasArray::BSTArray_ForEach_2(RemoveDiskLoadedAliasFunctor& arFunctor) {
    BGSBaseAlias** pCur = begin();
    BGSBaseAlias** pEnd = end();
    for (; pCur != pEnd; ++pCur) {
        BGSBaseAlias* pAlias = *pCur;
        if (pAlias) {
            uint64_t uiHandle = arFunctor.pHandlePolicy->GetHandleForObject(0xa0, pAlias);
            BSScript_ObjectBindPolicy_ClearDiskLoadedBoundInfo(arFunctor.pBindPolicy, uiHandle);
        }
    }
    return 1;
}
}   // namespace f4m_141321970

// @f4 0x1413219e0
// BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>::ForEach<GameScript::ObjectBindPolicy::ResolveQueuedObjectFunctor>   bstsmallsharedarray.h:201
namespace f4m_1413219f0 {
struct Item_1413219f0 {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct ItemList_1413219f0 {
    uint32_t count;
    uint8_t unk04[4];
    union {
        Item_1413219f0* items;
        Item_1413219f0 inlineItem;
    };
};

struct Callback_1413219f0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void invoke(void* context, Item_1413219f0* item, void** values, bool flag) = 0;
};

struct Target_1413219f0 {
    void* unk00;
    Callback_1413219f0* unk08;
};

// src: PC_PDB_2019 0x1413219f0
int BSTSmallSharedArray_ForEach(ItemList_1413219f0* list, Target_1413219f0* target)
{
    uint32_t count = list->count;
    Item_1413219f0* items;
    if (count > 1)
        items = list->items;
    else
        items = &list->inlineItem;

    for (uint32_t index = 0; index < list->count; ++index) {
        Item_1413219f0* item = &items[index];
        if (item->unk00 != 0) {
            void** values = &item->unk08;
            if (values[0] != 0 || values[1] != 0)
                target->unk08->invoke(target->unk00, item, values, false);
        }
    }
    return 1;
}
}   // namespace f4m_1413219f0

// @f4 0x141321a90
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator   bstscattertable.h:1505
namespace f4m_141321aa0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace BSScript {
// A script bound to an object.  src: modding community (Buffout 4 PDB, name)
class BoundScript {
public:
    // A property value.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (0x18 bytes)
    struct SimpleValue {
        uint64_t data[3];
    };
};
}

// A hash table: property names to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class PropertyTable {
public:
    struct Entry {
        BSFixedString key;
        BSScript::BoundScript::SimpleValue value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_6431ab121f50d37dcf41edb9deea62fc_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_6431ab121f50d37dcf41edb9deea62fc_: the work done on each property (its type has no name in C++).
struct Work6431ab12 {
    // _lambda_6431ab121f50d37dcf41edb9deea62fc_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult lambda_6431ab12_op_call(BSFixedString& key, BSScript::BoundScript::SimpleValue& value);

    BSContainer::ForEachResult operator()(BSFixedString& key, BSScript::BoundScript::SimpleValue& value) { return lambda_6431ab12_op_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void PropertyTable::BSTScatterTableBase_ForEachImpl<Work6431ab12>(Work6431ab12& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_141321aa0

// @f4 0x141321b30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,unsigned __int64,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1520
namespace f4m_141321b40 {
extern void GameScript_ObjectBindPolicy_InitScripts(void* apPolicy, uint64_t auiHandle);

namespace {

struct ScatterEntry {
    uint64_t uiKey;
    ScatterEntry* pNext;
};

struct ScatterIterator {
    ScatterEntry* pCurrent;
    ScatterEntry* pEnd;

    ScatterIterator() : pCurrent(0), pEnd(0) {}

    void Start(ScatterEntry* apFirst, ScatterEntry* apLast) {
        pCurrent = apFirst;
        pEnd = apLast;
        bool bFound = false;
        while (!bFound && pCurrent < pEnd) {
            if (pCurrent->pNext) {
                bFound = true;
            } else {
                ++pCurrent;
            }
        }
    }

    void Advance() {
        do {
            ++pCurrent;
        } while (pCurrent < pEnd && pCurrent->pNext == 0);
    }
};

struct InitQueuedObjectsFunctor {
    void* pPolicy;

    void operator()(uint64_t auiHandle) const {
        GameScript_ObjectBindPolicy_InitScripts(pPolicy, auiHandle);
    }
};

struct SetForEachShimFunctor {
    InitQueuedObjectsFunctor* pInner;
};

struct ScatterTable {
    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint64_t uiPad08[3];
    ScatterEntry* pEntries;

    ScatterIterator Begin() const {
        ScatterIterator kIter;
        if (pEntries) {
            kIter.Start(pEntries, pEntries + uiCapacity);
        }
        return kIter;
    }

    ScatterEntry* End() const {
        return pEntries ? pEntries + uiCapacity : 0;
    }
};

}  // namespace

void BSTScatterTableBase_ForEachImpl_2(const ScatterTable* apTable, SetForEachShimFunctor* apFunctor) {
    ScatterIterator kIter;
    if (apTable->pEntries) {
        kIter.Start(apTable->pEntries, apTable->pEntries + apTable->uiCapacity);
    }
    ScatterEntry* pEnd = apTable->pEntries ? apTable->pEntries + apTable->uiCapacity : 0;
    while (kIter.pCurrent != pEnd) {
        (*apFunctor->pInner)(kIter.pCurrent->uiKey);
        kIter.Advance();
    }
}
}   // namespace f4m_141321b40

// @f4 0x141321bd0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator   bstscattertable.h:1520
namespace f4m_141321be0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace BSScript {
// A script bound to an object.  src: modding community (Buffout 4 PDB, name)
class BoundScript {
public:
    // A property value.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (0x18 bytes)
    struct SimpleValue {
        uint64_t data[3];
    };
};
}

// A hash table: property names to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class PropertyTable {
public:
    struct Entry {
        BSFixedString key;
        BSScript::BoundScript::SimpleValue value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<GameScript::`anonymous_namespace'::ConvertPropertyFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_3(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace GameScript {
namespace {
// Converts each property.  src: modding community (Buffout 4 PDB, name)
struct ConvertPropertyFunctor {
    // ConvertPropertyFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult GameScript_ConvertPropertyFunctor_op_call(BSFixedString& key, BSScript::BoundScript::SimpleValue& value);

    BSContainer::ForEachResult operator()(BSFixedString& key, BSScript::BoundScript::SimpleValue& value) { return GameScript_ConvertPropertyFunctor_op_call(key, value); }
};
}
}

// Calls the functor on each used entry until it says to stop.
template <>
void PropertyTable::BSTScatterTableBase_ForEachImpl_3<GameScript::ConvertPropertyFunctor>(GameScript::ConvertPropertyFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_141321be0

// @f4 0x141321c70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __i   bstscattertable.h:1520
namespace f4m_141321c80 {
namespace BSContainer {
enum ForEachResult { kContinue = 1, kStop = 0 };
}

template <class T> class BSTSmallSharedArray { public: unsigned char _pad[0x20]; };

namespace GameScript {
namespace ObjectBindPolicy {
struct QueuedObject { unsigned char _pad[8]; };
struct ResolveObjectListFunctor {
    void* rObjBindPolicy;
    BSContainer::ForEachResult operator()(unsigned __int64, BSTSmallSharedArray<QueuedObject> const&);
};
}
}

struct ScatterEntry {
    unsigned __int64 key;                          // +0x00
    BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject> value; // +0x08 .. 0x27
    unsigned __int64 hash;                         // +0x28
};                                                 // 0x30

struct Table {
    unsigned char _pad0[4];   // +0x00
    unsigned int  count;      // +0x04
    unsigned char _pad1[0x18];// +0x08..0x1f
    ScatterEntry* pTable;     // +0x20
};

// src: PC_PDB_2019 0x141321c80
void BSTScatterTableBase_ForEachImpl_4(Table const* _this, GameScript::ObjectBindPolicy::ResolveObjectListFunctor& arFunctor)
{
    ScatterEntry* p = 0;
    ScatterEntry* end1 = 0;
    if (_this->pTable) {
        p = _this->pTable;
        end1 = _this->pTable + _this->count;
        bool done = false;
        do {
            if (p >= end1) { done = true; break; }
            if (p->hash != 0) { done = true; break; }
            p += 1;
        } while (!done);
    }
    ScatterEntry* end2 = _this->pTable ? _this->pTable + _this->count : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (p != end2) {
        do {
            if (result != BSContainer::kContinue) break;
            result = arFunctor(p->key, p->value);
            do { p += 1; } while (p < end1 && p->hash == 0);
        } while (p != end2);
    }
}
}   // namespace f4m_141321c80

// @f4 0x141321d20
// BSScript::BoundScript::ForEachProperty<GameScript::`anonymous namespace'::ConvertPropertyFunctor>   bsscriptboundscript.h:302
namespace f4m_141321d30 {
struct Visitor_141321d30;

struct Elem_141321d30
{
    char pad00[8];
    char payload[0x18];             // 0x08
};

int GameScript_ConvertPropertyFunctor_op_call(Visitor_141321d30* visitor, Elem_141321d30* elem, void* payload);

struct List_141321d30
{
    char pad00[0x10];
    uint32_t sizeBytes;               // 0x10
    char pad14[4];
    Elem_141321d30 elems[1];          // 0x18

    int BSScript_BoundScript_ForEachProperty(Visitor_141321d30* visitor);
};

int List_141321d30::BSScript_BoundScript_ForEachProperty(Visitor_141321d30* visitor)
{
    uint32_t count = sizeBytes >> 3;
    int result = 1;
    for (uint32_t i = 0; i < count && result == 1; ++i)
    {
        Elem_141321d30* e = &elems[i];
        result = GameScript_ConvertPropertyFunctor_op_call(visitor, e, e->payload);
    }
    return result;
}
}   // namespace f4m_141321d30

// @f4 0x141321d90
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:342
namespace f4m_141321da0 {
struct TableEntry {
    void* key;
    uint32_t value;
    TableEntry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    TableEntry* end;
};

// Looks up a key in a chained table and copies the found value out.
bool BSTScatterTableKernel_GetAt(Table* table, TableEntry* entries, uint32_t hash, void** key, uint32_t* result)
{
    TableEntry* found = 0;
    if (entries) {
        TableEntry* node = &entries[(table->size - 1) & hash];
        if (node && node->next) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool hit = found != 0;
    if (hit) {
        *result = found->value;
    }
    return hit;
}
}   // namespace f4m_141321da0

// @f4 0x141321e00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned _   bstscattertable.h:342
namespace f4m_141321e10 {
// Value stored in the table (32 bytes); assigned through its copy routine.
struct TableValue
{
    uint64_t data[4];
};

void BSTSmallSharedArray_op_assign(TableValue* dest, const TableValue* source);

struct TableEntry
{
    uint64_t    key;    // 00
    TableValue  value;  // 08
    TableEntry* next;   // 28
};

// Hash table with chained entries (BSTScatterTable layout).
struct ScatterTable
{
    uint32_t    unk00;      // 00
    uint32_t    capacity;   // 04
    uint64_t    unk08;      // 08
    TableEntry* sentinel;   // 10

    bool BSTScatterTableKernel_GetAt_2(TableEntry* entries, uint32_t hash, const uint64_t& key, TableValue& value) const;
};

// Looks up key in its hash chain and copies the value out when found.
bool ScatterTable::BSTScatterTableKernel_GetAt_2(TableEntry* entries, uint32_t hash, const uint64_t& key, TableValue& value) const
{
    TableEntry* found = 0;
    if (entries)
    {
        TableEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool ok = found != 0;
    if (ok)
        BSTSmallSharedArray_op_assign(&value, &found->value);
    return ok;
}
}   // namespace f4m_141321e10

// @f4 0x141321e70
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator   bstscattertable.h:962
namespace f4m_141321e80 {
struct Heap;
struct ScatterKey {
    const void* name;
    void BSFixedString_dtor();
};
struct ScatterValue {
    uint64_t content[3];
    void BoundScript_SimpleValue_dtor();
};
struct ScatterEntry;
struct ScatterLink {
    ScatterValue value;
    ScatterEntry* next;
};
struct ScatterEntry {
    ScatterKey key;
    ScatterLink link;
};

void ScrapHeap_Deallocate(Heap*, ScatterEntry* entries);
typedef void (*EntryCleanup)(ScatterKey* key, ScatterValue* value);

struct ScatterTable {
    uint32_t settings;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    ScatterEntry* endOfChain;
    Heap* heap;
    ScatterEntry* entries;

    void BSTScatterTableBase_KillTable(EntryCleanup cleanup, bool releaseStorage);
};

void ScatterTable::BSTScatterTableBase_KillTable(EntryCleanup cleanup, bool releaseStorage)
{
    ScatterLink* link;
    ScatterEntry* entry = entries;
    if (entry) {
        uint32_t remaining = capacity;
        if (remaining) {
            link = &entry->link;
            do {
                --remaining;
                if (link->next) {
                    cleanup(&entry->key, &link->value);
                    link->next = 0;
                    link->value.BoundScript_SimpleValue_dtor();
                    entry->key.BSFixedString_dtor();
                }
                ++entry;
                link = reinterpret_cast<ScatterLink*>(
                    reinterpret_cast<char*>(link) + sizeof(ScatterEntry));
            } while (remaining);
        }
        if (releaseStorage) {
            ScrapHeap_Deallocate(heap, entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    freeSlotHint = capacity;
}
}   // namespace f4m_141321e80

// @f4 0x141321f30
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::Variable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTable   bstscattertable.h:962
namespace f4m_141321f40 {
struct Variable;

// A script value. src: reasoned name
struct Variable_141321f40
{
    uint64_t unk00;                 // 0x00
    uint64_t unk08;                 // 0x08
};
void BSFixedString_dtor(void** string);
void BSScript_Variable_Cleanup(Variable*);

// One chained hash-map slot with a string key and a script value.  src: reasoned name
struct MapEntry_141321f40
{
    void* key;                      // 0x00
    Variable_141321f40 value;       // 0x08
    MapEntry_141321f40* next;       // 0x18
};

// src: reasoned name
struct HashMap_141321f40
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_141321f40* buckets;    // 0x20
};

typedef void (*EntryCallback_141321f40)(MapEntry_141321f40* entry, Variable_141321f40* value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable_2(HashMap_141321f40* map, EntryCallback_141321f40 callback, bool freeBuckets)
{
    MapEntry_141321f40* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                    BSScript_Variable_Cleanup((Variable*)&entry->value);
                    BSFixedString_dtor(&entry->key);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            ScrapHeap_Deallocate(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_141321f40

// @f4 0x141321ff0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __i   bstscattertable.h:962
namespace f4m_141322000 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x4];
    int m4;
    int m8;
    int mc;
    uint8_t pad10[0x10];
    Object2* m20;
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18;
};

struct Object3
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    Object4* m10;
    Object5* m18;
    Object6* m20;
};

struct Object4
{
    int m0;
};

struct Object5
{
    int m0;
};

struct Object6
{
    int m0;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

struct StackObj20
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void BSScript_MergedBoundScript_dtor(void*);
void BSTSmallSharedArray_Clear(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_Object_dtor(void*);
void BSScript_Object_IncRef(void*);
int BSScript_Object_DecRef(void*);

void BSTScatterTableBase_KillTable_3(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    StackObj20 tmp;
    StackObj30 tmp2;
    Object2* table;
    int count;
    Object3* cur;
    int value;
    void* obj;
    int refs;
    void* value2;
    void* value3;
    void* value4;
    void* value5;
    void* value6;
    void* value7;
    table = apArg1->m20;
    if (table != 0)
    {
        count = apArg1->m4;
        if (count != 0)
        {
            cur = (Object3*)&table->m18;
            do
            {
                count = count - 1;
                if (((Object3*)((uint8_t*)cur - 0x10))->m20 != 0)
                {
                    tmp.m0 = ((Object3*)((uint8_t*)cur - 0x10))->m0;
                    if (tmp.m0 == 1)
                    {
                        obj = ((Object3*)((uint8_t*)cur - 0x10))->m8;
                        (&tmp.m8)[0] = obj;
                        if (obj != 0)
                        {
                            BSScript_Object_IncRef(obj);
                        }
                        value2 = ((Object3*)((uint8_t*)cur - 0x10))->m10;
                        (&tmp2.m0)[0] = value2;
                        if (value2 != 0)
                        {
                            _InterlockedIncrement((long*)&((Object4*)value2)->m0);
                        }
                        value3 = ((Object3*)((uint8_t*)cur - 0x10))->m18;
                        (&tmp2.m8)[0] = value3;
                        if (value3 != 0)
                        {
                            _InterlockedIncrement((long*)&((Object5*)value3)->m0);
                        }
                    }
                    else
                    {
                        obj = ((Object3*)((uint8_t*)cur - 0x10))->m8;
                        (&tmp.m8)[0] = obj;
                    }
                    BSTSmallSharedArray_Clear(&tmp);
                    if (tmp.m0 == 1)
                    {
                        BSScript_MergedBoundScript_dtor(&tmp2);
                        value4 = tmp.m8;
                        if (value4 != 0)
                        {
                            refs = BSScript_Object_DecRef(value4);
                            if (refs == 0)
                            {
                                BSScript_Object_dtor(value4);
                                if (DAT_1438cce00 != 2)
                                {
                                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                                }
                                MemoryManager_Deallocate(DAT_1438cc980, value4, 0);
                            }
                        }
                    }
                    (&((Object3*)((uint8_t*)cur - 0x10))->m20)[0] = 0;
                    if (((Object3*)((uint8_t*)cur - 0x10))->m0 == 1)
                    {
                        BSScript_MergedBoundScript_dtor(cur);
                        value5 = ((Object3*)((uint8_t*)cur - 0x10))->m8;
                        if (value5 != 0)
                        {
                            refs = BSScript_Object_DecRef(value5);
                            if (refs == 0)
                            {
                                BSScript_Object_dtor(value5);
                                if (DAT_1438cce00 != 2)
                                {
                                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                                }
                                MemoryManager_Deallocate(DAT_1438cc980, value5, 0);
                            }
                        }
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x30);
            } while (count != 0);
        }
        if (apArg3 != 0)
        {
            value6 = apArg1->m20;
            if (DAT_1438cce00 != 2)
            {
                value7 = apArg1->m20;
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                value6 = value7;
            }
            MemoryManager_Deallocate(DAT_1438cc980, value6, 0);
            (&apArg1->m4)[0] = 0;
            (&apArg1->m20)[0] = 0;
        }
    }
    else
    {
        (&apArg1->m4)[0] = 0;
    }
    value = apArg1->m4;
    (&apArg1->m8)[0] = value;
    (&apArg1->mc)[0] = value;
}
}   // namespace f4m_141322000

// @f4 0x1413221c0
// BSScript::IVirtualMachine::PostErrorToLogger<char [512]>   bsscriptivirtualmachine.h:537
namespace f4m_1413221d0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8dfc8;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_2(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dfc8;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1413221d0

// @f4 0x141322240
// BSScript::IVirtualMachine::PostErrorToLogger<char const [60]>   bsscriptivirtualmachine.h:537
namespace f4m_141322250 {
struct ScriptMachine;
struct FixedString
{
    const char* text;
};

struct CachedErrorMessage
{
    const void* dispatch;
    const char* message;
    FixedString cachedText;
};

extern const void* const DAT_142d8dce0[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* error);
void BSFixedString_ctor(FixedString* text);
void BSFixedString_dtor(FixedString* text);

struct ScriptMachine
{
    typedef void (*ReportError)(ScriptMachine*, CachedErrorMessage*, uint32_t);
    static const size_t reportErrorSlot = 61;
    const ReportError* dispatch;

    void BSScript_IVirtualMachine_PostErrorToLogger(const char* message, uint32_t severity);
};

void ScriptMachine::BSScript_IVirtualMachine_PostErrorToLogger(const char* message, uint32_t severity)
{
    CachedErrorMessage error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.message = message;
    error.dispatch = DAT_142d8dce0;
    BSFixedString_ctor(&error.cachedText);
    dispatch[reportErrorSlot](this, &error, severity);
    BSFixedString_dtor(&error.cachedText);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace f4m_141322250

// @f4 0x1413222c0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_01a9aeccdae85e62e74f9dfdf482b3ee> >   bsscriptivirtualmachine.h:537
namespace f4m_1413222d0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8fdb0;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_3(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8fdb0;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1413222d0

// @f4 0x141322340
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_0b3fc351f45c8a0e2cc48827178e9ffc> >   bsscriptivirtualmachine.h:537
namespace f4m_141322350 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8fd98;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_4(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8fd98;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141322350

// @f4 0x1413223c0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_2a3a9b346400c5bd9a020d8e08352b72> >   bsscriptivirtualmachine.h:537
namespace f4m_1413223d0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8fdf8;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_5(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8fdf8;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1413223d0

// @f4 0x141322440
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_323d95f833a4fd0c41efe4da9b9ca52e> >   bsscriptivirtualmachine.h:537
namespace f4m_141322450 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8fe10;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_6(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8fe10;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141322450

// @f4 0x1413224c0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_44bde64aedc9c96ed6b1f955ebf88a0d> >   bsscriptivirtualmachine.h:537
namespace f4m_1413224d0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8fd80;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_7(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8fd80;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1413224d0

// @f4 0x141322540
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_bc875b062c58f48814969c4d09d76d9d> >   bsscriptivirtualmachine.h:537
namespace f4m_141322550 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8fde0;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_8(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8fde0;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141322550

// @f4 0x1413225c0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_ed07b502b210e8c707dedb26a94ba3a4> >   bsscriptivirtualmachine.h:537
namespace f4m_1413225d0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8fdc8;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_9(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8fdc8;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1413225d0

// @f4 0x141322640
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_f0a0c1dca7c493c2251bfdee1e88ce67> >   bsscriptivirtualmachine.h:537
namespace f4m_141322650 {
struct ScriptMachine;
struct FixedString
{
    const char* text;
};

struct CachedErrorMessage
{
    const void* dispatch;
    const char* message;
    FixedString cachedText;
};

extern const void* const DAT_142d8fe28[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* error);
void BSFixedString_ctor(FixedString* text);
void BSFixedString_dtor(FixedString* text);

struct ScriptMachine
{
    typedef void (*ReportError)(ScriptMachine*, CachedErrorMessage*, uint32_t);
    static const size_t reportErrorSlot = 61;
    const ReportError* dispatch;

    void BSScript_IVirtualMachine_PostErrorToLogger_10(const char* message, uint32_t severity);
};

void ScriptMachine::BSScript_IVirtualMachine_PostErrorToLogger_10(const char* message, uint32_t severity)
{
    CachedErrorMessage error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.message = message;
    error.dispatch = DAT_142d8fe28;
    BSFixedString_ctor(&error.cachedText);
    dispatch[reportErrorSlot](this, &error, severity);
    BSFixedString_dtor(&error.cachedText);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace f4m_141322650

// @f4 0x1413226c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::Variable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTab   bstscattertable.h:438
namespace f4m_1413226d0 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::TypeInfo: the raw type word, 8 bytes)
class TypeInfo
{
public:
    enum RawType
    {
        kNone
    };

    TypeInfo()
    {
        uiRaw = 0;
        eRawType = kNone;
    }

    union
    {
        unsigned __int64 uiRaw;
        RawType eRawType;
    };
};

// src: PC_PDB_2019 (BSScript::Variable: type + 8-byte value, copied through the private Assign 0x1426f0fb0)
class Variable
{
public:
    Variable(const Variable& arVariable)
    {
        uiValue = 0;
        Assign(arVariable);
    }
    Variable& operator=(const Variable& arVariable)
    {
        Assign(arVariable);
        return *this;
    }

private:
    void Assign(const Variable& arVariable) throw();   // Q14: declared nothrow (see BSFixedString)

    TypeInfo varType;          // 0x00
    unsigned __int64 uiValue;  // 0x08
};
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}

    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, BSScript::Variable, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, BSTScatterTableDefaultKVStorage> >, 8>
    StringVariableMapTraits_t;
typedef BSTScatterTableKernel<StringVariableMapTraits_t> StringVariableMapKernel_t;

// src: PC_PDB_2019 0x1413226d0
template bool StringVariableMapKernel_t::SetAt<StringVariableMapKernel_t::NoOpPreviousValueFunctor>(
    StringVariableMapKernel_t::Entry* apTable, unsigned int auiHashValue, const StringVariableMapKernel_t::Key& aKey, const StringVariableMapKernel_t::Value& aValue,
    StringVariableMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace f4m_1413226d0

// @f4 0x141322840
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned _   bstscattertable.h:438
namespace f4m_141322850 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

struct ValueT {
    char data[32];
    ValueT& BSTSmallSharedArray_op_assign(const ValueT& arOther);
};
struct HandleEntry {
    unsigned __int64 key;
    ValueT value;
    HandleEntry* next;
    void BSTScatterTableEntry_ctor(HandleEntry* apNext, const unsigned __int64& aKey, const ValueT& aValue);
};
struct NoOpFunctor {};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* BSTScatterTableKernel_GetNewEntry(HandleEntry* apEntries);
    bool BSTScatterTableKernel_SetAt(HandleEntry* apTable, unsigned int auiHashValue, const unsigned __int64& aKey, const ValueT& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x141322850
bool HandleKernel::BSTScatterTableKernel_SetAt(HandleEntry* apTable, unsigned int auiHashValue, const unsigned __int64& aKey, const ValueT& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            pEntry->BSTScatterTableEntry_ctor(pSentinel, aKey, aValue);
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key == aKey) {
                    pIter->value.BSTSmallSharedArray_op_assign(aValue);
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = BSTScatterTableKernel_GetNewEntry(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, pEntry->key, 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        pFree->BSTScatterTableEntry_ctor(pEntry->next, aKey, aValue);
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        pEntry->BSTScatterTableEntry_ctor(pSentinel, aKey, aValue);
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_141322850

// @f4 0x1413229c0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::Variable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTable   bstscattertable.h:1058
namespace f4m_1413229d0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1413229d0

// @f4 0x141322a50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __i   bstscattertable.h:1058
namespace f4m_141322a60 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_141322a60

// @f4 0x141322b00
// BSScrapArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >::BSScrapArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >   bsscraparray.inl:23
namespace f4m_141322b10 {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_141322b10

// @f4 0x141322b30
// BSScrapArray<BSScript::MergedBoundScript>::BSScrapArray<BSScript::MergedBoundScript>   bsscraparray.inl:35
namespace f4m_141322b40 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSScript::MergedBoundScript>: a BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>.
class BSScript_MergedBoundScriptScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSScript_MergedBoundScriptScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSScript_MergedBoundScriptScrapArray* BSScript_MergedBoundScriptScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BSScript::MergedBoundScript) */);
    return this;
}
}   // namespace f4m_141322b40

// @f4 0x141322ba0
// BSScrapArray<BSScript::BoundScript::SimpleValue>::BSScrapArray<BSScript::BoundScript::SimpleValue>   bsscraparray.inl:23
namespace f4m_141322bb0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSScrapArray_ctor_2(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_141322bb0

// @f4 0x141322bd0
// BSTArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::BSTArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAl   bstarray.inl:43
namespace f4m_141322be0 {
// The allocator constructor of 0x141b10d00 is not declared in the shared headers yet.
void BSTArrayBase_ctor(BSTArrayHeapAllocator* allocator);

// An array head: the heap block at the end, the heap block and element count of
// the array it belongs to in front of it.
// src: reasoned name
struct ArrayHead {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase countBase;
    uint32_t gap;
    BSTArrayHeapAllocator block;
};

ArrayHead* BSTArray_ctor(ArrayHead* array) {
    BSTArrayHeapAllocator* block = &array->block;
    memset(&array->allocator, 0, sizeof(array->allocator) + sizeof(array->countBase));
    BSTArrayBase_ctor(block);
    return array;
}
}   // namespace f4m_141322be0

// @f4 0x141322c00
// BSTArray<BSScript::MergedBoundScript,BSScrapArrayAllocator>::BSTArray<BSScript::MergedBoundScript,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_141322c10 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>
class BSScript_MergedBoundScriptScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSScript_MergedBoundScriptScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSScript_MergedBoundScriptScrapBSTArray* BSScript_MergedBoundScriptScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BSScript::MergedBoundScript) */);
    return this;
}
}   // namespace f4m_141322c10

// @f4 0x141322c70
// BSTArray<BSScript::BoundScript::SimpleValue,BSScrapArrayAllocator>::BSTArray<BSScript::BoundScript::SimpleValue,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_141322c80 {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_ctor_2(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_141322c80

// @f4 0x141322cf0
// BSTDefaultScrapScatterTable<BSFixedString,BSScript::BoundScript::SimpleValue>::BSTDefaultScrapScatterTable<BSFixedString,BSScript::BoundScript::SimpleValue>   bstscraphashmap.h:61
namespace f4m_141322d00 {
extern const char DAT_14380e1f8[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor(Entry* entry)
{
    entry->field_10 = DAT_14380e1f8;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_141322d00

// @f4 0x141322d50
// BSTDefaultScrapScatterTable<BSFixedString,BSScript::Variable>::BSTDefaultScrapScatterTable<BSFixedString,BSScript::Variable>   bstscraphashmap.h:63
namespace f4m_141322d60 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_2(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_141322d60

// @f4 0x141322d70
// BSTDefaultScrapScatterTable<BSFixedString,BSScript::Variable>::BSTDefaultScrapScatterTable<BSFixedString,BSScript::Variable>   bstscraphashmap.h:61
namespace f4m_141322d80 {
extern const char DAT_14380e1f4[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_3(Entry* entry)
{
    entry->field_10 = DAT_14380e1f4;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_141322d80

// @f4 0x141322dd0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTDefaultScrapScatterTable<BSFixedString,BSScript::BoundScript::SimpleValue> > >::BSTHashMapBase<BSTHashMapTraits<BSFi   bsthashmap.h:151
namespace f4m_141322de0 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_14380e1f8;
void MemoryManager_UpdateInitState(void*,uint32_t*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor(InitObject* self)
{
    self->vtable = &DAT_14380e1f8;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, (uint32_t*)&DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_141322de0

// @f4 0x141322e30
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSScript::Variable,BSTDefaultScrapScatterTable<BSFixedString,BSScript::Variable> > >::BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSScript::Variable,BST   bsthashmap.h:153
namespace f4m_141322e40 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMapBase_ctor_2(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_141322e40

// @f4 0x141322e50
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSScript::Variable,BSTDefaultScrapScatterTable<BSFixedString,BSScript::Variable> > >::BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSScript::Variable,BST   bsthashmap.h:151
namespace f4m_141322e60 {
class HeapManager;
class ScrapHeap;
struct ScatterTableEntry;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
extern ScatterTableEntry DAT_14380e1f4;

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(HeapManager* manager);

struct ScrapScatterTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    ScatterTableEntry* sentinel;
    ScrapHeap* heap;
    ScatterTableEntry* entries;
    ScrapScatterTable* BSTHashMapBase_ctor_3();
};

// Sets up an empty table whose entries come from the thread's scrap heap.
ScrapScatterTable* ScrapScatterTable::BSTHashMapBase_ctor_3()
{
    capacity = 0;
    freeCount = 0;
    freeOffset = 0;
    sentinel = &DAT_14380e1f4;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScatterTableEntry** slot = &entries;
    *slot = 0;
    return this;
}
}   // namespace f4m_141322e60

// @f4 0x141322eb0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator   bstscattertable.h:1004
namespace f4m_141322ec0 {
extern const char DAT_14380e1f8[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_2(Entry* entry)
{
    entry->field_10 = DAT_14380e1f8;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_141322ec0

// @f4 0x141322f10
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::Variable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTable   bstscattertable.h:1012
namespace f4m_141322f20 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_14380e1f4;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_141630b70 {
    uint64_t payload[3];
    ScrapEntry_141630b70* next;
};

struct ScrapStorage_141630b70 {
    ScrapHeap* heap;
    ScrapEntry_141630b70* entries;

    ScrapStorage_141630b70() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_141322f20 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_141630b70 storage;

    void ClearEntries() {
        ScrapEntry_141630b70* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x20)
    ScrapTable_141322f20(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_141630b70(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_141322f20::ScrapTable_141322f20(uint32_t initialSize)
    : capacity(CalcPow2Cap_141630b70(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_14380e1f4),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_141630b70*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_141630b70), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_141322f20

// @f4 0x141323000
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::Variable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTable   bstscattertable.h:1004
namespace f4m_141323010 {
extern const char DAT_14380e1f4[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_3(Entry* entry)
{
    entry->field_10 = DAT_14380e1f4;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_141323010

// @f4 0x141323060
// BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::Variable>::BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::Variable>   bstscattertable.h:1611
namespace f4m_141323070 {
// The BSFixedString copy constructor.  src: traced callee
extern "C" void BSFixedString_ctor_2(void* pString, void* pSource);

// The inner object's initialiser.  src: traced callee
extern "C" void BSScript_Variable_Assign(void* pInner, void* pArg);

// The inner object: two overlapping zero views and a second word.
// src: reasoned name
struct InnerObject {
    union {
        uint64_t m_uField00;   // +0x00
        uint32_t m_uField00b;  // +0x00
    };
    uint64_t m_uField08;       // +0x08
};

// The object holding the string and the inner object.  src: reasoned name
struct StringAndInner {
    uint64_t m_string;         // +0x00
    InnerObject m_inner;       // +0x08
};

// Copies the string and initialises the inner object.  src: reasoned name
StringAndInner* BSTScatterTableDefaultKVStorage_ctor(StringAndInner* self, void* pSource, void* pArg)
{
    BSFixedString_ctor_2(self, pSource);

    InnerObject* pInner = &self->m_inner;
    pInner->m_uField00 = 0;
    pInner->m_uField00b = 0;
    pInner->m_uField08 = 0;

    BSScript_Variable_Assign(pInner, pArg);
    return self;
}
}   // namespace f4m_141323070

// @f4 0x1413230a0
// BSTScatterTableDefaultKVStorage<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject> >::BSTScatterTableDefaultKVStorage<unsigned __int64,BSTSmallSharedArray<GameScript::Obj   bstscattertable.h:1611
namespace f4m_1413230b0 {
uint64_t ObjectBindPolicy_QueuedObject_ctor(uint64_t, uint64_t);

uint64_t BSTScatterTableDefaultKVStorage_ctor_2(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value3;
    if (!(value3 != 1)) {
        if (!((arg1 + 16) == 0)) {
            ObjectBindPolicy_QueuedObject_ctor((arg1 + 16), arg3 + 0x8);
            return arg1;
        }
        return arg1;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value5;
    return arg1;
}
}   // namespace f4m_1413230b0

// @f4 0x1413230f0
// BSTScatterTableEntry<BSFixedString,BSScript::Variable,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BSScript::Variable,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_141323100 {
// Copies a BSFixedString into the object's first member.  src: shared symbol map (0x141b41d70)
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

// Initializes the stream member at self+8 from the description at arg4.  src: reasoned name
extern "C" void BSScript_Variable_Assign(void* member, void* description);

// The head of the stream member: either a pointer or a dword, whichever the source selects.
union MemberHead {
    volatile uint64_t pointer;
    volatile uint32_t value;
};

// The stream member: the head at 0x00 and its second pointer at 0x08.  src: reasoned name
struct MemberState {
    MemberHead head;        // 0x00
    volatile uint64_t tail; // 0x08
};

// The object being built: the name at 0x00, the stream member at 0x08 and the owner pointer at 0x18.
// src: reasoned name
struct InfoStreamOwner {
    void* name;           // 0x00 (BSFixedString)
    MemberState member;   // 0x08
    void* field18;        // 0x18
};

// Builds the owner around the supplied name, stream description and owner pointer.  src: reasoned name
void* InfoStreamOwner_Init(InfoStreamOwner* self, void* owner, const void* name, void* description)
{
    BSFixedString_ctor_2(&self->name, name);

    MemberState* member = &self->member;
    member->head.pointer = 0;
    member->head.value = 0;
    member->tail = 0;
    BSScript_Variable_Assign(member, description);

    self->field18 = owner;
    return self;
}
}   // namespace f4m_141323100

// @f4 0x141323140
// BSTScatterTableEntry<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<unsigned __int64,BSTSmallSharedArray<GameSc   bstscattertable.h:70
namespace f4m_141323150 {
// BSTScatterTableEntry constructor for unsigned __int64 key and BSTSmallSharedArray value // src: PDB 1.10.155

struct BSTSmallSharedArray_QueuedObject {
    uint32_t uiSize;
    uint32_t pad04;
    uint64_t data;
};

struct BSTScatterTableEntry {
    uint64_t Key;        // +0x00
    uint32_t uiSize;     // +0x08
    uint32_t pad0c;      // +0x0c
    uint64_t Value;      // +0x10
    uint64_t pad18;      // +0x18
    uint64_t pNext;      // +0x20
    uint64_t pad28;      // +0x28
};

void ObjectBindPolicy_QueuedObject_ctor(void* dest, const void* src);

BSTScatterTableEntry* BSTScatterTableEntry_ctor(
    BSTScatterTableEntry* self,
    BSTScatterTableEntry* apNext,
    const uint64_t* aKey,
    const BSTSmallSharedArray_QueuedObject* aValue)
{
    self->Key = *aKey;
    uint32_t uiSize = aValue->uiSize;
    self->uiSize = uiSize;
    if (uiSize == 1) {
        void* pValue = (char*)self + 0x10;
        if (pValue != nullptr) {
            ObjectBindPolicy_QueuedObject_ctor(pValue, (const void*)((char*)aValue + 8));
            self->pad28 = (uint64_t)apNext;
            return self;
        }
        self->pad28 = (uint64_t)apNext;
        return self;
    }
    uint64_t value = aValue->data;
    self->Value = value;
    uint64_t* pNextSlot = &self->pad28;
    *pNextSlot = (uint64_t)apNext;
    return self;
}
}   // namespace f4m_141323150

// @f4 0x141323240
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString   bstscraphashmap.h:32
namespace f4m_141323250 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_141323250

// @f4 0x141323280
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BSScript::Variable,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BSScript::Varia   bstscraphashmap.h:32
namespace f4m_141323290 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_2(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_141323290

// @f4 0x1413232c0
// BSTScrapHashMap<BSFixedString,BSScript::BoundScript::SimpleValue>::BSTScrapHashMap<BSFixedString,BSScript::BoundScript::SimpleValue>   bstscraphashmap.h:81
namespace f4m_1413232d0 {
// The two handles the object takes from the database.
struct DatabaseHandles_1413232d0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1413232d0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1413232d0 handles; // 0x20
};
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_14380e1f8;
void MemoryManager_UpdateInitState(void*,uint32_t*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_1413232d0* BSTScrapHashMap_ctor(InitObject_1413232d0* self)
{
    self->vtable = &DAT_14380e1f8;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, (uint32_t*)&DAT_1438cce00);
    DatabaseHandles_1413232d0 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1413232d0

// @f4 0x141323320
// BSTScrapHashMap<BSFixedString,BSScript::Variable>::BSTScrapHashMap<BSFixedString,BSScript::Variable>   bstscraphashmap.h:83
namespace f4m_141323330 {
void BSTScatterTableBase_ctor(void*);

void* BSTScrapHashMap_ctor_2(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_141323330

// @f4 0x141323340
// BSTScrapHashMap<BSFixedString,BSScript::Variable>::BSTScrapHashMap<BSFixedString,BSScript::Variable>   bstscraphashmap.h:81
namespace f4m_141323350 {
// The two handles the object takes from the database.
struct DatabaseHandles_141323350
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_141323350
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_141323350 handles; // 0x20
};
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_14380e1f4;
void MemoryManager_UpdateInitState(void*,uint32_t*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_141323350* BSTScrapHashMap_ctor_3(InitObject_141323350* self)
{
    self->vtable = &DAT_14380e1f4;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, (uint32_t*)&DAT_1438cce00);
    DatabaseHandles_141323350 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_141323350

// @f4 0x1413233a0
// BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>::BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>   bstsmallsharedarray.h:111
namespace f4m_1413233b0 {
uint64_t ObjectBindPolicy_QueuedObject_ctor(uint64_t, uint64_t);

uint64_t BSTSmallSharedArray_ctor(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    if (!(value1 != 1)) {
        if (!((arg1 + 8) == 0)) {
            ObjectBindPolicy_QueuedObject_ctor((arg1 + 8), (arg2 + 8));
            return arg1;
        }
        return arg1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value3;
    return arg1;
}
}   // namespace f4m_1413233b0

// @f4 0x141323440
// BSScript::Internal::CachedErrorMessageImpl<<lambda_01a9aeccdae85e62e74f9dfdf482b3ee> >::CachedErrorMessageImpl<<lambda_01a9aeccdae85e62e74f9dfdf482b3ee> >   bsscripterrorlogger.h:159
namespace f4m_141323450 {
extern char DAT_142d8fdb0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8fdb0;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141323450

// @f4 0x141323480
// BSScript::Internal::CachedErrorMessageImpl<<lambda_0b3fc351f45c8a0e2cc48827178e9ffc> >::CachedErrorMessageImpl<<lambda_0b3fc351f45c8a0e2cc48827178e9ffc> >   bsscripterrorlogger.h:159
namespace f4m_141323490 {
extern char DAT_142d8fd98;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_2(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8fd98;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141323490

// @f4 0x1413234c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2a3a9b346400c5bd9a020d8e08352b72> >::CachedErrorMessageImpl<<lambda_2a3a9b346400c5bd9a020d8e08352b72> >   bsscripterrorlogger.h:159
namespace f4m_1413234d0 {
extern char DAT_142d8fdf8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_3(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8fdf8;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1413234d0

// @f4 0x141323500
// BSScript::Internal::CachedErrorMessageImpl<<lambda_323d95f833a4fd0c41efe4da9b9ca52e> >::CachedErrorMessageImpl<<lambda_323d95f833a4fd0c41efe4da9b9ca52e> >   bsscripterrorlogger.h:159
namespace f4m_141323510 {
extern char DAT_142d8fe10;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_4(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8fe10;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141323510

// @f4 0x141323540
// BSScript::Internal::CachedErrorMessageImpl<<lambda_44bde64aedc9c96ed6b1f955ebf88a0d> >::CachedErrorMessageImpl<<lambda_44bde64aedc9c96ed6b1f955ebf88a0d> >   bsscripterrorlogger.h:159
namespace f4m_141323550 {
extern char DAT_142d8fd80;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_5(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8fd80;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141323550

// @f4 0x141323580
// BSScript::Internal::CachedErrorMessageImpl<<lambda_bc875b062c58f48814969c4d09d76d9d> >::CachedErrorMessageImpl<<lambda_bc875b062c58f48814969c4d09d76d9d> >   bsscripterrorlogger.h:159
namespace f4m_141323590 {
extern char DAT_142d8fde0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_6(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8fde0;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141323590

// @f4 0x1413235c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ed07b502b210e8c707dedb26a94ba3a4> >::CachedErrorMessageImpl<<lambda_ed07b502b210e8c707dedb26a94ba3a4> >   bsscripterrorlogger.h:159
namespace f4m_1413235d0 {
extern char DAT_142d8fdc8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_7(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8fdc8;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1413235d0

// @f4 0x141323600
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f0a0c1dca7c493c2251bfdee1e88ce67> >::CachedErrorMessageImpl<<lambda_f0a0c1dca7c493c2251bfdee1e88ce67> >   bsscripterrorlogger.h:159
namespace f4m_141323610 {
extern char DAT_142d8fe28;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_8(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8fe28;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141323610

// @f4 0x141323730
// GameScript::ObjectBindPolicy::QueuedObject::QueuedObject
namespace f4m_141323740 {
void BSScript_Object_IncRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* ObjectBindPolicy_QueuedObject_ctor(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        BSScript_Object_IncRef(value2);
    }
    char* value5 = *reinterpret_cast<char**>((arg1 + 0x8));
    *reinterpret_cast<char**>((arg0 + 0x8)) = value5;
    char* value6 = *reinterpret_cast<char**>((arg1 + 0x8));
    if (value6 != 0) {
        long value7 = _InterlockedIncrement(reinterpret_cast<long*>(value6));
    }
    char* value8 = *reinterpret_cast<char**>((arg1 + 0x10));
    *reinterpret_cast<char**>((arg0 + 0x10)) = value8;
    char* value9 = *reinterpret_cast<char**>((arg1 + 0x10));
    if (value9 != 0) {
        long value10 = _InterlockedIncrement(reinterpret_cast<long*>(value9));
    }
    return arg0;
}
}   // namespace f4m_141323740

// @f4 0x141323790
// GameScript::ObjectBindPolicy::QueuedObject::QueuedObject   bgsgamescriptobjectbindpolicy.h:144
namespace f4m_1413237a0 {
void BSScript_Object_IncRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* ObjectBindPolicy_QueuedObject_ctor_2(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        BSScript_Object_IncRef(value2);
    }
    char* value5 = *reinterpret_cast<char**>(arg2);
    *reinterpret_cast<char**>((arg0 + 0x8)) = value5;
    char* value6 = *reinterpret_cast<char**>(arg2);
    if (value6 != 0) {
        long value7 = _InterlockedIncrement(reinterpret_cast<long*>(value6));
    }
    char* value8 = *reinterpret_cast<char**>((arg2 + 0x8));
    *reinterpret_cast<char**>((arg0 + 0x10)) = value8;
    char* value9 = *reinterpret_cast<char**>((arg2 + 0x8));
    if (value9 != 0) {
        long value10 = _InterlockedIncrement(reinterpret_cast<long*>(value9));
    }
    return arg0;
}
}   // namespace f4m_1413237a0

// @f4 0x141323860
// BSScrapArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >::~BSScrapArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >
namespace f4m_141323870 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSScrapArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_141323870

// @f4 0x141323880
// BSScrapArray<BSScript::BoundScript::SimpleValue>::~BSScrapArray<BSScript::BoundScript::SimpleValue>
namespace f4m_141323890 {
struct ArrayEntry
{
    void BoundScript_SimpleValue_dtor();

    void* unk00;
    void* unk08;
    void* unk10;
};

void BSTArrayBase_dtor(BSTArrayBase* base);

struct EntryArray : BSScrapArrayAllocator, BSTArrayBase
{
    void BSScrapArray_dtor_2();
};

// Destroys every entry, frees the block and tears down the array base.
void EntryArray::BSScrapArray_dtor_2()
{
    ArrayEntry* items = static_cast<ArrayEntry*>(data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].BoundScript_SimpleValue_dtor();
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_141323890

// @f4 0x1413238e0
// BSTArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::~BSTArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayA   bstarray.inl:155
namespace f4m_1413238f0 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_1413238f0

// @f4 0x141323900
// BSTArray<BSScript::BoundScript::SimpleValue,BSScrapArrayAllocator>::~BSTArray<BSScript::BoundScript::SimpleValue,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_141323910 {
struct Object
{
    uint8_t unknown000[8];
    uint8_t* elements;
    uint8_t unknown010[8];
    uint32_t count;
};

void BoundScript_SimpleValue_dtor(uint8_t* element);
void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSTArray_dtor_2(Object* object)
{
    uint8_t* element = object->elements;
    if (element != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                BoundScript_SimpleValue_dtor(element);
                element += 0x18;
                --remaining;
            } while (remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace f4m_141323910

// @f4 0x1413239f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator   bstscattertable.h:1024
namespace f4m_141323a00 {
extern "C" void BSTScatterTableKernel_NoOpFunctor(void* key, void* value);
extern "C" void ScrapHeap_Deallocate(void* scrapHeap, void* table);
extern "C" void BSFixedString_dtor(void* string);
extern "C" void BoundScript_SimpleValue_dtor(void* value);

struct ScrapHeap;

// src: PDB 1.10.155
struct SimpleValue {
    uint32_t eType : 16;
    int32_t eDiffType : 16;
    uint64_t data[2];
};

struct Entry;

// The value and the entry's chain pointer share one storage slot.
struct ValueSlot {
    SimpleValue value;
    Entry* pNext;
};

// src: PDB 1.10.155
struct Entry {
    BSFixedString Key;
    ValueSlot slot;
};

// src: PDB 1.10.155
struct ScatterTableBase {
    char gap0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    ScrapHeap* pThreadScrapHeap;
    Entry* pTable;
};

void BSTScatterTableBase_dtor_2(ScatterTableBase* table)
{
    Entry* pEntry = table->pTable;
    if (pEntry != nullptr)
    {
        uint32_t uiSize = table->uiSize;
        if (uiSize != 0)
        {
            ValueSlot* pSlot = &pEntry->slot;
            do
            {
                --uiSize;
                if (pSlot->pNext != nullptr)
                {
                    BSTScatterTableKernel_NoOpFunctor(pEntry, &pSlot->value);
                    pSlot->pNext = nullptr;
                    BoundScript_SimpleValue_dtor(&pSlot->value);
                    BSFixedString_dtor(&pEntry->Key);
                }
                ++pEntry;
                pSlot = (ValueSlot*)((char*)pSlot + sizeof(Entry));
            } while (uiSize != 0);
        }
        ScrapHeap_Deallocate(table->pThreadScrapHeap, table->pTable);
        table->uiSize = 0;
        table->uiFree = 0;
        table->pTable = nullptr;
        table->uiLastFree = 0;
    }
    else
    {
        table->uiSize = 0;
        table->uiFree = 0;
        table->uiLastFree = 0;
    }
}
}   // namespace f4m_141323a00

// @f4 0x141323ab0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::Variable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTable   bstscattertable.h:1024
namespace f4m_141323ac0 {
struct Count {
    uint32_t lo;
    uint32_t hi;
};

// A nested record held by each entry.
struct SubRecord {
    char unk00[0x10];
    void* ref;
};

// Each entry in the owner's table is 0x20 bytes.
struct Entry {
    void* unk00;
    SubRecord sub;
};

// The container that owns the entry table.
struct Owner {
    uint32_t unk00;
    Count count;
    uint32_t unk0c;
    uint64_t unk10;
    void* holder;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, SubRecord* sub);
void BSScript_Variable_Cleanup(SubRecord* sub);
void BSFixedString_dtor(Entry* entry);
void ScrapHeap_Deallocate(void* holder, Entry* entries);

void BSTScatterTableBase_dtor(Owner* self)
{
    Entry* entry = self->entries;
    if (entry != nullptr) {
        uint32_t remaining = self->count.lo;
        if (remaining != 0) {
            SubRecord* sub = &entry->sub;
            while (remaining--) {
                if (sub->ref != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_2(entry, sub);
                    sub->ref = nullptr;
                    BSScript_Variable_Cleanup(sub);
                    BSFixedString_dtor(entry);
                }
                entry = (Entry*)((char*)entry + sizeof(Entry));
                sub = (SubRecord*)((char*)sub + sizeof(Entry));
            }
        }
        ScrapHeap_Deallocate(self->holder, self->entries);
        self->count.lo = 0;
        self->count.hi = 0;
        self->entries = nullptr;
        self->unk0c = 0;
    } else {
        self->count.lo = 0;
        self->count.hi = 0;
        self->unk0c = 0;
    }
}
}   // namespace f4m_141323ac0

// @f4 0x141323b70
// BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::BoundScript::SimpleValue>::~BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::BoundScript::SimpleValue>
namespace f4m_141323b80 {
struct FixedString141323b80 {
    const char* data;
};
// BSFixedString destructor.
void BSFixedString_dtor(FixedString141323b80* string);
// Destructor of the member at +8.
void BoundScript_SimpleValue_dtor(void* member);

// A named entry: the name, then its data.
struct NamedEntry141323b80 {
    FixedString141323b80 name;  // 00
    char data[8];               // 08

    void BSTScatterTableDefaultKVStorage_dtor();
};

// Destructor: destroy the data, then the name.
void NamedEntry141323b80::BSTScatterTableDefaultKVStorage_dtor()
{
    BoundScript_SimpleValue_dtor(data);
    BSFixedString_dtor(&name);
}
}   // namespace f4m_141323b80

// @f4 0x141323b90
// BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::Variable>::~BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::Variable>
namespace f4m_141323ba0 {
struct FixedString141323ba0 {
    const char* data;
};
// BSFixedString destructor.
void BSFixedString_dtor(FixedString141323ba0* string);
// Destructor of the member at +8.
void BSScript_Variable_Cleanup(void* member);

// A named entry: the name, then its data.
struct NamedEntry141323ba0 {
    FixedString141323ba0 name;  // 00
    char data[8];               // 08

    void BSTScatterTableDefaultKVStorage_dtor_2();
};

// Destructor: destroy the data, then the name.
void NamedEntry141323ba0::BSTScatterTableDefaultKVStorage_dtor_2()
{
    BSScript_Variable_Cleanup(data);
    BSFixedString_dtor(&name);
}
}   // namespace f4m_141323ba0

// @f4 0x141323bd0
// BSTScatterTableEntry<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVS   bstscattertable.h:73
namespace f4m_141323be0 {
void BSFixedString_dtor(char*);
void BoundScript_SimpleValue_dtor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableEntry_dtor(char* p0)
{
    *reinterpret_cast<char**>((p0 + 0x20)) = 0;
    BoundScript_SimpleValue_dtor((p0 + 0x8));
    BSFixedString_dtor(p0);
}
}   // namespace f4m_141323be0

// @f4 0x141323c00
// BSTScatterTableEntry<BSFixedString,BSScript::Variable,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString,BSScript::Variable,BSTScatterTableDefaultKVStorage>   bstscattertable.h:73
namespace f4m_141323c10 {
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

struct Variant_141323c10
{
    char data[0x10];
};

void BSScript_Variable_Cleanup(Variant_141323c10* value) throw();

struct Entry_141323c10
{
    BSFixedString name;         // 0x00
    Variant_141323c10 value;    // 0x08
    void* extra;                // 0x18

    void BSTScatterTableEntry_dtor_2() throw();
};

void Entry_141323c10::BSTScatterTableEntry_dtor_2() throw()
{
    extra = 0;
    BSScript_Variable_Cleanup(&value);
    name.~BSFixedString();
}
}   // namespace f4m_141323c10

// @f4 0x141323cc0
// BSTSmartPointer<BSScript::Struct,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSScript::Struct,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_141323cd0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void BSScript_Struct_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void*,uint32_t*);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BSScript_Struct_dtor(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, (uint32_t*)&DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
}   // namespace f4m_141323cd0

// @f4 0x141323d40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_01a9aeccdae85e62e74f9dfdf482b3ee> >::~CachedErrorMessageImpl<<lambda_01a9aeccdae85e62e74f9dfdf482b3ee> >
namespace f4m_141323d50 {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void Internal_CachedErrorMessageImpl_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace f4m_141323d50

// @f4 0x141323d60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_0b3fc351f45c8a0e2cc48827178e9ffc> >::~CachedErrorMessageImpl<<lambda_0b3fc351f45c8a0e2cc48827178e9ffc> >
namespace f4m_141323d70 {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void Internal_CachedErrorMessageImpl_dtor_2(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace f4m_141323d70

// @f4 0x141323d80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2a3a9b346400c5bd9a020d8e08352b72> >::~CachedErrorMessageImpl<<lambda_2a3a9b346400c5bd9a020d8e08352b72> >
namespace f4m_141323d90 {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void Internal_CachedErrorMessageImpl_dtor_3(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace f4m_141323d90

// @f4 0x141323da0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_323d95f833a4fd0c41efe4da9b9ca52e> >::~CachedErrorMessageImpl<<lambda_323d95f833a4fd0c41efe4da9b9ca52e> >
namespace f4m_141323db0 {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void Internal_CachedErrorMessageImpl_dtor_4(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace f4m_141323db0

// @f4 0x141323dc0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_44bde64aedc9c96ed6b1f955ebf88a0d> >::~CachedErrorMessageImpl<<lambda_44bde64aedc9c96ed6b1f955ebf88a0d> >
namespace f4m_141323dd0 {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void Internal_CachedErrorMessageImpl_dtor_5(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace f4m_141323dd0

// @f4 0x141323de0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_bc875b062c58f48814969c4d09d76d9d> >::~CachedErrorMessageImpl<<lambda_bc875b062c58f48814969c4d09d76d9d> >
namespace f4m_141323df0 {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void Internal_CachedErrorMessageImpl_dtor_6(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace f4m_141323df0

// @f4 0x141323e00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ed07b502b210e8c707dedb26a94ba3a4> >::~CachedErrorMessageImpl<<lambda_ed07b502b210e8c707dedb26a94ba3a4> >
namespace f4m_141323e10 {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void Internal_CachedErrorMessageImpl_dtor_7(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace f4m_141323e10

// @f4 0x141323e20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f0a0c1dca7c493c2251bfdee1e88ce67> >::~CachedErrorMessageImpl<<lambda_f0a0c1dca7c493c2251bfdee1e88ce67> >
namespace f4m_141323e30 {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void Internal_CachedErrorMessageImpl_dtor_8(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace f4m_141323e30

// @f4 0x141323e80
// GameScript::ObjectBindPolicy::QueuedObject::~QueuedObject
namespace f4m_141323e90 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class Member_FUN_140cf8360
{
public:
    ~Member_FUN_140cf8360() throw();

    void* data;
};

class Shared_FUN_1426ebfa0
{
public:
    ~Shared_FUN_1426ebfa0() throw();
    int BSScript_Object_DecRef() throw();

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }
};

struct Holder_141323e90
{
    Shared_FUN_1426ebfa0* shared;   // 0x00
    Member_FUN_140cf8360 member;    // 0x08
};

void ObjectBindPolicy_QueuedObject_dtor(Holder_141323e90* holder)
{
    holder->member.~Member_FUN_140cf8360();
    Shared_FUN_1426ebfa0* shared = holder->shared;
    if (shared && shared->BSScript_Object_DecRef() == 0)
        delete shared;
}
}   // namespace f4m_141323e90

// @f4 0x141323ef0
// BSScript::Struct::operator delete   bsscriptstruct.h:40
namespace f4m_141323f00 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSScript_Struct_op_delete(void* object)
{
    if (object != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
}
}   // namespace f4m_141323f00

// @f4 0x141324000
// BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_141324010 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted141324010 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer141324010 {
    RefCounted141324010* object;

    SmartPointer141324010* BSTSmartPointer_op_assign(const SmartPointer141324010& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer141324010* SmartPointer141324010::BSTSmartPointer_op_assign(const SmartPointer141324010& other)
{
    RefCounted141324010* newObject = other.object;
    RefCounted141324010* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_141324010

// @f4 0x141324040
// BSScript::MergedBoundScript::operator=   bsscriptboundscript.h:250
namespace f4m_141324050 {
void BSTSmartPointer_op_assign_2(NiObject* object1, NiObject* object2);

NiObject* BSScript_MergedBoundScript_op_assign(NiObject* object1, NiObject* object2)
{
    BSTSmartPointer_op_assign_2(object1, object2);
    BSTSmartPointer_op_assign_2(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8),
                   reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object2) + 8));
    return object1;
}
}   // namespace f4m_141324050

// @f4 0x141324090
// GameScript::ObjectBindPolicy::QueuedObject::operator=
namespace f4m_1413240a0 {
// Smart-pointer assignment helpers. // src: PDB 1.10.155
extern "C" void BSTSmartPointer_op_assign_3(void* aDest, const void* aSrc);
extern "C" void BSTSmartPointer_op_assign_2(void* aDest, const void* aSrc);

// src: PDB 1.10.155 - BSScript::MergedBoundScript.
struct QueuedObjectBoundInfo
{
    void* pkChildScript;   // src: PDB 1.10.155
    void* pkParentScript;  // src: PDB 1.10.155

    QueuedObjectBoundInfo& operator=(const QueuedObjectBoundInfo& other)
    {
        BSTSmartPointer_op_assign_2(&pkChildScript, &other.pkChildScript);
        BSTSmartPointer_op_assign_2(&pkParentScript, &other.pkParentScript);
        return *this;
    }
};

// src: PDB 1.10.155 - GameScript::ObjectBindPolicy::QueuedObject.
struct QueuedObject
{
    void* kCreatedObject;                 // src: PDB 1.10.155
    QueuedObjectBoundInfo kBoundInfo;     // src: PDB 1.10.155
};

// GameScript::ObjectBindPolicy::QueuedObject::operator=  // src: PDB 1.10.155
QueuedObject& ObjectBindPolicy_QueuedObject_op_assign(QueuedObject* self, const QueuedObject& other)
{
    BSTSmartPointer_op_assign_3(&self->kCreatedObject, &other.kCreatedObject);
    self->kBoundInfo = other.kBoundInfo;
    return *self;
}
}   // namespace f4m_1413240a0

// @f4 0x141324290
// BSTSetBase<BSTSetTraits<unsigned __int64,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachShimFunctor<GameScript::ObjectBindPolicy::InitQueuedObjects>::operator()   bstset.h:136
namespace f4m_1413242a0 {
void GameScript_ObjectBindPolicy_InitScripts(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t BSTSetBase_SetForEachShimFunctor_op_call(char* p0, char* p1)
{
    char* v1 = *reinterpret_cast<char**>(p0);
    char* v2 = *reinterpret_cast<char**>(p1);
    char* v3 = *reinterpret_cast<char**>(v1);
    GameScript_ObjectBindPolicy_InitScripts(v3, v2);
    return 1;
}
}   // namespace f4m_1413242a0

// @f4 0x1413242b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned _   bstscattertable.h:137
namespace f4m_1413242c0 {
void BSTSmallSharedArray_op_assign(void*, void*);

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_op_call(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallSharedArray_op_assign(*(void**)apArg1, apArg3);
    return true;
}
}   // namespace f4m_1413242c0

// @f4 0x1413242d0
// GameScript::`anonymous namespace'::RemoveDiskLoadedAliasFunctor::operator()   bgsgamescriptobjectbindpolicy.cpp:523
namespace f4m_1413242e0 {
void BSScript_ObjectBindPolicy_ClearDiskLoadedBoundInfo(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GameScript_RemoveDiskLoadedAliasFunctor_op_call(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
        char* value2 = *reinterpret_cast<char**>(value1);
        char* result3 = (*reinterpret_cast<char* (***)(char*, uint32_t, char*)>(value1))[7](value1, 0xA0, arg1);
        char* value4 = *reinterpret_cast<char**>(arg0);
        BSScript_ObjectBindPolicy_ClearDiskLoadedBoundInfo(value4, result3);
    }
    return 1;
}
}   // namespace f4m_1413242e0

// @f4 0x141324310
// BSTScatterTableEntry<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141324320 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x17];
    void* m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BoundScript_SimpleValue_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m20 = 0;
    BoundScript_SimpleValue_dtor(&apArg1->m8, apArg2);
    BSFixedString_dtor(apArg1);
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
}   // namespace f4m_141324320

// @f4 0x141324380
// BSTScatterTableEntry<BSFixedString,BSScript::Variable,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141324390 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BSScript_Variable_Cleanup(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_2(Object* apArg1, int apArg2)
{
    apArg1->m18 = 0;
    BSScript_Variable_Cleanup(&apArg1->m8, apArg2);
    BSFixedString_dtor(apArg1);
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
}   // namespace f4m_141324390

// @f4 0x1413243f0
// BSTScatterTableEntry<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141324400 {
// src: PC_PDB_2019 0x141324400
// Game/Script/BGSGameScriptObjectBindPolicy.cpp
// BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,
//                      BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace GameScript
{
namespace ObjectBindPolicy
{
struct QueuedObject
{
    ~QueuedObject();

    unsigned __int64 uiHandle;
    void* pObject;
    unsigned int uiFlags;
};
}
}

// A shared array that stores a single element in place.
template <class T>
struct BSTSmallSharedArray
{
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1)
            reinterpret_cast<T*>(&kData)->~T();
    }

    unsigned int uiSize;
    // One element is stored in place; more live in a shared heap block.
    union
    {
        T* pHeap;
        unsigned __int64 auiLocal[(sizeof(T) + 7) / 8];
    } kData;
};

template <class KEY, class VALUE, class STORAGE>
struct BSTScatterTableEntry
{
    ~BSTScatterTableEntry() { pNext = 0; }

    KEY kKey;
    VALUE kValue;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableDefaultKVStorage;

typedef BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,
                             BSTScatterTableDefaultKVStorage> QueuedObjectEntry;

void* BSTScatterTableEntry_scalar_deleting_destructor_3(QueuedObjectEntry* pEntry, unsigned int uiFlags)
{
    pEntry->~QueuedObjectEntry();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pEntry, false);
    return pEntry;
}
}   // namespace f4m_141324400

// @f4 0x141324460
// BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_141324470 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BSScript_BoundScript_ClearProperties(void*, int);

Object* BSTSmartPointer_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* value6 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m0) == 0)
        {
            BSScript_BoundScript_ClearProperties(value, apArg2);
            BSFixedString_dtor(&value->m8);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value, 0);
        }
        value6 = value;
    }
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
}   // namespace f4m_141324470

// @f4 0x141324510
// BSScript::Internal::CachedErrorMessageImpl<<lambda_01a9aeccdae85e62e74f9dfdf482b3ee> >::`scalar deleting destructor'
namespace f4m_141324520 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141324520 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141324520* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl141324520* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141324520* CachedErrorMessageImpl141324520::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141324520

// @f4 0x141324580
// BSScript::Internal::CachedErrorMessageImpl<<lambda_0b3fc351f45c8a0e2cc48827178e9ffc> >::`scalar deleting destructor'
namespace f4m_141324590 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141324590 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141324590* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl141324590* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141324590* CachedErrorMessageImpl141324590::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141324590

// @f4 0x1413245f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2a3a9b346400c5bd9a020d8e08352b72> >::`scalar deleting destructor'
namespace f4m_141324600 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141324600 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141324600* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl141324600* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141324600* CachedErrorMessageImpl141324600::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141324600

// @f4 0x141324660
// BSScript::Internal::CachedErrorMessageImpl<<lambda_323d95f833a4fd0c41efe4da9b9ca52e> >::`scalar deleting destructor'
namespace f4m_141324670 {
struct MemoryManager;
struct ErrorDetails;

struct FixedString
{
    const void* entry;
};

struct CachedErrorMessage
{
    const void* dispatch;
    const ErrorDetails* details;
    FixedString message;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSFixedString_dtor(FixedString*);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage*);
void MemoryManager_UpdateInitState(MemoryManager*, int32_t* state);
void MemoryManager_Deallocate(MemoryManager*, void* allocation, bool aligned);

CachedErrorMessage* Internal_CachedErrorMessageImpl_scalar_deleting_destructor(CachedErrorMessage* error, uint32_t deletionFlags)
{
    BSFixedString_dtor(&error->message);
    BSScript_ICachedErrorMessage_dtor(error);

    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, error, false);
    }
    return error;
}
}   // namespace f4m_141324670

// @f4 0x1413246d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_44bde64aedc9c96ed6b1f955ebf88a0d> >::`scalar deleting destructor'
namespace f4m_1413246e0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1413246e0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1413246e0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl1413246e0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1413246e0* CachedErrorMessageImpl1413246e0::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413246e0

// @f4 0x141324740
// BSScript::Internal::CachedErrorMessageImpl<<lambda_bc875b062c58f48814969c4d09d76d9d> >::`scalar deleting destructor'
namespace f4m_141324750 {
// The cached error message object of a script lambda: its base part, then a member at +0x10.
struct CachedErrorMessage
{
    void* vtable;
    void* unk08;
    void* message;
};

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSFixedString_dtor(void** member);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* object);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Scalar deleting destructor: tears the object down and frees it when bit 0 of the flags is set.
CachedErrorMessage* Internal_CachedErrorMessageImpl_scalar_deleting_destructor_2(CachedErrorMessage* object, unsigned int deleteFlags)
{
    BSFixedString_dtor(&object->message);
    BSScript_ICachedErrorMessage_dtor(object);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141324750

// @f4 0x1413247b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ed07b502b210e8c707dedb26a94ba3a4> >::`scalar deleting destructor'
namespace f4m_1413247c0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1413247c0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1413247c0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl1413247c0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1413247c0* CachedErrorMessageImpl1413247c0::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413247c0

// @f4 0x141324820
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f0a0c1dca7c493c2251bfdee1e88ce67> >::`scalar deleting destructor'
namespace f4m_141324830 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141324830 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141324830* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl141324830* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141324830* CachedErrorMessageImpl141324830::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141324830

// @f4 0x141324890
// GameScript::ObjectBindPolicy::QueuedObject::`scalar deleting destructor'
namespace f4m_1413248a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void ObjectBindPolicy_QueuedObject_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ObjectBindPolicy_QueuedObject_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ObjectBindPolicy_QueuedObject_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413248a0

// @f4 0x1413248f0
// BSScript::BoundScript::SimpleValue::`scalar deleting destructor'
namespace f4m_141324900 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BoundScript_SimpleValue_dtor(void*, int);

void* BoundScript_SimpleValue_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BoundScript_SimpleValue_dtor(apArg1, apArg2);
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
}   // namespace f4m_141324900

// @f4 0x141324950
// BSScript::Struct::`scalar deleting destructor'
namespace f4m_141324960 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_Struct_dtor(void*, int);

void* BSScript_Struct_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSScript_Struct_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (apArg1 != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
        }
    }
    return apArg1;
}
}   // namespace f4m_141324960

// @f4 0x1413249c0
// BSTArray<BSScript::MergedBoundScript,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_1413249d0 {
class BSScrapArrayAllocator {
public:
    void* vtable;
    void* data;
    uint32_t capacity;
};

struct RefObject {
    volatile long refCount;
};

struct Element {
    RefObject* first;
    RefObject* second;
};

struct ElementArray : BSScrapArrayAllocator, BSTArrayBase {
};

uint32_t BSTArray_Add(ElementArray* array, Element* source)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacity, sizeof(Element));
    Element* destination = (Element*)array->data + index;
    if (destination) {
        destination->first = source->first;
        if (source->first) {
            _InterlockedIncrement(&source->first->refCount);
        }
        destination->second = source->second;
        if (source->second) {
            _InterlockedIncrement(&source->second->refCount);
        }
    }
    return index;
}
}   // namespace f4m_1413249d0

// @f4 0x141324a40
// BSTArray<unsigned __int64,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141324a50 {
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_2(PointerArray* array, void** item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *item;
        }
    }
    return index;
}
}   // namespace f4m_141324a50

// @f4 0x141324aa0
// BSTArray<BSScript::MergedBoundScript,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141324ab0 {
struct BSScript_MergedBoundScript;  // BSScript::MergedBoundScript
class ScrapHeap;

// BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>
struct BSScript_MergedBoundScriptArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_MergedBoundScriptArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSScript::MergedBoundScript) */);
}
}   // namespace f4m_141324ab0

// @f4 0x141324ae0
// BSTArray<unsigned __int64,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141324af0 {
struct UInt64;  // unsigned___int64

// BSTArray<unsigned___int64, BSTArrayHeapAllocator>
struct UInt64Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UInt64Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(unsigned___int64) */);
}
}   // namespace f4m_141324af0

// @f4 0x141324b20
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141324b30 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 48;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141324b30

// @f4 0x141324c10
// BSTArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_141324c20 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSScrapArrayAllocator_Deallocate(Object*);
void* BSFixedString_dtor(void*);
void* BSScript_BoundScript_ClearProperties(void*);

void BSTArray_Clear(Object* apArg1, unsigned char apArg2)
{
    Object2* value13 = (Object2*)apArg1->m8;
    if (apArg1->m8 != 0)
    {
        Object2* value11 = (Object2*)apArg1->m8;
        if (apArg1->m18 != 0)
        {
            void* value = apArg1->m8;
            int value2 = apArg1->m18;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            void* value10;
            do
            {
                value10 = cur->m0;
                if (cur->m0 != 0)
                {
                    Object3* value5 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m0) == 0)
                    {
                        BSScript_BoundScript_ClearProperties(value5);
                        BSFixedString_dtor(&value5->m8);
                        if (DAT_1438cce00 != 2)
                        {
                            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                        }
                        MemoryManager_Deallocate(DAT_1438cc980, value5, 0);
                    }
                    value10 = value5;
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value11 = cur;
        }
        if (apArg2 != 0)
        {
            BSScrapArrayAllocator_Deallocate(apArg1);
        }
        apArg1->m18 = 0;
        value13 = value11;
    }
}
}   // namespace f4m_141324c20

// @f4 0x141324cd0
// BSTArray<BSScript::BoundScript::SimpleValue,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_141324ce0 {
void BoundScript_SimpleValue_dtor(uint64_t);
void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_Clear_2(int64_t argument1,char argument2)



{

  int64_t value1;

  uint64_t value2;

  

  value1 = *(int64_t *)(argument1 + 8);

  if (value1 != 0) {

    if (*(uint32_t *)(argument1 + 0x18) != 0) {

      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);

      do {

        BoundScript_SimpleValue_dtor((uint64_t)(value1));

        value1 = value1 + 0x18;

        value2 = value2 - 1;

      } while (value2 != 0);

    }

    if (argument2 != '\0') {

      BSScrapArrayAllocator_Deallocate((uint64_t)(argument1));

    }

    *(uint32_t *)(argument1 + 0x18) = 0;

  }

  return;

}
}   // namespace f4m_141324ce0

// @f4 0x141324d40
// BSTArray<unsigned __int64,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141324d50 {
struct UInt64;  // unsigned___int64

// BSTArray<unsigned___int64, BSTArrayHeapAllocator>
struct UInt64Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void UInt64Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141324d50

// @f4 0x141324d90
// BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>::Clear   bstsmallsharedarray.h:297
namespace f4m_141324da0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct Payload_141324da0;

struct Entry_141324da0
{
    Payload_141324da0* payload;   // 0x00
    char sub[0x10];               // 0x08
};

void ObjectBindPolicy_QueuedObject_dtor(void* single) throw();
void BSScript_MergedBoundScript_dtor(void* sub) throw();
int BSScript_Object_DecRef(Payload_141324da0* p) throw();
void BSScript_Object_dtor(Payload_141324da0* p) throw();

inline void Free_141324da0(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
}

struct Container_141324da0
{
    uint32_t count;       // 0x00
    uint32_t pad04;
    union
    {
        char single[16];
        Entry_141324da0* entries;   // 0x08
    };

    void BSTSmallSharedArray_Clear();
};

void Container_141324da0::BSTSmallSharedArray_Clear()
{
    if (count == 1)
    {
        ObjectBindPolicy_QueuedObject_dtor(single);
        count = 0;
        return;
    }
    if (count > 1)
    {
        for (uint32_t i = 0; i < count; ++i)
        {
            Entry_141324da0* e = &entries[i];
            BSScript_MergedBoundScript_dtor(e->sub);
            Payload_141324da0* p = e->payload;
            if (p && !BSScript_Object_DecRef(p))
            {
                BSScript_Object_dtor(p);
                Free_141324da0(p);
            }
        }
        Free_141324da0(entries);
        count = 0;
        return;
    }
    count = 0;
}
}   // namespace f4m_141324da0

// @f4 0x141324ea0
// GameScript::`anonymous namespace'::UniqueIDCompareFunctor::CompareData   bgsgamescriptobjectbindpolicy.cpp:576
namespace f4m_141324eb0 {
// The extra-data list of an inventory stack.
class ExtraDataList {
public:
    void ExtraDataList_GetUniqueID(uint16_t& uniqueID, uint32_t& baseID) const;
};

// One stack of an inventory item.
struct InventoryStack {
    const void* const* vtable;
    uint32_t refCount;
    uint32_t unk0C;
    InventoryStack* nextStack;
    ExtraDataList* extra;      // +0x18
};

// Matches inventory stacks by their unique id.  src: RTTI (GameScript::UniqueIDCompareFunctor)
struct UniqueIDCompareFunctor {
    const void* const* vtable;
    uint16_t uniqueID;         // +0x08

    bool GameScript_UniqueIDCompareFunctor_CompareData(const InventoryStack& stack) const;
};

// True when the stack's extra data carries this functor's unique id.
bool UniqueIDCompareFunctor::GameScript_UniqueIDCompareFunctor_CompareData(const InventoryStack& stack) const
{
    uint16_t stackID = 0;
    uint32_t baseID = 0;
    stack.extra->ExtraDataList_GetUniqueID(stackID, baseID);
    return stackID == uniqueID;
}
}   // namespace f4m_141324eb0

// @f4 0x141325010
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141325020 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141325020

// @f4 0x141325070
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:211
namespace f4m_141325080 {
void BSFixedString_dtor(char*);
void BoundScript_SimpleValue_dtor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableKernel_DestructEntry(char* p0)
{
    *reinterpret_cast<char**>((p0 + 0x20)) = 0;
    BoundScript_SimpleValue_dtor((p0 + 0x8));
    BSFixedString_dtor(p0);
}
}   // namespace f4m_141325080

// @f4 0x1413250a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::Variable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTab   bstscattertable.h:211
namespace f4m_1413250b0 {
void BSFixedString_dtor(char*);
void BSScript_Variable_Cleanup(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableKernel_DestructEntry_2(char* p0)
{
    *reinterpret_cast<char**>((p0 + 0x18)) = 0;
    BSScript_Variable_Cleanup((p0 + 0x8));
    BSFixedString_dtor(p0);
}
}   // namespace f4m_1413250b0

// @f4 0x141325180
// BSTArray<BSScript::BoundScript::SimpleValue,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141325190 {
// BSScript::BoundScript::SimpleValue (24 bytes)
struct BSScript_BoundScript_SimpleValue {
    // BSScript::BoundScript::SimpleValue::~SimpleValue  // src: modding community (Buffout 4 PDB)
    void BoundScript_SimpleValue_dtor();

    uint8_t bytes[24];
};
class ScrapHeap;

// BSTArray<BSScript::BoundScript::SimpleValue, BSScrapArrayAllocator>
struct BSScript_BoundScript_SimpleValueArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSScript_BoundScript_SimpleValueArrayScrap::DestructItems(uint32_t start, uint32_t count)
{
    BSScript_BoundScript_SimpleValue* item = &static_cast<BSScript_BoundScript_SimpleValue*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->BoundScript_SimpleValue_dtor();
        ++item;
    }
}
}   // namespace f4m_141325190

// @f4 0x141325250
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:301
namespace f4m_141325260 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_3(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_141325260

// @f4 0x1413252b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned _   bstscattertable.h:301
namespace f4m_1413252c0 {
struct HashMapEntry
{
    void* key;
    uint8_t unknown008[0x20];
    HashMapEntry* next;
};

struct HashMap
{
    uint8_t unknown000[0x4];
    uint32_t count;
    uint8_t unknown008[0x8];
    HashMapEntry* endMarker;
};

struct KeyReference
{
    void* pointer;
};

HashMapEntry* BSTScatterTableKernel_GetAt_4(HashMap* map, HashMapEntry* buckets, uint32_t hash, KeyReference* key)
{
    HashMapEntry* result = NULL;
    if (buckets != NULL)
    {
        uint32_t mask = map->count - 1;
        HashMapEntry* entry = &buckets[mask & hash];
        if (entry != NULL && entry->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (entry->key == target)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            }
            while (entry != NULL && entry != map->endMarker);
        }
    }
    return result;
}
}   // namespace f4m_1413252c0

// @f4 0x141325310
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1133
namespace f4m_141325320 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

struct HashEntry {
    const void *key;    
    uint64_t value;     
    HashEntry *next;    
};

struct HashTable {
    uint32_t unk000;      
    uint32_t mask;        
    uint32_t unk008;      
    uint32_t unk00c;      
    HashEntry *end;       
    uint64_t unk018;      
    HashEntry *buckets;   
};

bool BSTScatterTableBase_GetAtImpl(HashTable *table, const void **key, uint32_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = *(uint32_t *)((uint8_t *)found + 8);

    return result;
}
}   // namespace f4m_141325320

// @f4 0x1413253b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __i   bstscattertable.h:1133
namespace f4m_1413253c0 {
struct EntryKey
{
    const char* name;
};

struct ScriptEntryValue
{
    uint32_t kind;
    void* payload;
    void* inputType;
    void* outputType;
};

struct ScriptEntry
{
    EntryKey key;
    ScriptEntryValue value;
    ScriptEntry* next;
};

void BSCRC32_GenerateCRC(uint32_t* hash, const char* text, uint32_t seed);
void BSTSmallSharedArray_op_assign(ScriptEntryValue* destination, const ScriptEntryValue* source);

struct ScriptEntryTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeIndex;
    uint32_t reserved;
    ScriptEntry* chainEnd;
    void* allocator;
    ScriptEntry* entries;

    const ScriptEntry* Find(const EntryKey& key, uint32_t hash) const
    {
        const ScriptEntry* found = 0;
        ScriptEntry* buckets = entries;
        if (buckets)
        {
            const ScriptEntry* entry = buckets + (hash & (capacity - 1));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key.name == key.name)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
        return found;
    }
};

bool BSTScatterTableBase_GetAtImpl_2(const ScriptEntryTable* table, const EntryKey& key, ScriptEntryValue& value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key.name, 0);
    const ScriptEntry* entry = table->Find(key, hash);
    bool found = entry ? true : false;
    if (found)
        BSTSmallSharedArray_op_assign(&value, &entry->value);
    return found;
}
}   // namespace f4m_1413253c0

// @f4 0x141325450
// BSScript::Internal::CachedErrorMessageImpl<<lambda_01a9aeccdae85e62e74f9dfdf482b3ee> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141325460 {
class BSFixedString;
void BSFixedString_ctor_3(BSFixedString* str, const char* text);
BSFixedString* BSFixedString_op_assign(BSFixedString* str, const BSFixedString* other);

// Interned engine string handle.  src: modding community
class BSFixedString
{
public:
    const char* data;  // 00
};

extern uint32_t DAT_1458d4178;  // initialization guard bits
extern BSFixedString DAT_1458d4170;
extern char DAT_142c4bb83[];
void QEmptyString_2_destroy_empty();
int atexit_f(void (*function)());

void lambda_323d95f8_op_call(void* owner, BSFixedString* name);

class NamedEntry141325460
{
public:
    BSFixedString* GetName(BSFixedString* out);

    void* vtable;        // 00
    void* owner;         // 08
    BSFixedString name;  // 10
};

// src: reasoned name (returns the entry's name, resolving it from the owner while it is still empty)
BSFixedString* NamedEntry141325460::GetName(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (name.data == DAT_1458d4170.data)
        lambda_323d95f8_op_call(owner, &name);
    return BSFixedString_op_assign(out, &name);
}
}   // namespace f4m_141325460

// @f4 0x1413254d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_0b3fc351f45c8a0e2cc48827178e9ffc> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1413254e0 {
// A script string: one handle to a reference-counted character buffer. // src: CommonLibF4
class BSFixedString
{
public:
	const char* _data;
};

extern BSFixedString DAT_1458d4170;        // the shared empty script string
extern const unsigned char DAT_142c4bb83[];// the "" literal the shared empty string is built from
extern unsigned DAT_1458d4178;             // one-time-initialization guard of the shared empty string

// The captured lambda that formats the error message on first use. // src: PDB 1.10.155
struct ErrorFormatFunctor;

void lambda_bc875b06_op_call(ErrorFormatFunctor* apFunctor, BSFixedString* apValue); // lambda operator()
void BSFixedString_ctor_3(BSFixedString* apString, const unsigned char* apSource);// BSFixedString::BSFixedString
void BSFixedString_op_assign(BSFixedString* apTarget, const BSFixedString* arSource); // BSFixedString::operator=
void atexit_f(void (*apCallback)(void));                              // atexit
void QEmptyString_2_destroy_empty_2();                                                      // dynamic atexit destructor for 'empty'

// A script error message formatted on first use and cached afterwards. // src: PDB 1.10.155
struct CachedErrorMessageImpl
{
	void* vfptr;                 // +0x00 ICachedErrorMessage's vtable
	ErrorFormatFunctor* Functor; // +0x08 the formatting lambda
	BSFixedString sCachedValue;  // +0x10 cached text
};

// CachedErrorMessageImpl::GetErrorMsg // src: PDB 1.10.155
// Formats the message into the cache the first time it is requested, then copies it out.
void Internal_CachedErrorMessageImpl_GetErrorMsg(CachedErrorMessageImpl* apError, BSFixedString* arMessage)
{
	if ((DAT_1458d4178 & 1) == 0)
	{
		DAT_1458d4178 |= 1;
		BSFixedString_ctor_3(&DAT_1458d4170, DAT_142c4bb83);
		atexit_f(QEmptyString_2_destroy_empty_2);
	}

	if (apError->sCachedValue._data == DAT_1458d4170._data)
		lambda_bc875b06_op_call(apError->Functor, &apError->sCachedValue);

	return BSFixedString_op_assign(arMessage, &apError->sCachedValue);
}
}   // namespace f4m_1413254e0

// @f4 0x141325550
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2a3a9b346400c5bd9a020d8e08352b72> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141325560 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_3(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_f0a0c1dc_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_2(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_f0a0c1dc_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_141325560

// @f4 0x1413255d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_323d95f833a4fd0c41efe4da9b9ca52e> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1413255e0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_3(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_2a3a9b34_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_3(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_2a3a9b34_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1413255e0

// @f4 0x141325650
// BSScript::Internal::CachedErrorMessageImpl<<lambda_44bde64aedc9c96ed6b1f955ebf88a0d> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141325660 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_3(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_01a9aecc_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_4(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_01a9aecc_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_141325660

// @f4 0x1413256d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_bc875b062c58f48814969c4d09d76d9d> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1413256e0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_3(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_44bde64a_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_5(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_44bde64a_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1413256e0

// @f4 0x141325750
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ed07b502b210e8c707dedb26a94ba3a4> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141325760 {
// Virtual slot 1 of CachedErrorMessageImpl<lambda> in BSScript::Internal.
// The shared message text is built once and cached in a process-wide slot;
// an exit callback releases it.  // src: RTTI (owner in the claim)

extern "C" {
    void BSFixedString_ctor_3(void* self, const char* text);
    void atexit_f(void (__cdecl* function)(void));
    void lambda_0b3fc351_op_call(void* owner, void* string);
    void BSFixedString_op_assign(void* target, void* string);
    extern uint32_t DAT_1458d4178;
    extern void* DAT_1458d4170;
    extern char QEmptyString_2_destroy_empty;
}

struct CachedErrorMessageImpl {
    void* vtable;      // +0x00
    void* owner;       // +0x08
    void* message;     // +0x10
};

void Internal_CachedErrorMessageImpl_GetErrorMsg_6(CachedErrorMessageImpl* self, void* target)
{
    uint32_t flags = DAT_1458d4178;
    if ((flags & 1) == 0) {
        DAT_1458d4178 = flags | 1;
        BSFixedString_ctor_3(&DAT_1458d4170, "");
        atexit_f(reinterpret_cast<void (__cdecl*)(void)>(&QEmptyString_2_destroy_empty));
    }
    if (self->message == DAT_1458d4170)
        lambda_0b3fc351_op_call(self->owner, &self->message);
    BSFixedString_op_assign(target, &self->message);
}
}   // namespace f4m_141325760

// @f4 0x1413257d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f0a0c1dca7c493c2251bfdee1e88ce67> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1413257e0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_3(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_ed07b502_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_7(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_ed07b502_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1413257e0

// @f4 0x141325850
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::Variable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTab   bstscattertable.h:236
namespace f4m_141325860 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace f4m_141325860

// @f4 0x1413258a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned _   bstscattertable.h:236
namespace f4m_1413258b0 {
namespace GameScript {
namespace ObjectBindPolicy {
// src: PC_PDB_2019 (GameScript::ObjectBindPolicy::QueuedObject)
struct QueuedObject;
}
}

// src: PC_PDB_2019 (BSTSmallSharedArray<T>): a count and either one inline element or a shared buffer.
template <class T>
class BSTSmallSharedArray
{
public:
    uint32_t uiSize;
    T*       pBuffer;
    void*    pInline[2];
};

// src: PC_PDB_2019 (BSTScatterTableDefaultKVStorage)
struct BSTScatterTableDefaultKVStorage
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<K, V, Storage>)
template <class K, class V, class Storage>
struct BSTScatterTableEntry
{
    K                     key;
    V                     value;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<K>)
template <class K>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableHeapAllocator<Entry>)
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: PC_PDB_2019 (BSTScatterTableTraits<...>)
template <class K, class V, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
    typedef HashPolicy HashPolicyType;
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::HashPolicyType
{
public:
    typedef typename Traits::Entry Entry;

    Entry* GetNewEntry(Entry* apTable);

    uint32_t uiSize;       // 04
    uint32_t uiFree;       // 08
    uint32_t uiLastFree;   // 0c
    Entry*   pTerminator;  // 10
};

// src: PC_PDB_2019 0x1413258b0
template <class Traits>
typename BSTScatterTableKernel<Traits>::Entry* BSTScatterTableKernel<Traits>::GetNewEntry(Entry* apTable)
{
    Entry* pEntry = 0;
    if (uiFree > 0)
    {
        const uint32_t uiMask = uiSize - 1;
        do
        {
            Entry* pCandidate = &apTable[uiLastFree = (uiLastFree - 1) & uiMask];
            if (!pCandidate->pNext)
                pEntry = pCandidate;
        } while (!pEntry);
        --uiFree;
    }
    return pEntry;
}

typedef BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject> QueuedObjectArray;
template class BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, QueuedObjectArray, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned __int64>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, QueuedObjectArray, BSTScatterTableDefaultKVStorage> >, 8> >;
}   // namespace f4m_1413258b0

// @f4 0x141325900
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:171
namespace f4m_141325910 {
// BSTScatterTableKernel_GetOccupied: the first entry in [a_begin, a_end) whose pointer at +0x20 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_141325910 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    void*    value;  // 20
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_141325910(const Entry_141325910* a_it, const Entry_141325910* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_141325910* BSTScatterTableKernel_GetOccupied(Entry_141325910* a_begin, Entry_141325910* a_end)
{
    while (IsEmpty_141325910(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_141325910

// @f4 0x141325920
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned _   bstscattertable.h:171
namespace f4m_141325930 {
// BSTScatterTableKernel_GetOccupied_2: the first entry in [a_begin, a_end) whose pointer at +0x28 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_141325930 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    void*    value;  // 28
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_141325930(const Entry_141325930* a_it, const Entry_141325930* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_141325930* BSTScatterTableKernel_GetOccupied_2(Entry_141325930* a_begin, Entry_141325930* a_end)
{
    while (IsEmpty_141325930(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_141325930

// @f4 0x141325940
// BSScript::StructTypeInfo::GetVariableIndex   bsscriptstructtypeinfo.h:118
namespace f4m_141325950 {
// src: PC_PDB_2019 0x141325950
// Game/Script/BGSGameScriptObjectBindPolicy.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, typename Traits::hash_policy()(kKey));
        if (pEntry)
        {
            rValue = pEntry->kValue;
            return true;
        }
        return false;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

class BSFixedString
{
public:
    bool operator==(const BSFixedString& kOther) const { return pData == kOther.pData; }

    void* pData;  // BSStringPool::Entry*
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript
{
    class ObjectTypeInfo;

    class IComplexType
    {
    public:
        virtual ~IComplexType();

        unsigned int uiRefCount;
    };

    class StructTypeInfo : public IComplexType
    {
    public:
        struct StructVar;
        enum LinkValidState
        {
        };

        unsigned int GetVariableIndex(const BSFixedString& asName) const;

        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pContainingObjTypeInfo;
        BSTArray<StructVar, BSTArrayHeapAllocator> VariablesA;
        BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> VarNameIndexMap;
        LinkValidState eLinkedValid;
    };
}

unsigned int BSScript::StructTypeInfo::GetVariableIndex(const BSFixedString& asName) const
{
    unsigned int uiIndex = 0xFFFFFFFF;
    VarNameIndexMap.GetValue(asName, uiIndex);
    return uiIndex;
}
}   // namespace f4m_141325950

// @f4 0x141325a90
// BSTArray<BSScript::MergedBoundScript,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141325aa0 {
// BSTArray_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 16-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_141325aa0 {
    void BSTArray_InitialReserve(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_141325aa0::BSTArray_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 16);
}
}   // namespace f4m_141325aa0

// @f4 0x141325b10
// BSTArray<unsigned __int64,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141325b20 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_141325b20

// @f4 0x141325b40
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:148
namespace f4m_141325b50 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_141325b50

// @f4 0x141325b50
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::Variable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTab   bstscattertable.h:148
namespace f4m_141325b60 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_141325b60

// @f4 0x141325b60
// BSScript::BoundScript::SimpleValue::QDiffType   bsscriptboundscript.h:69
namespace f4m_141325b70 {
struct UnkObject {
    uint16_t unk00;
    int16_t unk02;
};

int BoundScript_SimpleValue_QDiffType(UnkObject* self) {
    return self->unk02;
}
}   // namespace f4m_141325b70

// @f4 0x141325b70
// BSScript::MergedBoundScript::QHasData   bsscriptboundscript.h:258
namespace f4m_141325b80 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
};

bool BSScript_MergedBoundScript_QHasData(Object* object)
{
    if (object->unknown000 == 0 && object->unknown008 == 0)
        return false;
    return true;
}
}   // namespace f4m_141325b80

// @f4 0x141325b90
// BSTScatterTableDefaultKVStorage<BSFixedString,unsigned int>::QKey   bstscattertable.h:1615
namespace f4m_141325ba0 {
void* BSTScatterTableDefaultKVStorage_QKey(void* value)
{
    return value;
}
}   // namespace f4m_141325ba0

// @f4 0x141325ba0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::BoundScript::SimpleValue>::QKey   bstscattertable.h:1615
namespace f4m_141325bb0 {
void* BSTScatterTableDefaultKVStorage_QKey_2(void* value)
{
    return value;
}
}   // namespace f4m_141325bb0

// @f4 0x141325bb0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::Variable>::QKey   bstscattertable.h:1615
namespace f4m_141325bc0 {
void* BSTScatterTableDefaultKVStorage_QKey_3(void* value)
{
    return value;
}
}   // namespace f4m_141325bc0

// @f4 0x141325bc0
// BSTScatterTableDefaultKVStorage<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject> >::QKey   bstscattertable.h:1615
namespace f4m_141325bd0 {
void* BSTScatterTableDefaultKVStorage_QKey_4(void* value)
{
    return value;
}
}   // namespace f4m_141325bd0

// @f4 0x141325bd0
// BSTScatterTableEntry<BSFixedString,unsigned int,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_141325be0 {
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_141325be0

// @f4 0x141325be0
// BSTScatterTableEntry<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_141325bf0 {
void* BSTScatterTableEntry_QKey_2(void* value)
{
    return value;
}
}   // namespace f4m_141325bf0

// @f4 0x141325bf0
// BSTScatterTableEntry<BSFixedString,BSScript::Variable,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_141325c00 {
void* BSTScatterTableEntry_QKey_3(void* value)
{
    return value;
}
}   // namespace f4m_141325c00

// @f4 0x141325c00
// BSTScatterTableEntry<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_141325c10 {
void* BSTScatterTableEntry_QKey_4(void* value)
{
    return value;
}
}   // namespace f4m_141325c10

// @f4 0x141325c10
// BSScript::StructTypeInfo::QName   bsscriptstructtypeinfo.h:87
namespace f4m_141325c20 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BSScript_StructTypeInfo_QName(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_141325c20

// @f4 0x141325c20
// GameScript::`anonymous namespace'::ConvertPropertyFunctor::QNonConvertedProperties   bgsgamescriptobjectbindpolicy.cpp:151
namespace f4m_141325c30 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
};
int GameScript_ConvertPropertyFunctor_QNonConvertedProperties(const UnknownRecord* record)
{
    return record->unk28;
}
}   // namespace f4m_141325c30

// @f4 0x141325c30
// BSScript::BoundScript::QProperty   bsscriptboundscript.h:172
namespace f4m_141325c40 {
// src: reasoned - returns a 32-byte record address after a 24-byte prefix.
unsigned char* GetRecord32Address(unsigned char* base, unsigned int index)
{
    return base + (static_cast<unsigned __int64>(index) * 32 + 24);
}
}   // namespace f4m_141325c40

// @f4 0x141325c40
// BSScript::BoundScript::QPropertyCount   bsscriptboundscript.h:166
namespace f4m_141325c50 {
struct Record_141325c50
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
};
unsigned int BSScript_BoundScript_QPropertyCount(const Record_141325c50* record)
{
    return record->unk10 >> 0x3u;
}
}   // namespace f4m_141325c50

// @f4 0x141325c50
// BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>::QPtr   bstsmallsharedarray.h:228
namespace f4m_141325c60 {
void* BSTSmallSharedArray_QPtr(void* rcx)
{
    if (*(uint32_t*)rcx > 1) {
        return *(void**)((uintptr_t)rcx + 8);
    } else {
        return (void*)((uintptr_t)rcx + 8);
    }
}
}   // namespace f4m_141325c60

// @f4 0x141325c60
// BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>::QPtr   bstsmallsharedarray.h:235
namespace f4m_141325c70 {
void* BSTSmallSharedArray_QPtr_2(void* rcx)
{
    if (*(uint32_t*)rcx > 1) {
        return *(void**)((uintptr_t)rcx + 8);
    } else {
        return (void*)((uintptr_t)rcx + 8);
    }
}
}   // namespace f4m_141325c70

// @f4 0x141325c70
// BSScript::Struct::QStructType   bsscriptstruct.h:52
namespace f4m_141325c80 {
struct RefCounted_141325c80
{
    virtual void Release(int flags) = 0;

    long refCount;              
};

struct Holder_141325c80
{
    uint8_t unk00[0x10];        
    RefCounted_141325c80* object; 
};

void BSScript_Struct_QStructType(Holder_141325c80* holder, RefCounted_141325c80** slot)
{
    RefCounted_141325c80* incoming = holder->object;
    RefCounted_141325c80* previous = *slot;

    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        *slot = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }
}
}   // namespace f4m_141325c80

// @f4 0x141325ca0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:163
namespace f4m_141325cb0 {
// Returns the address of a global object. Name unknown.
extern char DAT_14380e1f8;

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return &DAT_14380e1f8;
}
}   // namespace f4m_141325cb0

// @f4 0x141325cb0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::Variable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTab   bstscattertable.h:163
namespace f4m_141325cc0 {
extern char DAT_14380e1f4;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_2() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_2() const
{
    return &DAT_14380e1f4;
}
}   // namespace f4m_141325cc0

// @f4 0x141325cc0
// BSScript::BoundScript::QType   bsscriptboundscript.h:151
namespace f4m_141325cd0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSScript_BoundScript_QType(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141325cd0

// @f4 0x141325cd0
// BSScript::BoundScript::SimpleValue::QType   bsscriptboundscript.h:68
namespace f4m_141325ce0 {
unsigned short BoundScript_SimpleValue_QType(const unsigned short* value)
{
    return *value;
}
}   // namespace f4m_141325ce0

// @f4 0x141325ce0
// BSScript::TypeTraits<BSTSmartPointer<BSScript::Struct,BSTSmartPointerIntrusiveRefCount> >::QTypeInfo   bsscripttypetraitsstruct.inl:113
namespace f4m_141325cf0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSScript_TypeTraits_QTypeInfo(char* p0)
{
    *reinterpret_cast<char**>(p0) = 0;
    *reinterpret_cast<uint32_t*>(p0) = 0x7;
    return p0;
}
}   // namespace f4m_141325cf0

// @f4 0x141325d00
// BSTScatterTableDefaultKVStorage<BSFixedString,unsigned int>::QValue   bstscattertable.h:1616
namespace f4m_141325d10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141325d10

// @f4 0x141325d10
// BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::BoundScript::SimpleValue>::QValue   bstscattertable.h:1616
namespace f4m_141325d20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141325d20

// @f4 0x141325d20
// BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::Variable>::QValue   bstscattertable.h:1616
namespace f4m_141325d30 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141325d30

// @f4 0x141325d30
// BSTScatterTableDefaultKVStorage<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject> >::QValue   bstscattertable.h:1616
namespace f4m_141325d40 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141325d40

// @f4 0x141325d40
// BSTScatterTableEntry<BSFixedString,unsigned int,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_141325d50 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141325d50

// @f4 0x141325d50
// BSTScatterTableEntry<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_141325d60 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141325d60

// @f4 0x141325d60
// BSTScatterTableEntry<BSFixedString,BSScript::Variable,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_141325d70 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141325d70

// @f4 0x141325d70
// BSTScatterTableEntry<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_141325d80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141325d80

// @f4 0x141325d80
// BSScript::Struct::QVariables   bsscriptstruct.h:142
namespace f4m_141325d90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* BSScript_Struct_QVariables(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_141325d90

// @f4 0x141325d90
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::Variable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTable   bstscattertable.h:916
namespace f4m_141325da0 {
// BSTScatterTableBase_Rehash: grows a scatter table keyed by 64-bit values: allocates twice as many entries (8 for an empty table)
// from the table's allocator, marks them all free, re-inserts every entry in use from the old block, then returns
// the old block to the allocator. The table is a private stand-in of BSTScatterTable (field names after CommonLibF4
// BSTHashMap.h) until include/ has the type.

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

class TableAllocator;

void* ScrapHeap_Allocate(TableAllocator* allocator, uint64_t size, uint32_t alignment);   // allocates a block
void ScrapHeap_Deallocate(TableAllocator* allocator, void* block);                          // frees a block

class ScatterTable
{
public:
    struct Pair
    {
        uint64_t key;
        uint8_t unknown008[0x10];
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    bool BSTScatterTableKernel_SetAt_3(Entry* table, uint32_t hash, const Pair& pair);   // inserts into a table with room
    void BSTScatterTableBase_Rehash();

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    TableAllocator* allocator;
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_Rehash()
{
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    Entry* newEntries = static_cast<Entry*>(ScrapHeap_Allocate(allocator, newCapacity * sizeof(Entry), 0x10));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries)
    {
        Entry* entry = newEntries;
        for (uint32_t count = newCapacity; count; --count)
        {
            entry->next = 0;
            ++entry;
        }
    }
    if (oldEntries)
    {
        Entry* entry = oldEntries;
        while (oldCapacity--)
        {
            if (entry->next)
                BSTScatterTableKernel_SetAt_3(entries, HashKey(entry->pair.key), entry->pair);
            ++entry;
        }
        ScrapHeap_Deallocate(allocator, oldEntries);
    }
}
}   // namespace f4m_141325da0

// @f4 0x141325e60
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __i   bstscattertable.h:916
namespace f4m_141325e70 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_141325e70
{
    unsigned __int64 key;
    void* value[4];
    Entry_FUN_141325e70* next;
};

struct Table_FUN_141325e70
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141325e70* entries;
};

void BSTScatterTableKernel_SetAt_4(Table_FUN_141325e70* table, Entry_FUN_141325e70* entries, unsigned int hash, Entry_FUN_141325e70* source);

void BSTScatterTableBase_Rehash_2(Table_FUN_141325e70* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141325e70* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141325e70* entries = (Entry_FUN_141325e70*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141325e70), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_141325e70* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_4(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141325e70

// @f4 0x141325f70
// BSTSmartPointerIntrusiveRefCount<BSScript::Struct>::Release   bstsmartpointer.h:428
namespace f4m_141325f80 {
class MemoryManager;

struct ReferencedResourceStorag141325f80 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void BSScript_Struct_dtor(ReferencedResourceStorag141325f80* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_141325f80(ReferencedResourceStorag141325f80* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        BSScript_Struct_dtor(resource);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_141325f80

// @f4 0x141325fe0
// BSTArray<unsigned __int64,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_141325ff0 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_141325ff0

// @f4 0x141326040
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTDefaultScatterTable<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolic   bsthashmap.h:228
namespace f4m_141326050 {
// Callees bound to their own addresses, declared with the signatures used here.
void BSCRC32_GenerateCRC(int* out, const void* key, int mode);
void BSTScatterTableKernel_ConditionalRemoveAt(void* object, const void* value, int code, void* owner, void** result);

// A command entry carries a target pointer at offset 0x20.
struct CommandRecord {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    const void* target;
};

struct Container {
    void* unk00;
    CommandRecord command;
};

struct Source {
    const void* key;
};

// Resolve a source's code, then dispatch the command with the caller's value.
void BSTHashMapBase_RemoveAt(Container* container, Source* source, void* value) {
    CommandRecord* cmd = &container->command;
    int code;
    BSCRC32_GenerateCRC(&code, source->key, 0);

    __declspec(align(16)) void* result = value;
    BSTScatterTableKernel_ConditionalRemoveAt(cmd, cmd->target, code, source, &result);
}
}   // namespace f4m_141326050

// @f4 0x1413260a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned _   bstscattertable.h:681
namespace f4m_1413260b0 {
void BSTScatterTableKernel_ConditionalRemoveAt(void* object, void* source, void* count, void* context, void*& value);

void BSTScatterTableKernel_RemoveAt(void* object, void* source, void* count, void* context, void* value)
{
    void* copy = value;
    BSTScatterTableKernel_ConditionalRemoveAt(object, source, count, context, copy);
}
}   // namespace f4m_1413260b0

// @f4 0x1413260d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __i   bstscattertable.h:1150
namespace f4m_1413260e0 {
// BSTScatterTableBase_RemoveAtImpl: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1413260e0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value);
};

void Table_1413260e0::BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value)
{
	Table_1413260e0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_1413260e0

// @f4 0x141326180
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::Variable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTab   bstscattertable.h:370
namespace f4m_141326190 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_3(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_141326190

// @f4 0x141326320
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned _   bstscattertable.h:370
namespace f4m_141326330 {
extern "C" uint32_t __fastcall BSCRC32_GenerateCRC(uint32_t* hashOut, uint64_t key, uint32_t seed);

struct _141326330_Entry {
    uint64_t key;
    uint8_t data[0x20];
    _141326330_Entry* next;
};


class _141326330_Table {
public:
    uint32_t unk0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t freeCursor;
    _141326330_Entry* sentinel;

    // src: reasoned name
    bool InsertEntry(_141326330_Entry* entries, uint32_t hash, const _141326330_Entry* src);
};


// Inserts a 48-byte scatter-table entry with Robin-Hood-style chain relocation.
bool _141326330_Table::InsertEntry(_141326330_Entry* entries, uint32_t hash, const _141326330_Entry* src) {
    if (entries) {
        uint32_t mask = cap - 1;
        _141326330_Entry* slot = entries + (hash & mask);
        if (!slot->next) {
            memcpy_s(slot, sizeof(*slot), src, sizeof(*slot));
            slot->next = sentinel;
            --freeCount;
            return true;
        }
        _141326330_Entry* freeSlot = 0;
        if (freeCount) {
            do {
                freeCursor = (freeCursor - 1) & mask;
                _141326330_Entry* cand = entries + freeCursor;
                if (!cand->next) {
                    freeSlot = cand;
                }
            } while (!freeSlot);
            --freeCount;
        }
        uint32_t bh;
        BSCRC32_GenerateCRC(&bh, slot->key, 0);
        _141326330_Entry* head = entries + (bh & (cap - 1));
        if (slot == head) {
            memcpy_s(freeSlot, sizeof(*slot), src, sizeof(*slot));
            freeSlot->next = slot->next;
            slot->next = freeSlot;
        } else {
            _141326330_Entry* prev = head;
            while (prev->next != slot) {
                prev = prev->next;
            }
            memcpy_s(freeSlot, sizeof(*slot), slot, sizeof(*slot));
            prev->next = freeSlot;
            memcpy_s(slot, sizeof(*slot), src, sizeof(*slot));
            slot->next = sentinel;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_141326330

// @f4 0x1413264c0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::Variable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTable   bstscattertable.h:1077
namespace f4m_1413264d0 {
struct HashMap_1413264d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_1413264d0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1413264d0* map);

void BSTScatterTableBase_SetAtImpl_3(HashMap_1413264d0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1413264d0

// @f4 0x141326550
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __i   bstscattertable.h:1077
namespace f4m_141326560 {
struct HashMap_141326560
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_141326560* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_141326560* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_141326560* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_141326560

// @f4 0x142ad3440
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad3450 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad3450

// @f4 0x142ad3450
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ad3460 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ad3460

// @f4 0x142ad3470
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad3480 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_3(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad3480

// @f4 0x142ad34a0
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad34b0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_3(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_3(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ad34b0

// @f4 0x142ad34d0
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad34e0 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_3(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad34e0

// @f4 0x142ad3500
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad3510 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_3(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad3510

// @f4 0x142ad3530
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad3540 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor_3(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_3(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ad3540

// @f4 0x142ad3560
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ad3570 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adcd24;
extern float DAT_145adcd28;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adcd24 = fBS2HkScaleSC_f;
	DAT_145adcd28 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ad3570

// @f4 0x142ad3590
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ad35a0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adcd14;
extern float DAT_145adcd18;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adcd14 = fHk2BSScaleSC;
	DAT_145adcd18 = fHk2BSScaleSC;
}
}   // namespace f4m_142ad35a0

// @f4 0x142bf7460
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf7470 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bf7470

// @f4 0x142bf74f0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf7500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf7500

// @f4 0x142bf7500
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf7510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf7510

// @f4 0x142bf7510
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf7520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf7520

// @f4 0x142bf7520
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf7530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf7530

// @f4 0x142bf7530
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf7540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf7540
