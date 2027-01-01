#include "f4_common.h"
#include <new>
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <locale>

// @f4 0x142555610
// BSPathingSearchRayCast::BSPathingSearchRayCast   bspathingsearchraycast.cpp:53
namespace f4m_142555620 {
extern const float BSPrecisionTimer_fFrequencyMS;

class BSPathingLocation
{
public:
    BSPathingLocation();
    char pad00[0x30];
};

class BSPrecisionTimer
{
public:
    BSPrecisionTimer()
        : iStart(0)
        , iLimit(0)
    {
    }

    static long long GetTimer();
    long long iStart;
    long long iLimit;
};

class BSPathingSearchRayCast
{
public:
    BSPathingSearchRayCast(float afUpdateTime);
    virtual ~BSPathingSearchRayCast();

    BSPathingLocation StartLocation;
    BSPathingLocation GoalLocation;
    void* spRequest;
    char pad70[0x90 - 0x70];
    int iStackSize;
    int pad94;
    void* pHavokWorld;
    void* pPickData;
    BSPrecisionTimer UpdateTimer;
    float fMaxDrop;
    float fMaxStep;
    float fMaxJump;
};

// src: PC_PDB_2019 0x142555620
BSPathingSearchRayCast::BSPathingSearchRayCast(float afUpdateTime)
    : spRequest(0)
    , iStackSize(0)
    , pHavokWorld(0)
    , pPickData(0)
    , UpdateTimer()
    , fMaxDrop(256.0f)
    , fMaxStep(32.0f)
    , fMaxJump(0.0f)
{
    if (afUpdateTime >= 3.402823466e+38f)
    {
        return;
    }
    UpdateTimer.iStart = BSPrecisionTimer::GetTimer();
    UpdateTimer.iLimit = (long long)(BSPrecisionTimer_fFrequencyMS * afUpdateTime);
}
}   // namespace f4m_142555620

// @f4 0x1425556c0
// BSPathingSearchRayCast::~BSPathingSearchRayCast   bspathingsearchraycast.cpp:61
namespace f4m_1425556d0 {
uint64_t BSPathingLocation_dtor(uint64_t);
class DispatchInterface1425556d0_2a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_143036138[];

uint64_t BSPathingSearchRayCast_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_143036138);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    if (value2 == 0) {
        const uint64_t callResult1 = BSPathingLocation_dtor(arg1 + 0x38);
        return BSPathingLocation_dtor(arg1 + 0x8);
    }
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        const uint64_t callResult1 = BSPathingLocation_dtor(arg1 + 0x38);
        return BSPathingLocation_dtor(arg1 + 0x8);
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1425556d0_2a*>(value2)->Invoke(1);
    BSPathingLocation_dtor(arg1 + 0x38);
    return BSPathingLocation_dtor(arg1 + 0x8);
}
}   // namespace f4m_1425556d0

// @f4 0x142555fa0
// BSPathingSearchRayCast::InitRayCasts   bspathingsearchraycast.cpp:218
namespace f4m_142555fb0 {
typedef void* (*ResolveInstanceMethod)(void* source);

extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void* MemoryManager_Allocate(void* allocator, size_t size, unsigned int alignment, bool aligned);
unsigned char* bhkPickData_ctor(void* storage);
void** BSPathingLocation_GetCell(void* component);

// src: REASONED resolves the source instance and initializes its companion configuration.
bool InitializeCompanionConfiguration(unsigned char* owner) {
    unsigned char* component = *reinterpret_cast<unsigned char**>(owner + 0x68);
    void* source = *BSPathingLocation_GetCell(component + 0x10);
    auto methods = *static_cast<ResolveInstanceMethod**>(source);
    void* instance = methods[7](source);
    *reinterpret_cast<void**>(owner + 0x98) = instance;
    if (!instance) {
        return false;
    }
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* storage = MemoryManager_Allocate(DAT_1438cc980, 0xE0, 16, true);
    unsigned char* configuration = storage ? bhkPickData_ctor(storage) : nullptr;
    *reinterpret_cast<unsigned char**>(owner + 0xA0) = configuration;
    *reinterpret_cast<uint32_t*>(configuration + 0x0C) = 0x6002A;
    return true;
}
}   // namespace f4m_142555fb0

// @f4 0x142556030
// BSPathingSearchRayCast::CleanUpRayCasts   bspathingsearchraycast.cpp:241
namespace f4m_142556040 {
extern "C" void bhkPickData_dtor(void* ptr);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_142556040 {
    uint8_t unk00[0xa0];
    void* unk_a0;
};

extern "C" void BSPathingSearchRayCast_CleanUpRayCasts(Cls_142556040* self)
{
    void* ptr = self->unk_a0;
    if (ptr == nullptr) {
        return;
    }
    bhkPickData_dtor(ptr);
    void* p = self->unk_a0;
    if (p != nullptr) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, true);
    }
    self->unk_a0 = nullptr;
}
}   // namespace f4m_142556040

// @f4 0x142556690
// BSPathingSearchRayCast::RayCast   bspathingsearchraycast.cpp:296
namespace f4m_1425566a0 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}

    NiPoint3 operator+(const NiPoint3& rhs) const
    {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const
    {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3 operator*(float scale) const
    {
        return NiPoint3(x * scale, y * scale, z * scale);
    }
};

extern const hkQuadFloat32 hkMath_hkSse_floatTwo; // Packed 2.0f for reciprocal refinement.
extern const hkSimdFloat32 DAT_143828480; // Unit maximum fraction.
extern const NiPoint3 NiPoint3_UNIT_Z; // Up axis.
extern float fBS2HkScaleSC_f;         // Game units to Havok units.

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;

    void setEndPoints(const hkVector4f& start, const hkVector4f& end,
                      const hkSimdFloat32& maxFraction)
    {
        hkVector4f displacement;
        displacement.setSub(end, start);
        setDirection(displacement, maxFraction);
        m_origin = start;
    }

private:
    void setDirection(const hkVector4f& displacement, const hkSimdFloat32& maxFraction)
    {
        hkVector4f direction;
        direction.setXYZ_W(displacement, maxFraction);
        hkVector4f zero;
        zero.setZero();
        direction.zeroIfTrue(zero.equal(direction));
        hkVector4f inverse;
        SetSaturatedReciprocal(inverse.m_quad, direction);
        m_direction = direction;
        inverse.setInt24W(zero.lessEqual(direction).getMask<hkVector4ComparisonMask::MASK_XYZ>());
        m_invDirection = inverse;
    }

    static hkQuadFloat32 RefineReciprocal(const hkQuadFloat32& direction)
    {
        const hkQuadFloat32 estimate = _mm_rcp_ps(direction);
        const hkQuadFloat32 product = _mm_mul_ps(direction, estimate);
        const hkQuadFloat32 two = hkMath_hkSse_floatTwo;
        const hkQuadFloat32 correction = _mm_sub_ps(two, product);
        return _mm_mul_ps(estimate, correction);
    }

    template <hkMathAccuracyMode Accuracy>
    static void SetReciprocal(hkQuadFloat32& result, hkVector4fParameter direction)
    {
        switch (Accuracy) {
        case HK_ACC_23_BIT:
            result = RefineReciprocal(direction.m_quad);
            break;
        case HK_ACC_12_BIT:
            result = _mm_rcp_ps(direction.m_quad);
            break;
        default:
            result = _mm_div_ps(_mm_set1_ps(1.0f), direction.m_quad);
            break;
        }
    }

    static void SetSaturatedReciprocal(hkQuadFloat32& result, hkVector4fParameter direction)
    {
        const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(direction.m_quad, _mm_setzero_ps());
        hkQuadFloat32 reciprocal;
        SetReciprocal<HK_ACC_23_BIT>(reciprocal, direction);
        hkQuadFloat32 saturated = _mm_set_ps1(3.40282e+38f);
        const __m128i signs = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(direction.m_quad), 31), 31);
        saturated = _mm_xor_ps(saturated, _mm_castsi128_ps(signs));
        result = _mm_or_ps(_mm_and_ps(equalsZero, saturated), _mm_andnot_ps(equalsZero, reciprocal));
    }
};

class bhkPickData {
public:
    void Reset();
    float GetHitFraction() const;

    void SetStartEnd(const NiPoint3& start, const NiPoint3& end)
    {
        hkVector4f havokEnd;
        ToHavokPoint(end, havokEnd);
        hkVector4f havokStart;
        ToHavokPoint(start, havokStart);
        SetStartEnd(havokStart, havokEnd);
    }

    void SetStartEnd(const hkVector4f& start, const hkVector4f& end)
    {
        m_ray.setEndPoints(start, end, DAT_143828480);
    }

private:
    static void ToHavokPoint(const NiPoint3& point, hkVector4f& result)
    {
        result(0) = point.x * fBS2HkScaleSC_f;
        result(1) = point.y * fBS2HkScaleSC_f;
        result(2) = point.z * fBS2HkScaleSC_f;
        result(3) = 0.0f;
    }

    unsigned char queryFilter[0x20];
    hkcdRay m_ray;
};

class bhkWorld {
public:
    bool PickObject(bhkPickData& pickData);
};

class BSPathingSearchRayCast {
public:
    bool RayCast(const NiPoint3& start, const NiPoint3& end, NiPoint3& hitPoint,
                 float heightOffset);

private:
    unsigned char searchState[0x98];
    bhkWorld* world;
    bhkPickData* pickData;
    int64_t startTime;
    int64_t timeout;
    float maxDropDistance;
};

// src: PC_PDB_2019 0x1425566a0
bool BSPathingSearchRayCast::RayCast(const NiPoint3& start, const NiPoint3& end,
                                   NiPoint3& hitPoint, float heightOffset)
{
    const NiPoint3 offset = NiPoint3_UNIT_Z * heightOffset;
    const NiPoint3 raisedStart = offset + start;
    const NiPoint3 raisedEnd = offset + end;

    pickData->Reset();
    bool found = false;
    pickData->SetStartEnd(raisedStart, raisedEnd);
    if (!world->PickObject(*pickData)) {
        const NiPoint3 lowerEnd = raisedEnd - NiPoint3_UNIT_Z * (heightOffset + maxDropDistance);
        pickData->Reset();
        pickData->SetStartEnd(raisedEnd, lowerEnd);
        if (world->PickObject(*pickData)) {
            hitPoint = raisedEnd + (lowerEnd - raisedEnd) * pickData->GetHitFraction();
            found = true;
        }
    }
    pickData->Reset();
    return found;
}
}   // namespace f4m_1425566a0

// @f4 0x142556a50
// BSPathingSearchRayCast::UnderWaterRayCast   bspathingsearchraycast.cpp:350
namespace f4m_142556a60 {
extern "C" void bhkPickData_Reset(void* self);
extern "C" void bhkPickData_SetStartEnd(void* self, void* a, void* b);
extern "C" bool bhkWorld_PickObject(void* self, void* a);

struct Cls_142556a60 {
    uint8_t unk00[0x98];
    void* unk98;
    void* unka0;
};

extern "C" bool BSPathingSearchRayCast_UnderWaterRayCast(Cls_142556a60* self, void* a, void* b)
{
    bhkPickData_Reset(self->unka0);
    bhkPickData_SetStartEnd(self->unka0, a, b);
    bool result = !bhkWorld_PickObject(self->unk98, self->unka0);
    bhkPickData_Reset(self->unka0);
    return result;
}
}   // namespace f4m_142556a60

// @f4 0x142556c90
// BSPathingSearchRayCast::RemoveDebugGeometry   bspathingsearchraycast.cpp:412
namespace f4m_142556ca0 {
extern "C" void* BSPathingSearchRayCast_spRootDrawNode;

struct Cls_142556ca0 {
    void* vtable;
    volatile long refCount;
    uint8_t unk0c[0x1c];
    void* ptr28;
};

extern "C" void BSPathingSearchRayCast_RemoveDebugGeometry()
{
    Cls_142556ca0* obj = static_cast<Cls_142556ca0*>(BSPathingSearchRayCast_spRootDrawNode);
    if (obj != nullptr) {
        void* p = obj->ptr28;
        if (p != nullptr) {
            void** vt = *reinterpret_cast<void***>(p);
            typedef void (*Fn)(void*, void*);
            Fn fn = reinterpret_cast<Fn>(vt[0x1e8 / 8]);
            fn(p, obj);
            obj = static_cast<Cls_142556ca0*>(BSPathingSearchRayCast_spRootDrawNode);
        }
        if (obj != nullptr) {
            BSPathingSearchRayCast_spRootDrawNode = nullptr;
            if (_InterlockedDecrement(&obj->refCount) == 0) {
                void** vt = *reinterpret_cast<void***>(obj);
                typedef void (*Dtor)(void*);
                Dtor dtor = reinterpret_cast<Dtor>(vt[1]);
                dtor(obj);
            }
        }
    }
}
}   // namespace f4m_142556ca0

// @f4 0x142556cf0
// BSPathingSearchRayCast::CreateDebugGeometryRoot   bspathingsearchraycast.cpp:392
namespace f4m_142556d00 {
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, uint8_t flag);
extern "C" void* NiNode_ctor(void* self, uint32_t arg);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);

extern "C" void* BSPathingSearchRayCast_spRootDrawNode;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_142556d00 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Obj_142556d00 {
    uint8_t unk00[0x28];
    void* unk28;
};

extern "C" void BSPathingSearchRayCast_CreateDebugGeometryRoot()
{
    void* rcx = BSPathingSearchRayCast_spRootDrawNode;
    if (rcx != nullptr) {
        void* r8 = reinterpret_cast<Obj_142556d00*>(rcx)->unk28;
        if (r8 != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(r8);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[0x3d])(r8, rcx);
            rcx = BSPathingSearchRayCast_spRootDrawNode;
        }
        if (rcx != nullptr) {
            BSPathingSearchRayCast_spRootDrawNode = nullptr;
            RefCounted_142556d00* rc = reinterpret_cast<RefCounted_142556d00*>(rcx);
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    }

    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x140ULL, 0x10U, 1);
    void* node = nullptr;
    if (mem != nullptr) {
        node = NiNode_ctor(mem, 0);
    }

    void* old = BSPathingSearchRayCast_spRootDrawNode;
    if (old != node) {
        if (node != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_142556d00*>(node)->refCount);
        }
        BSPathingSearchRayCast_spRootDrawNode = node;
        if (old != nullptr) {
            RefCounted_142556d00* rc = reinterpret_cast<RefCounted_142556d00*>(old);
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    }
}
}   // namespace f4m_142556d00

// @f4 0x142556dd0
// BSPathingSearchRayCast::UpdateAndAttachDebugGeometry   bspathingsearchraycast.cpp:402
namespace f4m_142556de0 {
extern "C" void* BSPathingSearchRayCast_spRootDrawNode;
extern "C" void* DAT_146593dc8;
extern "C" void NiAVObject_Update(void* a, void* b);

struct Cls_142556de0 {
    float x;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

extern "C" void BSPathingSearchRayCast_UpdateAndAttachDebugGeometry()
{
    Cls_142556de0 local;
    local.x = 0.0f;
    local.unk08 = 0;
    local.unk10 = 0;
    local.unk18 = 0;
    NiAVObject_Update(BSPathingSearchRayCast_spRootDrawNode, &local);
    void* obj = *reinterpret_cast<void**>(static_cast<uint8_t*>(DAT_146593dc8) + 8);
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, void*, uint8_t)>(vtbl[0x1d0 / 8])(obj, BSPathingSearchRayCast_spRootDrawNode, 1);
}
}   // namespace f4m_142556de0

// @f4 0x142556e80
// BSPathingSearchRayCast::DrawEdge   bspathingsearchraycast.cpp:475
namespace f4m_142556e90 {
struct PairRecord {
    uint64_t low;
    uint64_t high;
};

struct SourceRecord {
    void* owner;
    uint16_t kind;
    uint16_t field_0a;
    uint32_t field_0c;
    uint32_t flags;
};

int BSNavmesh_GetEdgeVertices(void* owner, uint16_t kind, uint32_t flags, PairRecord* first, PairRecord* second);

void BSPathingSearchRayCast_DrawEdge(void* context, SourceRecord* record)
{
    PairRecord first;
    PairRecord second;
    BSNavmesh_GetEdgeVertices(record->owner, record->kind, record->flags, &second, &first);
}
}   // namespace f4m_142556e90

// @f4 0x142557070
// ArrayReverse<BSPathingNode,BSTSmallArrayHeapAllocator<576> >   bstarrayalg.inl:404
namespace f4m_142557080 {
void* BSTArrayInternal_SwapElements(void*, void*, void*, int);

struct Node
{
    uint8_t data[0x48];
};

struct SmallAllocator
{
    uint32_t flags;
    uint32_t size;
    union
    {
        Node* data;
        Node buffer[8];
    };

    Node* GetData()
    {
        return (flags >> 31) ? buffer : data;
    }
};

struct Array
{
    SmallAllocator alloc;

    Node& operator[](uint32_t index)
    {
        return alloc.GetData()[index];
    }
};

void ArrayReverse_f(Array& arArray, uint32_t auiStart, uint32_t auiEnd)
{
    if (auiStart >= auiEnd)
        return;

    uint32_t start = auiStart;
    uint32_t end = auiEnd;

    while (start < end)
    {
        Node temp;
        BSTArrayInternal_SwapElements(&arArray[start], &arArray[end], &temp, 0x48);
        ++start;
        --end;
    }
}
}   // namespace f4m_142557080

// @f4 0x142557110
// BSTArray<BSPathingNode,BSTSmallArrayHeapAllocator<576> >::ConstructItems<BSPathingLocation>   bstarray.inl:1352
namespace f4m_142557120 {
// src: reasoned name (BSTSmallArray fill shape): copy-constructs count items from a value starting at index, in a
// small array of 0x48-byte items (top bit of the capacity word = inline storage); the by-value argument is then
// destroyed.

struct CopyContext;
extern CopyContext NiPoint3_ZERO;

struct Item48;
Item48* BSPathingNode_ctor(Item48* item, const Item48& source, CopyContext* context) throw();   // copy with context
void BSPathingLocation_dtor(Item48* item) throw();                                                  // ~Item48

struct Item48
{
    Item48(const Item48& rhs) { BSPathingNode_ctor(this, rhs, &NiPoint3_ZERO); }
    ~Item48() { BSPathingLocation_dtor(this); }

    char unk00[0x48];
};

struct Item48SmallArray
{
    Item48* GetData() { return (capacity & 0x80000000) ? (Item48*)&inlineData : heapData; }
    void FillItems(uint32_t index, uint32_t count, Item48 value);

    uint32_t capacity;           // 00
    union {
        Item48* heapData;        // 08
        char inlineData[0x48];   // 08
    };
};

void Item48SmallArray::FillItems(uint32_t index, uint32_t count, Item48 value)
{
    Item48* item = GetData() + index;
    for (uint32_t i = 0; i < count; ++i) {
        ::new ((void*)item) Item48(value);
        ++item;
    }
}
}   // namespace f4m_142557120

// @f4 0x142557180
// BSTArray<BSPathingNode,BSTSmallArrayHeapAllocator<576> >::ConstructItems<BSPathingLocation,BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount> >   bstarray.inl:1366
namespace f4m_142557190 {
class BSPathingLocation;
class BSPathingNode;
class MovementMessage {
public:
    virtual ~MovementMessage();
    volatile long refCount;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
    T* ptr;
public:
    BSTSmartPointer(const BSTSmartPointer&);
    ~BSTSmartPointer() {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};
typedef BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> ActionPointer;

extern void BSPathingLocation_dtor(BSPathingLocation*) throw();
extern void BSPathingNode_ctor_2(BSPathingNode*, const BSPathingLocation&, const ActionPointer&, const NiPoint3&) throw();

class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation&);
    ~BSPathingLocation() throw() { BSPathingLocation_dtor(this); }
private:
    NiPoint3 Location;
    const class BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    class BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
};

extern const NiPoint3 NiPoint3_ZERO;

class BSPathingNode {
public:
    BSPathingNode(const BSPathingLocation& location, const ActionPointer& action, const NiPoint3& point = NiPoint3_ZERO) throw()
    {
        BSPathingNode_ctor_2(this, location, action, point);
    }
private:
    unsigned __int64 nodeData[9];
};

template <unsigned Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return (capacity & 0x80000000u) ? local : heap; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template <class P0, class P1>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1);
};

template <> template <>
// src: PC_PDB_2019 0x142557190
void BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576> >::ConstructItems<BSPathingLocation, ActionPointer>(unsigned aiStartIndex, unsigned aiCount, BSPathingLocation aP0, ActionPointer aP1)
{
    BSPathingNode* next = static_cast<BSPathingNode*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSPathingNode(aP0, aP1);
}
}   // namespace f4m_142557190

// @f4 0x142557230
// BSTArray<BSPathingNode,BSTSmallArrayHeapAllocator<576> >::CopyTo<BSPathingNode,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_142557240 {
template <uint32_t BufferSize>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union {
        void* pHeap;
        char cBuffer[BufferSize];
    } Data;

    const void* GetBuffer() const
    {
        return uiUsingInternalBuffer ? static_cast<const void*>(Data.cBuffer) : Data.pHeap;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    T& operator[](uint32_t auiIndex) { return GetData()[auiIndex]; }

    bool SetSize(uint32_t auiSize);
    uint32_t Add(const T& arItem);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

template <class T, uint32_t N>
class BSTArray<T, BSTSmallArrayHeapAllocator<N> > : public BSTSmallArrayHeapAllocator<N>, public BSTArrayBase {
public:
    struct const_iterator {
        explicit const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const
    {
        return const_iterator(size == 0 ? nullptr : static_cast<const T*>(this->GetBuffer()));
    }

    const_iterator end() const
    {
        return const_iterator(size == 0 ? nullptr : static_cast<const T*>(this->GetBuffer()) + size);
    }

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

class BSPathingLocation {
public:
    BSPathingLocation& operator=(const BSPathingLocation& arRHS);

private:
    char storage[0x30];
};

class MovementMessage {
public:
    virtual ~MovementMessage();

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            delete this;
    }

    volatile long iRefCount;
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        Assign(arRHS.pObject);
        return *this;
    }

private:
    void Assign(T* const& arpSource)
    {
        T* const pNew = arpSource;
        T* const pOld = pObject;
        if (arpSource != pOld) {
            if (arpSource)
                pNew->IncRef();
            pObject = pNew;
            if (pOld)
                pOld->DecRef();
        }
    }

    T* pObject;
};

class BSPathingNode {
public:
    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage> spMessage;
    NiPoint3 Tangent;
};

// src: PC_PDB_2019 0x142557240
template <class T, uint32_t N>
template <class T2, class Allocator2>
bool BSTArray<T, BSTSmallArrayHeapAllocator<N> >::CopyTo(BSTArray<T2, Allocator2>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray[uiIndex++] = *it;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<Allocator2>(&arDestArray), uiCapacity, size, sizeof(T2))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = *it;
                else
                    arDestArray.Add(*it);
            }
            bResult = true;
        }
    }
    return bResult;
}
template bool BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576> >::CopyTo<BSPathingNode, BSTArrayHeapAllocator>(
    BSTArray<BSPathingNode, BSTArrayHeapAllocator>& arDestArray) const;
}   // namespace f4m_142557240

// @f4 0x142557470
// BSTArray<BSPathingNode,BSTSmallArrayHeapAllocator<576> >::BSTArray<BSPathingNode,BSTSmallArrayHeapAllocator<576> >   bstarray.inl:43
namespace f4m_142557480 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x248.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x244];
    Member member;

    Holder* BSTArray_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts the count at 2147483648 and constructs the member.
Holder* Holder::BSTArray_ctor()
{
    count = 2147483648;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace f4m_142557480

// @f4 0x1425574c0
// BSTSmallArray<BSPathingNode,8>::BSTSmallArray<BSPathingNode,8>   bstsmallarray.inl:129
namespace f4m_1425574d0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x248.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x244];
    Member member;

    Holder* BSTSmallArray_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts the count at 2147483648 and constructs the member.
Holder* Holder::BSTSmallArray_ctor()
{
    count = 2147483648;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace f4m_1425574d0

// @f4 0x142557500
// BSTArray<BSPathingNode,BSTSmallArrayHeapAllocator<576> >::~BSTArray<BSPathingNode,BSTSmallArrayHeapAllocator<576> >   bstarray.inl:155
namespace f4m_142557510 {
extern "C" {
void BSPathingNode_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
void BSTArrayBase_dtor(void* member);
}

struct _142557510_Elem {
    uint8_t bytes[72];
};

struct _SmallArr_142557510 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* buf;
        uint8_t inlineBuf[576];
    };
    uint32_t size;

    void* Data() { return local ? (void*)inlineBuf : buf; }
    void Clear_142557510();
};

// Destroys inline or heap elements in a small-buffer array, frees backing storage, and tears down the trailing member.
// src: reasoned name
void _SmallArr_142557510::Clear_142557510() {
    if (Data()) {
        uint32_t n = size;
        _142557510_Elem* p = (_142557510_Elem*)Data();
        for (uint32_t i = 0; i < n; ++i) {
            BSPathingNode_dtor(&p[i]);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace f4m_142557510

// @f4 0x1425575b0
// bhkPickData::operator delete   bhkworld.h:668
namespace f4m_1425575c0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void bhkPickData_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xe0);
    }
}
}   // namespace f4m_1425575c0

// @f4 0x142557600
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<576> >::`scalar deleting destructor'
namespace f4m_142557610 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c496c8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142557610

// @f4 0x142557650
// BSPathingSearchRayCast::`scalar deleting destructor'
namespace f4m_142557660 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x2f];
    unsigned char m38; // +0x38
    uint8_t pad39[0x2f];
    Object2* m68; // +0x68
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_143036138[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSPathingLocation_dtor(void*);

void* BSPathingSearchRayCast_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_143036138;
    if (apArg1->m68 != 0)
    {
        Object2* value = apArg1->m68;
        if (_InterlockedDecrement((long*)&apArg1->m68->m8) == 0)
        {
            value->vf0(1);
        }
    }
    BSPathingLocation_dtor(&apArg1->m38);
    BSPathingLocation_dtor(&apArg1->m8);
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
}   // namespace f4m_142557660

// @f4 0x1425576e0
// bhkPickData::`scalar deleting destructor'
namespace f4m_1425576f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void bhkPickData_dtor(void* p);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* bhkPickData_scalar_deleting_destructor(void* p, uint32_t flags) {
    bhkPickData_dtor(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        r->m_heap->blockFree(p, 0xe0);
    }
    return p;
}
}   // namespace f4m_1425576f0

// @f4 0x142557740
// BSTArray<BSPathingNode,BSTSmallArrayHeapAllocator<576> >::AddUninitialized   bstarray.inl:731
namespace f4m_142557750 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x240>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x240> > functor(this);
    return AddUninitialized(functor, oldCapacity, 72);
}
}   // namespace f4m_142557750

// @f4 0x142557780
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<576> >::Allocate   bstarray.h:838
namespace f4m_142557790 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 576); }
}   // namespace f4m_142557790

// @f4 0x142557790
// BSTSmallArrayHeapAllocator<576>::Allocate   bstsmallarray.inl:36
namespace f4m_1425577a0 {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_Allocate(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, apArg2, apArg3, 0x240);
}
}   // namespace f4m_1425577a0

// @f4 0x1425577a0
// BSPathingSearchRayCast::CheckUpdateTime   bspathingsearchraycast.h:99
namespace f4m_1425577b0 {
int64_t BSPrecisionTimer_GetTimer();  // the current tick count

// Answers whether the timer's limit (+0xB0) is set and has been exceeded since its start (+0xA8).
bool BSPathingSearchRayCast_CheckUpdateTime(char* object)
{
    int64_t limit = *reinterpret_cast<int64_t*>(object + 0xB0);
    if (limit && BSPrecisionTimer_GetTimer() - *reinterpret_cast<int64_t*>(object + 0xA8) > *reinterpret_cast<int64_t*>(object + 0xB0)) {
        return true;
    }
    return false;
}
}   // namespace f4m_1425577b0

// @f4 0x1425577e0
// BSTArray<BSPathingNode,BSTSmallArrayHeapAllocator<576> >::Clear   bstarray.inl:1188
namespace f4m_1425577f0 {
struct LargeItem {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

void BSPathingNode_dtor(LargeItem* item);

// A small array keeping up to 8 items inline; bit 31 of the first word marks inline storage.
struct SmallItemArray {
    bool IsLocal() const { return (capacityAndFlag >> 31) != 0; }
    LargeItem* Data() {
        return IsLocal() ? reinterpret_cast<LargeItem*>(&heapItems) : heapItems;
    }
    uint32_t& Size() { return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(this) + 0x248); }

    uint32_t capacityAndFlag;
    uint32_t unk04;
    LargeItem* heapItems;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallItemArray* array);

// Destroys all items; frees the heap block too when release is set.
void BSTArray_Clear(SmallItemArray* array, bool release) {
    if (array->Data()) {
        uint32_t count = array->Size();
        LargeItem* item = array->Data();
        for (uint32_t i = 0; i < count; ++i) {
            BSPathingNode_dtor(item);
            ++item;
        }
        if (release) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        }
        array->Size() = 0;
    }
}
}   // namespace f4m_1425577f0

// @f4 0x142557870
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<576> >::Deallocate   bstarray.h:847
namespace f4m_142557880 {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace f4m_142557880

// @f4 0x142557880
// BSTSmallArrayHeapAllocator<576>::Deallocate   bstsmallarray.inl:59
namespace f4m_142557890 {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace f4m_142557890

// @f4 0x142557890
// BSTArray<BSPathingNode,BSTSmallArrayHeapAllocator<576> >::DestructItems   bstarray.inl:1452
namespace f4m_1425578a0 {
struct ArrayElement48
{
	void BSPathingNode_dtor();  // destroy in place

	uint8_t storage[0x48];
};

// Small array: bit 31 of the header says the elements are stored inline.
struct SmallElementArray
{
	ArrayElement48* GetData()
	{
		return (header & 0x80000000) ? reinterpret_cast<ArrayElement48*>(&heapData) : heapData;
	}

	void BSTArray_DestructItems(uint32_t a_start, uint32_t a_count);

	uint32_t        header;    // 00
	uint32_t        unk04;     // 04
	ArrayElement48* heapData;  // 08 (or the first inline element)
};

// src: reasoned - destroys a_count elements starting at a_start.
void SmallElementArray::BSTArray_DestructItems(uint32_t a_start, uint32_t a_count)
{
	ArrayElement48* element = GetData() + a_start;
	for (uint32_t i = 0; i < a_count; ++i)
		element[i].BSPathingNode_dtor();
}
}   // namespace f4m_1425578a0

// @f4 0x142557900
// BSTArray<BSNavmeshEdgeLocation,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_142557910 {
struct BSNavmeshEdgeLocation;  // BSNavmeshEdgeLocation

// BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>
struct BSNavmeshEdgeLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSNavmeshEdgeLocationArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 40  /* sizeof(BSNavmeshEdgeLocation) */);
}
}   // namespace f4m_142557910

// @f4 0x142557980
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<576> >::Reallocate   bstarray.h:844
namespace f4m_142557990 {
struct Alloc_142557990 { char pad[8]; void* heap; };
void BSTSmallArrayHeapAllocatorCore_Reallocate(void* heap, void* a, void* b, void* c, uint32_t d, uint32_t e, uint32_t f) throw();

struct Functor_142557990 {
    char pad[8];
    void* heap;
    void BSTArrayAllocatorFunctor_Reallocate(void* a, void* b, void* c, uint32_t d, uint32_t e);
};

void Functor_142557990::BSTArrayAllocatorFunctor_Reallocate(void* a, void* b, void* c, uint32_t d, uint32_t e) {
    BSTSmallArrayHeapAllocatorCore_Reallocate(heap, a, b, c, d, e, 0x240);
}
}   // namespace f4m_142557990

// @f4 0x1425579b0
// BSTSmallArrayHeapAllocator<576>::Reallocate   bstsmallarray.inl:50
namespace f4m_1425579c0 {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
};

// Moves the items into a block with room for minCount (local or on the heap).  src: modding community (Buffout 4 PDB)
template <>
bool BSTSmallArrayHeapAllocator<576>::Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
{
    return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, 576);
}
}   // namespace f4m_1425579c0

// @f4 0x1425579e0
// BSTArray<BSNavmeshEdgeLocation,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1425579f0 {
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
                                  array->elements.size - first - count, 40);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1425579f0

// @f4 0x142557a40
// BSTArray<BSPathingNode,BSTSmallArrayHeapAllocator<576> >::Swap   bstarray.inl:1300
namespace f4m_142557a50 {
struct Entry
{
    uint8_t value[72];
};

void BSTArrayInternal_SwapElements(void* first, void* second, void* scratch, size_t size);

struct InlineEntryArray
{
    uint32_t capacityAndFlags;
    union
    {
        Entry* allocation;
        Entry inlineEntries[1];
    };

    Entry* Data()
    {
        const uint32_t inlineFlag = capacityAndFlags >> 31;
        return inlineFlag ? inlineEntries : allocation;
    }

    void BSTArray_Swap(uint32_t first, uint32_t second);
};

void InlineEntryArray::BSTArray_Swap(uint32_t first, uint32_t second)
{
    Entry scratch;
    BSTArrayInternal_SwapElements(&Data()[first], &Data()[second], &scratch, sizeof(scratch));
}
}   // namespace f4m_142557a50

// @f4 0x142557a90
// BSTArrayInternal::SwapItems<BSPathingNode,72>::Swap   bstarray.inl:1231
namespace f4m_142557aa0 {
void BSTArrayInternal_SwapElements(void* target, void* source, void* scratch, uint32_t itemSize);

// Calls BSTArrayInternal_SwapElements for 0x48-byte items, giving it room for one item on the stack.
void BSTArrayInternal_SwapItems_Swap(void* target, void* source)
{
    char scratch[0x48];
    BSTArrayInternal_SwapElements(target, source, scratch, 0x48);
}
}   // namespace f4m_142557aa0

// @f4 0x142b3fc30
// `dynamic initializer for 'BSPathingSearchRayCast::spRootDrawNode''   bspathingsearchraycast.cpp:43
namespace f4m_142b3fc40 {
void destroy_spRootDrawNode();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spRootDrawNode()
{
    atexit_f(destroy_spRootDrawNode);
}
}   // namespace f4m_142b3fc40

// @f4 0x142b3fc40
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b3fc50 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3fc50

// @f4 0x142b3fc60
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3fc70 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3fc70

// @f4 0x142b3fc80
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142b3fc90 {
extern float DAT_142c48d60;
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

void bhkConvert_init_fBS2HkScaleSC()
{
	fBS2HkScaleSC_f = DAT_142c48d60 / fHk2BSScaleSC;
}
}   // namespace f4m_142b3fc90

// @f4 0x142b3fca0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3fcb0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3fcb0

// @f4 0x142b3fcc0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3fcd0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3fcd0

// @f4 0x142b3fce0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3fcf0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3fcf0

// @f4 0x142b3fd00
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142b3fd10 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_146595014;
extern float DAT_146595018;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_146595014 = fBS2HkScaleSC_f;
	DAT_146595018 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142b3fd10

// @f4 0x142b3fd30
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142b3fd40 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_146595004;
extern float DAT_146595008;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_146595004 = fHk2BSScaleSC;
	DAT_146595008 = fHk2BSScaleSC;
}
}   // namespace f4m_142b3fd40

// @f4 0x142c03ea0
// `dynamic atexit destructor for 'BSPathingSearchRayCast::spRootDrawNode''
namespace f4m_142c03eb0 {
struct RefObject_142c03eb0
{
    virtual ~RefObject_142c03eb0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c03eb0* BSPathingSearchRayCast_spRootDrawNode;

void destroy_spRootDrawNode()
{
    RefObject_142c03eb0* object = BSPathingSearchRayCast_spRootDrawNode;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c03eb0
