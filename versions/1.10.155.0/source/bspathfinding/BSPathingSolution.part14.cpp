#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <climits>
#include <float.h>
#include "NiPoint3.h"
#include "BSPathingLocation.h"
#include <atomic>
#include <cstdint>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <xlocale>

// @f4 0x14249c400
// BSPathingSolution::BSPathingSolution   bspathingsolution.cpp:65
namespace f4m_14249c410 {
extern "C" void BSTArrayBase_ctor(BSTArrayBase* pThis);
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* pThis);

struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;
    BSIntrusiveRefCounted() : uiRefCount(0) {}
};

struct BSTSmallArrayStub {
    unsigned int uiCapacity;
    unsigned int pad0;
    void* data[14];
    BSTArrayBase base;
    BSTSmallArrayStub() : uiCapacity(0x80000000) {
        BSTArrayBase_ctor(&base);
    }
};

struct BSTArrayStub {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArrayStub() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    BSTSmallArrayStub VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArrayStub CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;

    BSPathingSolution();
};

// src: PC_PDB_2019 0x14249c410
BSPathingSolution::BSPathingSolution()
    : iFirstLoadedVirtualNodeIndex(-1)
    , iLastLoadedVirtualNodeIndex(-1)
    , fGoalRadius(-1.0f)
    , bIncompletePath(false)
    , bRequestGoalUnused(false)
{
}
}   // namespace f4m_14249c410

// @f4 0x14249c470
// BSPathingSolution::BSPathingSolution   bspathingsolution.cpp:71
namespace f4m_14249c480 {
void BSTArrayBase_ctor(BSTArrayBase* array);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t uiRefCount;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    BSTSmallArrayHeapAllocator() : capacity(0x80000000) {}

    uint32_t capacity;
    union {
        void* heap;
        char local[N];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    BSTSmallArray() { BSTArrayBase_ctor(this); }
};

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

class BSVirtualPathingNode {
public:
    uint64_t unk00[7];
};

class BSPathingNode {
public:
    uint64_t unk00[9];
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    BSPathingSolution(const BSPathingSolution& arPath);

    void CopyTo(BSPathingSolution* apPath) const;

    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

// src: PC_PDB_2019 0x14249c480
BSPathingSolution::BSPathingSolution(const BSPathingSolution& arPath)
{
    arPath.CopyTo(this);
}
}   // namespace f4m_14249c480

// @f4 0x14249c4e0
// BSPathingSolution::~BSPathingSolution   bspathingsolution.cpp:77
namespace f4m_14249c4f0 {
// Destructor of a container record (name unknown): shuts it down (BSPathingSolution_Clear), destroys its array of 0x48-byte
// entries (+0x90; each by BSPathingNode_dtor), then its member at +8 (BSTArray_dtor).

void BSTArrayBase_dtor(BSTArrayBase* base) throw();                     // ~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();       // ~BSTArrayHeapAllocator

struct Entry14249c4f0
{
    ~Entry14249c4f0() throw() { BSPathingNode_dtor(); }
    void BSPathingNode_dtor() throw();

    char unk00[0x48];
};

struct EntryArray14249c4f0
{
    ~EntryArray14249c4f0() throw()
    {
        Entry14249c4f0* item = (Entry14249c4f0*)allocator.data;
        if (item) {
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~Entry14249c4f0();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

struct Member14249c4f0
{
    ~Member14249c4f0() throw() { BSTArray_dtor(); }
    void BSTArray_dtor() throw();

    char unk00[0x88];
};

struct Container14249c4f0
{
    ~Container14249c4f0();
    void BSPathingSolution_Clear() throw();

    void* unk00;                   // 00
    Member14249c4f0 member;        // 08
    EntryArray14249c4f0 entries;   // 90
};

Container14249c4f0::~Container14249c4f0()
{
    BSPathingSolution_Clear();
}
}   // namespace f4m_14249c4f0

// @f4 0x14249c6e0
// BSPathingSolution::Write   bspathingsolution.cpp:1256
namespace f4m_14249c6f0 {
struct SaveWriter_14249c6f0
{
    virtual void Unk00();
    virtual void WriteFloat(float value);
    virtual void Unk10();
    virtual void Unk18();
    virtual void WriteCount(uint32_t value);
    virtual void WriteUInt(uint32_t value);
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void WriteBool(bool value);
};

struct Entry_14249c6f0
{
    uint64_t unk00[9];
};

void BSPathingNode_Write(Entry_14249c6f0* entry, SaveWriter_14249c6f0* writer) throw();
void BSPathingNode_dtor(Entry_14249c6f0* entry) throw();
void BSPathingStream_Trait_Write(SaveWriter_14249c6f0* writer, void* header) throw();
void BSTArrayBase_ctor(BSTArrayBase*) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();

struct BSScrapArrayAllocator
{
    void Deallocate() throw();
    void* heap;
    Entry_14249c6f0* data;
    uint32_t capacity;
};

struct EntryArray_14249c6f0
{
    Entry_14249c6f0* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

struct ScrapEntryArray_14249c6f0 : BSScrapArrayAllocator
{
    BSTArrayBase base;
};

struct Owner_14249c6f0
{
    void* vtable;
    uint64_t header;
    uint64_t pad10[15];
    uint32_t value88;
    uint32_t value8c;
    EntryArray_14249c6f0 entries;
    float valueA8;
    bool flagAC;
    bool flagAD;

    void BSPathingSolution_Write(SaveWriter_14249c6f0* writer);
};

void Owner_14249c6f0::BSPathingSolution_Write(SaveWriter_14249c6f0* writer)
{
    BSPathingStream_Trait_Write(writer, &header);
    writer->WriteUInt(value88);
    writer->WriteUInt(value8c);
    uint32_t count = entries.size;
    writer->WriteCount(count);
    for (uint32_t i = 0; i < count; ++i)
        BSPathingNode_Write(&entries.data[i], writer);
    writer->WriteFloat(valueA8);
    writer->WriteBool(flagAC);
    writer->WriteBool(flagAD);

    ScrapEntryArray_14249c6f0 extra;
    extra.heap = 0;
    extra.data = 0;
    extra.capacity = 0;
    BSTArrayBase_ctor(&extra.base);
    uint32_t extraCount = extra.base.size;
    writer->WriteCount(extraCount);
    for (uint32_t i = 0; i < extraCount; ++i)
        BSPathingNode_Write(&extra.data[i], writer);
    if (extra.data)
    {
        Entry_14249c6f0* e = extra.data;
        uint32_t n = extra.base.size;
        if (n)
        {
            uint64_t i = n;
            do
            {
                BSPathingNode_dtor(e);
                ++e;
            } while (--i);
        }
        extra.Deallocate();
        extra.base.size = 0;
    }
    BSTArrayBase_dtor(&extra.base);
}
}   // namespace f4m_14249c6f0

// @f4 0x14249c850
// BSPathingSolution::GetType   bspathingsolution.cpp:104
namespace f4m_14249c860 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BSPathingSolution_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "BSPathingSolution", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_14249c860

// @f4 0x14249c890
// BSPathingSolution::GetClassType   bspathingsolution.cpp:111
namespace f4m_14249c8a0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BSPathingSolution_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "BSPathingSolution", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_14249c8a0

// @f4 0x14249c9f0
// BSPathingSolution::IsValid   bspathingsolution.cpp:1479
namespace f4m_14249ca00 {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    operator bool() const { return pointer != nullptr; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class BSPathingCell {
public:
    virtual ~BSPathingCell();
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual bool IsInSameSpace(const BSTSmartPointer<BSPathingCell>& cell) const = 0;
};

class BSPathingLocation {
public:
    const BSTSmartPointer<BSPathingCell>& GetCell() const;

private:
    unsigned char locationData[0x38];
};

class BSVirtualPathingNode : public BSPathingLocation {
public:
    bool IsVirtualTeleportDoorNode() const;
};

class BSPathingSolution {
public:
    bool IsValid() const;

private:
    uintptr_t pathingBase;
    unsigned virtualNodeCapacity;
    union {
        BSVirtualPathingNode* allocatedNodes;
        BSVirtualPathingNode localNodes[2];
    };
    unsigned virtualNodeCount;
    unsigned pathState;
    unsigned detailStart;
    unsigned detailEnd;
    BSTArrayHeapAllocator detailedNodesStorage;
    BSTArrayBase detailedNodes;

    const BSVirtualPathingNode& VirtualNode(unsigned i) const
    {
        return (virtualNodeCapacity & 0x80000000 ? localNodes : allocatedNodes)[i];
    }
};

// src: PC_PDB_2019 0x14249ca00
bool BSPathingSolution::IsValid() const
{
    bool valid = virtualNodeCount > 1;
    if (valid) {
        if (detailStart != UINT_MAX && detailEnd != UINT_MAX)
            valid = detailedNodes.size > 1;
        for (unsigned i = 0; i < virtualNodeCount - 1; ++i) {
            if (!valid)
                break;
            if (!VirtualNode(i).IsVirtualTeleportDoorNode()) {
                valid = VirtualNode(i).GetCell() && VirtualNode(i + 1).GetCell() &&
                        VirtualNode(i).GetCell()->IsInSameSpace(VirtualNode(i + 1).GetCell());
            }
        }
    }
    return valid;
}
}   // namespace f4m_14249ca00

// @f4 0x14249cb70
// BSPathingSolution::SetLoadedVirtualNodeIndices   bspathingsolution.cpp:1287
namespace f4m_14249cb80 {
// src: reasoned - stores two dwords at +0x88/+0x8c
void BSPathingSolution_SetLoadedVirtualNodeIndices(void* self, unsigned int a, unsigned int b)
{
    *(unsigned int*)((char*)self + 0x88) = a;
    *(unsigned int*)((char*)self + 0x8c) = b;
}
}   // namespace f4m_14249cb80

// @f4 0x14249cb90
// BSPathingSolution::ComputeVirtualPathLength   bspathingsolution.cpp:121
namespace f4m_14249cba0 {
// Reasoned: BSPathingSolution_ComputeVirtualPathLength over all but the last point (count at 0x80), or 0 with fewer than two.
struct FUN_14249cba0_Path
{
    float BSPathingSolution_ComputeVirtualPathLength(uint32_t first, uint32_t last);
    float BSPathingSolution_ComputeVirtualPathLength_2();

    uint8_t  unk00[0x80];
    uint32_t count; // 0x80
};

float FUN_14249cba0_Path::BSPathingSolution_ComputeVirtualPathLength_2()
{
    uint32_t n = count;
    if (n > 1)
        return BSPathingSolution_ComputeVirtualPathLength(0, n - 1);
    return 0.0f;
}
}   // namespace f4m_14249cba0

// @f4 0x14249d2d0
// BSPathingSolution::ComputeTotalPathLength   bspathingsolution.cpp:1583
namespace f4m_14249d2e0 {
// BSTSmallArray<BSVirtualPathingNode,2>: only the element count (at +0x78 inside the array) is used here
struct VirtualNodeArray_14249d2e0
{
    uint32_t size() const { return uiSize; }

    char pad00[0x78];
    uint32_t uiSize;        // 0x78
    char pad7c[4];
};

class BSPathingSolution
{
public:
    float ComputeTotalPathLength() const;
    float ComputeVirtualPathLength(unsigned int auiStart, unsigned int auiEnd) const;
    float ComputeVirtualDistanceBetweenParameters(float afStart, float afEnd) const;
    float ComputeDetailedPathLength() const;

    void* pad00;                                        // BSIntrusiveRefCounted
    VirtualNodeArray_14249d2e0 VirtualPathingNodes;     // 0x08
    int iFirstLoadedVirtualNodeIndex;                   // 0x88
    int iLastLoadedVirtualNodeIndex;                    // 0x8c
};

// src: PC_PDB_2019 0x14249d2e0
float BSPathingSolution::ComputeTotalPathLength() const
{
    uint32_t uiCount = VirtualPathingNodes.size();
    if (uiCount != 0)
    {
        int iFirst = iFirstLoadedVirtualNodeIndex;
        if (iFirst >= 0 && iFirst < (int)uiCount)
        {
            int iLast = iLastLoadedVirtualNodeIndex;
            if (iLast >= 0 && iLast < (int)uiCount)
            {
                float fStart = ComputeVirtualDistanceBetweenParameters(0.0f, (float)iFirst);
                float fDetailed = ComputeDetailedPathLength();
                return ComputeVirtualDistanceBetweenParameters((float)iLastLoadedVirtualNodeIndex, (float)(VirtualPathingNodes.size() - 1))
                    + (fDetailed + fStart);
            }
        }
        return ComputeVirtualPathLength(0, uiCount - 1);
    }
    return 0.0f;
}
}   // namespace f4m_14249d2e0

// @f4 0x14249d400
// BSPathingSolution::ComputeDistanceBetweenParameters   bspathingsolution.cpp:655
namespace f4m_14249d410 {
struct PathPoint {
  float x, y, z;
  PathPoint() {}
  PathPoint(const PathPoint &p) : x(p.x), y(p.y), z(p.z) {}
};
struct HermiteSegment {
  PathPoint cubic, quadratic, linear, origin, displacement;
  float inversePlanarLengthSquared;
  void BSPathingSpline_ctor();
  void BSPathingSpline_SetKeys(const PathPoint &, const PathPoint &, const PathPoint &,
                     const PathPoint &, bool);
  float BSPathingSpline_ApproxLength(float start, float end, unsigned steps) const;
};
struct PathKnot {
  PathPoint position;
  unsigned char knotData[44];
  PathPoint tangent;
  float parameter;
};
struct Path {
  unsigned char pathData[0x90];
  BSTArrayHeapAllocator storage;
  BSTArrayBase knots;
  PathKnot *points() const { return static_cast<PathKnot *>(storage.data); }
  const PathKnot *at(unsigned index) const { return &points()[index]; }
  void setup(HermiteSegment &curve, unsigned index) const {
    const PathKnot &a = *at(index);
    const PathKnot &b = *at(index + 1);
    curve.BSPathingSpline_SetKeys(a.position, a.tangent, b.position, b.tangent, false);
  }
  float BSPathingSolution_ComputeDistanceBetweenParameters(float start, float end) const;
};

float Path::BSPathingSolution_ComputeDistanceBetweenParameters(float start, float end) const {
  float result;
  if (knots.size && end - start > 0.0001f) {
    unsigned first = static_cast<unsigned>(start);
    unsigned last = static_cast<unsigned>(end - 0.0001f);
    HermiteSegment curve;
    if (first == last) {
      curve.BSPathingSpline_ctor();
      setup(curve, first);
      result = curve.BSPathingSpline_ApproxLength(start - first, end - first, 2);
    } else {
      curve.BSPathingSpline_ctor();
      setup(curve, first);
      result = curve.BSPathingSpline_ApproxLength(start - first, 1.0f, 2);
      setup(curve, last);
      result += curve.BSPathingSpline_ApproxLength(0.0f, end - last, 2);
      for (unsigned i = first + 1; i < last; ++i) {
        setup(curve, i);
        result += curve.BSPathingSpline_ApproxLength(0.0f, 1.0f, 2);
      }
    }
  } else {
    result = 0.0f;
  }
  return result;
}
}   // namespace f4m_14249d410

// @f4 0x14249dbe0
// BSPathingSolution::ComputeDistanceToParameter   bspathingsolution.cpp:619
namespace f4m_14249dbf0 {
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_ZERO; // Zero vector.

class BSPathingSpline {
public:
    BSPathingSpline()
        : c3(NiPoint3_ZERO), c2(NiPoint3_ZERO), c1(NiPoint3_ZERO), c0(NiPoint3_ZERO),
          SplineDelta(NiPoint3_ZERO), fOneOverDeltaSqrXYLength(FLT_MAX)
    {
    }

    void SetKeys(const NiPoint3& start, const NiPoint3& startTangent, const NiPoint3& end,
                 const NiPoint3& endTangent, bool normalize);
    float ApproxLength(float start, float end, unsigned int steps);

private:
    NiPoint3 c3;
    NiPoint3 c2;
    NiPoint3 c1;
    NiPoint3 c0;
    NiPoint3 SplineDelta;
    float fOneOverDeltaSqrXYLength;
};

class BSPathingLocation {
public:
    NiPoint3 Location;

private:
    unsigned char navigationData[0x24];
};

class MovementMessage;

class BSPathingNode {
public:
    BSPathingLocation PathingLocation;
    MovementMessage* Action;
    NiPoint3 Tangent;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

struct BSIntrusiveRefCounted {
    volatile uint32_t uiRefCount;
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    float ComputeDistanceToParameter(float afParameter) const;
    float ComputeDetailedPathLength() const;

private:
    // Storage for BSTSmallArray<BSVirtualPathingNode, 2>.
    uint64_t VirtualPathingNodes[16];
    int32_t iFirstLoadedVirtualNodeIndex;
    int32_t iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

// src: PC_PDB_2019 0x14249dbf0
float BSPathingSolution::ComputeDistanceToParameter(float afParameter) const
{
    if (!CurrentPathingNodes.size) {
        return 0.0f;
    }
    if (afParameter >= static_cast<float>(CurrentPathingNodes.size - 1)) {
        return ComputeDetailedPathLength();
    }

    BSPathingSpline spline;
    float distance = 0.0f;
    const int segment = static_cast<int>(afParameter);
    for (int i = 0; i < segment; ++i) {
        const BSPathingNode& start = CurrentPathingNodes[i];
        const BSPathingNode& end = CurrentPathingNodes[i + 1];
        spline.SetKeys(start.PathingLocation.Location, start.Tangent,
                       end.PathingLocation.Location, end.Tangent, false);
        distance += spline.ApproxLength(0.0f, 1.0f, 2);
    }

    const BSPathingNode& start = CurrentPathingNodes[segment];
    const BSPathingNode& end = CurrentPathingNodes[segment + 1];
    spline.SetKeys(start.PathingLocation.Location, start.Tangent,
                   end.PathingLocation.Location, end.Tangent, false);
    return spline.ApproxLength(0.0f, afParameter - static_cast<float>(segment), 2) + distance;
}
}   // namespace f4m_14249dbf0

// @f4 0x14249df50
// BSPathingSolution::FindPointOnPath   bspathingsolution.cpp:308
namespace f4m_14249df60 {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    unsigned int ma0;
};

struct StackObj80
{
    void* m0;
};

bool BSPathingSolution_ComputeLocationFromParameter(Object*, float, void*);
bool BSPathingSolution_FindPointOnPathImpl(Object*, void*, float, float, unsigned char, void*, void*, float);

bool BSPathingSolution_FindPointOnPath(Object* apArg1, float apArg2, float apArg3, unsigned char apArg4, void* apArg5, void* apArg6, float apArg7)
{
    unsigned char tmp[12];
    StackObj80 tmp2;
    bool result = apArg1->ma0 > 0;
    if (result)
    {
        BSPathingSolution_ComputeLocationFromParameter(apArg1, apArg2, tmp);
        tmp2.m0 = tmp;
        result = BSPathingSolution_FindPointOnPathImpl(apArg1, &tmp2, apArg2, apArg3, apArg4, apArg5, apArg6, apArg7);
    }
    return result;
}
}   // namespace f4m_14249df60

// @f4 0x14249e000
// BSPathingSolution::FindPointOnPathOnCylinder   bspathingsolution.cpp:367
namespace f4m_14249e010 {
struct Vec3_14249e010 { float x, y, z; };

struct Segment_14249e010
{
    Vec3_14249e010 start;
    Vec3_14249e010 end;
};

struct Query_14249e010
{
    void BSPathingSolution_FindPointOnPathOnCylinder(const Vec3_14249e010* center, float a, float halfHeight, float b, bool c, uint64_t d, uint64_t e, float f);
    void BSPathingSolution_FindPointOnPathImpl_2(const Segment_14249e010* seg, float b, float a, bool c, uint64_t d, uint64_t e, float f);
};

void Query_14249e010::BSPathingSolution_FindPointOnPathOnCylinder(const Vec3_14249e010* center, float a, float halfHeight, float b, bool c, uint64_t d, uint64_t e, float f)
{
    Segment_14249e010 seg;
    seg.start.x = center->x;
    seg.start.y = center->y;
    seg.start.z = center->z + halfHeight;
    seg.end.x = center->x;
    seg.end.y = center->y;
    seg.end.z = center->z - halfHeight;
    BSPathingSolution_FindPointOnPathImpl_2(&seg, b, a, c, d, e, f);
}
}   // namespace f4m_14249e010

// @f4 0x14249e210
// BSPathingSolution::FindTangentAndAccelerationOnPath   bspathingsolution.cpp:552
namespace f4m_14249e220 {
__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
};

extern float NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8;
extern const float DAT_142c48d68;

class BSPathingSpline {
public:
    BSPathingSpline()
    {
        c3.x = NiPoint3_ZERO; c3.y = DAT_145c08da4; c3.z = DAT_145c08da8;
        c2.x = NiPoint3_ZERO; c2.y = DAT_145c08da4; c2.z = DAT_145c08da8;
        c1.x = NiPoint3_ZERO; c1.y = DAT_145c08da4; c1.z = DAT_145c08da8;
        c0.x = NiPoint3_ZERO; c0.y = DAT_145c08da4; c0.z = DAT_145c08da8;
        SplineDelta.x = NiPoint3_ZERO; SplineDelta.y = DAT_145c08da4; SplineDelta.z = DAT_145c08da8;
        fOneOverDeltaSqrXYLength = DAT_142c48d68;
    }

    void SetKeys(const NiPoint3& arLocation1, const NiPoint3& arTangent1, const NiPoint3& arLocation2, const NiPoint3& arTangent2, bool ab3DSpace);
    void FindTangentAndAccelerationOnSpline(float afParameter, NiPoint3& arReturnTangent, NiPoint3& arReturnAcc) const;

    NiPoint3 c3;
    NiPoint3 c2;
    NiPoint3 c1;
    NiPoint3 c0;
    NiPoint3 SplineDelta;
    float fOneOverDeltaSqrXYLength;
};

// One node of a path, 0x48 bytes; only the fields read here are modelled.
class BSPathingNode {
public:
    NiPoint3 Location;      // +0x00
    uint32_t unkc;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    NiPoint3 Tangent;       // +0x38
    float unk44;
};

class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

class BSPathingNodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSPathingNode& operator[](uint32_t i) const { return ((BSPathingNode*)data)[i]; }
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    bool FindTangentAndAccelerationOnPath(float afCurrentParameter, NiPoint3A& arReturnTangent, NiPoint3A& arReturnAcceleration) const;

    uint8_t VirtualPathingNodes[0x80];      // +0x08 BSTSmallArray<BSVirtualPathingNode,2>
    int32_t iFirstLoadedVirtualNodeIndex;   // +0x88
    int32_t iLastLoadedVirtualNodeIndex;    // +0x8c
    BSPathingNodeArray CurrentPathingNodes; // +0x90
    float fGoalRadius;                      // +0xa8
    bool bIncompletePath;                   // +0xac
    bool bRequestGoalUnused;                // +0xad
};

// src: PC_PDB_2019 0x14249e220
bool BSPathingSolution::FindTangentAndAccelerationOnPath(float afCurrentParameter, NiPoint3A& arReturnTangent, NiPoint3A& arReturnAcceleration) const
{
    int iNode = (int)afCurrentParameter;
    if (iNode < (int)CurrentPathingNodes.size - 1) {
        BSPathingSpline spline;
        const BSPathingNode& kNode = CurrentPathingNodes[iNode];
        const BSPathingNode& kNext = CurrentPathingNodes[iNode + 1];
        spline.SetKeys(kNode.Location, kNode.Tangent, kNext.Location, kNext.Tangent, false);
        spline.FindTangentAndAccelerationOnSpline(afCurrentParameter - (float)iNode, arReturnTangent, arReturnAcceleration);
        return true;
    }
    return false;
}
}   // namespace f4m_14249e220

// @f4 0x14249e340
// BSPathingSolution::FindClosestPointOnPath   bspathingsolution.cpp:926
namespace f4m_14249e350 {
void FindClosestPointFunctor();
void BSPathingSolution_FindClosestPointOnPathImpl(unsigned __int64, void*, unsigned __int64, float, unsigned __int64, unsigned __int64);

void BSPathingSolution_FindClosestPointOnPath(unsigned __int64 auiArg0, unsigned __int64 auiArg1, float afArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	BSPathingSolution_FindClosestPointOnPathImpl(auiArg0, FindClosestPointFunctor, auiArg1, afArg2, auiArg3, auiArg4);
}
}   // namespace f4m_14249e350

// @f4 0x14249e370
// BSPathingSolution::FindClosestPointOnPathXY   bspathingsolution.cpp:937
namespace f4m_14249e380 {
void FindClosestXYPointFunctor();
void BSPathingSolution_FindClosestPointOnPathImpl(unsigned __int64, void*, unsigned __int64, float, unsigned __int64, unsigned __int64);

void BSPathingSolution_FindClosestPointOnPathXY(unsigned __int64 auiArg0, unsigned __int64 auiArg1, float afArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	BSPathingSolution_FindClosestPointOnPathImpl(auiArg0, FindClosestXYPointFunctor, auiArg1, afArg2, auiArg3, auiArg4);
}
}   // namespace f4m_14249e380

// @f4 0x14249f270
// BSPathingSolution::CopyTo   bspathingsolution.cpp:832
namespace f4m_14249f280 {
struct Object;
struct Arg1;

struct Member8_Object
{
	char data[0x80];
};

struct Member90_Object
{
	char data[0x1c];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned int u88;
	unsigned int u8c;
	Member90_Object k90;
	unsigned char uac;
	unsigned char uad;
};

struct Member8_Arg1
{
	char data[0x80];
};

struct Member90_Arg1
{
	char data[0x1c];
};

struct Arg1
{
	char pad00[0x8];
	Member8_Arg1 k8;
	unsigned int u88;
	unsigned int u8c;
	Member90_Arg1 k90;
	unsigned char uac;
	unsigned char uad;
};

extern __declspec(thread) unsigned int etMemContextS;
void BSTArray_CopyTo(void*, void*);
void BSTArray_CopyTo_2(void*, void*);

void BSPathingSolution_CopyTo(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x4a;
	apArg1->u88 = apThis->u88;
	apArg1->u8c = apThis->u8c;
	apArg1->uac = (unsigned char)apThis->uac;
	apArg1->uad = (unsigned char)apThis->uad;
	BSTArray_CopyTo(&apThis->k8, &apArg1->k8);
	BSTArray_CopyTo_2(&apThis->k90, &apArg1->k90);
	etMemContextS = v0;
}
}   // namespace f4m_14249f280

// @f4 0x14249f6d0
// BSPathingSolution::FindMinimumTurnRadius   bspathingsolution.cpp:1470
namespace f4m_14249f6e0 {
uint64_t BSPathingSolution_IterateOverPathTangentAndAcceleration(float, uint64_t, float, float);

extern float DAT_142c48d68;

float BSPathingSolution_FindMinimumTurnRadius(uint64_t arg1, float arg2, float arg3)
{
    float outputValue1;
    const float value1 = DAT_142c48d68;
    outputValue1 = value1;
    BSPathingSolution_IterateOverPathTangentAndAcceleration(value1, reinterpret_cast<uintptr_t>(&outputValue1), arg2, arg3);
    const float value4 = outputValue1;
    return value4;
}
}   // namespace f4m_14249f6e0

// @f4 0x1424a04f0
// BSPathingSolution::TrimPath   bspathingsolution.cpp:1831
namespace f4m_1424a0500 {
typedef bool ClosestPointOnSegment(const NiPoint3& point, const NiPoint3& start, const NiPoint3& end,
                                   NiPoint3& closestPoint, float& distance, float& fraction);

extern "C" bool FindClosestPointFunctor(const NiPoint3& point, const NiPoint3& start, const NiPoint3& end,
                             NiPoint3& closestPoint, float& distance, float& fraction);

class BSPathingSolution {
public:
    void TrimPath(const NiPoint3& point);
    void TrimPath(float pathParameter);

private:
    template <class ProjectPoint>
    void FindClosestPointOnPathImpl(ProjectPoint& projectPoint, const NiPoint3& point, float startParameter,
                                    float& pathParameter, NiPoint3& closestPoint);
};

// src: PC_PDB_2019 0x1424a0500
void BSPathingSolution::TrimPath(const NiPoint3& point)
{
    float pathParameter;
    {
        float closestParameter = 0.0f;
        NiPoint3 closestPoint;
        FindClosestPointOnPathImpl<ClosestPointOnSegment>(FindClosestPointFunctor, point, 0.0f, closestParameter, closestPoint);
        pathParameter = closestParameter;
    }
    return TrimPath(pathParameter);
}
}   // namespace f4m_1424a0500

// @f4 0x1424a09f0
// BSTArray<BSVirtualPathingNode,BSTSmallArrayHeapAllocator<112> >::CopyTo<BSVirtualPathingNode,BSTSmallArrayHeapAllocator<112> >   bstarray.inl:166
namespace f4m_1424a0a00 {
struct BSTArrayBaseAllocSize : BSTArrayBase
{
    bool BSTArrayBase_SetAllocSize(const IAllocatorFunctor& arFunctor, uint32_t auiCurrentCapacity, uint32_t auiNewCapacity,
                       uint32_t auiItemSize);
};

template <uint32_t BUFFER_SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() const { return uiUsingInternalBuffer ? (void*)Buffer.cInternal : Buffer.pExternal; }
    uint32_t GetCapacity() const { return uiAllocSize; }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union
    {
        void* pExternal;
        char cInternal[BUFFER_SIZE];
    } Buffer;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* data() const { return (T*)Allocator::GetData(); }
    T* begin() const { return size == 0 ? 0 : data(); }
    T* end() const { return size == 0 ? 0 : data() + size; }
    T& operator[](uint32_t i) { return data()[i]; }

    uint32_t Add(const T& arItem);
    bool SetAllocSize(const IAllocatorFunctor& arFunctor, uint32_t auiCurrentCapacity, uint32_t auiNewCapacity,
                      uint32_t auiItemSize)
    {
        return static_cast<BSTArrayBaseAllocSize*>(static_cast<BSTArrayBase*>(this))
            ->BSTArrayBase_SetAllocSize(arFunctor, auiCurrentCapacity, auiNewCapacity, auiItemSize);
    }
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

class BSIntrusiveRefCounted
{
public:
    virtual ~BSIntrusiveRefCounted();

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            delete this;
    }

    long uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        T* pNew = arRHS.pObject;
        if (pNew != pObject)
        {
            T* pOld = pObject;
            if (pNew)
                pNew->IncRef();
            pObject = pNew;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }

    T* pObject;
};

class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& arRHS);

    char cData[0x30];
};

class BSVirtualPathingNode : public BSPathingLocation
{
public:
    BSTSmartPointer<BSIntrusiveRefCounted> spData;
};

// src: PC_PDB_2019 0x1424a0a00
template <class T, class Allocator>
template <class T2, class Allocator2>
bool BSTArray<T, Allocator>::CopyTo(BSTArray<T2, Allocator2>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t i = 0;
        for (const T *p = begin(), *pEnd = end(); p != pEnd; ++p)
            arDestArray[i++] = *p;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.GetCapacity();
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<Allocator2>(&arDestArray), uiCapacity, size, sizeof(T2)))
        {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t i = 0;
            for (const T *p = begin(), *pEnd = end(); p != pEnd; ++p)
            {
                if (i < uiDestSize)
                    arDestArray[i++] = *p;
                else
                    arDestArray.Add(*p);
            }
            bResult = true;
        }
    }
    return bResult;
}

template bool BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> >::CopyTo<
    BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> >(
    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> >& arDestArray) const;
}   // namespace f4m_1424a0a00

// @f4 0x1424a1260
// BSPathingSolution::FindPointOnPathImpl<BSPathingSpline::SqrLengthFromPointFunctor>   bspathingsolution.cpp:385
namespace f4m_1424a1270 {
class BSPathingNode {
public:
    BSPathingLocation Location;
    void* spActionAtNode;
    NiPoint3 Tangent;
};
static_assert(sizeof(BSPathingNode) == 0x48, "BSPathingNode must be 0x48");

class BSPathingSpline {
public:
    class SqrLengthFromPointFunctor {
    public:
        const NiPoint3& rPoint;
    };

    BSPathingSpline();
    void SetKeys(
        const NiPoint3& arLocation1,
        const NiPoint3& arTangent1,
        const NiPoint3& arLocation2,
        const NiPoint3& arTangent2,
        bool ab3DSpace);

    template <class Functor>
    bool FindPointOnSpline(
        Functor& arFunctor,
        float afStartParameter,
        float afDistance,
        bool abForward,
        float& arfReturnParameter,
        NiPoint3& arReturnPoint,
        float afEpsilon);

    NiPoint3 c3;
    NiPoint3 c2;
    NiPoint3 c1;
    NiPoint3 c0;
    NiPoint3 SplineDelta;
    float fOneOverDeltaSqrXYLength;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* Data() const { return static_cast<const T*>(data); }
    const T& operator[](uint32_t auiIndex) const { return Data()[auiIndex]; }
};

class BSPathingSolution {
public:
    uint8_t unk00[0x90];
    BSTArray<BSPathingNode> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;

    const BSPathingNode* GetLastNode() const;
    const BSPathingNode* GetFirstNode() const;

    const BSPathingNode* GetLastNodeInline() const
    {
        if (CurrentPathingNodes.size == 0) {
            return nullptr;
        }
        std::atomic_signal_fence(std::memory_order_seq_cst);
        return &CurrentPathingNodes[CurrentPathingNodes.size - 1];
    }

    const BSPathingNode* GetFirstNodeInline() const
    {
        return (CurrentPathingNodes.size != 0) ? CurrentPathingNodes.Data() : nullptr;
    }

    template <class Functor>
    bool FindPointOnPathImpl(
        Functor& arFunctor,
        float afCurrentParameter,
        float afDist,
        bool abForward,
        float& arfNewParameter,
        NiPoint3& arNewPoint,
        float afTolerance) const;
};

// src: PC_PDB_2019 0x1424a1270
template <>
bool BSPathingSolution::FindPointOnPathImpl<BSPathingSpline::SqrLengthFromPointFunctor>(
    BSPathingSpline::SqrLengthFromPointFunctor& arFunctor,
    float afCurrentParameter,
    float afDist,
    bool abForward,
    float& arfNewParameter,
    NiPoint3& arNewPoint,
    float afTolerance) const
{
    uint32_t numNodes = CurrentPathingNodes.size;
    bool bValid = (numNodes != 0);
    if (bValid) {
        if (abForward) {
            int32_t lastIdx = static_cast<int32_t>(numNodes - 1);
            float maxParam = static_cast<float>(lastIdx);
            bValid = (maxParam > afCurrentParameter);
            if (!bValid) {
                arfNewParameter = maxParam;
                const BSPathingNode* lastNode = GetLastNodeInline();
                arNewPoint = lastNode->Location.Location;
            } else {
                int32_t idx = static_cast<int32_t>(afCurrentParameter);
                BSPathingSpline spline;
                const BSPathingNode& n0 = CurrentPathingNodes[static_cast<uint32_t>(idx)];
                const BSPathingNode& n1 = CurrentPathingNodes[static_cast<uint32_t>(idx + 1)];
                spline.SetKeys(n0.Location.Location, n0.Tangent, n1.Location.Location, n1.Tangent, false);
                bool bFound = spline.FindPointOnSpline(
                    arFunctor,
                    afCurrentParameter - static_cast<float>(idx),
                    afDist,
                    abForward,
                    arfNewParameter,
                    arNewPoint,
                    afTolerance);

                while (!bFound && bValid) {
                    ++idx;
                    bValid = (idx < lastIdx);
                    if (!bValid) {
                        arfNewParameter = maxParam;
                        const BSPathingNode* lastNode = GetLastNode();
                        arNewPoint = lastNode->Location.Location;
                    } else {
                        const BSPathingNode& s0 = CurrentPathingNodes[static_cast<uint32_t>(idx)];
                        const BSPathingNode& s1 = CurrentPathingNodes[static_cast<uint32_t>(idx + 1)];
                        spline.SetKeys(s0.Location.Location, s0.Tangent, s1.Location.Location, s1.Tangent, false);
                        bFound = spline.FindPointOnSpline(
                            arFunctor,
                            0.0f,
                            afDist,
                            abForward,
                            arfNewParameter,
                            arNewPoint,
                            afTolerance);
                    }
                }

                if (bValid) {
                    arfNewParameter += static_cast<float>(idx);
                }
            }
        } else {
            bValid = (afCurrentParameter > 0.0f);
            if (!bValid) {
                arfNewParameter = 0.0f;
                const BSPathingNode* firstNode = GetFirstNodeInline();
                arNewPoint = firstNode->Location.Location;
            } else {
                int32_t idx = static_cast<int32_t>(afCurrentParameter);
                if (idx < 0) {
                    idx = 0;
                }
                if (idx >= static_cast<int32_t>(numNodes - 1)) {
                    --idx;
                }
                BSPathingSpline spline;
                const BSPathingNode& n0 = CurrentPathingNodes[static_cast<uint32_t>(idx)];
                const BSPathingNode& n1 = CurrentPathingNodes[static_cast<uint32_t>(idx + 1)];
                spline.SetKeys(n0.Location.Location, n0.Tangent, n1.Location.Location, n1.Tangent, false);
                bool bFound = spline.FindPointOnSpline(
                    arFunctor,
                    afCurrentParameter - static_cast<float>(idx),
                    afDist,
                    false,
                    arfNewParameter,
                    arNewPoint,
                    afTolerance);

                while (!bFound && bValid) {
                    --idx;
                    bValid = (idx >= 0);
                    if (!bValid) {
                        arfNewParameter = 0.0f;
                        const BSPathingNode* firstNode = GetFirstNode();
                        arNewPoint = firstNode->Location.Location;
                    } else {
                        const BSPathingNode& s0 = CurrentPathingNodes[static_cast<uint32_t>(idx)];
                        const BSPathingNode& s1 = CurrentPathingNodes[static_cast<uint32_t>(idx + 1)];
                        spline.SetKeys(s0.Location.Location, s0.Tangent, s1.Location.Location, s1.Tangent, false);
                        bFound = spline.FindPointOnSpline(
                            arFunctor,
                            1.0f,
                            afDist,
                            false,
                            arfNewParameter,
                            arNewPoint,
                            afTolerance);
                    }
                }

                if (bValid) {
                    arfNewParameter += static_cast<float>(idx);
                }
            }
        }
    }
    return bValid;
}
}   // namespace f4m_1424a1270

// @f4 0x1424a16a0
// BSPathingSolution::FindPointOnPathImpl<SqrLengthFromVerticalSegmentFunctor>   bspathingsolution.cpp:385
namespace f4m_1424a16b0 {
class BSPathingNode {
public:
    BSPathingLocation Location;
    void* spActionAtNode;
    NiPoint3 Tangent;
};
static_assert(sizeof(BSPathingNode) == 0x48, "BSPathingNode must be 0x48");

class SqrLengthFromVerticalSegmentFunctor {
public:
    NiPoint3 Point;
    float fHeight;
};

class BSPathingSpline {
public:
    class SqrLengthFromPointFunctor {
    public:
        const NiPoint3& rPoint;
    };

    BSPathingSpline();
    void SetKeys(
        const NiPoint3& arLocation1,
        const NiPoint3& arTangent1,
        const NiPoint3& arLocation2,
        const NiPoint3& arTangent2,
        bool ab3DSpace);

    template <class Functor>
    bool FindPointOnSpline(
        Functor& arFunctor,
        float afStartParameter,
        float afDistance,
        bool abForward,
        float& arfReturnParameter,
        NiPoint3& arReturnPoint,
        float afEpsilon);

    NiPoint3 c3;
    NiPoint3 c2;
    NiPoint3 c1;
    NiPoint3 c0;
    NiPoint3 SplineDelta;
    float fOneOverDeltaSqrXYLength;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* Data() const { return static_cast<const T*>(data); }
    const T& operator[](uint32_t auiIndex) const { return Data()[auiIndex]; }
};

class BSPathingSolution {
public:
    uint8_t unk00[0x90];
    BSTArray<BSPathingNode> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;

    const BSPathingNode* GetLastNode() const;
    const BSPathingNode* GetFirstNode() const;

    const BSPathingNode* GetLastNodeInline() const
    {
        if (CurrentPathingNodes.size == 0) {
            return nullptr;
        }
        std::atomic_signal_fence(std::memory_order_seq_cst);
        return &CurrentPathingNodes[CurrentPathingNodes.size - 1];
    }

    const BSPathingNode* GetFirstNodeInline() const
    {
        return (CurrentPathingNodes.size != 0) ? CurrentPathingNodes.Data() : nullptr;
    }

    template <class Functor>
    bool FindPointOnPathImpl(
        Functor& arFunctor,
        float afCurrentParameter,
        float afDist,
        bool abForward,
        float& arfNewParameter,
        NiPoint3& arNewPoint,
        float afTolerance) const;
};

// src: PC_PDB_2019 0x1424a16b0
template <>
bool BSPathingSolution::FindPointOnPathImpl<SqrLengthFromVerticalSegmentFunctor>(
    SqrLengthFromVerticalSegmentFunctor& arFunctor,
    float afCurrentParameter,
    float afDist,
    bool abForward,
    float& arfNewParameter,
    NiPoint3& arNewPoint,
    float afTolerance) const
{
    uint32_t numNodes = CurrentPathingNodes.size;
    bool bValid = (numNodes != 0);
    if (bValid) {
        if (abForward) {
            int32_t lastIdx = static_cast<int32_t>(numNodes - 1);
            float maxParam = static_cast<float>(lastIdx);
            bValid = (maxParam > afCurrentParameter);
            if (!bValid) {
                arfNewParameter = maxParam;
                const BSPathingNode* lastNode = GetLastNodeInline();
                arNewPoint = lastNode->Location.Location;
            } else {
                int32_t idx = static_cast<int32_t>(afCurrentParameter);
                BSPathingSpline spline;
                const BSPathingNode& n0 = CurrentPathingNodes[static_cast<uint32_t>(idx)];
                const BSPathingNode& n1 = CurrentPathingNodes[static_cast<uint32_t>(idx + 1)];
                spline.SetKeys(n0.Location.Location, n0.Tangent, n1.Location.Location, n1.Tangent, false);
                bool bFound = spline.FindPointOnSpline(
                    arFunctor,
                    afCurrentParameter - static_cast<float>(idx),
                    afDist,
                    abForward,
                    arfNewParameter,
                    arNewPoint,
                    afTolerance);

                while (!bFound && bValid) {
                    ++idx;
                    bValid = (idx < lastIdx);
                    if (!bValid) {
                        arfNewParameter = maxParam;
                        const BSPathingNode* lastNode = GetLastNode();
                        arNewPoint = lastNode->Location.Location;
                    } else {
                        const BSPathingNode& s0 = CurrentPathingNodes[static_cast<uint32_t>(idx)];
                        const BSPathingNode& s1 = CurrentPathingNodes[static_cast<uint32_t>(idx + 1)];
                        spline.SetKeys(s0.Location.Location, s0.Tangent, s1.Location.Location, s1.Tangent, false);
                        bFound = spline.FindPointOnSpline(
                            arFunctor,
                            0.0f,
                            afDist,
                            abForward,
                            arfNewParameter,
                            arNewPoint,
                            afTolerance);
                    }
                }

                if (bValid) {
                    arfNewParameter += static_cast<float>(idx);
                }
            }
        } else {
            bValid = (afCurrentParameter > 0.0f);
            if (!bValid) {
                arfNewParameter = 0.0f;
                const BSPathingNode* firstNode = GetFirstNodeInline();
                arNewPoint = firstNode->Location.Location;
            } else {
                int32_t idx = static_cast<int32_t>(afCurrentParameter);
                if (idx < 0) {
                    idx = 0;
                }
                if (idx >= static_cast<int32_t>(numNodes - 1)) {
                    --idx;
                }
                BSPathingSpline spline;
                const BSPathingNode& n0 = CurrentPathingNodes[static_cast<uint32_t>(idx)];
                const BSPathingNode& n1 = CurrentPathingNodes[static_cast<uint32_t>(idx + 1)];
                spline.SetKeys(n0.Location.Location, n0.Tangent, n1.Location.Location, n1.Tangent, false);
                bool bFound = spline.FindPointOnSpline(
                    arFunctor,
                    afCurrentParameter - static_cast<float>(idx),
                    afDist,
                    false,
                    arfNewParameter,
                    arNewPoint,
                    afTolerance);

                while (!bFound && bValid) {
                    --idx;
                    bValid = (idx >= 0);
                    if (!bValid) {
                        arfNewParameter = 0.0f;
                        const BSPathingNode* firstNode = GetFirstNode();
                        arNewPoint = firstNode->Location.Location;
                    } else {
                        const BSPathingNode& s0 = CurrentPathingNodes[static_cast<uint32_t>(idx)];
                        const BSPathingNode& s1 = CurrentPathingNodes[static_cast<uint32_t>(idx + 1)];
                        spline.SetKeys(s0.Location.Location, s0.Tangent, s1.Location.Location, s1.Tangent, false);
                        bFound = spline.FindPointOnSpline(
                            arFunctor,
                            1.0f,
                            afDist,
                            false,
                            arfNewParameter,
                            arNewPoint,
                            afTolerance);
                    }
                }

                if (bValid) {
                    arfNewParameter += static_cast<float>(idx);
                }
            }
        }
    }
    return bValid;
}
}   // namespace f4m_1424a16b0

// @f4 0x1424a2860
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingSolution> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsi   bstscattertable.h:438
namespace f4m_1424a2870 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1424a2870

// @f4 0x1424a29d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingSolution> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsign   bstscattertable.h:1058
namespace f4m_1424a29e0 {
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt(char* map, void* entries, unsigned int hash, unsigned int* key, void* value, bool* inserted);
void BSTScatterTableBase_Rehash(char* map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void BSTScatterTableBase_SetAtImpl(char* map, unsigned int* key, void* value, bool* inserted)
{
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, *key, 0);
    const unsigned int hash = hashOut;
    while (!BSTScatterTableKernel_SetAt(map, *(void**)(map + 0x618), hash, key, value, inserted))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_1424a29e0

// @f4 0x1424a2cd0
// BSScrapArray<`BSPathingSolution::SmoothHeights'::`5'::SmoothingData>::BSScrapArray<`BSPathingSolution::SmoothHeights'::`5'::SmoothingData>   bsscraparray.inl:23
namespace f4m_1424a2ce0 {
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
}   // namespace f4m_1424a2ce0

// @f4 0x1424a2d30
// BSTArray<`BSPathingSolution::SmoothHeights'::`5'::SmoothingData,BSScrapArrayAllocator>::BSTArray<`BSPathingSolution::SmoothHeights'::`5'::SmoothingData,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1424a2d40 {
struct InitializedOwner1424a2d40 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner1424a2d40* BSTArray_ctor_2(InitializedOwner1424a2d40* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_1424a2d40

// @f4 0x1424a2eb0
// BSScrapArray<BSPathingNode *>::~BSScrapArray<BSPathingNode *>
namespace f4m_1424a2ec0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424a2ec0

// @f4 0x1424a2ee0
// BSScrapArray<`BSPathingSolution::SmoothHeights'::`5'::SmoothingData>::~BSScrapArray<`BSPathingSolution::SmoothHeights'::`5'::SmoothingData>
namespace f4m_1424a2ef0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424a2ef0

// @f4 0x1424a2f40
// BSTArray<`BSPathingSolution::SmoothHeights'::`5'::SmoothingData,BSScrapArrayAllocator>::~BSTArray<`BSPathingSolution::SmoothHeights'::`5'::SmoothingData,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1424a2f50 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424a2f50

// @f4 0x1424a3030
// BSVirtualPathingNode::operator=
namespace f4m_1424a3040 {
// A reference-counted engine object.  src: reasoned name
struct Reference
{
    virtual ~Reference();
    long m_lRefCount;   // 0x08
};

// The pathing location record being assigned.  src: symbol
// (?FormatPathingLocation@@YAXAEBUPathingLocation@@PEADH@Z gives the type name)
struct PathingLocation
{
    uint8_t m_auGap00[0x20];
    Reference* m_pRef20;   // 0x20
    uint8_t m_auGap28[8];
    Reference* m_pRef30;   // 0x30
};

// Copies the record's common fields and its first reference member.
// src: reasoned name
extern "C" void BSPathingLocation_op_assign(PathingLocation* self, const PathingLocation* other);

// src: reasoned name — copy-assigns the pathing location's expired member.
PathingLocation* BSVirtualPathingNode_op_assign(PathingLocation* self, const PathingLocation* other)
{
    BSPathingLocation_op_assign(self, other);

    Reference* pNew = other->m_pRef30;
    Reference* pOld = self->m_pRef30;
    if (pNew != pOld)
    {
        if (pNew != NULL)
            _InterlockedIncrement(&pNew->m_lRefCount);
        self->m_pRef30 = pNew;
        if (pOld != NULL)
        {
            if (_InterlockedDecrement(&pOld->m_lRefCount) == 0)
                delete pOld;
        }
    }

    return self;
}
}   // namespace f4m_1424a3040

// @f4 0x1424a3430
// BSTArray<`BSPathingSolution::SmoothHeights'::`5'::SmoothingData,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1424a3440 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1424a3440

// @f4 0x1424a36f0
// BSPathingSolution::GetFirstNode   bspathingsolution.h:600
namespace f4m_1424a3700 {
struct FUN_1424a3700_Struct
{
    uint8_t unk00[0x90];
    uint64_t unk90;
    uint8_t unk98[0x08];
    uint32_t unka0;
};

extern "C" uint64_t BSPathingSolution_GetFirstNode(FUN_1424a3700_Struct* self)
{
    if (self->unka0 == 0)
    {
        return 0;
    }

    return self->unk90;
}
}   // namespace f4m_1424a3700

// @f4 0x1424a3730
// BSPathingSolution::GetLastNode   bspathingsolution.h:609
namespace f4m_1424a3740 {
struct Entry {
    uint8_t data[72];
};

struct Array {
    Entry* entries;
    uint8_t pad8[0x8];
    uint32_t count;

    bool Empty() const { return count == 0; }
    Entry* Last() { return &entries[count - 1]; }
};

struct Container {
    uint8_t pad0[0x90];
    Array array;
};

Entry* BSPathingSolution_GetLastNode(Container* container)
{
    if (container->array.Empty()) {
        return nullptr;
    }
    return container->array.Last();
}
}   // namespace f4m_1424a3740

// @f4 0x1424a3df0
// BSTArray<`BSPathingSolution::SmoothHeights'::`5'::SmoothingData,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_1424a3e00 {
struct BSPathingSolution_SmoothHeightsBSPathingRequest_5_SmoothingData;  // `BSPathingSolution::SmoothHeights(BSPathingRequest*)'::`5'::SmoothingData
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<`BSPathingSolution::SmoothHeights(BSPathingRequest*)'::`5'::SmoothingData, BSScrapArrayAllocator>
struct BSPathingSolution_SmoothHeightsBSPathingRequest_5_SmoothingDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSPathingSolution_SmoothHeightsBSPathingRequest_5_SmoothingDataArrayScrap::SetSize(uint32_t newSize)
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
            result = BSScrapArrayAllocator_Allocate(this, newSize, 16  /* sizeof(`BSPathingSolution::SmoothHeights(BSPathingRequest*)'::`5'::SmoothingData) */);
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, 16  /* sizeof(`BSPathingSolution::SmoothHeights(BSPathingRequest*)'::`5'::SmoothingData) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1424a3e00

// @f4 0x142b38bb0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterBSPathingSolution''   bspathingsolution.cpp:48
namespace f4m_142b38bc0 {
extern int icrc;
extern unsigned char DAT_146593d98[];
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void AutoRegisterPathing_ctor(void*, int);
void atexit_f(void (*)());
void destroy_autoRegisterBSPathingSolution();

void init_autoRegisterBSPathingSolution()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "BSPathingSolution", 0, 0);
    }
    AutoRegisterPathing_ctor(DAT_146593d98, icrc);
    atexit_f(destroy_autoRegisterBSPathingSolution);
}
}   // namespace f4m_142b38bc0

// @f4 0x142b38c70
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b38c80 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b38c80

// @f4 0x142b38c90
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b38ca0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b38ca0

// @f4 0x142b38cb0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b38cc0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b38cc0

// @f4 0x142c02000
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterBSPathingSolution''
namespace f4m_142c02010 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_14302e1c0;
extern void* DAT_146593d98;

void destroy_autoRegisterBSPathingSolution()
{
    DAT_146593d98 = &DAT_14302e1c0;
}
}   // namespace f4m_142c02010
