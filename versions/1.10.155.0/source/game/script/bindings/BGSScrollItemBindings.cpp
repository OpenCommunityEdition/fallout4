#include "f4_common.h"
#include <intrin.h>
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1413e58a0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413e58b0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1413e58b0

// @f4 0x1413e58f0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413e5900 {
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
}   // namespace f4m_1413e5900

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

// @f4 0x1413e5e70
// GameScript::BindScrollItemTypeToScript   bgsscrollitembindings.cpp:175
namespace f4m_1413e5e80 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 26 as "Scroll".  src: STRING "Scroll"
void GameScript_BindScrollItemTypeToScript(Holder* holder)
{
    holder->sink->Report(26, "Scroll");
}
}   // namespace f4m_1413e5e80

// @f4 0x1413e5fb0
// <lambda_ccca18c691715caa732b8112141fe357>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413e5fc0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ccca18c6_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413e5fc0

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

// @f4 0x1413e60b0
// <lambda_4ed0ab24f8ea38407a4201f759043074>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413e60c0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_4ed0ab24_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413e60c0

// @f4 0x1413e6140
// <lambda_81fbc47edc007d23639f2dd70f1d3888>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413e6150 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_81fbc47e_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413e6150

// @f4 0x1413e6160
// <lambda_81fbc47edc007d23639f2dd70f1d3888>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413e6170 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_81fbc47e(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1413e6170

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

// @f4 0x1413e61e0
// <lambda_5548f41d8a03169755d4f5e46a3d28a0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413e61f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5548f41d(ManagedObject* const& object)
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
}   // namespace f4m_1413e61f0

// @f4 0x1413e6260
// <lambda_fd5e0d97e4e2f7accc8fed1b707b7846>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413e6270 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fd5e0d97_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413e6270

// @f4 0x1413e62b0
// <lambda_fd5e0d97e4e2f7accc8fed1b707b7846>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413e62c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fd5e0d97(ManagedObject* const& object)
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
}   // namespace f4m_1413e62c0

// @f4 0x1413e6330
// GameScript::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::ScrollCastFunctor,22>::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::ScrollCastFunctor,22>   bgsgamescriptdelayfunctor.h:131
namespace f4m_1413e6340 {
// GameScript::ConcreteDelayFunctorFactory<ScrollCastFunctor, 22>
struct ScrollCastFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da3158[];  // ConcreteDelayFunctorFactory<ScrollCastFunctor, 22> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, ScrollCastFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<ScrollCastFunctor,22> (constructor: vtable store, then registers the factory)
ScrollCastFunctorFactory* ScrollCastFunctorFactory_Construct(ScrollCastFunctorFactory* factory)
{
    factory->vtable = DAT_142da3158;
    GameScript_DelayFunctorFactory_RegisterFactory(0x16, factory);
    return factory;
}
}   // namespace f4m_1413e6340

// @f4 0x1413e64f0
// BSScript::NativeLatentFunction2<ScrollItem,void,TESObjectREFR *,TESObjectREFR *>::NativeLatentFunction2<ScrollItem,void,TESObjectREFR *,TESObjectREFR *>   bsscriptnativelatentfunctionimpl.inl:59
namespace f4m_1413e6500 {
extern const void* const DAT_142da32e8; // ??_7?$NativeLatentFunction2@VScrollItem@@XPEAVTESObjectREFR@@PEAV2@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction2<ScrollItem, void, ...> (vtable ??_7?$NativeLatentFunction2@VScrollItem@@XPEAVTESObjectREFR@@PEAV2@@BSScript@@6B@): a latent native member function of ScrollItem.
class ScrollItemLatentNativeFunction2_1413e6500
{
public:
    typedef void* Callback;

    ScrollItemLatentNativeFunction2_1413e6500(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction2_ctor(BSScript::ScrollItemLatentNativeFunction2_1413e6500* function, const char* name, const char* className,
                   BSScript::ScrollItemLatentNativeFunction2_1413e6500::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction2<ScrollItem, void, ...> vtable); void is script type 0
ScrollItemLatentNativeFunction2_1413e6500::ScrollItemLatentNativeFunction2_1413e6500(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    BSScript_NativeFunction2_ctor(this, name, className, callback, extra);
    vtable = &DAT_142da32e8;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_1413e6500

// @f4 0x1413e65a0
// GameScript::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::ScrollCastFunctor,22>::~ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::ScrollCastFunctor,22>   bgsgamescriptdelayfunctor.h:132
namespace f4m_1413e65b0 {
// GameScript::ConcreteDelayFunctorFactory<ScrollCastFunctor, 22>
struct ScrollCastFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da3158[];  // ConcreteDelayFunctorFactory<ScrollCastFunctor, 22> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(ScrollCastFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ScrollCastFunctor,22> (destructor: unregisters the type, then the base destructor)
void ScrollCastFunctorFactory_Destruct(ScrollCastFunctorFactory* factory)
{
    factory->vtable = DAT_142da3158;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x16);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace f4m_1413e65b0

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

// @f4 0x1413e6620
// GameScript::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::ScrollCastFunctor,22>::`scalar deleting destructor'
namespace f4m_1413e6630 {
// GameScript::ConcreteDelayFunctorFactory<ScrollCastFunctor, 22>
struct ScrollCastFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da3158[];  // ConcreteDelayFunctorFactory<ScrollCastFunctor, 22> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(ScrollCastFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ScrollCastFunctor,22>, virtual slot 0 (scalar deleting destructor)
ScrollCastFunctorFactory* ScrollCastFunctorFactory_ScalarDeletingDestructor(ScrollCastFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da3158;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x16);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_1413e6630

// @f4 0x1413e6690
// BSScript::NativeFunction2<ScrollItem,bool,TESObjectREFR *,TESObjectREFR *>::`scalar deleting destructor'
namespace f4m_1413e66a0 {
struct MemoryManager;
struct ManagedObject;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void NF_util_NativeFunctionBase_dtor(ManagedObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* buffer, bool aligned);

struct ManagedObject
{
    ManagedObject* BSScript_NativeFunction2_scalar_deleting_destructor(uint32_t flags);
};

ManagedObject* ManagedObject::BSScript_NativeFunction2_scalar_deleting_destructor(uint32_t flags)
{
    NF_util_NativeFunctionBase_dtor(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413e66a0

// @f4 0x1413e66f0
// BSScript::NativeLatentFunction2<ScrollItem,void,TESObjectREFR *,TESObjectREFR *>::`scalar deleting destructor'
namespace f4m_1413e6700 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction2_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413e6700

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

// @f4 0x1413e67e0
// BSScript::NativeFunction2<ScrollItem,bool,TESObjectREFR *,TESObjectREFR *>::StubHandler<bool,TESObjectREFR *,TESObjectREFR *,0,BSScript::NativeFunction2<ScrollItem,bool,TESObjectREFR *,TESObjectREFR *   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413e67f0 {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e0e0;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct Variable_14139e0e0;

// The virtual machine as the stub handlers receive it; only passed on here.
struct VirtualMachine_1413e67f0;

// The native function's two arguments; only passed on here.
struct Param1_1413e67f0;
struct Param2_1413e67f0;

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1413e67f0
{
	TypeInfo_1413e67f0() {}
	explicit TypeInfo_1413e67f0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413e67f0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413e67f0(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_1413e67f0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413e67f0() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413e67f0& operator=(Variable_1413e67f0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413e67f0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a two-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it with the two arguments and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool NativeFunction2_StubHandler_CallStub(Variable_14139e0e0& arSelf,
	bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*, Param1_1413e67f0*, Param2_1413e67f0*),
	Param1_1413e67f0* p1, Param2_1413e67f0* p2,
	VirtualMachine_1413e67f0* apVM, unsigned int auiStackID, Variable_1413e67f0& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413e67f0 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf, p1, p2));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413e67f0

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

// @f4 0x1413e6950
// BSScript::TypeTraits<ScrollItem *>::ExtractFromVariable   bsscripttypetraitsobject.inl:318
namespace f4m_1413e6960 {
struct ScriptObjectRef_1413e6960 {
    void* obj;
};

struct HandlePolicy_1413e6960 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_1413e6960* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef_1413e6960* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType_1413e6960(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x1a)
void* UnpackScriptForm_1413e6960(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1413e6960(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x1au, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x1au, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413e6960

// @f4 0x1413e6a10
// GameScript::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::ScrollCastFunctor,22>::GetFunctorType   bgsgamescriptdelayfunctor.h:140
namespace f4m_1413e6a20 {
namespace GameScript {
namespace {
class ScrollCastFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kScrollCastFunctorTypeID = 22;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<ScrollCastFunctor, kScrollCastFunctorTypeID>*)
{
    return kScrollCastFunctorTypeID;
}
}
}   // namespace f4m_1413e6a20

// @f4 0x1413e6a20
// GameScript::`anonymous namespace'::ScrollCastFunctor::GetType   bgsscrollitembindings.cpp:49
namespace f4m_1413e6a30 {
namespace GameScript {
namespace {
class ScrollCastFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const ScrollCastFunctor*)
{
    return 22;
}
}
}   // namespace f4m_1413e6a30

// @f4 0x1413e6a30
// BSScript::NativeFunction2<ScrollItem,bool,TESObjectREFR *,TESObjectREFR *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e6a40 {
class TESFile {
public:
    bool BSScript_NativeFunction2_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction2_HasStub()
{
    return handle != 0;
}
}   // namespace f4m_1413e6a40

// @f4 0x1413e6a40
// GameScript::`anonymous namespace'::ScrollCastFunctor::IsLatent   bgsscrollitembindings.cpp:42
namespace f4m_1413e6a50 {
// Always true (a trivial override).
bool GameScript_ScrollCastFunctor_IsLatent()
{
    return true;
}
}   // namespace f4m_1413e6a50

// @f4 0x1413e6a50
// BSScript::SelfTraits<ScrollItem>::IsValid   bsscripttypetraits.h:94
namespace f4m_1413e6a60 {
class NiObject {
public:
    bool BSScript_SelfTraits_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_IsValid()
{
    return vtable != 0;
}
}   // namespace f4m_1413e6a60

// @f4 0x1413e6a60
// BSScript::NativeFunction2<ScrollItem,bool,TESObjectREFR *,TESObjectREFR *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e6a70 {
class ScrollItem;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESObjectREFR* BSScript_TypeTraits_ExtractFromVariable_2(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool NativeFunction2_StubHandler_CallStub(BSScript::Variable& baseValue, void* callback, TESObjectREFR* arg1, TESObjectREFR* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<ScrollItem, bool, TESObjectREFR*, TESObjectREFR*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    TESObjectREFR* arg1 = 0 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_2(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : nullptr;
    TESObjectREFR* arg2 = 1 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_2(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page), vm) : nullptr;
    return NativeFunction2_StubHandler_CallStub(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413e6a70

// @f4 0x1413e6b40
// BSScript::TypeTraits<ScrollItem *>::TypeMatches   bsscripttypetraitsobject.inl:299
namespace f4m_1413e6b50 {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct _1413e6b50_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413e6b50_Mgr* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413e6b50(void* obj) {
    bool ok = (BSScript_TypeInfo_GetRawType(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(obj);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x1a, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413e6b50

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

// @f4 0x142ad9900
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ad9910 {
// Static initializer: registers the exit-time teardown destroy_MaxKeyValue.

void destroy_MaxKeyValue();
int atexit_f(void (*a_func)());

void init_MaxKeyValue()
{
	atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ad9910

// @f4 0x142ad9910
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ad9920 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ad9920

// @f4 0x142ad9920
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ad9930 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ad9930

// @f4 0x142ad9930
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ad9940 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ad9940

// @f4 0x142ad9950
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ad9960 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ad9960

// @f4 0x142ad9970
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad9980 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad9980

// @f4 0x142ad9980
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ad9990 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ad9990

// @f4 0x142ad99a0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ad99b0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ad99b0

// @f4 0x142ad99c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ad99d0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ad99d0

// @f4 0x142ad99e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ad99f0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ad99f0

// @f4 0x142ad9a00
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad9a10 {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad9a10

// @f4 0x142ad9a30
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad9a40 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ad9a40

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

// @f4 0x142ad9a90
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad9aa0 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad9aa0

// @f4 0x142ad9ac0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad9ad0 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad9ad0

// @f4 0x142ad9af0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad9b00 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ad9b00

// @f4 0x142ad9b20
// ScriptShared::`dynamic initializer for 'sUserFlagConditional''   bgsgamescriptutils.h:49
namespace f4m_142ad9b30 {
class BSFixedString;
extern BSFixedString sUserFlagConditional_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void ScriptShared_destroy_sUserFlagConditional();
int atexit_f(void (*cleanup)());

void ScriptShared_init_sUserFlagConditional()
{
    BSFixedString_ctor(&sUserFlagConditional_f, "conditional");
    atexit_f(ScriptShared_destroy_sUserFlagConditional);
}
}   // namespace f4m_142ad9b30

// @f4 0x142ad9b50
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ad9b60 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ade834;
extern float DAT_145ade838;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ade834 = fBS2HkScaleSC_f;
	DAT_145ade838 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ad9b60

// @f4 0x142ad9b80
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ad9b90 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ade824;
extern float DAT_145ade828;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ade824 = fHk2BSScaleSC;
	DAT_145ade828 = fHk2BSScaleSC;
}
}   // namespace f4m_142ad9b90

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

// @f4 0x142bf9a90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bf9aa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bf9aa0

// @f4 0x142bf9aa0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bf9ab0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bf9ab0

// @f4 0x142bf9ab0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bf9ac0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bf9ac0

// @f4 0x142bf9ac0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf9ad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf9ad0

// @f4 0x142bf9ad0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf9ae0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf9ae0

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

// @f4 0x142bf9b10
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf9b20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf9b20

// @f4 0x142bf9b20
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf9b30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf9b30

// @f4 0x142bf9b30
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf9b40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf9b40

// @f4 0x142bf9b40
// ScriptShared::`dynamic atexit destructor for 'sUserFlagConditional''
namespace f4m_142bf9b50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_f;
void BSFixedString_dtor(void *object);

void ScriptShared_destroy_sUserFlagConditional() { BSFixedString_dtor(&sUserFlagConditional_f); }
}   // namespace f4m_142bf9b50
