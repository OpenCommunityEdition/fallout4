#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x141003bf0
// CombatCoverSegment::CheckOverlap   combatcovermap.cpp:62
namespace f4m_141003c00 {
struct TargetStruct
{
    uint8_t unk00[0x08];
    float field_08;
    float field_0c;
};

extern "C" bool CombatCoverSegment_CheckOverlap(const TargetStruct* self, const TargetStruct* other)
{
    if (self->field_0c >= other->field_08)
    {
        if (other->field_0c >= self->field_08)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_141003c00

// @f4 0x141003c20
// CombatCoverSegment::CalculateDistance   combatcovermap.cpp:70
namespace f4m_141003c30 {
struct FloatRange
{
    uint8_t m_auGap00[8];
    float m_fMin;  // 0x08
    float m_fMax;  // 0x0c
};

float CombatCoverSegment_CalculateDistance(FloatRange* self, float value)
{
    if (value > self->m_fMax)
        return value - self->m_fMax;
    if (!(value >= self->m_fMin))
        goto neg;
    return 0.0f;
neg:
    return self->m_fMin - value;
}
}   // namespace f4m_141003c30

// @f4 0x141003c50
// CombatCoverSegment::SetData   combatcovermap.cpp:85
namespace f4m_141003c60 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	float f8;
	float fc;
};



void CombatCoverSegment_SetData(Object* apThis, float afArg1, float afArg2, unsigned __int64 auiArg3)
{
	apThis->f8 = afArg1;
	apThis->fc = afArg2;
	apThis->u0 = auiArg3;
}
}   // namespace f4m_141003c60

// @f4 0x141003c70
// CombatCoverReservation::CombatCoverReservation   combatcovermap.cpp:100
namespace f4m_141003c80 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& kPoint) : x(kPoint.x), y(kPoint.y), z(kPoint.z) {}

    float x;
    float y;
    float z;
};

class BSNavmesh;

class BSNavmeshTriangleHandle
{
public:
    BSNavmeshTriangleHandle(const BSNavmeshTriangleHandle& arHandle) : pNavmesh(arHandle.pNavmesh), usTriangle(arHandle.usTriangle) {}

    BSNavmesh* pNavmesh;
    unsigned short usTriangle;
};

class BSNavmeshEdgeHandle : public BSNavmeshTriangleHandle
{
public:
    BSNavmeshEdgeHandle(const BSNavmeshEdgeHandle& arHandle) : BSNavmeshTriangleHandle(arHandle), uiEdge(arHandle.uiEdge) {}

    unsigned int uiEdge;
};

class CombatCoverEdge
{
public:
    BSNavmeshEdgeHandle hEdge;
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];
};

struct CombatCoverSegment;

class CombatCoverReservation
{
public:
    CombatCoverReservation(const CombatCoverEdge& arCoverEdge);

    CombatCoverEdge CoverEdge;
    BSTArray<CombatCoverSegment> SegmentArray;
};

// src: PC_PDB_2019 0x141003c80
CombatCoverReservation::CombatCoverReservation(const CombatCoverEdge& arCoverEdge) : CoverEdge(arCoverEdge)
{
}
}   // namespace f4m_141003c80

// @f4 0x141004310
// CombatCoverReservation::ReserveCover   combatcovermap.cpp:247
namespace f4m_141004320 {
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

extern float DAT_1437201b0;
static const float fReservationEpsilon = 0.0001f;

class CombatCoverUtilities {
public:
    static float CalculateReservationWidth(float afActorWidth) throw();
};



class BSNavmeshInfo;
struct BSNavmeshEdgeHandle {
    BSNavmeshInfo* pNavmeshInfo;
    char Data[0x10];
};

class CombatCoverEdge {
public:
    BSNavmeshEdgeHandle hEdge;
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];
};

class CombatCoverEdgeSegment {
public:
    int eType;
    short sIndex;
    short sFlags;
    float fStart[2];
    float fMinOffset;
    float fMaxOffset;
    bool IsFlagSet(int iBit) const { return ((static_cast<unsigned int>(sFlags) >> iBit) & 1) != 0; }
};

class CombatCoverSearchData {
public:
    unsigned int hActor;
    int Flags;
    float OptimalRange[2];
    float MaximumRange[2];
    float fActorRadius;
};

class CombatCoverSearch {
public:
    void* vtbl;
    void* pad08;
    CombatCoverSearchData SearchData;
};

class CombatCoverLocation {
public:
    CombatCoverLocation(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment,
                        const CombatCoverSearchData& arSearchData, float afCoverOffset) throw();
    static void* operator new(size_t aSize) throw() {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(aSize, 0, false);
    }
    static void operator delete(void*) throw();
    char data[0xc0];
};

struct CombatCoverSegment {
    CombatCoverLocation* pCoverLocation;
    float fStart;
    float fEnd;
    CombatCoverSegment(float afStart, float afEnd) : pCoverLocation(0), fStart(afStart), fEnd(afEnd) {}
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](unsigned int i) { return static_cast<T*>(data)[i]; }
    void Add(const T& value) {
        uint32_t uiCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        unsigned int index = AddUninitialized(functor, uiCapacity, sizeof(T));
        new (static_cast<T*>(data) + index) T(value);
    }
};

class CombatCoverReservation {
public:
    CombatCoverLocation* ReserveCover(const CombatCoverEdgeSegment& arCoverEdgeSegment,
                                      const CombatCoverSearch* apCoverSearch, float afCoverOffset);
protected:
    void ReserveCoverSegment(CombatCoverLocation* apCoverLocation, unsigned int auiSegment, float afWidth) throw();
public:
    CombatCoverEdge CoverEdge;
    BSTArray<CombatCoverSegment> SegmentArray;
};

// src: PC_PDB_2019 0x141004320
CombatCoverLocation* CombatCoverReservation::ReserveCover(const CombatCoverEdgeSegment& arCoverEdgeSegment,
                                                          const CombatCoverSearch* apCoverSearch, float afCoverOffset)
{
    const CombatCoverSearchData& searchData = apCoverSearch->SearchData;
    float fWidth;
    if (arCoverEdgeSegment.IsFlagSet(2))
        fWidth = arCoverEdgeSegment.fStart[1] - arCoverEdgeSegment.fStart[0];
    else
        fWidth = searchData.fActorRadius * 2.0f;
    float fReservationWidth = CombatCoverUtilities::CalculateReservationWidth(fWidth);
    CombatCoverLocation* pCoverLocation = 0;
    if (SegmentArray.size == 0)
        SegmentArray.Add(CombatCoverSegment(-DAT_1437201b0, CoverEdge.fLength + DAT_1437201b0));
    for (unsigned int i = 0; i < SegmentArray.size; ++i) {
        CombatCoverSegment& segment = SegmentArray[i];
        if (!segment.pCoverLocation) {
            float fHalfWidth = fReservationWidth * 0.5f - fReservationEpsilon;
            if (afCoverOffset - fHalfWidth >= segment.fStart && !(fHalfWidth + afCoverOffset > segment.fEnd)) {
                pCoverLocation = new CombatCoverLocation(CoverEdge, arCoverEdgeSegment, searchData, afCoverOffset);
                ReserveCoverSegment(pCoverLocation, i, fReservationWidth);
                break;
            }
        }
    }
    return pCoverLocation;
}
}   // namespace f4m_141004320

// @f4 0x1410044d0
// CombatCoverReservation::UnreserveCover   combatcovermap.cpp:277
namespace f4m_1410044e0 {
// src: PC_PDB_2019 0x1410044e0

struct BSNavmeshInfo;
class CombatCoverLocation;

struct BSNavmeshTriHandle {
	BSNavmeshInfo* pNavMeshInfo;
	unsigned short usTriangle;
};

struct BSNavmeshEdgeHandle : public BSNavmeshTriHandle {
	int iEdgeIndex;
};

struct CombatCoverEdge {
	BSNavmeshEdgeHandle hEdge;
	NiPoint3 VertexArray[2];
	NiPoint3 Normal;
	NiPoint3 EdgeVector;
	float fLength;
	unsigned int uiCoverKey;
	unsigned short usCoverEdgeIndexArray[2];
};

struct CombatCoverSegment {
	CombatCoverLocation* pCoverLocation;
	float fStart;
	float fEnd;
};

// BSTArray<CombatCoverSegment, BSTArrayHeapAllocator>
struct CombatCoverSegmentArray : public BSTArrayHeapAllocator, public BSTArrayBase {
	CombatCoverSegment& operator[](uint32_t aIndex) { return static_cast<CombatCoverSegment*>(data)[aIndex]; }

	void RemoveAt(uint32_t aIndex)
	{
		if (size == 1) {
			if (data)
				size = 0;
		} else {
			MoveItems(data, aIndex, aIndex + 1, size - aIndex - 1, sizeof(CombatCoverSegment));
			--size;
		}
	}
};

class CombatCoverReservation {
public:
	bool UnreserveCover(CombatCoverLocation* apCoverLocation);

	CombatCoverEdge CoverEdge;
	CombatCoverSegmentArray SegmentArray;
};

bool CombatCoverReservation::UnreserveCover(CombatCoverLocation* apCoverLocation)
{
	for (uint32_t index = 0; index < SegmentArray.size; ++index) {
		if (SegmentArray[index].pCoverLocation == apCoverLocation) {
			bool prevFree = index != 0 && SegmentArray[index - 1].pCoverLocation == 0;
			bool nextFree = index < SegmentArray.size - 1 && SegmentArray[index + 1].pCoverLocation == 0;

			float fStart = prevFree ? SegmentArray[index - 1].fStart : SegmentArray[index].fStart;
			float fEnd = nextFree ? SegmentArray[index + 1].fEnd : SegmentArray[index].fEnd;

			CombatCoverSegment& segment = SegmentArray[index];
			segment.fStart = fStart;
			segment.fEnd = fEnd;
			segment.pCoverLocation = 0;

			if (nextFree)
				SegmentArray.RemoveAt(index + 1);
			if (prevFree)
				SegmentArray.RemoveAt(index - 1);
			break;
		}
	}

	return SegmentArray.size == 1 && SegmentArray[0].pCoverLocation == 0;
}
}   // namespace f4m_1410044e0

// @f4 0x141004830
// CombatCoverReservation::FindUnreservedSegment   combatcovermap.cpp:470
namespace f4m_141004840 {
// addr: 0x141004840
// src: PC_PDB_2019 0x141004840
// src: public symbol name, PC_PDB_2019 0x141004840

template <class T>
struct SegArray_141004840 {
    T* pData;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;
    uint32_t size() const { return uiSize; }
    T* data() const { return pData; }
};

struct CombatCoverLocation_141004840;

struct CombatCoverSegment_141004840 {
    CombatCoverLocation_141004840* pCoverLocation;
    float fStart;
    float fEnd;
};

struct CombatCoverEdge_141004840 {
    uint8_t pad00[72];
    float fMaxOffset;
    uint8_t pad4C[12];
};

class CombatCoverReservation_141004840 {
    CombatCoverEdge_141004840 CoverEdge;
    SegArray_141004840<CombatCoverSegment_141004840> SegmentArray;

public:
    // CombatCoverReservation::FindUnreservedSegment
    void CombatCoverReservation_FindUnreservedSegment(float afOffset, CombatCoverSegment_141004840& arSegment) const;
};

void CombatCoverReservation_141004840::CombatCoverReservation_FindUnreservedSegment(float afOffset, CombatCoverSegment_141004840& arSegment) const
{
    uint32_t count = SegmentArray.size();
    int before = count - 1;
    uint32_t after = 0;

    if (!(afOffset > 0.0f)) {
        before = -1;
    } else if (afOffset >= CoverEdge.fMaxOffset) {
        after = count;
    } else {
        int found = -1;
        if (count != 0) {
            const CombatCoverSegment_141004840* segment = SegmentArray.data();
            while (true) {
                if (afOffset >= segment->fStart && !(afOffset > segment->fEnd)) {
                    found = after;
                    break;
                }
                ++after;
                ++segment;
                if (after >= count)
                    break;
            }
        }
        before = found - 1;
        after = found + 1;
    }

    __int64 i = before;
    if (before >= 0) {
        const CombatCoverSegment_141004840* seg1 = SegmentArray.data() + i;
        for (;;) {
            if (seg1->pCoverLocation == nullptr) {
                --seg1;
                if (--i >= 0)
                    continue;
            } else {
                arSegment.fStart = seg1->fEnd;
            }
            break;
        }
    }
    uint32_t total = SegmentArray.size();
    uint64_t j = after;
    if ((uint32_t)j < total) {
        const CombatCoverSegment_141004840* seg2 = SegmentArray.data() + j;
        for (;;) {
            if (seg2->pCoverLocation == nullptr) {
                ++seg2;
                if (++after < total)
                    continue;
            } else {
                arSegment.fEnd = seg2->fStart;
            }
            break;
        }
    }
}
}   // namespace f4m_141004840

// @f4 0x1410048f0
// CombatCoverReservation::ValidateCoverEdge   combatcovermap.cpp:515
namespace f4m_141004900 {
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }
    float x;
    float y;
    float z;
};

class CombatCoverEdge {
public:
    CombatCoverEdge& operator=(const CombatCoverEdge& rhs)
    {
        pLocation = rhs.pLocation;
        usFlags = rhs.usFlags;
        uiNavmeshIndex = rhs.uiNavmeshIndex;
        kLeftPoint = rhs.kLeftPoint;
        kRightPoint = rhs.kRightPoint;
        kLeftNormal = rhs.kLeftNormal;
        kRightNormal = rhs.kRightNormal;
        fHeight = rhs.fHeight;
        fWidth = rhs.fWidth;
        usLeftType = rhs.usLeftType;
        usRightType = rhs.usRightType;
        return *this;
    }

    void* pLocation;
    uint16_t usFlags;
    __declspec(align(8)) uint32_t uiNavmeshIndex;
    __declspec(align(8)) NiPoint3 kLeftPoint;
    NiPoint3 kRightPoint;
    NiPoint3 kLeftNormal;
    NiPoint3 kRightNormal;
    float fHeight;
    float fWidth;
    uint16_t usLeftType;
    uint16_t usRightType;
};

class CombatCoverObject {
public:
    void* vtable;
    uint64_t uiRefCount;
    CombatCoverEdge kCoverEdge;
    uint32_t pad5c;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint32_t unka8;
    uint32_t uiFlags;
};

struct CombatCoverSegment {
    CombatCoverObject* pCoverObject;
    uint64_t uiData;
};

class CombatCoverUtilities {
public:
    static bool CheckCoverEdge(const CombatCoverEdge& arEdge);
    static bool FixCoverEdge(CombatCoverEdge& arEdge);
};

class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apPtr) : pPtr(apPtr) {}
    T& operator*() const { return *pPtr; }
    BSTArrayIterator& operator++()
    {
        ++pPtr;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& rhs) const { return pPtr != rhs.pPtr; }
    T* pPtr;
};

template <class T>
class SegmentArray {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = 0;
        if (uiSize) {
            first = pData;
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (!uiSize) {
            last = 0;
        } else {
            last = pData + uiSize;
        }
        return BSTArrayIterator<T>(last);
    }

    T* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
};

class CombatCoverReservation {
public:
    bool ValidateCoverEdge();

    CombatCoverEdge CoverEdge;
    SegmentArray<CombatCoverSegment> SegmentArray;
};

// src: PC_PDB_2019 0x141004900
bool CombatCoverReservation::ValidateCoverEdge()
{
    if (CombatCoverUtilities::CheckCoverEdge(CoverEdge)) {
        return false;
    }
    if (CombatCoverUtilities::FixCoverEdge(CoverEdge)) {
        for (CombatCoverSegment& segment : SegmentArray) {
            if (segment.pCoverObject) {
                segment.pCoverObject->kCoverEdge = CoverEdge;
            }
        }
        return true;
    }
    for (CombatCoverSegment& segment : SegmentArray) {
        if (segment.pCoverObject) {
            segment.pCoverObject->uiFlags |= 0x8000;
        }
    }
    return false;
}
}   // namespace f4m_141004900

// @f4 0x141004c10
// CombatCoverReservation::CheckOffset   combatcovermap.cpp:387
namespace f4m_141004c20 {
// Slack taken off each side of the span before it is compared with an entry.
const float kTolerance = 0.0001f;

struct RangeEntry
{
    void* owner;
    float minimum;
    float maximum;

    bool Fits(float center, float width) const
    {
        float halfWidth = width * 0.5f - kTolerance;
        return center - halfWidth >= minimum && !(halfWidth + center > maximum);
    }
};

struct RangeSet
{
    uint8_t unk00[0x58];
    RangeEntry* entries;
    uint64_t unk60;
    uint32_t count;

    bool CombatCoverReservation_CheckOffset(float center, float width);
};

// Returns true when the span around center fits inside one unowned entry; an empty set accepts anything.
bool RangeSet::CombatCoverReservation_CheckOffset(float center, float width)
{
    uint32_t count = this->count;
    bool result = (count == 0);
    for (uint32_t i = 0; i < count; ++i) {
        RangeEntry& entry = entries[i];
        if (entry.owner == 0 && entry.Fits(center, width))
            return true;
    }
    return result;
}
}   // namespace f4m_141004c20

// @f4 0x141004e50
// CombatCoverMap::CombatCoverMap   combatcovermap.cpp:628
namespace f4m_141004e60 {
class CombatCoverReservation;
class CombatCoverMap;
extern "C" CombatCoverMap* DAT_145ad73f0;

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Policy> struct BSTSDMTraits { typedef Policy Storage; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Storage {};
template <class T> class BSTSingletonSDM
    : BSTSingletonSDMBase<BSTSDMTraits<T, BSTSingletonSDMOpStaticBuffer<T>>> {
protected:
    BSTSingletonSDM() { Instance() = static_cast<T*>(this); }

private:
    static T*& Instance();
};

template <> inline CombatCoverMap*& BSTSingletonSDM<CombatCoverMap>::Instance()
{
    return DAT_145ad73f0;
}

class BSReadWriteLock {
    uint32_t writerThread;
    volatile uint32_t lockState;

public:
    BSReadWriteLock();
};

template <class Key, class Value> struct BSTScatterTableEntry;
template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value> class BSTScatterTableKernel
    : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
    typedef BSTScatterTableEntry<Key, Value> Entry;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const Entry* terminator;

protected:
    explicit BSTScatterTableKernel(const Entry* endEntry)
        : uiSize(0), uiFree(0), uiLastFree(0), terminator(endEntry) {}
};

template <class Key, class Value> class BSTDefaultScatterTable : BSTScatterTableKernel<Key, Value> {
    typedef BSTScatterTableEntry<Key, Value> Entry;
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;

protected:
    explicit BSTDefaultScatterTable(const Entry* endEntry)
        : BSTScatterTableKernel<Key, Value>(endEntry), entries(nullptr) {}
};

template <class Key, class Value> struct BSTHashMapTraits {};
template <class Key, class Value> class BSTHashMap
    : BSTHashMapTraits<Key, Value>, BSTDefaultScatterTable<Key, Value> {
public:
    explicit BSTHashMap(const BSTScatterTableEntry<Key, Value>* terminator)
        : BSTDefaultScatterTable<Key, Value>(terminator) {}
};

class CombatCoverMap : public BSTSingletonSDM<CombatCoverMap> {
    BSTHashMap<uint32_t, CombatCoverReservation*> reservations;
    BSReadWriteLock lock;

public:
    CombatCoverMap();
};

extern "C" const BSTScatterTableEntry<uint32_t, CombatCoverReservation*> DAT_1437b50a0;

// src: PC_PDB_2019 0x141004e60
CombatCoverMap::CombatCoverMap()
    : reservations(&DAT_1437b50a0), lock(BSReadWriteLock())
{
    static_assert(offsetof(CombatCoverMap, lock) == 0x38, "cover map lock layout");
}
}   // namespace f4m_141004e60

// @f4 0x141004ea0
// CombatCoverMap::~CombatCoverMap   combatcovermap.cpp:633
namespace f4m_141004eb0 {
// src: reasoned layout from this function: the owner (the list at +0x10)
struct ClearedListOwner {
    uint8_t unk00[0x10];
    uint8_t list[8];   // 10
};

void BSTScatterTableBase_KillTable(void* list, void** removed, void* extra);   // takes from the list
void BSTScatterTableBase_dtor(void* list);                                // then finishes it
extern void* DAT_145ad73f0;                                     // cleared afterwards

// src: the function's name is not known. Runs BSTScatterTableBase_KillTable (into a local) and BSTScatterTableBase_dtor on the +0x10 list, then clears
// DAT_145ad73f0.
void CombatCoverMap_dtor(ClearedListOwner* owner)
{
    void* list = owner->list;
    void* removed;
    BSTScatterTableBase_KillTable(list, &removed, 0);
    BSTScatterTableBase_dtor(list);
    DAT_145ad73f0 = 0;
}
}   // namespace f4m_141004eb0

// @f4 0x141005920
// CalculateCoverDirection   combatcovermap.cpp:109
namespace f4m_141005930 {
// A 3D point.  src: modding community (NiPoint3)
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    float Dot(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }
};

// A moving body: where it started, two working vectors and the direction it travels in.
struct MovingBody
{
    void* vtable;
    void* owner;
    void* data;
    NiPoint3 origin;
    NiPoint3 velocity;
    NiPoint3 extent;
    NiPoint3 direction;

    uint32_t CalculateCoverDirection_f(const MovingBody* other, float t) const;
};

// Returns 1 when other's direction point lies ahead of (or level with) this body at time t, measured along its direction. (0 otherwise)
uint32_t MovingBody::CalculateCoverDirection_f(const MovingBody* other, float t) const
{
    NiPoint3 position = direction * t + origin;
    return direction.Dot(other->direction - position) >= 0.0f;
}
}   // namespace f4m_141005930

// @f4 0x1410059b0
// AddCoverOffset   combatcovermap.cpp:122
namespace f4m_1410059c0 {
extern void* DAT_142d19240;

extern void CombatCoverUtilities_SetCoverOffsetData(float*, uint32_t, uint8_t);
extern uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

struct Functor_1410059c0 {
    void* vftable;
    void* allocator;
};

struct Obj_1410059c0 {
    uint32_t m_o0;
    uint32_t m_o4;
    void* m_o8;
    uint8_t m_o10[0x78];
    uint8_t m_o88[1];
};

void AddCoverOffset_f(Obj_1410059c0* self, float arg2, uint32_t arg3, uint8_t arg4) {
    CombatCoverUtilities_SetCoverOffsetData(&arg2, arg3, arg4);
    Functor_1410059c0 functor;
    functor.vftable = &DAT_142d19240;
    functor.allocator = self;
    uint32_t idx = BSTArrayBase_AddUninitialized(self->m_o88, &functor, self->m_o0 & 0x7FFFFFFF, 4);
    if (idx != 0xFFFFFFFF) {
        float* base = (self->m_o0 & 0x80000000) ? (float*)&self->m_o8 : (float*)self->m_o8;
        float* elem = base + idx;
        if (elem) {
            *elem = arg2;
        }
    }
}
}   // namespace f4m_1410059c0

// @f4 0x141005a50
// <lambda_df0216350be4d0711d55cf07fdf07c1b>::operator()   combatcovermap.cpp:525
namespace f4m_141005a60 {
struct CombatCoverSegment;

__int64 __fastcall lambda_df021635_op_call(CombatCoverSegment *arCoverSegment, __int64 *a2)
{
    __int64 v2 = *a2;
    if (*a2 != 0)
    {
        __int64 pCoverLocation = *(__int64 *)arCoverSegment;
        *(__int64 *)(v2 + 0x10) = *(__int64 *)pCoverLocation;
        *(uint16_t *)(v2 + 0x18) = *(uint16_t *)(pCoverLocation + 8);
        *(uint32_t *)(v2 + 0x20) = *(uint32_t *)(pCoverLocation + 0x10);
        *(uint32_t *)(v2 + 0x28) = *(uint32_t *)(pCoverLocation + 0x18);
        *(uint32_t *)(v2 + 0x2C) = *(uint32_t *)(pCoverLocation + 0x1C);
        *(uint32_t *)(v2 + 0x30) = *(uint32_t *)(pCoverLocation + 0x20);
        *(uint32_t *)(v2 + 0x34) = *(uint32_t *)(pCoverLocation + 0x24);
        *(uint32_t *)(v2 + 0x38) = *(uint32_t *)(pCoverLocation + 0x28);
        *(uint32_t *)(v2 + 0x3C) = *(uint32_t *)(pCoverLocation + 0x2C);
        *(uint32_t *)(v2 + 0x40) = *(uint32_t *)(pCoverLocation + 0x30);
        *(uint32_t *)(v2 + 0x44) = *(uint32_t *)(pCoverLocation + 0x34);
        *(uint32_t *)(v2 + 0x48) = *(uint32_t *)(pCoverLocation + 0x38);
        *(uint32_t *)(v2 + 0x4C) = *(uint32_t *)(pCoverLocation + 0x3C);
        *(uint32_t *)(v2 + 0x50) = *(uint32_t *)(pCoverLocation + 0x40);
        *(uint32_t *)(v2 + 0x54) = *(uint32_t *)(pCoverLocation + 0x44);
        *(uint32_t *)(v2 + 0x58) = *(uint32_t *)(pCoverLocation + 0x48);
        *(uint32_t *)(v2 + 0x5C) = *(uint32_t *)(pCoverLocation + 0x4C);
        *(uint16_t *)(v2 + 0x60) = *(uint16_t *)(pCoverLocation + 0x50);
        *(uint16_t *)(v2 + 0x62) = *(uint16_t *)(pCoverLocation + 0x52);
    }
    return 1;
}
}   // namespace f4m_141005a60

// @f4 0x141005b00
// <lambda_37417139bdfcaddd88531e0f31ab72ef>::operator()   combatcovermap.cpp:529
namespace f4m_141005b10 {
struct TargetStruct
{
    uint8_t unk00[0xac];
    uint32_t flags;
};

extern "C" int32_t lambda_37417139_op_call(void* rcx, TargetStruct** rdx)
{
    TargetStruct* obj = rdx[0];

    if (obj != nullptr)
    {
        obj->flags |= 0x8000;
    }

    return 1;
}
}   // namespace f4m_141005b10

// @f4 0x141005b20
// <lambda_37417139bdfcaddd88531e0f31ab72ef>::<helper_func_cdecl>   combatcovermap.cpp:529
namespace f4m_141005b30 {
struct FUN_141005b30_Struct {
    uint8_t unk00[0xac];
    uint32_t flags;
};

extern "C" int lambda_37417139(FUN_141005b30_Struct* self)
{
    FUN_141005b30_Struct* target = *reinterpret_cast<FUN_141005b30_Struct**>(self);
    if (target != nullptr) {
        target->flags |= 0x8000;
    }
    return 1;
}
}   // namespace f4m_141005b30

// @f4 0x141005b60
// <lambda_96b28801a8ae1131999758b391689ed3>::operator()   combatcovermap.cpp:758
namespace f4m_141005b70 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0;
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20;
};

struct Object4
{
    uint8_t pad0[0x4c];
    uint32_t m4c;
};

extern "C" void BSCRC32_GenerateCRC(void*, int, int);
extern "C" unsigned char BSTScatterTableKernel_SetAt(Object3*, void*, uint32_t, void*, void*, void*);
extern "C" void BSTScatterTableBase_Rehash(Object3*);

int lambda_96b28801_op_call(Object* apArg1, Object4* apArg2)
{
    uint32_t key = apArg2->m4c;
    uint32_t hash;
    char prev;
    Object3* table = (Object3*)((uint8_t*)apArg1->m0 + 0x10);

    BSCRC32_GenerateCRC(&hash, key, 0);
    uint32_t hashValue = hash;

    if (BSTScatterTableKernel_SetAt(table, table->m20, hashValue, &key, &apArg2, &prev) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash(table);
        } while (BSTScatterTableKernel_SetAt(table, table->m20, hashValue, &key, &apArg2, &prev) == 0);
    }

    return 1;
}
}   // namespace f4m_141005b70

// @f4 0x141005c10
// <lambda_c41c8535e8b2a7cb7fed3ac2cc47ce17>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141005c20 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c41c8535_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141005c20

// @f4 0x141005d20
// <lambda_56edf268d1d524f04d76854b651feabb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141005d30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_56edf268_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141005d30

// @f4 0x141005d40
// <lambda_56edf268d1d524f04d76854b651feabb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141005d50 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_56edf268(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141005d50

// @f4 0x1410060a0
// BSTArray<CombatCoverReservation *,BSScrapArrayAllocator>::ForEach<<lambda_96b28801a8ae1131999758b391689ed3> >   bstarray.h:700
namespace f4m_1410060b0 {
class Item;

class ItemVisitor
{
public:
    uint32_t lambda_96b28801_op_call(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->lambda_96b28801_op_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1410060b0

// @f4 0x141006110
// BSTArray<CombatCoverSegment,BSTArrayHeapAllocator>::ForEach<<lambda_df0216350be4d0711d55cf07fdf07c1b> >   bstarray.h:700
namespace f4m_141006120 {
struct CombatCoverSegment
{
    void* pInner;
    uint64_t unknown08;
};

struct InnerRecord
{
    uint64_t f0;
    uint16_t f8;
    uint8_t pad[6];
    uint32_t f10[16];
    uint16_t f50;
    uint16_t f52;
};

struct InnerData
{
    uint8_t pad[0x10];
    InnerRecord rec;
};

struct MorphFunctor
{
    const InnerRecord* pSrc;
};

static int lambda_df021635_op_call(const void* functor, CombatCoverSegment* segment, ...)
{
    InnerData* dst = (InnerData*)segment->pInner;
    if (!dst)
        return 1;
    dst->rec = ((const MorphFunctor*)functor)->pSrc[0];
    return 1;
}

struct CoverArray
{
    CombatCoverSegment* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

int BSTArray_ForEach_2(CoverArray* arr, const void* functor)
{
    CombatCoverSegment* end = nullptr;
    CombatCoverSegment* current = nullptr;
    if (arr->size)
        current = arr->data;
    if (arr->size)
        end = arr->data + arr->size;
    int result = 1;
    for (; current != end; ++current)
    {
        result = lambda_df021635_op_call(functor, current);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141006120

// @f4 0x1410068d0
// BSScrapArray<CombatCoverReservation *>::~BSScrapArray<CombatCoverReservation *>
namespace f4m_1410068e0 {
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
}   // namespace f4m_1410068e0

// @f4 0x141007660
// CombatCoverLocation::QActor   combatcoverutilities.h:494
namespace f4m_141007670 {
// CombatCoverLocation_QActor: returns the 32-bit handle at +0xA4 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_141007670 {
    Handle_141007670(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_141007670 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint32_t unkA0;  // A0
    uint32_t handle;  // A4

    Handle_141007670 CombatCoverLocation_QActor();
};

Handle_141007670 Object_141007670::CombatCoverLocation_QActor()
{
    return Handle_141007670(handle);
}
}   // namespace f4m_141007670

// @f4 0x141007670
// CombatCoverSearchData::QActorWidth   combatcoverutilities.h:266
namespace f4m_141007680 {
// An object holding a float value at +0x18.
struct ScaledValueObject_141007680
{
	void* unk00;
	void* unk08;
	void* unk10;
	float m_value;  // 18

	float CombatCoverSearchData_QActorWidth() const;
};

// Returns twice the value at +0x18.
float ScaledValueObject_141007680::CombatCoverSearchData_QActorWidth() const
{
	return m_value * 2.0f;
}
}   // namespace f4m_141007680

// @f4 0x1410076a0
// CombatCoverLocation::QCoverKey   combatcoverutilities.h:501
namespace f4m_1410076b0 {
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
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
};
int CombatCoverLocation_QCoverKey(const UnknownRecord* record)
{
    return record->unk5c;
}
}   // namespace f4m_1410076b0

// @f4 0x141007750
// CombatCoverData::QLeftEdgeOpen   combatcoverutilities.h:114
namespace f4m_141007760 {
// CombatCoverData_QLeftEdgeOpen: low bit of the signed word at 0x6.
// src: reasoned â€” movsx of a signed short field (Q4).
int CombatCoverData_QLeftEdgeOpen(void* self) {
    return (*(short*)((char*)self + 6)) & 1;
}
}   // namespace f4m_141007760

// @f4 0x141007770
// CombatCoverEdgeSegment::QLength   combatcoverutilities.h:216
namespace f4m_141007780 {
// An object holding a float interval at +0x8 (start) and +0xC (end).
struct FloatInterval
{
	void* unk00;
	float m_start;  // 08
	float m_end;    // 0C

	float CombatCoverEdgeSegment_QLength() const;
};

// Returns the length of the interval, end minus start.
float FloatInterval::CombatCoverEdgeSegment_QLength() const
{
	return m_end - m_start;
}
}   // namespace f4m_141007780

// @f4 0x141007780
// CombatCoverData::QNarrowCover   combatcoverutilities.h:122
namespace f4m_141007790 {
// An object with a signed 16-bit flag word at +0x6 (its earlier fields are not known here).
struct ShortFlagObject_141007790
{
	int unk00;
	short unk04;
	short m_flags;  // 06

	unsigned int CombatCoverData_QNarrowCover() const;
};

// Bit 2 of the flag word, as 0 or 1.
unsigned int ShortFlagObject_141007790::CombatCoverData_QNarrowCover() const
{
	return (m_flags & 4u) >> 2;
}
}   // namespace f4m_141007790

// @f4 0x141007790
// CombatCoverEdgeSegment::QOffset   combatcoverutilities.h:213
namespace f4m_1410077a0 {
struct Self1410077a0 {
    void* f00;
    float value;
};

// src: reasoned — indexed float array read
float CombatCoverEdgeSegment_QOffset(Self1410077a0* self, unsigned int index)
{
    return (&self->value)[index];
}
}   // namespace f4m_1410077a0

// @f4 0x1410077a0
// CombatCoverData::QRightEdgeOpen   combatcoverutilities.h:115
namespace f4m_1410077b0 {
struct Record_1410077b0
{
    unsigned int field00;
    unsigned short field04;
    short flags;
};

// src: reasoned - extracts bit one from the signed 16-bit flag field.
int GetShortSecondFlag(const Record_1410077b0* record)
{
    return (static_cast<unsigned int>(record->flags) & 2u) >> 1;
}
}   // namespace f4m_1410077b0

// @f4 0x142ab7c00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab7c10 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab7c10

// @f4 0x142ab7cc0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab7cd0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab7cd0

// @f4 0x142ab7d40
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab7d50 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad73e4;
extern float DAT_145ad73e8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad73e4 = fBS2HkScaleSC_f;
	DAT_145ad73e8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab7d50

// @f4 0x142ab7d70
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab7d80 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad73d4;
extern float DAT_145ad73d8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad73d4 = fHk2BSScaleSC;
	DAT_145ad73d8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab7d80

// @f4 0x142be9fd0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be9fe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be9fe0
