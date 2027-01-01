#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "BSSpinLock.h"

// @f4 0x140a01e50
// FlatScreenModel::~FlatScreenModel   flatscreenmodel.cpp:66
namespace f4m_140a01e60 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" void* DAT_142d13320;
extern "C" void* DAT_142d13308;
extern "C" void* DAT_145a600f8;
extern "C" void* DAT_1458cd0a0;
extern "C" void* DAT_145a600f0;
extern "C" void BSTEventSource_UnregisterSink(void* source, void* sink);
extern "C" void* Interface3D_Renderer_GetByName(void* name);
extern "C" void Interface3D_Renderer_Release(void* renderer);
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);
extern "C" void BSResource_EntryQueue_Push(void* queue, void* entry);
extern "C" void BSFixedString_dtor(void* str);

// src: PC_PDB_2019 0x140a02f50
struct FlatScreenModel
{
    ~FlatScreenModel();
};

// src: PC_PDB_2019 0x140a01e60
FlatScreenModel::~FlatScreenModel()
{
    *(void**)this = &DAT_142d13320;

    void* source = DAT_145a600f8;
    if (source)
        BSTEventSource_UnregisterSink((char*)source + 0x10, this);

    void* name = (char*)this + 0x10;
    void* renderer = Interface3D_Renderer_GetByName(name);
    if (renderer)
        Interface3D_Renderer_Release(renderer);

    void* entry = *(void**)((char*)this + 0x18);
    if (entry) {
        void* db = DAT_1458cd0a0;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            uint32_t current = *(uint32_t*)((char*)db + 0x8b700);
            const uint32_t* pCurrent = &current;
            const uint32_t& previous = *pCurrent + 0x1ff;
            void* queue = (char*)db + 0x88700 + (size_t)(previous % 0x200) * 24;
            BSResource_EntryQueue_Push(queue, entry);
        }
    }

    BSFixedString_dtor(name);
    *(void**)this = &DAT_142d13308;
    DAT_145a600f0 = 0;
}
}   // namespace f4m_140a01e60

// @f4 0x140a01f20
// FlatScreenModel::ProcessEvent   flatscreenmodel.cpp:76
namespace f4m_140a01f30 {
// A named render target of the interface (enabled flag at +0x4c).
class UIRenderTarget
{
public:
    char m_pad[0x4c];
    bool enabled;  // +0x4c
};

class UI;

UIRenderTarget* Interface3D_Renderer_GetByName(const BSFixedString& name);
bool UI_CustomRendererHasQuads(UI* ui, const BSFixedString& menuName);
void Interface3D_Renderer_Enable(UIRenderTarget* target, bool flag);
void Interface3D_Renderer_Disable(UIRenderTarget* target);

extern UI* DAT_1458d0898;

// src: RTTI (FlatScreenModel vtable, slot 1)
class FlatScreenModel
{
public:
    int ProcessEvent(const void* event, void* source);

    char m_pad[0x10];
    BSFixedString menuName;  // +0x10
};

// src: reasoned name (event sink slot). Turns the menu's render target on or off to follow whether the menu is open.
int FlatScreenModel::ProcessEvent(const void* event, void* source)
{
    UIRenderTarget* target = Interface3D_Renderer_GetByName(menuName);
    if (target)
    {
        bool open = UI_CustomRendererHasQuads(DAT_1458d0898, menuName);
        if (open != target->enabled)
        {
            if (open)
                Interface3D_Renderer_Enable(target, false);
            else
                Interface3D_Renderer_Disable(target);
        }
    }
    return 0;
}
}   // namespace f4m_140a01f30

// @f4 0x140a01fa0
// FlatScreenModel::InitModel   flatscreenmodel.cpp:100
namespace f4m_140a01fb0 {
class NiNode;

// src: modding community (NiPoint3)
struct NiPoint3
{
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    float x;
    float y;
    float z;
};

// src: RTTI (NiAVObject); layout src: modding community. Only the members used here are named.
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void    DeleteThis();
    virtual void    Unk02();
    virtual void    Unk03();
    virtual NiNode* IsNode();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long refCount;     // 0x08
    uint8_t       unk0C[0x54];
    NiPoint3      translate;    // 0x60, local translation
};

// src: RTTI (NiNode)
class NiNode : public NiAVObject
{
};

// src: modding community (NiUpdateData)
struct NiUpdateData
{
    NiUpdateData() : time(0.0f), camera(NULL), unk10(NULL), flags(0) {}

    float    time;
    void*    camera;
    void*    unk10;
    uint32_t flags;
};

void NiAVObject_Update(NiAVObject* object, NiUpdateData* data); // updates the object's world data

struct AttachedEffect
{
    uint8_t unk00[0x53];
    bool    unk53;
};

// Holds the attached effect; its layout is not known yet.
struct EffectSlot
{
    uint64_t unk00;
};

AttachedEffect* Interface3D_Renderer_GetByName(EffectSlot* slot);
void            Interface3D_Renderer_MainScreen_SetScreenAttached3D(AttachedEffect* effect, NiNode* target);
void            Interface3D_Renderer_Offscreen_SetDisplayMode(AttachedEffect* effect, uint32_t unk1, uint32_t unk2, const char* name);
void            Interface3D_Renderer_MainScreen_EnableScreenAttached3DMasking(AttachedEffect* effect, const char* first, const char* second);
void            Interface3D_Renderer_Offscreen_SetPostEffect(AttachedEffect* effect, uint32_t unk);
void            Interface3D_Renderer_MainScreen_SetBackgroundMode(AttachedEffect* effect, bool unk);
void            Interface3D_Renderer_Offscreen_SetRenderTargetSize(AttachedEffect* effect, uint32_t unk);

// Setting values (the value fields of consecutive game settings).
extern float       DAT_14375abe8;
extern float       DAT_14375ac00;
extern float       DAT_14375ac18;
extern const char* DAT_14375abb8;
extern const char* DAT_14375abd0;
extern const char* DAT_14375aba0;

struct EffectRoot
{
    uint8_t     unk00[0x20];
    NiAVObject* object; // 0x20
};

struct EffectOwner
{
    void FlatScreenModel_InitModel();

    uint8_t     unk00[0x10];
    EffectSlot  slot;  // 0x10
    EffectRoot* root;  // 0x18
};

// Positions the root node from the settings and configures the effect attached to it.
void EffectOwner::FlatScreenModel_InitModel()
{
    NiNode* node = root->object->IsNode();
    if (node)
        node->IncRefCount();

    node->translate = NiPoint3(DAT_14375abe8, DAT_14375ac00, DAT_14375ac18);

    NiUpdateData updateData;
    NiAVObject_Update(node, &updateData);

    AttachedEffect* effect = Interface3D_Renderer_GetByName(&slot);
    Interface3D_Renderer_MainScreen_SetScreenAttached3D(effect, node);
    Interface3D_Renderer_Offscreen_SetDisplayMode(effect, 2, 0, DAT_14375abb8);
    Interface3D_Renderer_MainScreen_EnableScreenAttached3DMasking(effect, DAT_14375aba0, DAT_14375abd0);
    Interface3D_Renderer_Offscreen_SetPostEffect(effect, 2);
    effect->unk53 = true;
    Interface3D_Renderer_MainScreen_SetBackgroundMode(effect, false);
    Interface3D_Renderer_Offscreen_SetRenderTargetSize(effect, 1);

    node->DecRefCount();
}
}   // namespace f4m_140a01fb0

// @f4 0x140a020e0
// Find<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *,ArrayEqualFunctor<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *,BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *>,BSTArrayHeapAllocato   bstarrayalg.h:197
namespace f4m_140a020f0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_f(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a020f0

// @f4 0x140a02130
// Find<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *,BSTArrayHeapAllocator,BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *>   bstarrayalg.h:220
namespace f4m_140a02140 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_2(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a02140

// @f4 0x140a02180
// BSTSingletonSDM<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a02190 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60100;   // the static object
extern LazyResult* DAT_145a600f8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a600f8) {
        DAT_145a600f8 = BSTGlobalEvent_EventSource_ctor(&DAT_145a60100, argument);
    }
}
}   // namespace f4m_140a02190

// @f4 0x140a021b0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent> > > >::   bstsingleton.h:111
namespace f4m_140a021c0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60100;   // the static object
extern LazyResult* DAT_145a600f8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a600f8) {
        DAT_145a600f8 = BSTGlobalEvent_EventSource_ctor(&DAT_145a60100, argument);
    }
}
}   // namespace f4m_140a021c0

// @f4 0x140a021e0
// IsInArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *,ArrayEqualFunctor<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *,BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *>,BSTArrayHeapAll   bstarrayalg.h:305
namespace f4m_140a021f0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_f(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a021f0

// @f4 0x140a02240
// IsInArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *,BSTArrayHeapAllocator,BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *>   bstarrayalg.h:310
namespace f4m_140a02250 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_2(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a02250

// @f4 0x140a022a0
// BSTGlobalEvent::RegisterSink<UIAdvanceMenusFunctionCompleteEvent>   bstglobalevent.h:58
namespace f4m_140a022b0 {
// 0x140a022b0: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* DAT_145a600f8;
extern "C" char DAT_145a60100;
extern "C" void* DAT_1458cec18;
extern "C" void* BSTGlobalEvent_EventSource_ctor(void*, void*);
extern "C" void BSTEventSource_RegisterSink(void*, void*);

void BSTGlobalEvent_RegisterSink(void* self) {
    void* p = DAT_145a600f8;
    if (!p) {
        p = BSTGlobalEvent_EventSource_ctor(&DAT_145a60100, (char*)DAT_1458cec18 + 0x10);
        DAT_145a600f8 = p;
    }
    BSTEventSource_RegisterSink((char*)p + 0x10, self);
}
}   // namespace f4m_140a022b0

// @f4 0x140a02310
// BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a02320 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a02320

// @f4 0x140a02340
// BSTEventSource<UIAdvanceMenusFunctionCompleteEvent>::BSTEventSource<UIAdvanceMenusFunctionCompleteEvent>   bstevent.h:126
namespace f4m_140a02350 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A02350 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A02350();
};

// Starts unlocked with empty lists.
LockedLists140A02350::LockedLists140A02350() : flag(false)
{
}
}   // namespace f4m_140a02350

// @f4 0x140a02540
// BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a02550 {
struct BSTEventSinkUIAdvanceMenusFunctionCompleteEvent;  // BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkUIAdvanceMenusFunctionCompleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkUIAdvanceMenusFunctionCompleteEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a02550

// @f4 0x140a02590
// BSTEventSource<UIAdvanceMenusFunctionCompleteEvent>::~BSTEventSource<UIAdvanceMenusFunctionCompleteEvent>
namespace f4m_140a025a0 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a025a0

// @f4 0x140a02690
// BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>::~EventSource<UIAdvanceMenusFunctionCompleteEvent>
namespace f4m_140a026a0 {
extern void BSTEventSource_dtor(void *pEventSource);
extern const void *DAT_142c4b900[];
extern unsigned __int64 DAT_145a600f8;

void BSTGlobalEvent_EventSource_dtor(void *pThis)
{
    BSTEventSource_dtor((char *)pThis + 0x10);
    *(const void **)pThis = DAT_142c4b900;
    DAT_145a600f8 = 0;
}
}   // namespace f4m_140a026a0

// @f4 0x140a026e0
// BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>::`scalar deleting destructor'
namespace f4m_140a026f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct UIAdvanceMenusFunctionCompleteEvent;

// src: RTTI (BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a026f0

// @f4 0x140a02730
// BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>::`scalar deleting destructor'
namespace f4m_140a02740 {
extern void* DAT_145a600f8;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfUIAdvanceMenusFunctionCompleteEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfUIAdvanceMenusFunctionCompleteEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a600f8 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a02740

// @f4 0x140a027a0
// FlatScreenModel::`scalar deleting destructor'
namespace f4m_140a027b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FlatScreenModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* FlatScreenModel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    FlatScreenModel_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a027b0

// @f4 0x140a02800
// BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a02810 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a02810

// @f4 0x140a02860
// BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a02870 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a02870

// @f4 0x140a028a0
// BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a028b0 {
struct BSTEventSinkUIAdvanceMenusFunctionCompleteEvent;  // BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>

// BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkUIAdvanceMenusFunctionCompleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkUIAdvanceMenusFunctionCompleteEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a028b0

// @f4 0x140a02900
// BSTSingletonSDM<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a02910 {
// BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEvent();
};

extern BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEvent* g_145a600f8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEventSingleton::KillSDM()
{
    if (g_145a600f8) {
        g_145a600f8->~BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEvent();
        g_145a600f8 = nullptr;
    }
}
}   // namespace f4m_140a02910

// @f4 0x140a02930
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent> > > >::   bstsingleton.h:128
namespace f4m_140a02940 {
// BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEvent();
};

extern BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEvent* g_145a600f8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>>>>
struct BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEventSDMBase::KillSDM()
{
    if (g_145a600f8) {
        g_145a600f8->~BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEvent();
        g_145a600f8 = nullptr;
    }
}
}   // namespace f4m_140a02940

// @f4 0x140a02960
// BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a02970 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a02970

// @f4 0x140a02990
// BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a029a0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct UIAdvanceMenusFunctionCompleteEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_2(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent >* g_145a600f8;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_2(this);
    if (g_145a600f8) {
        g_145a600f8->~EventSource();
        g_145a600f8 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a029a0

// @f4 0x140a02a30
// BSTEventSource<UIAdvanceMenusFunctionCompleteEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a02a40 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void BSTEventSource_RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_RegisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a02a40

// @f4 0x140a02be0
// BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a02bf0 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a02bf0

// @f4 0x140a02c40
// BSTEventSource<UIAdvanceMenusFunctionCompleteEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a02c50 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a02c50

// @f4 0x142a77840
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142a77850 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a77850()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a77850
