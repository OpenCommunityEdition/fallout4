#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <cfloat>

// @f4 0x1407d1010
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1407d1020 {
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
}   // namespace f4m_1407d1020

// @f4 0x1407d1030
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1407d1040 {
extern char BSTSmartPointerPrivate_IfHelperDummy;
typedef char* BoolType;

struct Handle_FUN_1407d1040
{
    void* ptr;
    operator BoolType() const { return ptr == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy; }
};

struct Finder_FUN_1407d1040
{
    Handle_FUN_1407d1040* target;
    Handle_FUN_1407d1040** found;
};

bool lambda_3763db3e_op_call(Finder_FUN_1407d1040* f, Handle_FUN_1407d1040* h)
{
    if ((BoolType)*h == (BoolType)*f->target)
        *f->found = h;
    return *f->found == 0;
}
}   // namespace f4m_1407d1040

// @f4 0x1407d1240
// BGSAutoWater::~BGSAutoWater   bgsautowater.cpp:215
namespace f4m_1407d1250 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x17];
    Object2* m20; // +0x20
    Object3* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern void* DAT_1458d0ab8;
void BSTArray_dtor(void*);

void BGSAutoWater_dtor(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        apArg1->m20 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apArg1->m28 != 0)
    {
        Object3* value2 = apArg1->m28;
        apArg1->m28 = 0;
        if (_InterlockedDecrement((long*)&value2->m8) == 0)
        {
            value2->vf1();
        }
    }
    if (apArg1->m28 != 0)
    {
        Object3* value3 = apArg1->m28;
        if (_InterlockedDecrement((long*)&apArg1->m28->m8) == 0)
        {
            value3->vf1();
        }
    }
    if (apArg1->m20 != 0)
    {
        Object2* value4 = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->m8) == 0)
        {
            value4->vf1();
        }
    }
    BSTArray_dtor(&apArg1->m8);
    DAT_1458d0ab8 = 0;
}
}   // namespace f4m_1407d1250

// @f4 0x1407d13f0
// BGSAutoWater::CreateQuad   bgsautowater.cpp:418
namespace f4m_1407d1400 {
struct MeshPoint {
    float x, y, z;
    void set(float px, float py, float pz) {
        x = px;
        y = py;
        z = pz;
    }
};
struct MeshUV {
    float u, v;
    MeshUV() {}
    MeshUV(float u, float v) : u(u), v(v) {}
};
struct MeshColor {
    float r, g, b, a;
    MeshColor() : r(0), g(0), b(0), a(0) {}
    MeshColor(float r, float g, float b, float a) : r(r), g(g), b(b), a(a) {}
};
struct WaterMesh;
extern WaterMesh *BSGraphics_Utility_CreateTriShape(unsigned triangleCount, const unsigned short *indices, unsigned vertexCount,
                                const MeshPoint *positions, const MeshUV *uvs, const MeshUV *secondaryUVs,
                                const MeshPoint *normals, const MeshPoint *tangents,
                                const MeshPoint *bitangents, const MeshColor *colors, const void *weights,
                                const void *boneIndices, const void *extraData, const void *customData,
                                const void *skinData, bool dynamic);
extern MeshPoint waterNormal;
extern unsigned DAT_145a579dc;
extern __declspec(thread) unsigned etMemContextS;
struct MeshMemoryScope {
    unsigned previous;
    explicit MeshMemoryScope(unsigned mode) : previous(etMemContextS) { etMemContextS = mode; }
    void restore() const { etMemContextS = previous; }
};
// src: reasoned from the water mesh fallback in the caller
WaterMesh *CreateWaterQuad(float width, float height, unsigned repeats, bool useNormals, bool useColors) {
    MeshMemoryScope scope(0x22);
    MeshPoint positions[4];
    positions[0].set(width * 0.5f, height * 0.5f, 0);
    positions[1].set(width * -0.5f, height * 0.5f, 0);
    positions[2].set(width * -0.5f, height * -0.5f, 0);
    positions[3].set(width * 0.5f, height * -0.5f, 0);
    unsigned short indices[6] = {0, 1, 2, 0, 2, 3};
    if (!(DAT_145a579dc & 1)) {
        DAT_145a579dc |= 1;
        waterNormal.set(0, 0, 1);
    }
    MeshPoint normals[4];
    if (useNormals) {
        for (unsigned i = 0; i < 4; ++i)
            normals[i] = waterNormal;
    }
    MeshColor colors[4];
    if (useColors) {
        for (unsigned i = 0; i < 4; ++i)
            colors[i] = MeshColor(1, 1, 1, 1);
    }
    float scale = static_cast<float>(repeats);
    MeshUV uvs[4];
    uvs[0] = MeshUV(scale, 0);
    uvs[1] = MeshUV(0, 0);
    uvs[2] = MeshUV(0, scale);
    uvs[3] = MeshUV(scale, scale);
    WaterMesh *mesh = BSGraphics_Utility_CreateTriShape(2, indices, 4, positions, uvs, 0, useNormals ? normals : 0, 0, 0,
                                    useColors ? colors : 0, 0, 0, 0, 0, 0, false);
    scope.restore();
    return mesh;
}
}   // namespace f4m_1407d1400

// @f4 0x1407d16e0
// BGSAutoWater::CloneWaterRipples   bgsautowater.cpp:464
namespace f4m_1407d16f0 {
struct Part;
int NiObject_Clone(Part* part);

// An object with an optional part at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x28];
    Part* part;

    int BGSAutoWater_CloneWaterRipples();
};

// Hands the part on when there is one.
int Owner::BGSAutoWater_CloneWaterRipples()
{
    if (part)
        return NiObject_Clone(part);
    return 0;
}
}   // namespace f4m_1407d16f0

// @f4 0x1407d1dd0
// <lambda_4f536c8038c951c4f4cc62341885eaa9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407d1de0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_4f536c80_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407d1de0

// @f4 0x1407d1e50
// <lambda_6cce5e85d2c8a7c93260018de7a0005d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407d1e60 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_6cce5e85_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407d1e60

// @f4 0x1407d1ee0
// <lambda_be002b9e9c8b707512fb416448411d1b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407d1ef0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_be002b9e_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1407d1ef0

// @f4 0x1407d1f30
// <lambda_be002b9e9c8b707512fb416448411d1b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407d1f40 {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern char* DAT_1438ccfd0;
void BSResource_EntryDBBase_ForceLoadEntry(void* owner, RefTarget* target);

bool lambda_be002b9e(RefTarget** targetRef)
{
    char* owner = DAT_1438ccfd0;
    RefTarget* target = *targetRef;
    uint32_t kind = target->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(owner + 0x100, target);
        target->flags;
    }
    return true;
}
}   // namespace f4m_1407d1f40

// @f4 0x1407d1fb0
// <lambda_dc76ac0ce4436b867ff0c372a4f84e86>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407d1fc0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_dc76ac0c_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407d1fc0

// @f4 0x1407d1fd0
// <lambda_dc76ac0ce4436b867ff0c372a4f84e86>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407d1fe0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_dc76ac0c(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407d1fe0

// @f4 0x1407d2040
// BSTArray<NiPointer<BSMultiBoundAABB>,BSTArrayHeapAllocator>::Add<BSMultiBoundAABB *>   bstarray.inl:629
namespace f4m_1407d2050 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1407d2050

// @f4 0x1407d20e0
// ReverseRemoveAt<`anonymous namespace'::SubBound,BSTArrayHeapAllocator>   bstarrayalg.inl:454
namespace f4m_1407d20f0 {
// A 0x10-byte container element.  src: reasoned name
struct Element
{
    uint8_t m_auData[0x10];
};

// The cursor/source container.  src: reasoned name
struct Cursor
{
    Element* m_pAt0;      // 0x00
};

// The array container.  src: reasoned name
struct ElementArray
{
    Element* m_pAt0;      // 0x00
    uint8_t m_auUnk008[8];// 0x08
    uint32_t m_uiAt10;    // 0x10
};

// Moves the cursor to the erased element.  src: reasoned name
extern "C" void BSTArray_RemoveAt(ElementArray* pArray, Cursor* pCursor, Element** ppElement);

// Removes one element and fixes the cursor.  src: reasoned name
Cursor* ReverseRemoveAt_f(Cursor* pCursor, ElementArray* pArray, Element** ppElement)
{
    Element* pElement = *ppElement;
    BSTArray_RemoveAt(pArray, pCursor, &pElement);

    Element* pLast;
    if (pArray->m_uiAt10 == 0)
        pLast = NULL;
    else
        pLast = pArray->m_pAt0 - 1;

    if (pCursor->m_pAt0 != pLast)
        pCursor->m_pAt0 = pCursor->m_pAt0 - 1;

    return pCursor;
}
}   // namespace f4m_1407d20f0

// @f4 0x1407d2150
// BSTArray<`anonymous namespace'::SubBound,BSTArrayHeapAllocator>::BSTArray<`anonymous namespace'::SubBound,BSTArrayHeapAllocator>   bstarray.inl:72
namespace f4m_1407d2160 {
void BSTArray_InitialSetup(void*, int, int);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTArray_ctor(void* apArg1, int apArg2, int apArg3)
{
    BSTArrayHeapAllocator_ctor(apArg1);
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x10);
    BSTArray_InitialSetup(apArg1, apArg2, apArg3);
    return apArg1;
}
}   // namespace f4m_1407d2160

// @f4 0x1407d21a0
// BSTArray<NiPointer<BSMultiBoundAABB>,BSTArrayHeapAllocator>::BSTArray<NiPointer<BSMultiBoundAABB>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1407d21b0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1407d21b0

// @f4 0x1407d2250
// `anonymous namespace'::BoundBuilder::BoundBuilder   bgsautowater.cpp:140
namespace f4m_1407d2260 {
uint64_t BSTArrayHeapAllocator_ctor();
uint64_t BSTArrayBase_ctor(uint64_t);
uint64_t BSTArrayBase_InitialReserve(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142c4a948[];

uint64_t BoundBuilder_ctor(uint64_t arg1)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    BSTArrayHeapAllocator_ctor();
    BSTArrayBase_ctor(arg1 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c4a948);
    localState1.value2 = arg1;
    BSTArrayBase_InitialReserve(arg1 + 0x10, reinterpret_cast<uintptr_t>(&localState1), static_cast<uint32_t>(static_cast<uint64_t>(16) - 0x8), 16);
    return arg1;
}
}   // namespace f4m_1407d2260

// @f4 0x1407d2310
// BSTArray<`anonymous namespace'::SubBound,BSTArrayHeapAllocator>::~BSTArray<`anonymous namespace'::SubBound,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1407d2320 {
struct Anonymous_namespace_SubBound;  // `anonymous_namespace'::SubBound
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<`anonymous_namespace'::SubBound, BSTArrayHeapAllocator>
struct Anonymous_namespace_SubBoundArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Anonymous_namespace_SubBoundArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1407d2320

// @f4 0x1407d2350
// BSTArray<NiPointer<BSMultiBoundAABB>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<BSMultiBoundAABB>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1407d2360 {
struct RefBase_1407d2360 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1407d2360 { RefBase_1407d2360* obj; };

struct ScrapArr_1407d2360 {
    Elem_1407d2360* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1407d2360::BSTArray_dtor() {
    Elem_1407d2360* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_1407d2360

// @f4 0x1407d2430
// `anonymous namespace'::BoundBuilder::~BoundBuilder
namespace f4m_1407d2440 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BoundBuilder_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1407d2440

// @f4 0x1407d24f0
// NiPointer<BSMultiBoundAABB>::`scalar deleting destructor'
namespace f4m_1407d2500 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiPointer_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1407d2500

// @f4 0x1407d2570
// BSTArray<`anonymous namespace'::SubBound,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_1407d2580 {
struct Item16 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

struct Item16Array : BSTArrayHeapAllocator, BSTArrayBase {
};

uint32_t BSTArray_Add_2(Item16Array* array, const Item16* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacity, sizeof(Item16));
    Item16* slot = &static_cast<Item16*>(array->data)[index];
    if (slot)
        *slot = *item;
    return index;
}
}   // namespace f4m_1407d2580

// @f4 0x1407d25e0
// `anonymous namespace'::BoundBuilder::AddPoint   bgsautowater.cpp:159
namespace f4m_1407d25f0 {
// An area rectangle (16 bytes).
struct AreaRect {
    float minX;   // 00
    float minY;   // 04
    float maxX;   // 08
    float maxY;   // 0C

    AreaRect(float x0, float y0, float x1, float y1) : minX(x0), minY(y0), maxX(x1), maxY(y1) {}
};

// A list of area rectangles.
struct AreaRectList {
    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

extern float fInclusiveSpanC_f;  // the margin around a point

void BoundBuilder_Coalesce(AreaRectList* list, AreaRect** grown);  // merges the rectangles overlapping a grown one

// src: reasoned name (adds a point to a set of areas; the real name is not known yet).
// When a rectangle contains the point, grows it to keep the margin around the point and, if it grew and there are
// others, merges the ones it now overlaps. Otherwise adds a new rectangle of the margin around the point.
void BoundBuilder_AddPoint(AreaRectList* list, const float* point)
{
    AreaRect* rect = !list->base.size ? NULL : static_cast<AreaRect*>(list->allocator.data);
    for (; rect != (!list->base.size ? NULL : static_cast<AreaRect*>(list->allocator.data) + list->base.size); ++rect) {
        if (point[0] > rect->maxX || !(point[0] >= rect->minX) || point[1] > rect->maxY || !(point[1] >= rect->minY)) {
            continue;
        }
        const float margin = fInclusiveSpanC_f;
        const float x = point[0];
        const float y = point[1];
        const float maxX = x + margin;
        const float minX = x - margin;
        const float maxY = y + margin;
        const float minY = y - margin;
        AreaRect* found = rect;
        bool grown = false;
        if (maxX > found->maxX) {
            found->maxX = maxX;
            grown = true;
        } else if (!(minX >= found->minX)) {
            found->minX = minX;
            grown = true;
        }
        if (maxY > found->maxY) {
            found->maxY = maxY;
            grown = true;
        } else if (!(minY >= found->minY)) {
            found->minY = minY;
            grown = true;
        }
        if (grown && list->base.size > 1) {
            BoundBuilder_Coalesce(list, &rect);
        }
        return;
    }
    const AreaRect around(point[0] - fInclusiveSpanC_f, point[1] - fInclusiveSpanC_f, point[0] + fInclusiveSpanC_f,
                          point[1] + fInclusiveSpanC_f);
    const uint32_t index = list->base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&list->allocator),
                                                       list->allocator.capacity, sizeof(AreaRect));
    new (&static_cast<AreaRect*>(list->allocator.data)[index]) AreaRect(around);
}
}   // namespace f4m_1407d25f0

// @f4 0x1407d27d0
// BSTArray<`anonymous namespace'::SubBound,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407d27e0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 16);
}
}   // namespace f4m_1407d27e0

// @f4 0x1407d2810
// BSTArray<NiPointer<BSMultiBoundAABB>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407d2820 {
struct NiPointerBSMultiBoundAABB;  // NiPointer<BSMultiBoundAABB>

// BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>
struct NiPointerBSMultiBoundAABBArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSMultiBoundAABBArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSMultiBoundAABB>) */);
}
}   // namespace f4m_1407d2820

// @f4 0x1407d2850
// BSTArray<`anonymous namespace'::SubBound,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1407d2860 {
struct Anonymous_namespace_SubBound;  // `anonymous_namespace'::SubBound

// BSTArray<`anonymous_namespace'::SubBound, BSTArrayHeapAllocator>
struct Anonymous_namespace_SubBoundArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Anonymous_namespace_SubBoundArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1407d2860

// @f4 0x1407d2880
// BSTArray<NiPointer<BSMultiBoundAABB>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1407d2890 {
struct RefBase_1407d2890 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1407d2890 {
    RefBase_1407d2890* obj;
};
struct Elem16_1407d2890 {
    RefBase_1407d2890* obj;
    uint64_t unk08;
};

struct ScrapArr_1407d2890 {
    Elem8_1407d2890* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1407d2890::BSTArray_Clear(bool freeMem) {
    Elem8_1407d2890* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1407d2890

// @f4 0x1407d2900
// `anonymous namespace'::BoundBuilder::Coalesce   bgsautowater.cpp:144
namespace f4m_1407d2910 {
template <class T>
class BSTArrayConstIterator {
public:
    const T* pEntry;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    T& operator*() const { return *const_cast<T*>(this->pEntry); }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* Entries() { return static_cast<T*>(this->data); }
    T* ReverseEnd() { return !size ? 0 : Entries() - 1; }
    void Remove(uint32_t index)
    {
        if (size == 1) {
            if (this->data)
                size = 0;
        } else {
            MoveItems(this->data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

namespace {
inline float Min(float a, float b) { return !(a >= b) ? a : b; }
inline float Max(float a, float b) { return a > b ? a : b; }

struct SubBound {
    float minX, minY, maxX, maxY; // inferred from the overlap test
    bool Overlaps(const SubBound& other) const
    {
        return maxX >= other.minX && !(minX > other.maxX)
                && maxY >= other.minY && !(minY > other.maxY);
    }

    void Expand(const SubBound& other)
    {
        minX = Min(minX, other.minX);
        minY = Min(minY, other.minY);
        maxX = Max(maxX, other.maxX);
        maxY = Max(maxY, other.maxY);
    }
};

class BoundBuilder {
public:
    void Coalesce(BSTArrayIterator<SubBound>& arItChanged);
    BSTArray<SubBound> bounds;
};

// src: PC_PDB_2019 0x1407d2910
void BoundBuilder::Coalesce(BSTArrayIterator<SubBound>& arItChanged)
{
    SubBound* it = !bounds.size ? 0 : bounds.Entries() + (bounds.size - 1);
    while (it != bounds.ReverseEnd()) {
        if (it != &*arItChanged && it->Overlaps(*arItChanged)) {
            (*arItChanged).Expand(*it);
            uint32_t index = static_cast<uint32_t>(it - bounds.Entries());
            bounds.Remove(index);
            it = !bounds.size ? 0 : bounds.Entries() + index;
            if (it == bounds.ReverseEnd())
                continue;
        }
        --it;
    }
}
}
}   // namespace f4m_1407d2910

// @f4 0x1407d2c20
// BSTArray<NiPointer<BSMultiBoundAABB>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1407d2c30 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1407d2c30

// @f4 0x1407d2c80
// `anonymous namespace'::BoundBuilder::GetMultiBounds   bgsautowater.cpp:181
namespace f4m_1407d2c90 {
struct ShapeParameters
{
    float centerX;
    float centerY;
    float centerZ;
    float radius;
};

struct Shape
{
    const void* vtable;
    long referenceCount;
};

template <class Entry>
struct Array
{
    Entry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    Entry* GetIterator(uint32_t index) const
    {
        Entry* iterator = 0;
        if (count)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

struct AllocatorDispatch;
extern const AllocatorDispatch DAT_142c4a948;
extern const AllocatorDispatch DAT_142c496c8;

struct ShapeAllocation
{
    const AllocatorDispatch* dispatch;
    Array<Shape*>* array;
};

Shape* SubBound_CreateMultiBound(const ShapeParameters* parameters, float scale);
uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, ShapeAllocation* allocator, uint32_t capacity, uint32_t entrySize);

void BoundBuilder_GetMultiBounds(const Array<ShapeParameters>* source, Array<Shape*>* shapes, float scale)
{
    const ShapeParameters* current = source->GetIterator(0);
    const ShapeParameters* end = source->GetIterator(source->count);
    for (; current != end; ++current)
    {
        Shape* shape = SubBound_CreateMultiBound(current, scale);
        const uint32_t capacity = shapes->capacity;
        ShapeAllocation allocator = {&DAT_142c4a948, shapes};
        const uint32_t index = BSTArrayBase_AddUninitialized(&shapes->count, &allocator, capacity, sizeof(Shape*));
        allocator.dispatch = &DAT_142c496c8;
        if (index != uint32_t(-1))
        {
            Shape** slot = shapes->entries + index;
            if (slot)
            {
                *slot = shape;
                if (shape)
                {
                    _InterlockedIncrement(&shape->referenceCount);
                }
            }
        }
    }
}
}   // namespace f4m_1407d2c90

// @f4 0x1407d2d60
// BSTArray<`anonymous namespace'::SubBound,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1407d2d70 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace f4m_1407d2d70

// @f4 0x1407d2da0
// BSTArray<`anonymous namespace'::SubBound,BSTArrayHeapAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_1407d2db0 {
// src: PC_PDB_2019 0x1407d2db0

namespace {

class SubBound {
public:
    float fMinX;
    float fMinY;
    float fMaxX;
    float fMaxY;
};

}  // namespace

class SubBoundArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

extern "C" bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator,
                              uint32_t count, uint32_t itemSize);

bool BSTArray_InitialSetup(SubBoundArray* pArray, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    pArray->size = 0;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(static_cast<BSTArrayHeapAllocator*>(pArray));
    uint32_t uiCapacity = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    bool bReserved = BSTArrayBase_InitialReserve(static_cast<BSTArrayBase*>(pArray), &allocator, uiCapacity, sizeof(SubBound));
    if (bReserved)
    {
        if (aiInitialSize)
        {
            SubBound* pSubBound = static_cast<SubBound*>(pArray->data);
            size_t uiCount = aiInitialSize;
            do
            {
                if (pSubBound)
                {
                    pSubBound->fMinX = FLT_MAX;
                    pSubBound->fMinY = FLT_MAX;
                    pSubBound->fMaxX = FLT_MIN;
                    pSubBound->fMaxY = FLT_MAX;
                }
                ++pSubBound;
            } while (--uiCount);
            pArray->size = aiInitialSize;
        }
    }
    return bReserved;
}
}   // namespace f4m_1407d2db0

// @f4 0x1407d2ec0
// BSTArray<`anonymous namespace'::SubBound,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1407d2ed0 {
struct Anonymous_namespace_SubBound;  // `anonymous_namespace'::SubBound

// BSTArray<`anonymous_namespace'::SubBound, BSTArrayHeapAllocator>
struct Anonymous_namespace_SubBoundArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_SubBoundArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(`anonymous_namespace'::SubBound) */);
}
}   // namespace f4m_1407d2ed0

// @f4 0x1407d2f60
// BSTArray<`anonymous namespace'::SubBound,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1407d2f70 {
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
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1407d2f70

// @f4 0x1407d2fc0
// BSTArray<`anonymous namespace'::SubBound,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1407d2fd0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
struct FACTION_RANK
{
    uint64_t unk00;
    uint64_t unk08;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt_1407d2fd0(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1407d2fd0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt_1407d2fd0(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<FACTION_RANK> BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::RemoveAt_1407d2fd0(BSTArrayIterator<FACTION_RANK>);
}   // namespace f4m_1407d2fd0

// @f4 0x142a67e30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a67e40 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a67e40

// @f4 0x142a67e40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a67e50 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a67e50

// @f4 0x142a67e50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a67e60 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a67e60

// @f4 0x142a67e60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a67e70 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a67e70

// @f4 0x142a67e70
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a67e80 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a67e80

// @f4 0x142a67e80
// `anonymous namespace'::`dynamic initializer for 'fInclusiveSpanC''   bgsautowater.cpp:40
namespace f4m_142a67e90 {
extern float fVertSpanC_f;
extern float fInclusiveSpanC_f;

// Derives one global setting from another at startup.
void init_fInclusiveSpanC()
{
    fInclusiveSpanC_f = fVertSpanC_f * 1.5f;
}
}   // namespace f4m_142a67e90

// @f4 0x142a67ea0
// `anonymous namespace'::`dynamic initializer for 'fVertSpanC''   bgsautowater.cpp:37
namespace f4m_142a67eb0 {
extern float CELL_WIDTH_FLOAT;
extern float DAT_142d02434;
extern float fVertSpanC_f;

void init_fVertSpanC()
{
	fVertSpanC_f = DAT_142d02434 * CELL_WIDTH_FLOAT;
}
}   // namespace f4m_142a67eb0

// @f4 0x142bbf290
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbf2a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbf2a0

// @f4 0x142bbf2a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bbf2b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bbf2b0

// @f4 0x142bbf2b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbf2c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bbf2c0

// @f4 0x142bbf2c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbf2d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bbf2d0
