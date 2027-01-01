#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <windows.h>
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include <new>
#include "BSFixedString.h"

// @f4 0x141cf7a50
// BSBezierCurve::BSBezierCurve   bsbeziercurve.cpp:48
namespace f4m_141cf7a60 {
// addr: 0x141cf7a60
// src: reasoned from BSTArray pair layout and callee store widths;
//      byte-identical twin of verified 0x140124340

extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);

struct ArrayPairMember141cf7a60
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;

    void Init()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

struct PairedArrays141cf7a60
{
    ArrayPairMember141cf7a60 first;
    ArrayPairMember141cf7a60 second;

    PairedArrays141cf7a60* BSBezierCurve_ctor();
};

PairedArrays141cf7a60* PairedArrays141cf7a60::BSBezierCurve_ctor()
{
    first.Init();
    second.Init();
    return this;
}
}   // namespace f4m_141cf7a60

// @f4 0x141cf7aa0
// BSBezierCurve::GenerateCurve   bsbeziercurve.cpp:147
namespace f4m_141cf7ab0 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
};

void GenerateCurveHelper(unsigned __int64, unsigned int, Object*, void*, Object*);

void BSBezierCurve_GenerateCurve(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	GenerateCurveHelper(auiArg1, (unsigned int)auiArg2, apThis, &apThis->k18, apThis);
}
}   // namespace f4m_141cf7ab0

// @f4 0x141cf7ad0
// BSBezierCurve::GenerateCurve   bsbeziercurve.cpp:152
namespace f4m_141cf7ae0 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
};

void GenerateCurveHelper_2(unsigned __int64, unsigned int, Object*, void*, Object*);

void BSBezierCurve_GenerateCurve_2(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	GenerateCurveHelper_2(auiArg1, (unsigned int)auiArg2, apThis, &apThis->k18, apThis);
}
}   // namespace f4m_141cf7ae0

// @f4 0x141cf7b00
// BSBezierCurve::Clear   bsbeziercurve.cpp:160
namespace f4m_141cf7b10 {
struct HeapArray_141cf7b10 : BSTArrayHeapAllocator, BSTArrayBase { void Clear() { if (data) { Deallocate(); size = 0; } } };
struct ArrayPair_141cf7b10 { HeapArray_141cf7b10 first; HeapArray_141cf7b10 second; void Clear(); };
void ArrayPair_141cf7b10::Clear() { first.Clear(); second.Clear(); }
}   // namespace f4m_141cf7b10

// @f4 0x141cf7df0
// BSBezierCurve::GetTangentAtDistance   bsbeziercurve.cpp:251
namespace f4m_141cf7e00 {
struct Object2_141cf7e00
{
    float x;
    float y;
    float z;
    float time;
};

struct Object_141cf7e00
{
    uint8_t unk00[0x18];
    Object2_141cf7e00* points;
    uint8_t unk20[0x8];
    uint32_t count;
};

struct Delta_141cf7e00
{
    float x;
    float y;
    float z;
};

void BSBezierCurve_GetTangentAtDistance(Object_141cf7e00* object, float value, Delta_141cf7e00* out)
{
    uint32_t count = object->count;
    float limit = 0.0f;
    if (count != 0)
        limit = object->points[count - 1].time;

    if (value > limit)
        value = limit;
    else if (!(value >= 0.0f))
        value = 0.0f;

    uint32_t index = 1;
    if (count <= 1)
        return;

    Object2_141cf7e00* point = &object->points[1];
    while (index < count)
    {
        if (value > point->time)
        {
            ++index;
            ++point;
            continue;
        }
        Delta_141cf7e00 delta;
        delta.x = point->x - object->points[index - 1].x;
        delta.y = point->y - object->points[index - 1].y;
        delta.z = point->z - object->points[index - 1].z;
        *out = delta;
        return;
    }
}
}   // namespace f4m_141cf7e00

// @f4 0x141cf7e90
// BSBezierCurve::QApproximateLength   bsbeziercurve.cpp:170
namespace f4m_141cf7ea0 {
// src: PDB 1.10.155
struct BSBezierCurveSample
{
    NiPoint3 Position;
    float fApproximateDistance;
};

template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase
{
};

// src: PDB 1.10.155
struct BSBezierCurve
{
    BSTArray<NiPoint3, BSTArrayHeapAllocator> PointsA;
    BSTArray<BSBezierCurveSample, BSTArrayHeapAllocator> SamplesA;
};

// BSBezierCurve::QApproximateLength  // src: PDB 1.10.155
float BSBezierCurve_QApproximateLength(BSBezierCurve* curve)
{
    if (curve->SamplesA.size != 0)
        return ((BSBezierCurveSample*)curve->SamplesA.data)[curve->SamplesA.size - 1].fApproximateDistance;

    return 0.0f;
}
}   // namespace f4m_141cf7ea0

// @f4 0x141cf82e0
// BSTArray<NiPoint3,BSScrapArrayAllocator>::CopyTo<NiPoint3,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_141cf82f0 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x141cf82f0
template <>
template <>
bool BSTArray<NiPoint3, BSScrapArrayAllocator>::CopyTo<NiPoint3, BSTArrayHeapAllocator>(BSTArray<NiPoint3, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            { NiPoint3& rDest = arDestArray[uiIndex++]; rDest.x = rItem.x; rDest.y = rItem.y; rDest.z = rItem.z; }
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(NiPoint3)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    { NiPoint3& rDest = arDestArray[uiIndex++]; rDest.x = rItem.x; rDest.y = rItem.y; rDest.z = rItem.z; }
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_141cf82f0

// @f4 0x141cf8970
// BSTArray<BSBezierCurve::Sample,BSTArrayHeapAllocator>::BSTArray<BSBezierCurve::Sample,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141cf8980 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141cf8980

// @f4 0x141cf89f0
// BSTArray<BSBezierCurve::Sample,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_141cf8a00 {
// A point in 3D space.  src: modding community (Buffout 4 PDB)
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// The zero point.  src: reasoned (.data, copied into new samples)
extern NiPoint3 NiPoint3_ZERO;

// BSBezierCurve::Sample  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct BezierSample {
    BezierSample() : point(NiPoint3_ZERO), t(0) {}

    NiPoint3 point;  // src: reasoned (starts at the zero point)
    uint32_t t;  // src: reasoned (0)
};

// BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>
struct BezierSampleArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t BezierSampleArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BezierSample));
    if (index != (uint32_t)-1) {
        new (&static_cast<BezierSample*>(data)[index]) BezierSample;
    }
    return index;
}
}   // namespace f4m_141cf8a00

// @f4 0x141cf8a70
// BSTArray<BSBezierCurve::Sample,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141cf8a80 {
struct BSBezierCurve_Sample;  // BSBezierCurve::Sample

// BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>
struct BSBezierCurve_SampleArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSBezierCurve_SampleArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSBezierCurve::Sample) */);
}
}   // namespace f4m_141cf8a80

// @f4 0x141cf8ab0
// BSTArray<BSBezierCurve::Sample,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_141cf8ac0 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

// A point in space.  src: PDB 1.10.155
struct NiPoint3 {
    float x;
    float y;
    float z;

    void SetToZero()
    {
        x = NiPoint3_ZERO;
        y = DAT_145c08da4;
        z = DAT_145c08da8;
    }
};

// One key sample of a spline: its position and its approximate distance.  src: PDB 1.10.155
struct BSBezierCurveSample {
    NiPoint3 Position;
    float fApproximateDistance;
};

// BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::ConstructDefaultItems  // src: PDB 1.10.155
// Fills the given range of the array with default samples.
void BSTArray_ConstructDefaultItems(BSTArrayHeapAllocator* pArray, uint32_t aiStartIndex, uint32_t aiCount)
{
    BSBezierCurveSample* pItem = (BSBezierCurveSample*)pArray->data + aiStartIndex;

    if (aiCount != 0) {
        for (uint64_t i = aiCount; i != 0; --i) {
            if (pItem != nullptr) {
                pItem->Position.SetToZero();
                pItem->fApproximateDistance = 0.0f;
            }
            ++pItem;
        }
    }
}
}   // namespace f4m_141cf8ac0

// @f4 0x141cf8b00
// BSBezierCurve::Sample::SetApproximateDistance   bsbeziercurve.h:53
namespace f4m_141cf8b10 {
// movss dword ptr [rcx + 0xc], xmm1. // src: reasoned name

void BSBezierCurve_Sample_SetApproximateDistance(void* self, float a1)
{
    *(float*)((char*)self + 0xc) = a1;
}
}   // namespace f4m_141cf8b10

// @f4 0x141cf8b10
// BSBezierCurve::Sample::SetPosition   bsbeziercurve.h:52
namespace f4m_141cf8b20 {
// src: REASONED copies the observed fields in order.
void CopyDword0To0And4To4And8To8_141cf8b20(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
}
}   // namespace f4m_141cf8b20

// @f4 0x141cf8b30
// BSTArray<BSBezierCurve::Sample,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_141cf8b40 {
struct BSBezierCurve_Sample;  // BSBezierCurve::Sample
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>
struct BSBezierCurve_SampleArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool BSBezierCurve_SampleArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 16  /* sizeof(BSBezierCurve::Sample) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 16  /* sizeof(BSBezierCurve::Sample) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_141cf8b40
