#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1401082d0
// `anonymous namespace'::CollectReferences::operator()   tes.cpp:10702
namespace f4m_1401082e0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CollectReferences_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1401082e0

// @f4 0x1401082f0
// `anonymous namespace'::FindClosestReference::operator()   tes.cpp:10735
namespace f4m_140108300 {
// src: PC_PDB_2019 0x140108300
// FindClosestReference::operator(), Shared/FileIO/TES.cpp

namespace BSContainer
{
enum ForEachResult
{
    kBreak = 0,
    kContinue = 1
};
}

// A 3D point, 12 bytes.
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

// A 16-byte aligned point for SSE work.
struct __declspec(align(16)) NiPoint3A
{
    float x;
    float y;
    float z;

    NiPoint3A() {}
    NiPoint3A(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}

    NiPoint3A operator-(const NiPoint3A& o) const
    {
        NiPoint3A r;
        _mm_store_ps(&r.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&o.x)));
        return r;
    }

    float SqrLength() const
    {
        __m128 v = _mm_load_ps(&x);
        v = _mm_mul_ps(v, v);
        __m128 t = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 1, 2, 1));
        v = _mm_add_ss(v, t);
        t = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
        v = _mm_add_ss(v, t);
        return _mm_cvtss_f32(v);
    }
};

// The reference count base inside a reference.
class CountedBase
{
public:
    virtual void Unused();
    virtual void Delete();

    long refCount;
};

class TESObjectREFR
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    CountedBase counted;        // 0x20
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
    unsigned long long unk90;
    unsigned long long unk98;
    unsigned long long unka0;
    unsigned long long unka8;
    unsigned long long unkb0;
    unsigned long long unkb8;
    unsigned long long unkc0;
    unsigned long long unkc8;
    NiPoint3A position;         // 0xd0
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* p);
    NiPointer& operator=(const NiPointer& rhs);

    T* m_pObject;
};

template <class T>
NiPointer<T>& NiPointer<T>::operator=(const NiPointer<T>& rhs)
{
    T* old = m_pObject;
    T* p = rhs.m_pObject;
    if (old != p)
    {
        if (p)
            _InterlockedIncrement(&p->counted.refCount);
        m_pObject = p;
        if (old)
        {
            CountedBase* pBase = &old->counted;
            if ((_InterlockedDecrement(&pBase->refCount) & 0x3ff) == 0)
                pBase->Delete();
        }
    }
    return *this;
}

template <class T>
NiPointer<T>& NiPointer<T>::operator=(T* p)
{
    if (m_pObject != p)
    {
        if (p)
            _InterlockedIncrement(&p->counted.refCount);
        T* old = m_pObject;
        m_pObject = p;
        if (old)
        {
            CountedBase* pBase = &old->counted;
            if ((_InterlockedDecrement(&pBase->refCount) & 0x3ff) == 0)
                pBase->Delete();
        }
    }
    return *this;
}

class FindClosestReference
{
public:
    BSContainer::ForEachResult FindClosestReference_op_call(NiPointer<TESObjectREFR>& aspRef) const;

    NiPoint3 m_origin;
    mutable float m_fClosestDist;
    NiPointer<TESObjectREFR>* m_pClosest;
};

BSContainer::ForEachResult FindClosestReference::FindClosestReference_op_call(NiPointer<TESObjectREFR>& aspRef) const
{
    NiPoint3A delta = aspRef.m_pObject->position - NiPoint3A(m_origin);
    float dist = delta.SqrLength();
    if (dist >= m_fClosestDist)
        return BSContainer::kContinue;

    m_fClosestDist = dist;
    *m_pClosest = aspRef;
    return BSContainer::kContinue;
}
}   // namespace f4m_140108300

// @f4 0x1401083a0
// `anonymous namespace'::GatherQueuedRefFunctor::operator()   tes.cpp:8166
namespace f4m_1401083b0 {
struct Entry;

// src: reasoned name from the eligibility check and pointer append.
int CollectEligibleEntry(BSTArrayHeapAllocator* allocator, Entry* entry)
{
    if (reinterpret_cast<const uint8_t*>(entry)[0x10A] == 1) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(allocator);
        BSTArrayBase* array = reinterpret_cast<BSTArrayBase*>(allocator + 1);
        uint32_t index = array->AddUninitialized(functor, allocator->capacity, sizeof(Entry*));
        if (index != static_cast<uint32_t>(-1)) {
            new (static_cast<Entry**>(allocator->data) + index) Entry*(entry);
        }
    }
    return 1;
}
}   // namespace f4m_1401083b0

// @f4 0x140108420
// `anonymous namespace'::RunCellTestFunctor::operator()   tes.cpp:8458
namespace f4m_140108430 {
class TESForm;
struct TESFullName;
struct FormMethods {
    void* formOperations[58];
    const char* (*GetFormEditorID)(const TESForm*);
};
struct FullNameMethods {
    void* componentOperations[8];
    const char* (*GetFullName)(const TESFullName*);
};
class TESForm { public: FormMethods* methods; char formState[0x18]; };
struct TESFullName { FullNameMethods* names; void* strFullName; };
struct NiPoint2 { float x, y; };
struct TESWorldSpace : TESForm, TESFullName {
    char worldData[0x1a8];
    NiPoint2 MinimumCoords, MaximumCoords;
};
class TES;
class TESObjectCELL;
extern TES* tes_f;
extern short DAT_1436d9b50;
extern void TES_SetWorldSpace(TES*, TESWorldSpace*, bool);
extern TESObjectCELL* TESWorldSpace_GetCellFromKey(const TESWorldSpace*, unsigned);
extern TESObjectCELL* TESWorldSpace_LoadCell(TESWorldSpace*, int, int);
extern void TES_TestCell(TES*, TESObjectCELL*, unsigned, unsigned __int64);

inline short CellCoordinate(float position) {
    float whole = static_cast<float>(static_cast<int>(position));
    float floored = position - whole >= 0.0f ? whole : whole - 1.0f;
    return static_cast<short>(static_cast<int>(floored) >> 12);
}

namespace BSContainer { enum ForEachResult { Stop, Continue }; }
namespace {
class RunCellTestFunctor {
public:
    unsigned __int64 testStartTime;
    unsigned testFlags;
    BSContainer::ForEachResult operator()(TESForm* apForm);
};

// src: PC_PDB_2019 0x140108430
BSContainer::ForEachResult RunCellTestFunctor::operator()(TESForm* apForm) {
    TESWorldSpace* world = static_cast<TESWorldSpace*>(apForm);
    if (world) {
        TES_SetWorldSpace(tes_f, world, true);
        short minX = CellCoordinate(world->MinimumCoords.x);
        short minY = CellCoordinate(world->MinimumCoords.y);
        short maxX = CellCoordinate(world->MaximumCoords.x);
        short maxY = CellCoordinate(world->MaximumCoords.y);
        const char* name = world->names->GetFullName(world);
        if (name && *name) world->methods->GetFormEditorID(world);
        short step = DAT_1436d9b50;
        for (short x = minX; x < maxX; x += step) {
            for (short y = minY; y < maxY; y += step) {
                unsigned key = (static_cast<unsigned>(x) << 16) | static_cast<unsigned short>(y);
                TESObjectCELL* cell = TESWorldSpace_GetCellFromKey(world, key);
                if (!cell) cell = TESWorldSpace_LoadCell(world, x, y);
                if (cell) TES_TestCell(tes_f, cell, testFlags, testStartTime);
            }
        }
    }
    return BSContainer::Continue;
}
}
}   // namespace f4m_140108430

// @f4 0x140108640
// `anonymous namespace'::SetCullMarkersFunctor::operator()   tes.cpp:1021
namespace f4m_140108650 {
struct SceneObject;
struct WorldReference;
struct LinkedReference;

struct ExtraDataList
{
    LinkedReference* ExtraDataList_GetPrimitive();
};

struct SceneVTable
{
    void (*destroy)(SceneObject*);
    void (*release)(SceneObject*);
    void (*objectMethods[4])();
    SceneObject* (*GetFadeNode)(SceneObject*);
    void (*sceneMethods[38])();
    void (*SetVisibility)(SceneObject*, uint8_t);
};

struct SceneObject
{
    SceneVTable* vtable;
    long references;
    unsigned char sceneState[0xfc];
    union
    {
        uint64_t flags;
        struct
        {
            uint64_t updateFlags : 14;
            uint64_t fadeEnabled : 1;
        } fadeState;
    };

    bool IsFadeEnabled() const { return fadeState.fadeEnabled != 0; }
    void AddReference() { _InterlockedIncrement(&references); }
    void Release()
    {
        if (_InterlockedDecrement(&references) == 0)
            vtable->release(this);
    }
};

struct WorldReferenceVTable
{
    void (*formMethods[140])();
    SceneObject* (*GetSceneObject)(WorldReference*);
};

struct BaseForm
{
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadOrder;
    uint8_t type;
};

struct WorldReference
{
    WorldReferenceVTable* vtable;
    unsigned char referenceState[0xd8];
    BaseForm* baseForm;
    void* parentCell;
    void* loadedData;
    void* referenceData;
    ExtraDataList* extraData;

    ExtraDataList* GetExtraData() const { return extraData; }
    SceneObject* GetSceneObject() { return vtable->GetSceneObject(this); }
};

struct ReferencePtr
{
    WorldReference* reference;

    WorldReference* Get() const { return reference; }
};

bool TESObjectREFR_IsMarker(WorldReference* reference);

struct VisibilityVisitor
{
    uint8_t visibility;

    uint32_t SetCullMarkersFunctor_op_call(const ReferencePtr& target);
};

uint32_t VisibilityVisitor::SetCullMarkersFunctor_op_call(const ReferencePtr& target)
{
    if (target.Get() && target.Get()->GetSceneObject())
    {
        if (TESObjectREFR_IsMarker(target.Get()) ||
            (target.Get()->GetExtraData()->ExtraDataList_GetPrimitive() && target.Get()->baseForm &&
             target.Get()->baseForm->type == 0x1b))
        {
            SceneObject* scene = target.Get()->GetSceneObject();
            scene->vtable->SetVisibility(scene, visibility);
        }

        SceneObject* scene = target.Get()->GetSceneObject();
        if (scene->IsFadeEnabled())
        {
            SceneObject* fade = scene->vtable->GetFadeNode(scene);
            if (fade)
            {
                fade->AddReference();
                fade->flags &= ~uint64_t(0x40000000);
                fade->Release();
            }
        }
    }
    return 1;
}
}   // namespace f4m_140108650

// @f4 0x140108720
// `anonymous namespace'::SetCullMarkersMultiBoundFunctor::operator()   tes.cpp:1064
namespace f4m_140108730 {
// addr: 0x140108730
// src: PC_PDB_2019 0x140108730
// src: public symbol name, PC_PDB_2019 0x140108730

struct Markers_140108730;
struct Ref_140108730 {
    char pad0[0xE0];
    void* bound;
};

struct Functor_140108730 {
    void* key;
    unsigned char flag;
};

struct RefHolder_140108730 {
    Ref_140108730* ref;
};

typedef Markers_140108730* (*GetFn)(Ref_140108730*);
typedef void (*SetFn)(Markers_140108730*, unsigned char);

int SetCullMarkersMultiBoundFunctor_op_call(Functor_140108730* self, RefHolder_140108730* h);
int SetCullMarkersMultiBoundFunctor_op_call(Functor_140108730* self, RefHolder_140108730* h)
{
    Ref_140108730* r = h->ref;
    if (r && (*(GetFn**)r)[140](r) && h->ref->bound == self->key) {
        Markers_140108730* m = (*(GetFn**)h->ref)[140](h->ref);
        (*(SetFn**)m)[45](m, self->flag);
    }
    return 1;
}
}   // namespace f4m_140108730

// @f4 0x140108790
// BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles>::`scalar deleting destructor'
namespace f4m_1401087a0 {
extern "C" void* DAT_142c560e0[];
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" void QueuedFile_QueueMe(void* handles);

// Reference-counted handle block owned by a queued resource collection.
struct HandleBlock_1401087a0 {
    virtual void DeleteThis(uint32_t freeMem);
    uint8_t pad08[0x28];
    volatile long refCount;
};

// Queued resource collection (TESQueuedHandles of TESModelDB): vtable at 0, handle block at 8.
struct QueuedCollection_1401087a0 {
    void* vtbl;
    HandleBlock_1401087a0* handles;

    void* DeletingDtor(uint32_t flags);
};

static inline void* GetMemMgr_1401087a0() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Releases the queued handles, drops the handle block reference and
// optionally frees the collection itself.
// src: reasoned name
void* QueuedCollection_1401087a0::DeletingDtor(uint32_t flags)
{
    vtbl = DAT_142c560e0;
    if (handles) {
        QueuedFile_QueueMe(handles);
    }
    HandleBlock_1401087a0* block = handles;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        block->DeleteThis(1);
    }
    if (flags & 1) {
        MemoryManager_Deallocate(GetMemMgr_1401087a0(), this, false);
    }
    return this;
}
}   // namespace f4m_1401087a0

// @f4 0x140108820
// BSSimpleList<NiPointer<ImageSpaceModifierInstance> >::`scalar deleting destructor'
namespace f4m_140108830 {
struct MemoryManager;
struct ReferenceList;
struct ReferencedObject;
struct ReferenceLink;

typedef void (*ReferenceLinkCleanup)(ReferenceLink* link, void* context);

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSSimpleList_RemoveAll(ReferenceList* list, ReferenceLinkCleanup cleanup, void* context);
void NiPointer_dtor(ReferenceList* list);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ReferenceList
{
    ReferencedObject* reference;
    ReferenceLink* head;

    ReferenceList* BSSimpleList_scalar_deleting_destructor(uint32_t flags);
};

ReferenceList* ReferenceList::BSSimpleList_scalar_deleting_destructor(uint32_t flags)
{
    BSSimpleList_RemoveAll(this, 0, 0);
    NiPointer_dtor(this);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140108830

// @f4 0x140108890
// BSTArray<BGSDefaultObject *,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_1401088a0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401088a0

// @f4 0x140108910
// BSTEventSink<PositionPlayerEvent>::`scalar deleting destructor'
namespace f4m_140108920 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c55790;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c55790;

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
}   // namespace f4m_140108920

// @f4 0x140108960
// BSTEventSink<BSResource::Archive2::StreamOpenedEvent>::`scalar deleting destructor'
namespace f4m_140108970 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c55778;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_scalar_deleting_destructor_2(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c55778;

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
}   // namespace f4m_140108970

// @f4 0x1401089b0
// BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>::`scalar deleting destructor'
namespace f4m_1401089c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSResource_EntryBase_dtor(void* object);

void* BSResource_Entry_scalar_deleting_destructor(void* object, unsigned int flags)
{
    BSResource_EntryBase_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1401089c0

// @f4 0x140108a10
// BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs>::`scalar deleting destructor'
namespace f4m_140108a20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSResource_EntryBase_dtor(void* object);

void* BSResource_Entry_scalar_deleting_destructor_2(void* object, unsigned int flags)
{
    BSResource_EntryBase_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140108a20

// @f4 0x140108a70
// BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>::`scalar deleting destructor'
namespace f4m_140108a80 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSResource_EntryBase_dtor(void* object);

void* BSResource_Entry_scalar_deleting_destructor_3(void* object, unsigned int flags)
{
    BSResource_EntryBase_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140108a80

// @f4 0x140108ad0
// NiPointer<TESObjectREFR>::`scalar deleting destructor'
namespace f4m_140108ae0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

typedef void (*FUN_VTABLE_DTOR_140108ae0)(void*);

struct RefCounted_140108ae0 {
    void** vtable;
    volatile long refCount;
};

struct FUN_140108ae0_Struct {
    RefCounted_140108ae0* ptr;
};

extern "C" FUN_140108ae0_Struct* NiPointer_scalar_deleting_destructor(FUN_140108ae0_Struct* self, int flags)
{
    RefCounted_140108ae0* obj = self->ptr;
    if (obj != nullptr) {
        RefCounted_140108ae0* base = reinterpret_cast<RefCounted_140108ae0*>(
            reinterpret_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&base->refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            FUN_VTABLE_DTOR_140108ae0 dtor =
                reinterpret_cast<FUN_VTABLE_DTOR_140108ae0>(base->vtable[1]);
            dtor(base);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140108ae0

// @f4 0x140108b50
// SettingT<INIPrefSettingCollection>::`scalar deleting destructor'
namespace f4m_140108b60 {
extern "C" void* DAT_142c556f0;
extern "C" void SettingT_InitCollection(void* self);
extern "C" void Setting_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* SettingT_pCollection;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct SettingT_INIPrefSettingCollection_140108b60 {
    void* vtable;
};

extern "C" SettingT_INIPrefSettingCollection_140108b60* SettingT_scalar_deleting_destructor(SettingT_INIPrefSettingCollection_140108b60* self, uint32_t flags)
{
    self->vtable = &DAT_142c556f0;
    SettingT_InitCollection(self);
    void* mgr = SettingT_pCollection;
    void** vt = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void(*)(void*, void*)>(vt[2])(mgr, self);
    Setting_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140108b60

// @f4 0x140108bd0
// AddCellGrassTask::`scalar deleting destructor'
namespace f4m_140108be0 {
struct AddCellGrassTask;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void QueuedFile_dtor(AddCellGrassTask* task);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeTaskMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

AddCellGrassTask* AddCellGrassTask_scalar_deleting_destructor(AddCellGrassTask* task, uint32_t deleteFlags)
{
    QueuedFile_dtor(task);
    if (deleteFlags & 1)
        FreeTaskMemory(task);

    return task;
}
}   // namespace f4m_140108be0

// @f4 0x140108c30
// BGSAutoWater::`scalar deleting destructor'
namespace f4m_140108c40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSAutoWater_dtor(void* object);

void* BGSAutoWater_scalar_deleting_destructor(void* object, unsigned int flags)
{
    BGSAutoWater_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140108c40

// @f4 0x140108c90
// BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs::`scalar deleting destructor'
namespace f4m_140108ca0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* EntryDBTraits_CArgs_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_140108ca0

// @f4 0x140108cf0
// INIPrefSettingCollection::`scalar deleting destructor'
namespace f4m_140108d00 {
class INIPrefSettingCollection {
public:
    void* INIPrefSettingCollection_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void SettingCollectionList_dtor(void* object);

void* INIPrefSettingCollection::INIPrefSettingCollection_scalar_deleting_destructor(unsigned int flags)
{
    SettingCollectionList_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140108d00

// @f4 0x140108d50
// ModelLoader::`scalar deleting destructor'
namespace f4m_140108d60 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ModelLoader_dtor(void* object);

void* ModelLoader_scalar_deleting_destructor(void* object, unsigned int flags)
{
    ModelLoader_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140108d60

// @f4 0x140108db0
// TES::ParticleObjectCache::`scalar deleting destructor'
namespace f4m_140108dc0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void TES_ParticleObjectCache_dtor(void* object);

void* TES_ParticleObjectCache_scalar_deleting_destructor(void* object, unsigned int flags)
{
    TES_ParticleObjectCache_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140108dc0

// @f4 0x140108e10
// TES::`scalar deleting destructor'
namespace f4m_140108e20 {
class TES {
public:
    void* TES_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void TES_dtor(void* object);

void* TES::TES_scalar_deleting_destructor(unsigned int flags)
{
    TES_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140108e20

// @f4 0x140108e70
// TESDataHandler::`scalar deleting destructor'
namespace f4m_140108e80 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void TESDataHandler_dtor(void* object);

void* TESDataHandler_scalar_deleting_destructor(void* object, unsigned int flags)
{
    TESDataHandler_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140108e80

// @f4 0x140108ed0
// TESIdleManager::`scalar deleting destructor'
namespace f4m_140108ee0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void TESIdleManager_dtor(void* object);

void* TESIdleManager_scalar_deleting_destructor(void* object, unsigned int flags)
{
    TESIdleManager_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140108ee0

// @f4 0x140108f30
// TESWaterSystem::`scalar deleting destructor'
namespace f4m_140108f40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void TESWaterSystem_dtor(void* object);

void* TESWaterSystem_scalar_deleting_destructor(void* object, unsigned int flags)
{
    TESWaterSystem_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140108f40
