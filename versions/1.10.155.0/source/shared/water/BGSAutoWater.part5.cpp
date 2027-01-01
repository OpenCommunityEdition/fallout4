#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <cfloat>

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

// @f4 0x142a67e60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a67e70 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a67e70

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

// @f4 0x142bbf2c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbf2d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bbf2d0
