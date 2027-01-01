#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x141f8ba50
// hknpFirstPersonGun::hknpFirstPersonGun   hknpfirstpersongun.cpp:20
namespace f4m_141f8ba60 {
extern const char DAT_142c4bb83[];

struct hkStringPtr_141f8ba60 {
    const char* string;
};
void hkStringPtr_ctor(hkStringPtr_141f8ba60* self, const char* text) throw();

struct Flag_141f8ba60 { uint8_t v; Flag_141f8ba60() throw() : v(0) {} };

struct hkCounts_141f8ba60 {
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
    int size;
    int capacityAndFlags;
    hkCounts_141f8ba60() throw() {}
};
struct hkArrayEmpty_141f8ba60 {
    void* data;
    hkCounts_141f8ba60 counts;
    hkArrayEmpty_141f8ba60() throw() {}
    void Init() throw()
    {
        data = 0;
        counts.size = 0;
        counts.capacityAndFlags = DONT_DEALLOCATE;
    }
    enum { DONT_DEALLOCATE = 0x80000000 };
};

struct Header_141f8ba60 {
    uint16_t memSize;           // 0x08
    uint16_t refCount;          // 0x0a
    Header_141f8ba60() throw() : memSize(1), refCount(0xffff) {}
};

// src: RTTI.
class hknpFirstPersonGun : public Header_141f8ba60 {
public:
    hknpFirstPersonGun() throw();
    virtual void v0();
private:
    char pad0c[4];
    Flag_141f8ba60 flag10;      // 0x10
    char pad11[7];
    hkStringPtr_141f8ba60 name; // 0x18
    uint8_t type;               // 0x20
    char pad21[7];
    hkArrayEmpty_141f8ba60 array; // 0x28
    int extra;                  // 0x38
};

hknpFirstPersonGun::hknpFirstPersonGun() throw()
{
    hkStringPtr_ctor(&name, DAT_142c4bb83);
    type = 0x71;
    array.Init();
    extra = 0;
}
}   // namespace f4m_141f8ba60

// @f4 0x141f8bab0
// hknpFirstPersonGun::hknpFirstPersonGun   hknpfirstpersongun.cpp:26
namespace f4m_141f8bac0 {
struct hkFinishLoadedObjectFlag {
    int32_t m_finishing;
};

struct hknpGunMember {
    __forceinline hknpGunMember() {
        hkStringPtr_ctor_2();
    }

    void hkStringPtr_ctor_2();

    uint8_t unk00[0x10];
};

class hknpFirstPersonGun {
public:
    __forceinline hknpFirstPersonGun(hkFinishLoadedObjectFlag flag) : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {
        if (flag.m_finishing) {
            m_enabled = false;
        }
    }
    virtual ~hknpFirstPersonGun();

    hknpFirstPersonGun* hknpFirstPersonGun_ctor(hkFinishLoadedObjectFlag flag);

    uint64_t unk08;
    bool m_enabled;
    uint8_t unk11[7];
    hknpGunMember m_member;
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

// Constructs the gun in place (finish-loading constructor).
hknpFirstPersonGun* hknpFirstPersonGun::hknpFirstPersonGun_ctor(hkFinishLoadedObjectFlag flag) {
    this->hknpFirstPersonGun::hknpFirstPersonGun(flag);
    return this;
}
}   // namespace f4m_141f8bac0

// @f4 0x141f8bb00
// hknpFirstPersonGun::~hknpFirstPersonGun   hknpfirstpersongun.cpp:34
namespace f4m_141f8bb10 {
struct ReferencedObject
{
    virtual void Destroy();
    virtual void GetClass();
    virtual void GetStatistics();
    virtual void DeleteThis();

    union ReferenceState
    {
        long word;
        volatile long atomic;
        struct
        {
            uint16_t references;
            uint16_t allocationSize;
        } counts;
        struct
        {
            unsigned long references : 16;
            unsigned long allocationSize : 16;
        } bits;
    } state;

    void Release()
    {
        if (state.counts.allocationSize)
        {
            long previous;
            uint32_t next;
            do
            {
                previous = state.atomic;
                ReferenceState updated;
                updated.word = previous;
                --updated.bits.references;
                next = updated.word;
            } while (_InterlockedCompareExchange(&state.atomic, next, previous) != previous);

            if (static_cast<uint16_t>(next) == 0)
            {
                DeleteThis();
            }
        }
    }
};

struct HeapAllocator
{
    const void* const* dispatch;

    void Free(void* allocation, int32_t bytes)
    {
        typedef void (*FreeAllocation)(HeapAllocator*, void*, int32_t);
        reinterpret_cast<FreeAllocation>(dispatch[4])(this, allocation, bytes);
    }
};

struct GunName
{
    const char* text;
};

struct GunResourceArray
{
    ReferencedObject** entries;
    int32_t count;
    int32_t capacityAndFlags;
};

struct hknpFirstPersonGun
{
    const void* dispatch;
    uint32_t referenceState;
    void* userData;
    GunName name;
    uint32_t gunType;
    GunResourceArray resources;
};

extern const char DAT_142ea8cc8;
extern const char DAT_142c4a7c0;
extern HeapAllocator hkContainerHeapAllocator_s_alloc;
void hkStringPtr_dtor(GunName* name);

void hknpFirstPersonGun_dtor(hknpFirstPersonGun* gun)
{
    gun->dispatch = &DAT_142ea8cc8;
    for (int32_t index = 0; index < gun->resources.count; ++index)
    {
        gun->resources.entries[index]->Release();
    }
    const int32_t capacity = gun->resources.capacityAndFlags;
    gun->resources.count = 0;
    if (capacity >= 0)
    {
        hkContainerHeapAllocator_s_alloc.Free(gun->resources.entries, (capacity & 0x3fffffff) * sizeof(*gun->resources.entries));
    }
    gun->resources.entries = 0;
    gun->resources.capacityAndFlags = static_cast<int32_t>(0x80000000);
    hkStringPtr_dtor(&gun->name);
    gun->dispatch = &DAT_142c4a7c0;
}
}   // namespace f4m_141f8bb10

// @f4 0x141f8bbf0
// hknpFirstPersonGun::quitGun   hknpfirstpersongun.cpp:47
namespace f4m_141f8bc00 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
};


void hknpFirstPersonGun_quitGun(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s9();
    return;
}
}   // namespace f4m_141f8bc00

// @f4 0x141f8bc00
// hknpFirstPersonGun::getName   hknpfirstpersongun.cpp:42
namespace f4m_141f8bc10 {
class hkStringPtr
{
public:
    enum { OWNED_FLAG = 0x1 };

    const char* cString() const
    {
        return reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(m_stringAndFlag) & ~uintptr_t(OWNED_FLAG));
    }

    const char* m_stringAndFlag;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

struct hkContainerHeapAllocator;
class hknpFirstPersonGunBulletListener;

template<typename T, typename Allocator>
class hkArray
{
public:
    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint32_t m_memSizeAndRefCount;
};

class hknpFirstPersonGun : public hkReferencedObject
{
public:
    enum Type {};
    enum KeyboardKey {};

    virtual const char* getName() const;

    hkEnum<Type, uint8_t>                                                   m_type;
    hkStringPtr                                                             m_name;
    hkEnum<KeyboardKey, uint8_t>                                            m_keyboardKey;
    hkArray<hknpFirstPersonGunBulletListener*, hkContainerHeapAllocator>    m_listeners;
    unsigned int                                                            m_collisionFilterInfo;
};

// src: PC_PDB_2019 0x141f8bc10
const char* hknpFirstPersonGun::getName() const
{
    return m_name.cString();
}
}   // namespace f4m_141f8bc10

// @f4 0x141f8bf80
// hknpFirstPersonGun::calcVelocityToTarget   hknpfirstpersongun.cpp:94
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141f8bf90 {
// src: PC_PDB_2019 0x141f8bf90
// hknpFirstPersonGun::calcVelocityToTarget

// Havok's global constant tables are not in the symbol map; bind them by address for the shared prelude.
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hknpFirstPersonGun
{
public:
    static void calcVelocityToTarget(const hkVector4f& position, const hkVector4f& target, const hkVector4f& gravity,
                                     float speed, hkVector4f& velocity);
};

// Velocity that carries a projectile at the given speed from position to target, with the drop under gravity
// compensated by an extra upward component that is never faster than the speed itself.
void hknpFirstPersonGun::calcVelocityToTarget(const hkVector4f& position, const hkVector4f& target,
                                              const hkVector4f& gravity, float speed, hkVector4f& velocity)
{
    hkVector4f delta;
    delta.setSub(target, position);
    const hkSimdFloat32 distance = delta.length<3>();
    if (distance.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
        hkSimdFloat32 sspeed;
        sspeed.setFromFloat(speed);

        hkSimdFloat32 time;
        time.setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>(distance, sspeed);

        hkVector4f compensation;
        compensation.setMul(-time * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>(), gravity);

        const hkSimdFloat32 compensationSpeed = compensation.length<3>();
        if (compensationSpeed.isGreater(sspeed)) {
            hkSimdFloat32 scale;
            scale.setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>(sspeed, compensationSpeed);
            compensation.mul(scale);
        }

        hkSimdFloat32 directScale;
        directScale.setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>(sspeed, distance);
        velocity.setAddMul(compensation, delta, directScale);
    } else {
        velocity = delta;
    }
}
}   // namespace f4m_141f8bf90
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f8c150
// hkArray<hknpFirstPersonGunBulletListener *,hkContainerHeapAllocator>::~hkArray<hknpFirstPersonGunBulletListener *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f8c160 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f8c160)

struct hkMemoryAllocator_141f8c160 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f8c160 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f8c160 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f8c160*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f8c160<Elem_141f8c160>;
}   // namespace f4m_141f8c160

// @f4 0x141f8c1c0
// hknpFirstPersonGun::operator delete   hknpfirstpersongun.h:51
namespace f4m_141f8c1d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpFirstPersonGun_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f8c1d0

// @f4 0x141f8c210
// hknpFirstPersonGun::`scalar deleting destructor'
namespace f4m_141f8c220 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpFirstPersonGun_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141f8c220(hkObj* self, uint32_t flags) {
    hknpFirstPersonGun_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f8c220

// @f4 0x141f8c270
// hkArrayBase<hknpFirstPersonGunBulletListener *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f8c280 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141f8c280

// @f4 0x141f8c2e0
// hkArray<hknpFirstPersonGunBulletListener *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f8c2f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f8c2f0)

struct hkMemoryAllocator_141f8c2f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f8c2f0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f8c2f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f8c2f0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f8c2f0<Elem_141f8c2f0>;
}   // namespace f4m_141f8c2f0

// @f4 0x141f8c340
// hknpFirstPersonGun::fireGun   hknpfirstpersongun.h:97
namespace f4m_141f8c350 {
// Empty stub: returns immediately without touching any state.
void hknpFirstPersonGun_fireGun() {
}
}   // namespace f4m_141f8c350

// @f4 0x141f8c350
// hkArrayBase<hknpFirstPersonGunBulletListener *>::getCapacity   hkarray.inl:47
namespace f4m_141f8c360 {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


int hkArrayBase_getCapacity(Object* apArg1)
{
    return apArg1->mc & 0x3fffffff;
}
}   // namespace f4m_141f8c360

// @f4 0x141f8c360
// hknpFirstPersonGun::reset   hknpfirstpersongun.h:108
namespace f4m_141f8c370 {
// Empty stub: returns immediately without touching any state.
void hknpFirstPersonGun_reset() {
}
}   // namespace f4m_141f8c370
