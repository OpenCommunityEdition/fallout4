#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <string.h>
#include "NiExtraData.h"
#include "NiObject.h"
#include "Setting.h"
#include "havok_base.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x14063b2b0
// SpecificItemCollector::SpecificItemCollector   specificitemcollector.cpp:28
namespace f4m_14063b2c0 {
struct Actor;

struct SpecificItemCollector
{
    void* volatile m0;
    int m8;
    uint8_t padc[0x4];
    __m128 m10;
    __m128 m20;
    __m128 m30;
    int m40;
    uint8_t pad44[0x4];
    int m48;
    unsigned short m4c;
    uint8_t pad4e[0x2];
    unsigned int m50;
    unsigned int m54;
    void* volatile m58;
    int m60;
    unsigned short m64;
    uint8_t pad66[0x2];
    unsigned int m68;
    int m6c;
    void* m70;
    void* m78;
    unsigned char m80;
    uint8_t pad81[0xf];
    volatile int m90;
    float fMinHitFraction;
};

extern __m128 DAT_143828670;
extern unsigned char DAT_142c4a7d8[];
extern unsigned char DAT_142c4a818[];
extern unsigned char DAT_142cbf0b8[];
extern "C" void* __stdcall Actor_GetCollisionFilter(void*, void*);

void* SpecificItemCollector_ctor(SpecificItemCollector* apThis, Actor* apMob)
{
    __declspec(align(8)) int ifltr;
    apThis->m0 = DAT_142c4a7d8;
    apThis->m8 = 0;
    (&apThis->m10)[0] = DAT_143828670;
    apThis->m0 = DAT_142c4a818;
    apThis->m78 = 0;
    apThis->m20 = _mm_setzero_ps();
    apThis->m30 = _mm_setzero_ps();
    (&apThis->m40)[0] = 0x7f7fffee;
    apThis->m48 = 0x7fffffff;
    (&apThis->m50)[0] = 0xffffffff;
    apThis->m4c = 0xffff;
    (&apThis->m54)[0] = 0;
    (&apThis->m58)[0] = 0;
    apThis->m60 = 0x7fffffff;
    (&apThis->m68)[0] = 0xffffffff;
    apThis->m64 = 0xffff;
    apThis->m6c = 0;
    apThis->m70 = 0;
    (&apThis->m10)[0] = DAT_143828670;
    apThis->m78 = 0;
    apThis->m20 = _mm_setzero_ps();
    apThis->m40 = 0x7f7fffee;
    apThis->m30 = _mm_setzero_ps();
    (&apThis->m48)[0] = 0x7fffffff;
    (&apThis->m50)[0] = 0xffffffff;
    apThis->m4c = 0xffff;
    (&apThis->m54)[0] = 0;
    apThis->m58 = 0;
    (&apThis->m60)[0] = 0x7fffffff;
    apThis->m68 = 0xffffffff;
    (&apThis->m64)[0] = 0xffff;
    apThis->m6c = 0;
    apThis->m70 = 0;
    (&apThis->m80)[0] = 0;
    (&apThis->m0)[0] = DAT_142cbf0b8;
    apThis->m90 = 0;
    if (apMob != 0)
    {
        Actor_GetCollisionFilter(apMob, &ifltr);
        apThis->fMinHitFraction = 0.0f;
        apThis->m90 = ifltr;
    }
    return (void*)(apThis);
}
}   // namespace f4m_14063b2c0

// @f4 0x14063b3d0
// SpecificItemCollector::addHit   specificitemcollector.cpp:38
namespace f4m_14063b3e0 {
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffffu, hknpBodyIdBaseDiscriminant> {};
struct hknpMaterialIdBaseDiscriminant;
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> {};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_materialId;
        hkUint32 m_shapeKey;
        hkUint32 m_collisionFilterInfo;
        hkUlong m_userData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint32 m_queryType;
    hkUint32 m_hitFlags;
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

private:
    hkUint32 m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector {
public:
    virtual void addHit(const hknpCollisionResult& hit);

private:
    hknpCollisionResult m_hit;
    bool m_hasHit;
};

class CFilter {
public:
    explicit CFilter(hkUint32 filter) { memcpy(&m_filterBits, &filter, sizeof(filter)); }

    hkUint32 layer() const { return m_filterBits.layer; }
    hkUint32 systemGroup() const { return m_filterBits.systemGroup; }

private:
    struct FilterBits {
        hkUint32 layer : 7;
        hkUint32 flags : 9;
        hkUint32 systemGroup : 16;
    };
    FilterBits m_filterBits;
};

class SpecificItemCollector : public hknpClosestHitCollector {
public:
    void addHit(const hknpCollisionResult& hit) override;

private:
    CFilter m_filter;
    float m_minFraction;
};

// src: PC_PDB_2019 0x14063b3e0
void SpecificItemCollector::addHit(const hknpCollisionResult& hit)
{
    if (!(hit.m_fraction >= m_minFraction)) {
        return;
    }
    const CFilter hitFilter(hit.m_hitBodyInfo.m_collisionFilterInfo);
    if (hitFilter.layer() == m_filter.layer() && hitFilter.systemGroup() != m_filter.systemGroup()) {
        return;
    }
    hknpClosestHitCollector::addHit(hit);
}
}   // namespace f4m_14063b3e0

// @f4 0x14063b680
// SpecificItemCollector::`scalar deleting destructor'
namespace f4m_14063b690 {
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

// scalar deleting destructor of a class derived from hkBaseObject, with a fixed-size Havok class allocator
void* SpecificItemCollector_scalar_deleting_destructor(hkBaseObject* self, unsigned int flags)
{
    self->hkBaseObject::~hkBaseObject();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x90);
    }
    return self;
}
}   // namespace f4m_14063b690

// @f4 0x1429d9a30
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429d9a40 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429d9a40

// @f4 0x1429d9a60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429d9a70 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429d9a70

// @f4 0x142b70560
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b70570 {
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
void DestroyNiPtrArray_142b70570() {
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
}   // namespace f4m_142b70570
