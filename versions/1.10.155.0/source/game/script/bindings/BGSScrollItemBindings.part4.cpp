#include "f4_common.h"
#include <intrin.h>
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1413e5c00
// GameScript::`anonymous namespace'::ScrollCastFunctor::SaveImpl   bgsscrollitembindings.cpp:116
namespace f4m_1413e5c10 {
struct Object;
struct Type1_10;

struct Member18_Object
{
	char data[0x4];
};

struct Member1c_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
	Member18_Object k18;
	Member1c_Object k1c;
};

struct Type1_10
{
	char pad00[0x14];
	unsigned int u14;
};

unsigned char GameScript_WriteFormIDToSave(unsigned __int64, unsigned int);
unsigned char GameScript_SaveObjectReferenceHandle(unsigned __int64, void*);

unsigned char GameScript_ScrollCastFunctor_SaveImpl(Object* apThis, unsigned __int64 auiArg1)
{
	Type1_10* v0 = apThis->p10;
	unsigned int v1;
	v1 = 0;
	if (v0)
	{
	v1 = v0->u14;
	}
	unsigned char r0 = GameScript_WriteFormIDToSave(auiArg1, v1);
	unsigned __int64 v3;
	v3 = r0;
	if ((unsigned char)r0)
	{
	unsigned char r1 = GameScript_SaveObjectReferenceHandle(auiArg1, &apThis->k18);
	unsigned __int64 v2;
	v2 = r1;
	if ((unsigned char)r1)
	{
	unsigned char r2 = GameScript_SaveObjectReferenceHandle(auiArg1, &apThis->k1c);
	if ((unsigned char)r2)
	{
	return 1;
	}
	v2 = r2;
	}
	v3 = v2;
	}
	return 0;
}
}   // namespace f4m_1413e5c10

// @f4 0x1413e5c70
// GameScript::`anonymous namespace'::ScrollCastFunctor::LoadImpl   bgsscrollitembindings.cpp:136
namespace f4m_1413e5c80 {
struct SaveReader;
struct LoadContext;

struct TESForm
{
    void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t changeFlags;
    uint8_t formType;
};

struct ScriptState
{
    virtual ~ScriptState();

    long referenceCount;
};

struct ScriptSystem
{
    ScriptState* State()
    {
        const size_t stateOffset = 0xb0;
        return *reinterpret_cast<ScriptState**>(reinterpret_cast<char*>(this) + stateOffset);
    }
};

extern ScriptSystem* DAT_1458d3308;
TESForm* TESForm_GetFormByNumericID(uint32_t formId);
bool GameScript_ReadFormIDFromSave(SaveReader* reader, uint32_t* formId);
bool GameScript_LoadObjectReferenceHandle(SaveReader* reader, uint32_t* reference, bool* resolved);

struct ScrollCastFunctor
{
    void* vtable;
    uint64_t stackId;
    TESForm* scroll;
    uint32_t caster;
    uint32_t target;
    ScriptState* state;

    bool ReadPayload(SaveReader* reader, bool* resolved);
    bool GameScript_ScrollCastFunctor_LoadImpl(SaveReader* reader, LoadContext* context, bool* resolved);
};

__forceinline bool ScrollCastFunctor::ReadPayload(SaveReader* reader, bool* resolved)
{
    uint32_t formId = 0;
    if (!GameScript_ReadFormIDFromSave(reader, &formId))
        return false;
    if (formId)
    {
        TESForm* form = TESForm_GetFormByNumericID(formId);
        bool isScroll;
        if (form && form->formType == 0x1a)
        {
            isScroll = true;
            scroll = form;
        }
        else
        {
            isScroll = false;
        }
        *resolved = *resolved && isScroll;
    }
    return GameScript_LoadObjectReferenceHandle(reader, &caster, resolved)
        && GameScript_LoadObjectReferenceHandle(reader, &target, resolved);
}

bool ScrollCastFunctor::GameScript_ScrollCastFunctor_LoadImpl(SaveReader* reader, LoadContext*, bool* resolved)
{
    const bool loaded = ReadPayload(reader, resolved);
    ScriptState* replacement = DAT_1458d3308->State();
    ScriptState* previous = state;
    if (replacement != previous)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->referenceCount);
        state = replacement;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0)
            delete previous;
    }
    return loaded;
}
}   // namespace f4m_1413e5c80

// @f4 0x1413e5d60
// GameScript::`anonymous namespace'::latentMem_Scroll_Cast   bgsscrollitembindings.cpp:166
namespace f4m_1413e5d70 {
// src: PC_PDB_2019 0x1413e5d70
// The vtable of ScrollCastFunctor and the globals used by the latent cast function.
extern "C" {
    extern char DAT_142da3118;                 // ScrollCastFunctor vftable
    extern char DAT_1438cc980;                 // memory manager buffer
    extern unsigned int DAT_1438cce00;         // memory manager init fence
    extern void* DAT_1458d3308;                // GameVM singleton
    void MemoryManager_UpdateInitState(char*, unsigned int*);
    void* MemoryManager_Allocate(void*, size_t, unsigned int, bool);
    unsigned int* TESObjectREFR_GetHandle(void*, unsigned int*);
    bool GameVM_QueueRenderSafeCall(void*, void*);
}

namespace BSScript {
struct IVirtualMachine {
    void* vtable;
    long refCount;
};
}

struct ScrollItem;
struct TESObjectREFR;

struct DelayFunctor {
    void* vtable;
    long refCount;
};

struct FunctorPointer {
    DelayFunctor* ptr;
    FunctorPointer(DelayFunctor* p) : ptr(p) {
        if (p) _InterlockedIncrement(&p->refCount);
    }
    ~FunctorPointer() {
        DelayFunctor* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            void** vt = static_cast<void**>(p->vtable);
            (reinterpret_cast<void (__fastcall *)(DelayFunctor*, int)>(vt[0]))(p, 1);
        }
    }
};

struct ScrollCastFunctor {
    void* vtable;
    long refCount;
    unsigned int stackID;
    void* apSelf;
    unsigned int arg1Handle;
    unsigned int arg2Handle;
    void* apVM;
};

namespace GameScript {
namespace {

// src: PC_PDB_2019 0x1413e5d70
bool latentMem_Scroll_Cast(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                           ScrollItem* apSelf, TESObjectREFR* arg1, TESObjectREFR* arg2)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrollCastFunctor* functor = static_cast<ScrollCastFunctor*>(
        MemoryManager_Allocate(&DAT_1438cc980, 0x28, 0, false));

    if (functor) {
        unsigned int hArg2, hArg1;
        unsigned int* handle2 = TESObjectREFR_GetHandle(arg2, &hArg2);
        unsigned int* handle1 = TESObjectREFR_GetHandle(arg1, &hArg1);
        functor->refCount = 0;
        functor->stackID = auiStackID;
        functor->apSelf = apSelf;
        void** slot = &functor->vtable;
        slot[0] = &DAT_142da3118;
        functor->arg1Handle = *handle1;
        functor->arg2Handle = *handle2;
        void** vmSlot = &functor->apVM;
        *vmSlot = apVM;
        if (apVM) _InterlockedIncrement(&apVM->refCount);
    } else {
        functor = nullptr;
    }

    FunctorPointer smartPtr(reinterpret_cast<DelayFunctor*>(functor));
    return GameVM_QueueRenderSafeCall(DAT_1458d3308, &smartPtr);
}

} // namespace
} // namespace GameScript
}   // namespace f4m_1413e5d70

// @f4 0x1413e6030
// <lambda_e92952dfc1700e850eae76150f339d91>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413e6040 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e92952df_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413e6040

// @f4 0x1413e6190
// <lambda_5548f41d8a03169755d4f5e46a3d28a0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413e61a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5548f41d_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413e61a0

// @f4 0x1413e65f0
// GameScript::`anonymous namespace'::ScrollCastFunctor::~ScrollCastFunctor
namespace f4m_1413e6600 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x20.  src: reasoned name
struct Holder {
    char unknown000[0x20];
    RefObject* object;

    void GameScript_ScrollCastFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::GameScript_ScrollCastFunctor_dtor()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace f4m_1413e6600

// @f4 0x1413e6750
// GameScript::`anonymous namespace'::ScrollCastFunctor::`scalar deleting destructor'
namespace f4m_1413e6760 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void GameScript_DelayFunctor_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* GameScript_ScrollCastFunctor_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[4]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    GameScript_DelayFunctor_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1413e6760

// @f4 0x1413e68b0
// GameScript::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::ScrollCastFunctor,22>::Create   bgsgamescriptdelayfunctor.h:136
namespace f4m_1413e68c0 {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern const void* const DAT_142da3118[];

extern void MemoryManager_UpdateInitState(char* buffer, uint32_t* initFence);
extern void* MemoryManager_Allocate(char* buffer, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <typename T, typename RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;

    BSTSmartPointer(T* apObj)
        : pPtr(apObj)
    {
        if (pPtr != 0)
        {
            pPtr->IncRef();
        }
    }

    ~BSTSmartPointer()
    {
        if (pPtr != 0)
        {
            pPtr->DecRef();
        }
    }

    void Swap(BSTSmartPointer& other)
    {
        if (pPtr != other.pPtr)
        {
            T* pTemp = pPtr;
            pPtr = other.pPtr;
            other.pPtr = pTemp;
        }
    }

    BSTSmartPointer& operator=(T* apObj)
    {
        BSTSmartPointer tmp(apObj);
        Swap(tmp);
        return *this;
    }
};

namespace GameScript
{

struct FunctorMemberPtr
{
    void* pObject;

    FunctorMemberPtr()
        : pObject(0)
    {
    }
};

class DelayFunctor
{
public:
    const void* const* vtable;
    long iRefCount;
    uint32_t uiPad0C;
    uint64_t uiStackID;

    DelayFunctor()
        : iRefCount(0)
        , uiPad0C(0)
        , uiStackID(0)
    {
        vtable = DAT_142da3118;
    }

    void IncRef()
    {
        _InterlockedIncrement(&iRefCount);
    }

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
        {
            typedef void (*DtorFn)(DelayFunctor*, uint32_t);
            reinterpret_cast<DtorFn>(vtable[0])(this, 1);
        }
    }
};

namespace
{

class ScrollCastFunctor : public DelayFunctor
{
public:
    FunctorMemberPtr pCaster;
    FunctorMemberPtr pTarget;

    ScrollCastFunctor()
        : DelayFunctor()
    {
    }

    static void* operator new(size_t size)
    {
        return AllocateMemory(size);
    }
};

}

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const = 0;
};

template <typename TFunctor, int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const;
};

// src: PC_PDB_2019 0x1413e68c0
template <>
void ConcreteDelayFunctorFactory<ScrollCastFunctor, 22>::Create(
    BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const
{
    apNewObj = new ScrollCastFunctor();
}

}
}   // namespace f4m_1413e68c0

// @f4 0x142ad98c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ad98d0 {
// A slot of the large pointer table cleared at startup.
struct PointerTableSlot142ad98d0 {
    void* object;
    uint64_t data;
};

extern PointerTableSlot142ad98d0 DAT_1438cd038[0x200000];

void destroy_HandleEntries();
int atexit_f(void (*function)());

// Dynamic initializer: clears every slot of the table, then registers its exit-time destructor.
int init_HandleEntries()
{
    int i = 0x200000 - 1;
    PointerTableSlot142ad98d0* slot = DAT_1438cd038;
    for (; i >= 0; --i) {
        slot->object = 0;
        ++slot;
    }
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142ad98d0

// @f4 0x142ad98f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ad9900 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ad9900

// @f4 0x142ad9a60
// GameScript::`anonymous namespace'::`dynamic initializer for 'sScrollCastFunctorFactory''   bgsscrollitembindings.cpp:66
namespace f4m_142ad9a70 {
extern unsigned char sScrollCastFunctorFactory_f[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_f(void (*)());
void GameScript_destroy_sScrollCastFunctorFactory();

void GameScript_init_sScrollCastFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(0x16, sScrollCastFunctorFactory_f);
    atexit_f(GameScript_destroy_sScrollCastFunctorFactory);
}
}   // namespace f4m_142ad9a70

// @f4 0x142bf9a30
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf9a40 {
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
void DestroyNiPtrArray_142bf9a40() {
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
}   // namespace f4m_142bf9a40

// @f4 0x142bf9ae0
// GameScript::`anonymous namespace'::`dynamic atexit destructor for 'sScrollCastFunctorFactory''
namespace f4m_142bf9af0 {
// GameScript::ConcreteDelayFunctorFactory<ScrollCastFunctor, 22>
struct ScrollCastFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da3158[];  // ConcreteDelayFunctorFactory<ScrollCastFunctor, 22> vftable
extern ScrollCastFunctorFactory sScrollCastFunctorFactory_f;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(ScrollCastFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ScrollCastFunctor,22> (exit-time destructor of the global factory instance)
void ScrollCastFunctorFactory_DestroyGlobal()
{
    sScrollCastFunctorFactory_f.vtable = DAT_142da3158;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x16);
    GameScript_DelayFunctorFactory_dtor(&sScrollCastFunctorFactory_f);
}
}   // namespace f4m_142bf9af0
