#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include <atomic>
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include <windows.h>
#include <math.h>
#include <cstdint>
#include <emmintrin.h>

// @f4 0x14005b720
// hkMath::clamp<int,int,int>   hkssemathfuncs.inl:889
namespace f4m_14005b720 {
// src: signed comparisons bound the input to the supplied minimum and maximum.
int ClampSignedInteger(int value, int minimum, int maximum)
{
    if (value < minimum)
        return minimum;
    return value > maximum ? maximum : value;
}
}   // namespace f4m_14005b720

// @f4 0x14005b740
// CellHfCollision::CellHfCollision   cellhfcollision.cpp:70
namespace f4m_14005b740 {
extern "C" long NiRefObject_ms_uiObjects;
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a1);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* a1);

class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual void Unknown00();
    unsigned int m_uiRefCount;   // 0x08
};

struct CollisionArray
{
    BSTArrayHeapAllocator m_allocator;   // 0x00
    BSTArrayBase m_base;                 // 0x10

    CollisionArray()
    {
        BSTArrayHeapAllocator_ctor(&m_allocator);
        BSTArrayBase_ctor(&m_base);
    }
};

class CellHfCollision : public NiRefObject
{
public:
    CellHfCollision();
    virtual void Unknown01();
    CollisionArray CollisionA;   // 0x10
};

CellHfCollision::CellHfCollision()
{
}
}   // namespace f4m_14005b740

// @f4 0x14005b7a0
// CellHfCollision::~CellHfCollision   cellhfcollision.cpp:73
namespace f4m_14005b7a0 {
uint64_t CellHfCollision_Kill();
uint64_t BSTArray_dtor(uint64_t);

extern unsigned char DAT_142c4cc80[];
extern unsigned char DAT_142c4cc38[];
extern volatile long NiRefObject_ms_uiObjects;

uint64_t CellHfCollision_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4cc80);
    CellHfCollision_Kill();
    BSTArray_dtor(arg1 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4cc38);
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    return reinterpret_cast<uintptr_t>(DAT_142c4cc38);
}
}   // namespace f4m_14005b7a0

// @f4 0x14005c2c0
// CellHfCollision::Add   cellhfcollision.cpp:209
#pragma push_macro("NIOBJ_VSLOT")
namespace f4m_14005c2c0 {
class NiAVObject;
class bhkWorld;

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

#define NIOBJ_VSLOT(n) virtual void VirtualSlot##n();

// NiObject: slots 2..39 (0x10..0x138) are not modelled by name here.
class NiCollisionObject : public NiObject
{
public:
    virtual void SetSceneGraphObject(NiAVObject* apSceneObject);   // slot 40 (+0x140)
    NIOBJ_VSLOT(41) NIOBJ_VSLOT(42) NIOBJ_VSLOT(43) NIOBJ_VSLOT(44) NIOBJ_VSLOT(45)

    NiAVObject* pSceneObject;   // 10
};

class bhkNPCollisionObject : public NiCollisionObject
{
public:
    virtual void AddToWorld(bhkWorld& arWorld);   // slot 46 (+0x170)
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator {
    public:
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        T* operator->() const { return p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& o) const { return p != o.p; }
        bool operator==(const iterator& o) const { return p == o.p; }
        T* p;
    };
    uint32_t QSize() const { return size; }
    bool IsEmpty() const { return size == 0; }
    iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
    iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
};

class CellHfCollision : public NiRefObject
{
public:
    bool Add(bhkWorld* apWorld);

    BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> CollisionA;   // 10
};

// src: PC_PDB_2019 0x14005c2c0
bool CellHfCollision::Add(bhkWorld* apWorld)
{
    if (apWorld)
    {
        for (NiPointer<bhkNPCollisionObject>& spObject : CollisionA)
        {
            bhkNPCollisionObject* pObject = spObject;
            NiAVObject* pSceneObject = pObject->pSceneObject;
            pObject->SetSceneGraphObject(0);
            pObject->AddToWorld(*apWorld);
            pObject->SetSceneGraphObject(pSceneObject);
        }
    }
    return false;
}
}   // namespace f4m_14005c2c0
#pragma pop_macro("NIOBJ_VSLOT")

// @f4 0x14005c390
// CellHfCollision::Remove   cellhfcollision.cpp:94
namespace f4m_14005c390 {
class bhkNPCollisionObject {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46();
    virtual void RemoveFromWorld();
};

template <class T>
struct NiPointer {
    T* m_pObject;
    T* operator->() const { return m_pObject; }
};

struct CollisionArray : BSTArrayHeapAllocator, BSTArrayBase {
    NiPointer<bhkNPCollisionObject>* begin() { return !size ? 0 : (NiPointer<bhkNPCollisionObject>*)data; }
    NiPointer<bhkNPCollisionObject>* end() { return !size ? 0 : (NiPointer<bhkNPCollisionObject>*)data + size; }
};

class NiRefObject {
public:
    void* vtbl;
    uint32_t m_uiRefCount;
};

class CellHfCollision : public NiRefObject {
public:
    void Remove();
    CollisionArray CollisionA;
};

// src: PC_PDB_2019 0x14005c390
void CellHfCollision::Remove()
{
    for (NiPointer<bhkNPCollisionObject>& obj : CollisionA) {
        obj->RemoveFromWorld();
    }
}
}   // namespace f4m_14005c390

// @f4 0x14005c3f0
// CellHfCollision::CalcAabb   cellhfcollision.cpp:238
namespace f4m_14005c3f0 {
class hknpShape {
public:
 struct Dispatch {
  const void* precedingMethods[6];
  void (*calcAabb)(const hknpShape*,const hkTransformf&,hkAabb&);
 };
 const Dispatch* dispatch;
 void calcAabb(const hkTransformf& transform,hkAabb& bounds) const { dispatch->calcAabb(this,transform,bounds); }
};
class hknpBody {
public:
 hkTransformf m_transform;
 unsigned int m_flags,m_collisionFilterInfo;
 const hknpShape* m_shape;
};
class bhkNPCollisionObject { public: const hknpBody* GetBody() const; };
template<class T> class NiPointer { public: T* pObject; T* operator->() const { return pObject; } operator bool() const { return pObject!=0; } };
template<class T,class Allocator> class BSTArray {
public:
 Allocator allocator;
 BSTArrayBase base;
 const T* begin() const { if(base.size==0) return 0; return static_cast<const T*>(allocator.data); }
 const T* end() const { if(base.size==0) return 0; return static_cast<const T*>(allocator.data)+base.size; }
};
class CellHfCollision : public NiRefObject {
public:
 BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator> CollisionA;
 void CalcAabb(hkAabb&) const;
};
// src: PC_PDB_2019 0x14005c3f0
void CellHfCollision::CalcAabb(hkAabb& arAabb) const {
 const NiPointer<bhkNPCollisionObject>* current=CollisionA.begin();
 const NiPointer<bhkNPCollisionObject>* last=CollisionA.end();
 for(;current!=last;++current) {
  if(*current) {
   const hknpBody* body=(*current)->GetBody();
   if(body && body->m_shape) {
    hkAabb bounds;
    body->m_shape->calcAabb(body->m_transform,bounds);
    arAabb.includeAabb(bounds);
   }
  }
 }
}
}   // namespace f4m_14005c3f0

// @f4 0x14005cb90
// CellHfCollision::LoadChunkData   cellhfcollision.cpp:325
namespace f4m_14005cb90 {
struct RecordReader_14005cb90 {
    unsigned char header[0x2b8];
    unsigned int chunkSize;
};

struct PoolEntry_14005cb90 {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Destroy();
    volatile long refAndFlags;
};

void MemoryManager_AutoScrapBuffer_ctor(char**, unsigned int, unsigned int);
void MemoryManager_AutoScrapBuffer_dtor(char**);
bool TESFile_GetChunkData(RecordReader_14005cb90*, void*, unsigned int);
PoolEntry_14005cb90* hkSerializeUtil_loadObject(char*, unsigned int, int);
struct Sink_14005cb90;
void BSTArray_Add(Sink_14005cb90*, PoolEntry_14005cb90**);

static void AddRef(PoolEntry_14005cb90* p)
{
    if (p && (((unsigned short*)&p->refAndFlags)[1] != 0)) {
        long old, desired;
        do {
            old = p->refAndFlags;
            desired = old ^ (((old + 1) ^ old) & 0xffff);
        } while (_InterlockedCompareExchange(&p->refAndFlags, desired, old) != old);
    }
}

static void Release(PoolEntry_14005cb90* p)
{
    if (p && (((unsigned short*)&p->refAndFlags)[1] != 0)) {
        long old, desired;
        do {
            old = p->refAndFlags;
            desired = old ^ (((old - 1) ^ old) & 0xffff);
        } while (_InterlockedCompareExchange(&p->refAndFlags, desired, old) != old);
        if ((desired & 0xffff) == 0)
            p->Destroy();
    }
}

void CellHfCollision_LoadChunkData(RecordReader_14005cb90* reader, Sink_14005cb90* sink)
{
    unsigned int size = reader->chunkSize;
    char* buffer;
    MemoryManager_AutoScrapBuffer_ctor(&buffer, size, 8);
    TESFile_GetChunkData(reader, buffer, size);
    PoolEntry_14005cb90* entry = hkSerializeUtil_loadObject(buffer, size, 0);
    AddRef(entry);
    PoolEntry_14005cb90* argument = entry;
    BSTArray_Add(sink, &argument);
    Release(entry);
    MemoryManager_AutoScrapBuffer_dtor(&buffer);
}
}   // namespace f4m_14005cb90

// @f4 0x14005cc80
// <lambda_99ec5571844cefe39206f0680e2ecd46>::operator()   cellhfcollision.cpp:83
namespace f4m_14005cc80 {
class DispatchInterface14005cc80_4a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14005cc80_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t lambda_99ec5571_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    if (!(value61 == 0)) {
        const uint64_t value151 = *reinterpret_cast<const uint64_t*>(value61 + 0x100);
        if (!(value151 == 0)) {
            *reinterpret_cast<uint64_t*>(value61 + 0x100) = 0;
            const uint32_t atomicValue381 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value151 + 0x8)->fetch_sub(1) - 1);
            if (!(atomicValue381 != 0)) {
                const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value151);
                reinterpret_cast<DispatchInterface14005cc80_2f*>(value151)->Invoke();
            }
        }
        const uint64_t value501 = *reinterpret_cast<const uint64_t*>(value61 + 0x100);
        if (!(value501 == 0)) {
            const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value501 + 0x10);
            if (!(value621 == value61)) {
                const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value501);
                reinterpret_cast<DispatchInterface14005cc80_4a*>(value501)->Invoke(value61);
            }
        }
    }
    return 1;
}
}   // namespace f4m_14005cc80

// @f4 0x14005ccf0
// <lambda_99ec5571844cefe39206f0680e2ecd46>::<helper_func_cdecl>   cellhfcollision.cpp:87
namespace f4m_14005ccf0 {
class DispatchInterface14005ccf0_4a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14005ccf0_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t lambda_99ec5571(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value61 == 0)) {
        const uint64_t value151 = *reinterpret_cast<const uint64_t*>(value61 + 0x100);
        if (!(value151 == 0)) {
            *reinterpret_cast<uint64_t*>(value61 + 0x100) = 0;
            const uint32_t atomicValue381 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value151 + 0x8)->fetch_sub(1) - 1);
            if (!(atomicValue381 != 0)) {
                const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value151);
                reinterpret_cast<DispatchInterface14005ccf0_2f*>(value151)->Invoke();
            }
        }
        const uint64_t value501 = *reinterpret_cast<const uint64_t*>(value61 + 0x100);
        if (!(value501 == 0)) {
            const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value501 + 0x10);
            if (!(value621 == value61)) {
                const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value501);
                reinterpret_cast<DispatchInterface14005ccf0_4a*>(value501)->Invoke(value61);
            }
        }
    }
    return 1;
}
}   // namespace f4m_14005ccf0

// @f4 0x14005cd70
// <lambda_c751aa8412700416a7fb95fd9a8f4f62>::operator()   cellhfcollision.cpp:96
namespace f4m_14005cd70 {
struct I {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void f35();
    virtual void f36();
    virtual void f37();
    virtual void f38();
    virtual void f39();
    virtual void f40();
    virtual void f41();
    virtual void f42();
    virtual void f43();
    virtual void f44();
    virtual void f45();
    virtual void f46();
    virtual void f47();
};

int lambda_c751aa84_op_call(void* a, I* p)
{
    p->f47();
    return 1;
}
}   // namespace f4m_14005cd70

// @f4 0x14005cd90
// <lambda_c751aa8412700416a7fb95fd9a8f4f62>::<helper_func_cdecl>   cellhfcollision.cpp:99
namespace f4m_14005cd90 {
struct I {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void f35();
    virtual void f36();
    virtual void f37();
    virtual void f38();
    virtual void f39();
    virtual void f40();
    virtual void f41();
    virtual void f42();
    virtual void f43();
    virtual void f44();
    virtual void f45();
    virtual void f46();
    virtual void f47();
};

int lambda_c751aa84(I* p)
{
    p->f47();
    return 1;
}
}   // namespace f4m_14005cd90

// @f4 0x14005cdd0
// <lambda_d499f39cd3b2d9ff8e32d0af790a3e0d>::operator()   cellhfcollision.cpp:213
namespace f4m_14005cdd0 {
class DispatchInterface14005cdd0_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
typedef uint64_t (*MemberCallback14005cdd0_30)(uint64_t, uint64_t);
class DispatchInterface14005cdd0_3f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint32_t lambda_d499f39c_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    reinterpret_cast<DispatchInterface14005cdd0_21*>(arg2)->Invoke(0);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value421 = *reinterpret_cast<const uint64_t*>(arg1);
    (*reinterpret_cast<const MemberCallback14005cdd0_30*>(value391 + 0x170))(arg2, value421);
    reinterpret_cast<DispatchInterface14005cdd0_3f*>(arg2)->Invoke(value181);
    return 1;
}
}   // namespace f4m_14005cdd0

// @f4 0x14005ce40
// <lambda_0396717859a9702d302b49f5dc494655>::operator()   cellhfcollision.cpp:241
namespace f4m_14005ce40 {
struct Bound_14005ce40
{
    __m128 min;
    __m128 max;
};

struct Shape_14005ce40
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void GetBound(void* node, Bound_14005ce40* out);
};

struct Node_14005ce40
{
    char pad00[0x48];
    Shape_14005ce40* shape;     // 0x48
};

Node_14005ce40* bhkNPCollisionObject_GetBody(void* object);

class BoundAccumulator_14005ce40
{
public:
    int lambda_03967178_op_call(void* object);

    Bound_14005ce40* total;     // 0x00
};

int BoundAccumulator_14005ce40::lambda_03967178_op_call(void* object)
{
    if (object)
    {
        Node_14005ce40* node = bhkNPCollisionObject_GetBody(object);
        if (node && node->shape)
        {
            Bound_14005ce40 bound;
            node->shape->GetBound(node, &bound);
            Bound_14005ce40* t = total;
            __m128 lo = t->min;
            __m128 hi = t->max;
            t->min = _mm_min_ps(lo, bound.min);
            t->max = _mm_max_ps(hi, bound.max);
        }
    }
    return 1;
}
}   // namespace f4m_14005ce40

// @f4 0x14005cea0
// BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>::Add<bhkNPCollisionObject *>   bstarray.inl:629
namespace f4m_14005cea0 {
struct Outer_cea0 { void* data; uint32_t cap; char pad[4]; BSTArrayBase array; };
uint32_t BSTArray_Add_2(Outer_cea0* self, void* obj)
{
    uint32_t cap = self->cap;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f((BSTArrayHeapAllocator*)self);
    uint32_t idx = self->array.AddUninitialized(f, cap, 8);
    if (idx != 0xFFFFFFFFu) {
        void* data = self->data;
        void** slot = (void**)((char*)data + (uint64_t)idx * 8);
        if (slot) {
            *slot = obj;
            if (obj)
                _InterlockedIncrement((long*)((char*)obj + 8));
        }
    }
    return idx;
}
}   // namespace f4m_14005cea0

// @f4 0x14005cf10
// BSTArray<hkRefPtr<hknpShape const >,BSTArrayHeapAllocator>::Add<hkRefPtr<hknpShape> >   bstarray.inl:629
namespace f4m_14005cf10 {
extern "C" long _InterlockedCompareExchange(long*, long, long);

class RObj {
public:
    virtual void Unk0();
    virtual void Unk1();
    virtual void Unk2();
    virtual void Destroy();
    union RefCountWord {
        uint32_t value;
        struct { uint16_t referenceCount; uint16_t memSizeAndFlags; };
    };
    RefCountWord refCount;
};

struct ArrayContainer {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

extern "C" void BSTArray_ConstructItems(ArrayContainer* container, uint32_t index, uint32_t count, RObj** object);

uint32_t BSTArray_Add(ArrayContainer* container, RObj** outObject)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&container->allocator);
    uint32_t index = container->array.AddUninitialized(functor, container->allocator.capacity, 8);

    if (index != 0xFFFFFFFFu) {
        RObj* object = *outObject;
        if (object != nullptr) {
            if (object->refCount.memSizeAndFlags != 0) {
                uint32_t oldValue;
                uint32_t newValue;
                do {
                    oldValue = object->refCount.value;
                    newValue = (oldValue & 0xFFFF0000u) | ((oldValue + 1u) & 0xFFFFu);
                } while (_InterlockedCompareExchange((long*)&object->refCount.value, (long)newValue, (long)oldValue) != (long)oldValue);
            }
        }
        RObj* stored = *outObject;
        BSTArray_ConstructItems(container, index, 1, &stored);
    }

    RObj* oldObject = *outObject;
    if (oldObject != nullptr) {
        if (oldObject->refCount.memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = oldObject->refCount.value;
                newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1u) & 0xFFFFu);
            } while (_InterlockedCompareExchange((long*)&oldObject->refCount.value, (long)newValue, (long)oldValue) != (long)oldValue);
            if ((uint16_t)newValue == 0)
                oldObject->Destroy();
        }
    }
    *outObject = nullptr;
    return index;
}
}   // namespace f4m_14005cf10

// @f4 0x14005d030
// BSTArray<hkRefPtr<hknpShape const >,BSTArrayHeapAllocator>::ConstructItems<hkRefPtr<hknpShape> >   bstarray.inl:1352
namespace f4m_14005d030 {
// addr: 0x14005d030
// src: public symbol name, PC_PDB_2019 0x14005d030

inline void* operator new(size_t, void* apPlace) throw() { return apPlace; }
inline void operator delete(void*, void*) throw() {}

struct hkReferencedObject_14005d030
{
    virtual ~hkReferencedObject_14005d030() {}
    virtual void unk08() {}
    virtual void unk10() {}
    virtual void deleteThisReferencedObject() {}

    union
    {
        mutable volatile long m_memSizeAndRefCount;
        struct
        {
            uint16_t m_refCount;
            uint16_t m_memSize;
        };
    };

    void addReference() const
    {
        if (m_memSize != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference() const
    {
        if (m_memSize != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
            {
                const_cast<hkReferencedObject_14005d030*>(this)->deleteThisReferencedObject();
            }
        }
    }
};

struct hknpShape_14005d030 : public hkReferencedObject_14005d030
{
};

template <class T>
struct hkRefPtr_14005d030
{
    T* m_pntr;

    hkRefPtr_14005d030(const hkRefPtr_14005d030& rp)
    {
        T* p = rp.m_pntr;
        if (p)
        {
            p->addReference();
        }
        m_pntr = p;
    }

    template <class U>
    hkRefPtr_14005d030(const hkRefPtr_14005d030<U>& rp)
    {
        U* p = rp.m_pntr;
        if (p)
        {
            p->addReference();
        }
        m_pntr = p;
    }

    ~hkRefPtr_14005d030()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

struct BSTArray_14005d030 : public BSTArrayHeapAllocator, public BSTArrayBase
{
    void BSTArray_ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, hkRefPtr_14005d030<hknpShape_14005d030> aP0);
};

void BSTArray_14005d030::BSTArray_ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, hkRefPtr_14005d030<hknpShape_14005d030> aP0)
{
    hkRefPtr_14005d030<const hknpShape_14005d030>* pDest = (hkRefPtr_14005d030<const hknpShape_14005d030>*)data + aiStartIndex;
    if (aiCount)
    {
        size_t i = aiCount;
        do
        {
            if (pDest)
            {
                new (pDest) hkRefPtr_14005d030<const hknpShape_14005d030>(aP0);
            }
            ++pDest;
        } while (--i);
    }
}
}   // namespace f4m_14005d030

// @f4 0x14005d0f0
// BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>::ForEach<<lambda_0396717859a9702d302b49f5dc494655> >   bstarray.h:712
namespace f4m_14005d0f0 {
void* bhkNPCollisionObject_GetBody(void* obj);

struct Bounds_14005d0f0
{
    __m128 lo;
    __m128 hi;
};

class BoundSource_14005d0f0
{
public:
    virtual void Dummy00();
    virtual void Dummy08();
    virtual void Dummy10();
    virtual void Dummy18();
    virtual void Dummy20();
    virtual void Dummy28();
    virtual void GetBounds(void* node, Bounds_14005d0f0* out);
};

struct Node_14005d0f0
{
    char pad00[0x48];
    BoundSource_14005d0f0* source; // 0x48
};

struct ObjList_14005d0f0
{
    void** data;        // 0x00
    uint32_t capacity;  // 0x08
    uint32_t pad0c;
    uint32_t size;      // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

int BSTArray_ForEach(ObjList_14005d0f0* list, Bounds_14005d0f0** accum)
{
    void** it = list->begin();
    void** last = list->end();
    for (; it != last; ++it)
    {
        if (*it)
        {
            Node_14005d0f0* node = (Node_14005d0f0*)bhkNPCollisionObject_GetBody(*it);
            if (node && node->source)
            {
                Bounds_14005d0f0 b;
                node->source->GetBounds(node, &b);
                Bounds_14005d0f0* a = *accum;
                a->lo = _mm_min_ps(a->lo, b.lo);
                a->hi = _mm_max_ps(a->hi, b.hi);
            }
        }
    }
    return 1;
}
}   // namespace f4m_14005d0f0

// @f4 0x14005d240
// BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>::ForEach<<lambda_c751aa8412700416a7fb95fd9a8f4f62> >   bstarray.h:700
namespace f4m_14005d240 {
class FUN_14005d240Target;

class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
};

class FUN_14005d240Target;

class ObjectArray
{
public:
    Element** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t BSTArray_ForEach_2(ObjectArray* object)
{
    Element** current = object->count == 0 ? 0 : object->items;
    Element** end = object->count == 0 ? 0 : object->items + object->count;
    for (; current != end; ++current)
    {
        Element* element = *current;
        element->unknown178();
    }
    return 1;
}
}   // namespace f4m_14005d240

// @f4 0x14005d2a0
// BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>::ForEach<<lambda_d499f39cd3b2d9ff8e32d0af790a3e0d> >   bstarray.h:700
namespace f4m_14005d2a0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class NiAVObject;
class hknpWorld;

class bhkNPCollisionObject
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V0a();
    virtual void V0b();
    virtual void V0c();
    virtual void V0d();
    virtual void V0e();
    virtual void V0f();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V1a();
    virtual void V1b();
    virtual void V1c();
    virtual void V1d();
    virtual void V1e();
    virtual void V1f();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void SetSceneObject(NiAVObject* apObj);
    virtual void V29();
    virtual void V2a();
    virtual void V2b();
    virtual void V2c();
    virtual void V2d();
    virtual void SetWorld(void* apWorld);

    unsigned int m_uiRefCount;
    unsigned int pad0c;
    NiAVObject* m_pkSceneObject;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
    T* operator->() const { return m_pObject; }
};

struct Functor
{
    void* pWorld;
    void operator()(const NiPointer<bhkNPCollisionObject>& p) const
    {
        bhkNPCollisionObject* obj = p.m_pObject;
        NiAVObject* save = obj->m_pkSceneObject;
        obj->SetSceneObject(0);
        obj->SetWorld(pWorld);
        obj->SetSceneObject(save);
    }
};

struct It { NiPointer<bhkNPCollisionObject>* p; It(NiPointer<bhkNPCollisionObject>* a) : p(a) {} bool operator!=(const It& o) const { return p != o.p; } void operator++() { ++p; } NiPointer<bhkNPCollisionObject>& operator*() const { return *p; } };
struct PtrArray
{
    NiPointer<bhkNPCollisionObject>* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
    It begin() { return !size ? 0 : data; }
    It end() { return !size ? 0 : data + size; }
};

// src: PC_PDB_2019 0x14005d2a0
BSContainer::ForEachResult BSTArray_ForEach_3(PtrArray* self, const Functor& functor)
{
    for (It it = self->begin(), e = self->end(); it != e; ++it)
        functor(*it);
    return BSContainer::kContinue;
}
}   // namespace f4m_14005d2a0

// @f4 0x14005d340
// hkArrayUtil::construct<hknpMaterial>   hkarrayutil.inl:15
namespace f4m_14005d340 {
extern "C" void hknpMaterial_ctor(void*);
void hkArrayUtil_construct(void* p, int32_t n)
{
    if (n <= 0) return;
    uint64_t i = (uint32_t)n;
    do {
        if (p) hknpMaterial_ctor(p);
        p = (char*)p + 0x50;
    } while (--i);
}
}   // namespace f4m_14005d340

// @f4 0x14005d4c0
// hkArrayUtil::constructWithCopy<hknpMaterial>   hkarrayutil.inl:33
namespace f4m_14005d4c0 {
extern "C" void hknpMaterial_ctor_2(void*, void*);
void hkArrayUtil_constructWithCopy(void* p, int32_t n, void* arg)
{
    if (n <= 0) return;
    uint64_t i = (uint32_t)n;
    do {
        if (p) hknpMaterial_ctor_2(p, arg);
        p = (char*)p + 0x50;
    } while (--i);
}
}   // namespace f4m_14005d4c0

// @f4 0x14005d530
// hkArrayUtil::destruct<hknpMinMaxQuadTree::MinMaxLevel>   hkarrayutil.inl:66
namespace f4m_14005d530 {
// addr: 0x14005d530
// src: public symbol name, PC_PDB_2019 0x14005d530

class hkMemoryAllocator_14005d530 {
public:
    virtual void unk00();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator_14005d530 {
    struct Allocator : public hkMemoryAllocator_14005d530 {
    };
    static hkMemoryAllocator_14005d530& getAllocator_14005d530();
};

extern hkContainerHeapAllocator_14005d530::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator_14005d530& hkContainerHeapAllocator_14005d530::getAllocator_14005d530()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct hkArrayUint32_14005d530 {
    uint32_t* m_data;
    int m_size;
    int m_capacityAndFlags;

    inline ~hkArrayUint32_14005d530()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocator_14005d530::getAllocator_14005d530().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * 4);
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct MinMaxLevel_14005d530 {
    hkArrayUint32_14005d530 m_minMaxData;
    uint16_t m_xRes;
    uint16_t m_zRes;
};

void hkArrayUtil_destruct(MinMaxLevel_14005d530* t, int n)
{
    for (int i = n - 1; i >= 0; --i)
        t[i].~MinMaxLevel_14005d530();
}
}   // namespace f4m_14005d530

// @f4 0x14005d660
// hkArrayUtil::destruct<hkRefPtr<hkReferencedObject const > >   hkarrayutil.inl:66
namespace f4m_14005d660 {
// hkArrayUtil_destruct_2: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_2(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_2<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_14005d660

// @f4 0x14005d6e0
// hkArrayUtil::destruct<hknpConstraintCinfo>   hkarrayutil.inl:66
namespace f4m_14005d6e0 {
// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// class key unknown (no RTTI)
class hknpConstraintCinfo {
public:
    hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
    uint8_t pad08[0x10];  // src: reasoned (the loop step)
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Destroys count items, the last first.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayUtil::destruct<hknpConstraintCinfo>(hknpConstraintCinfo* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
{
    for (int i = count - 1; i >= 0; i--) {
        elements[i].~hknpConstraintCinfo();
    }
}
}   // namespace f4m_14005d6e0

// @f4 0x14005d760
// hkArrayUtil::destruct<hknpMaterial>   hkarrayutil.inl:66
namespace f4m_14005d760 {
// A plain pointer to a constant string; its destructor lives in another unit.
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_pString;           // 0x00
};

// The physical properties of one collision material.
class hknpMaterial
{
public:
    ~hknpMaterial() {}

    hkStringPtr m_name;              // 0x00
    uint32_t m_isExclusive;          // 0x08
    uint32_t m_flags;                // 0x0c
    uint8_t m_triggerType;           // 0x10
    uint8_t m_triggerManifoldTolerance;  // 0x11
    uint16_t m_dynamicFriction;      // 0x12
    uint16_t m_staticFriction;       // 0x14
    uint16_t m_restitution;          // 0x16
    uint64_t m_unk18;                // 0x18
    uint64_t m_unk20;                // 0x20
    uint64_t m_unk28;                // 0x28
    uint64_t m_unk30;                // 0x30
    uint64_t m_unk38;                // 0x38
    uint64_t m_unk40;                // 0x40
    uint64_t m_unk48;                // 0x48
};

namespace hkTrait {

template <int N> struct TraitBool
{
};

}

class hkArrayUtil
{
public:
    template <class T>
    static void destruct(T* t, int n, hkTrait::TraitBool<0>);

    int m_dummy;                     // 0x00
};

// Destroys n elements in place, newest first.
template <class T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
    for (int i = n - 1; i >= 0; --i)
        t[i].~T();
}

template void hkArrayUtil::destruct<hknpMaterial>(hknpMaterial* t, int n, hkTrait::TraitBool<0>);
}   // namespace f4m_14005d760

// @f4 0x14005d8b0
// hkObjectResource::stealContents<hknpShape>   hkobjectresource.h:43
namespace f4m_14005d8b0 {
class DispatchInterface14005d8b0_1c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t hknpShape_staticClass();
uint64_t hkClass_getName(uint64_t);
typedef uint64_t (*HelperCallback14005d8b0_4e)(uint64_t, uint64_t, uint64_t);

extern uint64_t hkSingleton_s_instance;

void hkObjectResource_stealContents(uint64_t arg1)
{
    const uint64_t value1 = hkSingleton_s_instance;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14005d8b0_1c*>(value1)->Invoke();
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult2 = hknpShape_staticClass();
    const uint64_t callResult3 = hkClass_getName(callResult2);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value4 + 0x48);
    reinterpret_cast<HelperCallback14005d8b0_4e>(value7)(arg1, callResult3, callResult1);
    return;
}
}   // namespace f4m_14005d8b0

// @f4 0x14005d910
// BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>::BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14005d910 {
// BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::BSTArray  // src: PDB 1.10.155
// Initializes the heap allocator base and the array-state base.

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);  // src: PDB 1.10.155
void BSTArrayBase_ctor(BSTArrayBase* arrayBase);           // src: PDB 1.10.155

struct BSTArrayObj {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

BSTArrayObj* BSTArray_ctor(BSTArrayObj* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14005d910

// @f4 0x14005dd00
// hkAabb::hkAabb   hkaabb.h:25
namespace f4m_14005dd00 {
// Returns the given object unchanged.
void* hkAabb_ctor(void* object)
{
    return object;
}
}   // namespace f4m_14005dd00

// @f4 0x14005dd10
// hkQuaternionf::hkQuaternionf
namespace f4m_14005dd10 {
// src: reasoned - copies an aligned packed vector and returns the destination.
__m128* CopyAlignedVector(__m128* destination, const __m128* source)
{
    *destination = *source;
    return destination;
}
}   // namespace f4m_14005dd10

// @f4 0x14005dd20
// `anonymous namespace'::hknpBSHeightFieldShape::hknpBSHeightFieldShape   cellhfcollision.cpp:33
namespace f4m_14005dd20 {
extern "C" {
void hknpHeightFieldShape_ctor(void* shape, const void* config);
void hknpHeightFieldShape_buildMinMaxTree(void* shape);
extern const uintptr_t DAT_142c4cc98[];
}

// src: hknpBSHeightFieldShape vtable; initializes the height field shape.
void* InitializeBSHeightFieldShape(void* shape, const void* config,
                                   const void* heights, const void* materials,
                                   float heightScale)
{
    uint8_t* object = static_cast<uint8_t*>(shape);
    const uint8_t* settings = static_cast<const uint8_t*>(config);

    hknpHeightFieldShape_ctor(shape, config);
    const uintptr_t* vtable = DAT_142c4cc98;
    *reinterpret_cast<float*>(object + 0x104) = heightScale;
    *reinterpret_cast<const uintptr_t**>(object) = vtable;
    *reinterpret_cast<const void**>(object + 0xf0) = heights;
    *reinterpret_cast<const void**>(object + 0xf8) = materials;
    *reinterpret_cast<uint32_t*>(object + 0x108) =
        *reinterpret_cast<const uint32_t*>(settings + 0x20);
    *reinterpret_cast<uint32_t*>(object + 0x100) =
        *reinterpret_cast<const uint32_t*>(settings + 0x24) - 1;
    hknpHeightFieldShape_buildMinMaxTree(shape);
    return shape;
}
}   // namespace f4m_14005dd20

// @f4 0x14005ddb0
// hknpBodyCinfo::hknpBodyCinfo
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_14005ddb0 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    hkReferencedObject(const hkReferencedObject&) : m_memSizeAndRefCount(0xffff0001) {}

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
struct hkVector4f {
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// A rotation.  src: modding community (Buffout 4 PDB)
struct hkQuaternionf {
    hkVector4f m_vec;
};
class hknpShape;
// A rotation matrix as three columns.  src: modding community (Buffout 4 PDB)
struct hkRotationf {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};
// A rotation and a translation.  src: modding community (Buffout 4 PDB)
struct hkTransformf {
    hkRotationf m_rotation;
    hkVector4f m_translation;
};
// Havok's bit flags stored in a smaller integer.  src: modding community (Havok headers)
template <typename BITS, typename STORAGE>
struct hkFlags {
    STORAGE m_storage;
};
// Small id types of the physics system.  src: PC_PDB_2019 (type names); layouts src: reasoned
struct hknpCollisionFlags {
    unsigned int m_storage;
};
struct hknpBodyId {
    unsigned int m_serialAndIndex;
};
struct hknpMotionId {
    unsigned int m_value;
};
struct hknpMaterialId {
    unsigned short m_value;
};
struct hknpBodyQualityId {
    unsigned char m_value;
};

// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    hkStringPtr(const hkStringPtr& strRef);
    const char* m_stringAndFlag;
};
class hknpShape;
class hkLocalFrame : public hkReferencedObject {
};
namespace hknpBodyFlags {
enum SpuFlagsEnum { FORCE_NARROW_PHASE_PPU = 1 };
}

// The settings a body is made from.  src: PC_PDB_2019 (class name, field names and types of 0x14005ddb0)
class hknpBodyCinfo {
public:
    // The game's copy is the one the compiler writes: every member in order.  src: PC_PDB_2019 0x14005ddb0
    hknpBodyCinfo(const hknpBodyCinfo& other);

    const hknpShape* m_shape;                                     // +00
    hknpBodyId m_reservedBodyId;                                  // +08
    hknpMotionId m_motionId;                                      // +0C
    hknpBodyQualityId m_qualityId;                                // +10
    hknpMaterialId m_materialId;                                  // +12
    unsigned int m_collisionFilterInfo;                           // +14
    hknpCollisionFlags m_flags;                                   // +18
    float m_collisionLookAheadDistance;                           // +1C
    hkStringPtr m_name;                                           // +20
    unsigned __int64 m_userData;                                  // +28
    hkVector4f m_position;                                        // +30
    hkQuaternionf m_orientation;                                  // +40
    hkFlags<hknpBodyFlags::SpuFlagsEnum, unsigned char> m_spuFlags;  // +50
    hkRefPtr<hkLocalFrame> m_localFrame;                          // +58
};

// src: PC_PDB_2019 0x14005ddb0
hknpBodyCinfo::hknpBodyCinfo(const hknpBodyCinfo& other) :
    m_shape(other.m_shape), m_reservedBodyId(other.m_reservedBodyId), m_motionId(other.m_motionId),
    m_qualityId(other.m_qualityId), m_materialId(other.m_materialId), m_collisionFilterInfo(other.m_collisionFilterInfo),
    m_flags(other.m_flags), m_collisionLookAheadDistance(other.m_collisionLookAheadDistance), m_name(other.m_name),
    m_userData(other.m_userData), m_position(other.m_position), m_orientation(other.m_orientation),
    m_spuFlags(other.m_spuFlags), m_localFrame(other.m_localFrame)
{
}
}   // namespace f4m_14005ddb0
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14005de80
// hknpPhysicsSystemData::hknpPhysicsSystemData   hknpphysicssystem.h:30
namespace f4m_14005de80 {
struct Member70
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	volatile unsigned int u8;
	char pad0c[0x4];
	volatile unsigned __int64 u10;
	volatile unsigned int u18;
	volatile unsigned int u1c;
	volatile unsigned __int64 u20;
	volatile unsigned int u28;
	volatile unsigned int u2c;
	volatile unsigned __int64 u30;
	volatile unsigned int u38;
	volatile unsigned int u3c;
	volatile unsigned __int64 u40;
	volatile unsigned int u48;
	volatile unsigned int u4c;
	volatile unsigned __int64 u50;
	volatile unsigned int u58;
	volatile unsigned int u5c;
	volatile unsigned __int64 u60;
	volatile unsigned int u68;
	volatile unsigned int u6c;
	Member70 k70;
};
extern void* DAT_142c4cc50[];
void hkStringPtr_ctor(void* apThis);

Object* hknpPhysicsSystemData_ctor(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = DAT_142c4cc50;
	apThis->u1c = 0x80000000;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u2c = 0x80000000;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u3c = 0x80000000;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u4c = 0x80000000;
	apThis->u50 = 0;
	apThis->u58 = 0;
	apThis->u5c = 0x80000000;
	apThis->u60 = 0;
	apThis->u68 = 0;
	apThis->u6c = 0x80000000;
	hkStringPtr_ctor(&apThis->k70);
	return apThis;
}
}   // namespace f4m_14005de80

// @f4 0x14005df10
// BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14005df10 {
struct RefBase_14005df10 {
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

struct ScrapArr_14005df10 {
    RefBase_14005df10** data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_14005df10::BSTArray_dtor() {
    RefBase_14005df10** p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (*p) {
                    (*p)->DecRefCount();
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
}   // namespace f4m_14005df10

// @f4 0x14005dfc0
// hkArray<unsigned short,hkContainerHeapAllocator>::~hkArray<unsigned short,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14005dfc0 {
extern "C" void* hkContainerHeapAllocator_s_alloc;
typedef void (*Fn)(void*, void*, uint32_t);

struct Arr {
    void* data;
    uint32_t f8;
    uint32_t flags;
};

void hkArray_dtor(Arr* self)
{
    uint32_t n = self->flags;
    self->f8 = 0;
    if ((int)n >= 0) {
        ((Fn*)hkContainerHeapAllocator_s_alloc)[4]((void*)&hkContainerHeapAllocator_s_alloc, self->data, (n & 0x3fffffffu) * 2u);
    }
    self->data = nullptr;
    self->flags = 0x80000000u;
}
}   // namespace f4m_14005dfc0

// @f4 0x14005e020
// hkArray<unsigned int,hkContainerHeapAllocator>::~hkArray<unsigned int,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14005e020 {
// Empties an hkArray of 4-byte elements and gives its buffer back to the container allocator, unless the array
// does not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}


// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArray_dtor_2();

    uint32_t* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArray_dtor_2()
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        ContainerAllocator().BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(uint32_t));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace f4m_14005e020

// @f4 0x14005e080
// hkArray<hknpMinMaxQuadTree::MinMaxLevel,hkContainerHeapAllocator>::~hkArray<hknpMinMaxQuadTree::MinMaxLevel,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14005e080 {
struct HavokAllocator
{
    virtual void AllocateBlock();
    virtual void FreeBlock();
    virtual void AllocateBuffer();
    virtual void ReallocateBuffer();
    virtual void FreeBuffer(void* memory, uint32_t bytes);
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;

template <class T>
struct HavokArray
{
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    void ClearAndFree()
    {
        int32_t capacity = capacityAndFlags;
        size = 0;
        if (capacity >= 0)
        {
            HavokAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
            allocator->FreeBuffer(data, (capacity & 0x3fffffff) * static_cast<uint32_t>(sizeof(T)));
        }
        data = 0;
        capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

struct ArrayEntry : HavokArray<uint32_t>
{
    uint64_t metadata;
};

void hkArray_dtor_3(HavokArray<ArrayEntry>* array)
{
    ArrayEntry* entries = array->data;
    for (ptrdiff_t index = array->size - 1; index >= 0; --index)
        entries[index].ClearAndFree();

    array->ClearAndFree();
}
}   // namespace f4m_14005e080

// @f4 0x14005e220
// hkArray<hknpMotionCinfo,hkContainerHeapAllocator>::~hkArray<hknpMotionCinfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14005e220 {
extern "C" void* hkContainerHeapAllocator_s_alloc;
typedef void (*Fn)(void*, void*, uint32_t);

struct Arr {
    void* data;
    uint32_t f8;
    uint32_t flags;
};

void hkArray_dtor_4(Arr* self)
{
    uint32_t n = self->flags;
    self->f8 = 0;
    if ((int)n >= 0) {
        ((Fn*)hkContainerHeapAllocator_s_alloc)[4]((void*)&hkContainerHeapAllocator_s_alloc, self->data, (n & 0x3fffffffu) * 0x70);
    }
    self->data = nullptr;
    self->flags = 0x80000000u;
}
}   // namespace f4m_14005e220

// @f4 0x14005e280
// hkArray<hkRefPtr<hkReferencedObject const >,hkContainerHeapAllocator>::~hkArray<hkRefPtr<hkReferencedObject const >,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14005e280 {
// A reference-counted object: the low 16 bits of the counter word count references.
struct Referenced_14005e280
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void Destroy(); // slot 3

    void RemoveReference()
    {
        if (memSize != 0)
        {
            uint32_t oldValue;
            uint32_t newValue;
            do
            {
                oldValue = counter;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(&counter, newValue, oldValue)) != oldValue);
            if ((newValue & 0xFFFF) == 0)
            {
                Destroy();
            }
        }
    }

    union
    {
        volatile long counter; // 0x08
        struct
        {
            uint16_t references; // 0x08
            uint16_t memSize;    // 0x0A, zero for objects that are never freed
        };
    };
};

struct Allocator_14005e280
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void Free(void* block, int32_t size); // slot 4
};

extern Allocator_14005e280 hkContainerHeapAllocator_s_alloc;

inline Allocator_14005e280& GetAllocator_14005e280()
{
    return hkContainerHeapAllocator_s_alloc;
}

// A counted pointer to such an object.
struct RefPtr_14005e280
{
    void Release()
    {
        if (object)
        {
            object->RemoveReference();
        }
        object = NULL;
    }

    Referenced_14005e280* object;
};

struct Array_14005e280
{
    void hkArray_dtor_5();

    RefPtr_14005e280*      data;             // 0x00
    int32_t                size;             // 0x08
    int32_t                capacityAndFlags; // 0x0C, negative when the storage is not owned
};

// Releases every element, last first, then frees the storage.
void Array_14005e280::hkArray_dtor_5()
{
    RefPtr_14005e280* elements = data;
    for (int32_t i = size - 1; i >= 0; --i)
    {
        elements[i].Release();
    }
    size = 0;
    if (capacityAndFlags >= 0)
    {
        GetAllocator_14005e280().Free(data, (capacityAndFlags & 0x3FFFFFFF) * sizeof(RefPtr_14005e280));
    }
    data = NULL;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14005e280

// @f4 0x14005e350
// hkArray<hknpConstraintCinfo,hkContainerHeapAllocator>::~hkArray<hknpConstraintCinfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14005e350 {
// hkArray<hknpConstraintCinfo, hkContainerHeapAllocator>::~hkArray
// src: PDB 1.10.155 0x14005e350

// A reference-counted object. Only the counts and the virtual slot that runs
// when the last reference goes are needed here.
class hkReferencedObject
{
public:
    virtual void m_unk00();
    virtual void m_unk08();
    virtual void m_unk10();
    virtual void DeleteThis();  // +0x18

    union RefCount
    {
        uint32_t m_value;
        struct
        {
            uint16_t m_refCount;
            uint16_t m_derefCount;
        } m_parts;
    } m_count;  // +0x8
};

// One element of the array. The first pointer is its only non-trivial member.
struct hknpConstraintCinfo
{
    hkReferencedObject* m_constraint;  // +0x0
    uint32_t m_constraintType;         // +0x8
    uint32_t m_bodyA;                  // +0xc
    uint32_t m_bodyB;                  // +0x10
    uint32_t m_flags;                  // +0x14
};

// The allocator interface. Slot 4 (+0x20) frees a block.
class hkMemoryAllocator
{
public:
    virtual void m_unk00();
    virtual void m_unk08();
    virtual void m_unk10();
    virtual void m_unk18();
    virtual void Deallocate(void* block, int numBytes);  // +0x20
};

// The heap allocator singleton, which overrides the free slot.
class hkContainerHeapAllocator : public hkMemoryAllocator
{
public:
    virtual void Deallocate(void* block, int numBytes);  // +0x20
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct hkArray
{
    hknpConstraintCinfo* m_data;  // +0x0
    int m_size;                   // +0x8
    int m_capacityAndFlags;       // +0xc
};

void hkArray_dtor_6(hkArray* self)
{
    hknpConstraintCinfo* data = self->m_data;
    for (int i = self->m_size - 1; i >= 0; --i)
    {
        hknpConstraintCinfo* element = &data[i];
        hkReferencedObject* object = element->m_constraint;
        if (object != 0 && object->m_count.m_parts.m_derefCount != 0)
        {
            uint32_t oldValue;
            uint32_t newValue;
            do
            {
                oldValue = object->m_count.m_value;
                newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
            }
            while (_InterlockedCompareExchange(reinterpret_cast<long*>(&object->m_count.m_value),
                                               static_cast<long>(newValue),
                                               static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                object->DeleteThis();
            }
        }
        element->m_constraint = 0;
    }

    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000) == 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.Deallocate(self->m_data,
                             (self->m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hknpConstraintCinfo)));
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14005e350

// @f4 0x14005e420
// hkArray<hknpMaterial,hkContainerHeapAllocator>::~hkArray<hknpMaterial,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14005e420 {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Element_14005e420
{
    ~Element_14005e420() throw();
    char data[0x50];
};

void hkStringPtr_dtor(Element_14005e420* self) throw();

Element_14005e420::~Element_14005e420() throw()
{
    hkStringPtr_dtor(this);
}

struct hkArray_14005e420
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void hkArray_dtor_7();

    Element_14005e420* m_data;      // 0x00
    int m_size;                     // 0x08
    int m_capacityAndFlags;         // 0x0c
};

void hkArray_14005e420::hkArray_dtor_7()
{
    Element_14005e420* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~Element_14005e420();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(Element_14005e420));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_14005e420

// @f4 0x14005e4b0
// hkArray<hknpMotionProperties,hkContainerHeapAllocator>::~hkArray<hknpMotionProperties,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14005e4b0 {
// Empties an hkArray of 64-byte elements and gives its buffer back to the container allocator, unless the array
// does not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element64
{
    unsigned char unknown000[0x40];
};

// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArray_dtor_8();

    Element64* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArray_dtor_8()
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        ContainerAllocator().BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element64));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace f4m_14005e4b0

// @f4 0x14005e5a0
// hkRefPtr<hkReferencedObject const >::~hkRefPtr<hkReferencedObject const >   hkrefptr.inl:61
namespace f4m_14005e5a0 {
struct FUN_14005e5a0_Object {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Destroy();
    volatile long bits;
};

// Drops a reference held by the pointer: atomically decrements the low 16-bit count and destroys the object at zero.
void hkRefPtr_dtor(FUN_14005e5a0_Object** pointer)
{
    FUN_14005e5a0_Object* object = *pointer;
    if (object && *((uint16_t*)&object->bits + 1)) {
        long oldBits;
        long newBits;
        do {
            oldBits = object->bits;
            newBits = (oldBits & 0xffff0000) | ((oldBits - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&object->bits, newBits, oldBits) != oldBits);
        if ((uint16_t)newBits == 0) {
            object->Destroy();
        }
    }
    *pointer = 0;
}
}   // namespace f4m_14005e5a0

// @f4 0x14005e600
// hkRefPtr<hkLocalFrame>::~hkRefPtr<hkLocalFrame>   hkrefptr.inl:61
namespace f4m_14005e600 {
class hkClass;

class hkReferencedObject14005e600 {
public:
    virtual ~hkReferencedObject14005e600();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields14005e600 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields14005e600 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_14005e600(hkReferencedObject14005e600*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject14005e600* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_14005e600

// @f4 0x14005e660
// hkRefPtr<hkObjectResource>::~hkRefPtr<hkObjectResource>   hkrefptr.inl:61
namespace f4m_14005e660 {
class hkClass;

class hkReferencedObject14005e660 {
public:
    virtual ~hkReferencedObject14005e660();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields14005e660 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields14005e660 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_14005e660(hkReferencedObject14005e660*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject14005e660* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_14005e660

// @f4 0x14005e6c0
// hkRefPtr<hknpShape>::~hkRefPtr<hknpShape>   hkrefptr.inl:61
namespace f4m_14005e6c0 {
class hkClass;

class hkReferencedObject14005e6c0 {
public:
    virtual ~hkReferencedObject14005e6c0();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields14005e6c0 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields14005e6c0 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_14005e6c0(hkReferencedObject14005e6c0*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject14005e6c0* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_14005e6c0

// @f4 0x14005e720
// hkRefPtr<hkpConstraintData>::~hkRefPtr<hkpConstraintData>   hkrefptr.inl:61
namespace f4m_14005e720 {
class hkClass;

class hkReferencedObject14005e720 {
public:
    virtual ~hkReferencedObject14005e720();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields14005e720 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields14005e720 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_14005e720(hkReferencedObject14005e720*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject14005e720* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_14005e720

// @f4 0x14005e780
// hknpSparseCompactMap<unsigned short>::~hknpSparseCompactMap<unsigned short>
namespace f4m_14005e780 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int32_t size);
    virtual void blockFree(void* memory, int32_t size);
    virtual void* bufAlloc(int32_t& size);
    virtual void bufFree(void* memory, int32_t size);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template<class T> struct hkArray {
    __forceinline void clearAndDeallocate() {
        size = 0;
        if (capacityAndFlags >= 0) {
            hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
            allocator->bufFree(data, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct IndexArrays {
    void hknpSparseCompactMap_dtor();

    uint64_t unk00;
    hkArray<uint16_t> first;
    hkArray<uint16_t> second;
};

// Frees both index arrays.
void IndexArrays::hknpSparseCompactMap_dtor() {
    second.clearAndDeallocate();
    first.clearAndDeallocate();
}
}   // namespace f4m_14005e780

// @f4 0x14005e810
// hknpMinMaxQuadTree::MinMaxLevel::~MinMaxLevel
namespace f4m_14005e810 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hknpMinMaxQuadTree_MinMaxLevel_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14005e810

// @f4 0x14005e890
// `anonymous namespace'::hknpBSHeightFieldShape::~hknpBSHeightFieldShape   cellhfcollision.cpp:38
namespace f4m_14005e890 {
struct Member30
{
	char data[0x80];
};

struct Memberb0
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	Member30 k30;
	Memberb0 kb0;
};
extern void* DAT_142c4cc98[];
void hknpMinMaxQuadTree_dtor(void* apThis);
void hknpSparseCompactMap_dtor(void* apThis);
void hknpShape_dtor(Object* apThis);

void hknpBSHeightFieldShape_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c4cc98;
	hknpMinMaxQuadTree_dtor(&apThis->kb0);
	hknpSparseCompactMap_dtor(&apThis->k30);
	hknpShape_dtor(apThis);
}
}   // namespace f4m_14005e890

// @f4 0x14005e8d0
// hknpBodyCinfo::~hknpBodyCinfo
namespace f4m_14005e8d0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

struct HavokReferenceOwnerPart_14005e8d0;
// destructor of the member at +0x20
void hkStringPtr_dtor(HavokReferenceOwnerPart_14005e8d0* part);

// The member at +0x20.  src: reasoned
struct HavokReferenceOwnerPart_14005e8d0 {
    uint8_t data[0x38];
};

// An object with a member at +0x20 and an hkRefPtr<T> at +0x58.  src: reasoned
struct HavokReferenceOwner_14005e8d0 {
    void Release();

    uint8_t unk00[0x20];
    HavokReferenceOwnerPart_14005e8d0 part;
    hkReferencedObject* object;
};

// src: reasoned name (drops the held reference, then destroys the member at +0x20)
void HavokReferenceOwner_14005e8d0::Release()
{
    if (object)
        object->removeReference();
    object = 0;
    hkStringPtr_dtor(&part);
}
}   // namespace f4m_14005e8d0

// @f4 0x14005e930
// hknpCompositeShape::~hknpCompositeShape
namespace f4m_14005e930 {
extern "C" {
    void hknpSparseCompactMap_dtor(void* a);
    void* hknpShape_dtor(void* a);
}

void* hknpCompositeShape_dtor(char* self)
{
    hknpSparseCompactMap_dtor(self + 0x30);
    return hknpShape_dtor(self);
}
}   // namespace f4m_14005e930

// @f4 0x14005e950
// hknpConstraintCinfo::~hknpConstraintCinfo
namespace f4m_14005e950 {
class hkClass;

class hkReferencedObject14005e950 {
public:
    virtual ~hkReferencedObject14005e950();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields14005e950 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields14005e950 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_14005e950(hkReferencedObject14005e950*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject14005e950* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_14005e950

// @f4 0x14005e9b0
// hknpHeightFieldShape::~hknpHeightFieldShape
namespace f4m_14005e9b0 {
extern "C" {
    void hknpMinMaxQuadTree_dtor(void* a);
    void hknpSparseCompactMap_dtor(void* a);
    void* hknpShape_dtor(void* a);
}
void* hknpHeightFieldShape_dtor(char* self)
{
    hknpMinMaxQuadTree_dtor(self + 0xb0);
    hknpSparseCompactMap_dtor(self + 0x30);
    return hknpShape_dtor(self);
}
}   // namespace f4m_14005e9b0

// @f4 0x14005e9e0
// hknpMinMaxQuadTree::~hknpMinMaxQuadTree
namespace f4m_14005e9e0 {
// Allocator interface; only the release slot is used here.
struct Allocator
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Free(void* memory, uint32_t size);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

inline void ReleaseMemory(void* memory, uint32_t size)
{
    Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->Free(memory, size);
}

// Growable array of 32-bit values; the capacity's top bit marks storage that must not be released.
struct ValueArray
{
    uint32_t* data;
    uint32_t size;
    int32_t capacity;
};

// An entry that owns a value array.
struct ArrayEntry
{
    ValueArray values;
    uint64_t reserved;
};

struct EntryArray
{
    ArrayEntry* data;
    uint32_t size;
    int32_t capacity;

    void hknpMinMaxQuadTree_dtor();
};

// Releases every entry's values, then the entry storage itself, leaving the array empty.
void EntryArray::hknpMinMaxQuadTree_dtor()
{
    ArrayEntry* entries = data;
    for (int64_t index = (int32_t)(size - 1); index >= 0; --index)
    {
        ValueArray& values = entries[index].values;
        int32_t valueCapacity = values.capacity;
        values.size = 0;
        if (valueCapacity >= 0)
        {
            ReleaseMemory(values.data, (valueCapacity & 0x3fffffff) * 4);
        }
        values.data = 0;
        values.capacity = (int32_t)0x80000000;
    }
    int32_t entryCapacity = capacity;
    size = 0;
    if (entryCapacity >= 0)
    {
        ReleaseMemory(data, (entryCapacity & 0x3fffffff) * 24);
    }
    data = 0;
    capacity = (int32_t)0x80000000;
}
}   // namespace f4m_14005e9e0

// @f4 0x14005eac0
// hkRefCountedProperties::operator new   hkrefcountedproperties.h:24
namespace f4m_14005eac0 {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
void hkRefCountedProperties_op_new()
{
    void* tls = __imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** obj = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*obj;
    ((void (*)(void*, uint32_t))vt[1])(obj, 0x10);
}
}   // namespace f4m_14005eac0

// @f4 0x14005eaf0
// hknpCompressedHeightFieldShape::operator new   hknpcompressedheightfieldshape.h:21
namespace f4m_14005eaf0 {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
void hknpCompressedHeightFieldShape_op_new(uint64_t a)
{
    void* tls = __imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** obj = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*obj;
    ((void (*)(void*, uint32_t))vt[1])(obj, (uint32_t)a);
}
}   // namespace f4m_14005eaf0

// @f4 0x14005eb20
// hknpPhysicsSystemData::operator new   hknpphysicssystem.h:26
namespace f4m_14005eb20 {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
void hknpPhysicsSystemData_op_new(uint64_t a)
{
    void* tls = __imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** obj = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*obj;
    ((void (*)(void*, uint32_t))vt[1])(obj, (uint32_t)a);
}
}   // namespace f4m_14005eb20

// @f4 0x14005eb60
// hknpMinMaxQuadTree::MinMaxLevel::operator delete   hknpminmaxquadtree.h:29
namespace f4m_14005eb60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(void* object, unsigned int size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    VirtualObject* unknown058;
};

void hknpMinMaxQuadTree_MinMaxLevel_op_delete(void* object)
{
    if (object == NULL)
        return;
    ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    unsigned int size = 0x18;
    void* target = object;
    threadData->unknown058->unknown010(target, size);
}
}   // namespace f4m_14005eb60

// @f4 0x14005eba0
// hknpBodyCinfo::operator delete   hknpbody.h:273
namespace f4m_14005eba0 {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
void hknpBodyCinfo_op_delete(void* p)
{
    if (!p) return;
    void* tls = __imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** obj = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*obj;
    ((void (*)(void*, void*, uint32_t))vt[2])(obj, p, 0x60);
}
}   // namespace f4m_14005eba0

// @f4 0x14005ebe0
// hknpConstraintCinfo::operator delete   hknpconstraintcinfo.h:22
namespace f4m_14005ebe0 {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
void hknpConstraintCinfo_op_delete(void* p)
{
    if (!p) return;
    void* tls = __imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** obj = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*obj;
    ((void (*)(void*, void*, uint32_t))vt[2])(obj, p, 0x18);
}
}   // namespace f4m_14005ebe0

// @f4 0x14005ec20
// hknpHeightFieldShape::operator delete   hknpheightfieldshape.h:74
namespace f4m_14005ec20 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_14005ec20 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls14005ec20 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpHeightFieldShape_op_delete(uint64_t a2);
};

void Cls14005ec20::hknpHeightFieldShape_op_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget_14005ec20* tgt = *(DispatchTarget_14005ec20**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_14005ec20

// @f4 0x14005ec70
// hknpMaterial::operator delete   hknpmaterial.h:77
namespace f4m_14005ec70 {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
void hknpMaterial_op_delete(void* p)
{
    if (!p) return;
    void* tls = __imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** obj = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*obj;
    ((void (*)(void*, void*, uint32_t))vt[2])(obj, p, 0x50);
}
}   // namespace f4m_14005ec70

// @f4 0x14005ecb0
// hknpPhysicsSystemData::operator delete   hknpphysicssystem.h:26
namespace f4m_14005ecb0 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_14005ecb0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls14005ecb0 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpPhysicsSystemData_op_delete(uint64_t a2);
};

void Cls14005ecb0::hknpPhysicsSystemData_op_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget_14005ecb0* tgt = *(DispatchTarget_14005ecb0**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_14005ecb0

// @f4 0x14005ed00
// NiPointer<NiCollisionObject>::operator=   nismartpointer.h:155
namespace f4m_14005ed00 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_14005ed00

// @f4 0x14005ee40
// NiPointer<bhkNPCollisionObject>::`scalar deleting destructor'
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_14005ee40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** NiPointer_scalar_deleting_destructor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14005ee40
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x14005eeb0
// hkRefPtr<hkReferencedObject const >::`scalar deleting destructor'
namespace f4m_14005eeb0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_14005eeb0 {
    hkRefPtr_14005eeb0& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_14005eeb0& hkRefPtr_14005eeb0::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace f4m_14005eeb0

// @f4 0x14005ef20
// CellHfCollision::`scalar deleting destructor'
namespace f4m_14005ef20 {
extern "C" {
extern const uint8_t DAT_142c4cc80;
extern const uint8_t DAT_142c4cc38;
extern long NiRefObject_ms_uiObjects;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void CellHfCollision_Kill(void* object);
void BSTArray_dtor(void* member);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* object, uint32_t flags);
}

// src: CellHfCollision and NiRefObject vtables identify the deleting destructor.
void* DestroyCellHfCollision(void* object, uint32_t flags)
{
    *static_cast<const void**>(object) = &DAT_142c4cc80;
    CellHfCollision_Kill(object);
    BSTArray_dtor(static_cast<uint8_t*>(object) + 0x10);
    *static_cast<const void**>(object) = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14005ef20

// @f4 0x14005efa0
// hknpMinMaxQuadTree::MinMaxLevel::`scalar deleting destructor'
namespace f4m_14005efa0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

// src: PC_PDB_2019 0x14005efa0
hkArr* target_14005efa0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * sizeof(uint32_t)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_14005efa0

// @f4 0x14005f020
// NiRefObject::`scalar deleting destructor'
namespace f4m_14005f020 {
extern char DAT_142c4cc38;
extern long NiRefObject_ms_uiObjects;
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls14005f020 {
public:
    void* vtbl;         // +0x00

    Cls14005f020* NiRefObject_scalar_deleting_destructor(int flags);
};

Cls14005f020* Cls14005f020::NiRefObject_scalar_deleting_destructor(int flags)
{
    vtbl = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_14005f020

// @f4 0x14005f080
// `anonymous namespace'::hknpBSHeightFieldShape::`scalar deleting destructor'
namespace f4m_14005f080 {
extern uint8_t DAT_142c4cc98;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Vtable_14005f080 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsBlock_14005f080 {
    uint8_t unk00[0x58];
    Vtable_14005f080* unk58;
};

struct Object_14005f080 {
    void* vtable;              
    uint16_t unk08;
    uint16_t unk0a;
    uint8_t unk0c[0x24];
    uint8_t unk30[0x80];
    uint8_t unkB0[0x60];
};

void hknpMinMaxQuadTree_dtor(void* object);
void hknpSparseCompactMap_dtor(void* object);
void hknpShape_dtor(void* object);

Object_14005f080* hknpBSHeightFieldShape_scalar_deleting_destructor(Object_14005f080* object, uint32_t flags)
{
    object->vtable = (void*)&DAT_142c4cc98;
    hknpMinMaxQuadTree_dtor(object->unkB0);
    hknpSparseCompactMap_dtor(object->unk30);
    hknpShape_dtor(object);

    if (flags & 1)
    {
        uint32_t size = 0x110;
        uint16_t stored = object->unk0a;
        if (stored != 0xffff)
            size = stored;

        TlsBlock_14005f080* tls = (TlsBlock_14005f080*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Vtable_14005f080* vt = tls->unk58;
        vt->unk10(object, size);
    }

    return object;
}
}   // namespace f4m_14005f080

// @f4 0x14005f1a0
// hknpConstraintCinfo::`scalar deleting destructor'
namespace f4m_14005f1a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* m_stack[11];          // 00 hkMemoryRouter::Stack, not used here
    hkMemoryAllocator* m_heap;  // 58
};

// src: Havok (hkReferencedObject: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkpConstraintData)
class hkpConstraintData : public hkReferencedObject
{
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// src: PC_PDB_2019 (hknpBodyId)
struct hknpBodyId
{
    unsigned int m_serialAndIndex;
};

// src: PC_PDB_2019 (hknpConstraintCinfo, Shared/Havok/CellHfCollision.cpp)
class hknpConstraintCinfo
{
public:
    static void operator delete(void* p, size_t numBytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)numBytes);
    }

    void* ScalarDeletingDestructor(unsigned int flags);

    hkRefPtr<hkpConstraintData> m_constraintData;  // 00
    hknpBodyId m_bodyA;                            // 08
    hknpBodyId m_bodyB;                            // 0c
    unsigned char m_flags;                         // 10
};

// src: PC_PDB_2019 0x14005f1a0 (hknpConstraintCinfo scalar deleting destructor)
void* hknpConstraintCinfo::ScalarDeletingDestructor(unsigned int flags)
{
    this->~hknpConstraintCinfo();
    if (flags & 1)
        operator delete(this, sizeof(hknpConstraintCinfo));
    return this;
}
}   // namespace f4m_14005f1a0

// @f4 0x14005f230
// hknpMaterial::`scalar deleting destructor'
namespace f4m_14005f230 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkStringPtr_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

// src: PC_PDB_2019 0x14005f230
void* target_14005f230(void* self, uint32_t flags) {
    hkStringPtr_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x50);
    }
    return self;
}
}   // namespace f4m_14005f230

// @f4 0x14005f280
// hknpPhysicsSystemData::`scalar deleting destructor'
namespace f4m_14005f280 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpPhysicsSystemData_dtor(void* self);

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

// src: PC_PDB_2019 0x14005f280
hkObj* target_14005f280(hkObj* self, uint32_t flags) {
    hknpPhysicsSystemData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x78 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14005f280

// @f4 0x14005f300
// BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14005f300 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_14005f300

// @f4 0x14005f340
// BSTArray<hkRefPtr<hknpShape const >,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14005f340 {
extern "C" unsigned int BSTArrayBase_AddUninitialized(void* self, void* functor, unsigned int n, unsigned int elem);
extern "C" char DAT_142c4a948;

struct Functor
{
    void* m_vtable;
    void* m_owner;
};

class BSTArray
{
public:
    unsigned int AddUninitialized();
    char m_pad[8];
    unsigned int m_size;
};

// src: PC_PDB_2019 0x14005f340
unsigned int BSTArray::AddUninitialized()
{
    unsigned int n = m_size;
    void* vt = &DAT_142c4a948;
    Functor f;
    f.m_vtable = vt;
    f.m_owner = this;
    return BSTArrayBase_AddUninitialized((char*)this + 0x10, &f, n, 8);
}
}   // namespace f4m_14005f340

// @f4 0x14005f380
// BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14005f380 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void BSTArrayHeapAllocator_Deallocate(Object*);

void BSTArray_Clear(Object* apArg1, unsigned char apArg2)
{
    Object2* value7 = (Object2*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value6 = (Object2*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m0;
            int value2 = apArg1->m10;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object3* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        if (apArg2 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg1);
        }
        apArg1->m10 = 0;
        value7 = value6;
    }
}
}   // namespace f4m_14005f380

// @f4 0x14005f400
// BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14005f400 {
// src: PC_PDB_2019 0x14005f400

// The reference-counted base of every engine object. The second vtable slot
// frees the object once its last reference is gone.
class NiRefObject
{
public:
    virtual void Unused();     // vtable slot 0
    virtual void DeleteThis(); // vtable slot 1

    long refCount;             // 0x08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }
};

class bhkNPCollisionObject;

// A pointer that keeps its target alive and releases it when the pointer dies.
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject; // 0x00
};

class bhkNPCollisionObject : public NiRefObject
{
};

// The engine's dynamic array: the heap block first, then the element count.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
private:
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <class T, class Allocator>
void BSTArray<T, Allocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    T* item = static_cast<T*>(this->data) + aiStartIndex;

    if (aiCount == 0)
        return;

    size_t remaining = aiCount;
    do
    {
        item->~T();
        ++item;
    } while (--remaining);
}

template class BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>;
}   // namespace f4m_14005f400

// @f4 0x14005f450
// NiQuaternion::FromAngleAxisX   niquaternion.inl:184
namespace f4m_14005f450 {
extern "C" float sinf(float angle);
extern "C" float cosf(float angle);

struct Quaternion_14005f450 {
    float w;             
    float x;             
    float y;             
    float z;             
};

void NiQuaternion_FromAngleAxisX(Quaternion_14005f450* quaternion, float angle)
{
    float halfAngle = angle * 0.5f;
    quaternion->x = sinf(halfAngle);
    quaternion->w = cosf(halfAngle);
    quaternion->y = 0.0f;
    quaternion->z = 0.0f;
}
}   // namespace f4m_14005f450

// @f4 0x14005f580
// NiSinCos   nimath.inl:100
namespace f4m_14005f580 {
// src: PC_PDB_2019 0x14005f580 (function name)
// src: PDB 1.10.155 (parameter names)
void NiSinCos(float fRadians, float& fSin, float& fCos)
{
    fSin = sinf(fRadians);
    fCos = cosf(fRadians);
}
}   // namespace f4m_14005f580

// @f4 0x14005f600
// NiAVObject::SetCollisionObject   niavobject.inl:439
namespace f4m_14005f600 {
struct RefTarget_14005f600
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140(void* owner);

    long refCount;
    void* owner;
};

struct Owner_14005f600
{
    uint8_t unk000[0x100];
    RefTarget_14005f600* target;
};

void NiAVObject_SetCollisionObject(Owner_14005f600* owner, RefTarget_14005f600* incoming)
{
    RefTarget_14005f600* previous = owner->target;

    if (previous != incoming)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        owner->target = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk08();
    }

    RefTarget_14005f600* target = owner->target;
    if (target != 0 && target->owner != owner)
        target->unk140(owner);
}
}   // namespace f4m_14005f600

// @f4 0x14005f660
// hkArrayBase<unsigned short>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14005f660 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkMemoryAllocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(void* buffer, int32_t numBytes);
};

class hkArrayBase
{
public:
    void hkArrayBase_clearAndDeallocate(hkMemoryAllocator& allocator);

    uint16_t* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArrayBase::hkArrayBase_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    int32_t capacityAndFlags = _capacityAndFlags;
    _size = 0;
    if (capacityAndFlags >= 0)
    {
        int32_t byteCount = (capacityAndFlags & 0x3FFFFFFF) * sizeof(uint16_t);
        allocator.unknown020(_data, byteCount);
        _data = 0;
        _capacityAndFlags = 0x80000000;
    }
    else
    {
        _data = 0;
        _capacityAndFlags = 0x80000000;
    }
}
}   // namespace f4m_14005f660

// @f4 0x14005f6c0
// hkArrayBase<unsigned int>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14005f6c0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14005f6c0)

struct hkMemoryAllocator_14005f6c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_14005f6c0 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_14005f6c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_14005f6c0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_14005f6c0<Elem_14005f6c0>;
}   // namespace f4m_14005f6c0

// @f4 0x14005f720
// hkArrayBase<hknpMinMaxQuadTree::MinMaxLevel>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14005f720 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void clearAndDeallocate();
    __forceinline ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
struct hknpMinMaxQuadTree {
    struct MinMaxLevel {
        hkArray<uint32_t, hkContainerHeapAllocator> m_minMaxData;   // 00
        uint16_t m_xRes;   // 10
        uint16_t m_zRes;   // 12
        uint32_t m_pad14;
    };
};

// src: PC_PDB_2019 0x14005f720
template <>
void hkArrayBase<hknpMinMaxQuadTree::MinMaxLevel>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    destruct(m_data, m_size);
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, getCapacity() * sizeof(hknpMinMaxQuadTree::MinMaxLevel));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_14005f720

// @f4 0x14005f8e0
// hkArrayBase<hknpMotionCinfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14005f8e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkMemoryAllocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(void* buffer, int32_t numBytes);
};

struct hknpMotionCinfo
{
    uint8_t unknown000[0x70];
};

class hkArrayBase
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArrayBase_clearAndDeallocate_2(hkMemoryAllocator& allocator);

    hknpMotionCinfo* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArrayBase::hkArrayBase_clearAndDeallocate_2(hkMemoryAllocator& allocator)
{
    int32_t capacity = _capacityAndFlags;
    _size = 0;
    if (capacity >= 0)
    {
        allocator.unknown020(_data, (capacity & kCapacityMask) * sizeof(hknpMotionCinfo));
        _data = 0;
        _capacityAndFlags = kDontDeallocate;
    }
    else
    {
        _data = 0;
        _capacityAndFlags = kDontDeallocate;
    }
}
}   // namespace f4m_14005f8e0

// @f4 0x14005f940
// hkArrayBase<hkRefPtr<hkReferencedObject const > >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14005f940 {
struct hkReferencedObject_14005f940 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_14005f940 {
    const hkReferencedObject_14005f940* m_pntr;
    ~hkRefPtr_14005f940() {
        const hkReferencedObject_14005f940* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator_14005f940 {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase_14005f940 {
    hkRefPtr_14005f940* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_14005f940& alloc);
};

// src: PC_PDB_2019 0x14005f940
void hkArrayBase_14005f940::_clearAndDeallocate(hkMemoryAllocator_14005f940& alloc) {
    hkRefPtr_14005f940* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_14005f940();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr_14005f940));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_14005f940

// @f4 0x14005fa10
// hkArrayBase<hknpConstraintCinfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14005fa10 {
// src: PC_PDB_2019 0x14005fa10

// The Havok heap allocator interface. Only the block release entry (slot 4) is
// used here; the earlier slots belong to the allocator's own interface.
class hkMemoryAllocator
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void blockFree(void* p, int numBytes);
};

// Havok's reference-counted base object. The reference count and the
// memory-size flags share one 32-bit word at +0x8.
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void getClassType();
    virtual void calcContentStatistics();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSizeAndFlags == 0)
            return;

        long oldValue;
        long newValue;
        do
        {
            oldValue = m_referenceCountAndFlags;
            newValue = (long)(((unsigned long)oldValue & 0xffff0000UL) |
                              (((unsigned long)oldValue - 1) & 0xffffUL));
        } while (_InterlockedCompareExchange(&m_referenceCountAndFlags, newValue, oldValue) != oldValue);

        if ((unsigned short)newValue == 0)
            deleteThisReferencedObject();
    }

    union
    {
        long m_referenceCountAndFlags;   // 0x08
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

// A counted pointer to a Havok object; releasing it drops one reference.
template <typename T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr != 0)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// The constraint record an array holds: a counted constraint plus its ids.
class hknpConstraintCinfo
{
public:
    hkRefPtr<hkReferencedObject> m_constraint;   // 0x00
    unsigned int m_constraintId;                 // 0x08
    unsigned int m_bodyIdA;                      // 0x0c
    unsigned int m_bodyIdB;                      // 0x10
    unsigned int m_flags;                        // 0x14
};

// A growable array; the top bit of the capacity word marks storage it does not own.
template <typename T>
class hkArrayBase
{
public:
    // Destroys every element and releases the storage block.
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        T* data = m_data;
        int i = m_size - 1;
        for (; i >= 0; i--)
        {
            data[i].~T();
        }

        m_size = 0;

        if (m_capacityAndFlags >= 0)
        {
            alloc.blockFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }

        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

template class hkArrayBase<hknpConstraintCinfo>;
}   // namespace f4m_14005fa10

// @f4 0x14005fae0
// hkArrayBase<hknpMaterial>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14005fae0 {
// src: PC_PDB_2019 0x14005fae0

class hkStringPtr
{
public:
    ~hkStringPtr();

private:
    const char* m_stringAndFlag;
};

class hkMemoryAllocator
{
public:
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* blockRealloc(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hknpMaterial
{
public:
    hkStringPtr m_name;         // 0x00
    unsigned int unk08;         // 0x08
    unsigned int unk0C;         // 0x0C
    unsigned int unk10;         // 0x10
    unsigned int unk14;         // 0x14
    unsigned int unk18;         // 0x18
    unsigned int unk1C;         // 0x1C
    unsigned int unk20;         // 0x20
    unsigned int unk24;         // 0x24
    unsigned int unk28;         // 0x28
    unsigned int unk2C;         // 0x2C
    unsigned int unk30;         // 0x30
    unsigned int unk34;         // 0x34
    unsigned int unk38;         // 0x38
    unsigned int unk3C;         // 0x3C
    unsigned int unk40;         // 0x40
    unsigned int unk44;         // 0x44
    unsigned int unk48;         // 0x48
    unsigned int unk4C;         // 0x4C
};

template <typename T>
class hkArrayBase;

template <>
class hkArrayBase<hknpMaterial>
{
public:
    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    hknpMaterial* m_data;       // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

void hkArrayBase<hknpMaterial>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    hknpMaterial* data = m_data;
    int i = m_size;
    while (--i >= 0)
    {
        data[i].~hknpMaterial();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0)
    {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(hknpMaterial));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_14005fae0

// @f4 0x14005fb70
// hkArrayBase<hknpMotionProperties>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14005fb70 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14005fb70)

struct hkMemoryAllocator_14005fb70 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_14005fb70 {
    uint64_t f[8];
};

template <typename T>
struct hkArrayBase_14005fb70 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_14005fb70& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_14005fb70<Elem_14005fb70>;
}   // namespace f4m_14005fb70

// @f4 0x14005fbd0
// hkArrayBase<hknpMaterial>::_expandOne   hkarray.inl:361
namespace f4m_14005fbd0 {
struct Object_14005fc30;

struct Object_14005fbd0
{
    uint8_t unk00[0x50];
};

struct EntryArray_14005fbd0
{
    Object_14005fbd0* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,Object_14005fc30*,int);
void hknpMaterial_ctor(Object_14005fbd0* entry);

Object_14005fbd0* hkArrayBase_expandOne(EntryArray_14005fbd0* array, void* lock)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (Object_14005fc30*)array, 0x50);

    Object_14005fbd0* slot = array->data + array->size;
    if (slot != 0)
        hknpMaterial_ctor(slot);

    Object_14005fbd0* result = array->data + array->size;
    array->size = array->size + 1;
    return result;
}
}   // namespace f4m_14005fbd0

// @f4 0x14005fc30
// hkArrayBase<hknpBodyCinfo>::_pushBack   hkarray.inl:274
namespace f4m_14005fc30 {
struct Element_14005fc30
{
    uint8_t unk00[0x60];
};

struct Object_14005fc30
{
    Element_14005fc30* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, Object_14005fc30* array, int itemSize);
void hknpBodyCinfo_ctor(Element_14005fc30* dest, const void* source);

void hkArrayBase_pushBack(Object_14005fc30* array, void* lock, const void* source)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x60);

    Element_14005fc30* slot = array->data + array->size;
    if (slot != 0)
        hknpBodyCinfo_ctor(slot, source);

    ++array->size;
}
}   // namespace f4m_14005fc30

// @f4 0x14005fc90
// hkArrayBase<hkRefPtr<hkReferencedObject const > >::_pushBack   hkarray.inl:274
namespace f4m_14005fc90 {
// src: PC_PDB_2019 0x14005fc90
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkReferencedObject
{
public:
	void* m_vtable;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void addReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old + 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
				break;
		}
	}
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _pushBack(hkMemoryAllocator& alloc, const T& t);
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArrayBase<hkRefPtr<const hkReferencedObject>>;
}   // namespace f4m_14005fc90

// @f4 0x14005fd20
// hkArrayBase<hknpMaterial>::_pushBack   hkarray.inl:274
namespace f4m_14005fd20 {
struct Object_14005fc30;

struct Object_14005fd20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

struct EntryArray_14005fd20
{
    Object_14005fd20* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,Object_14005fc30*,int);
void hknpMaterial_ctor_2(Object_14005fd20* dest, const void* source);

void hkArrayBase_pushBack_2(EntryArray_14005fd20* array, void* lock, const void* source)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (Object_14005fc30*)array, 0x50);

    Object_14005fd20* slot = &array->data[array->size];
    if (slot != 0)
        hknpMaterial_ctor_2(slot, source);

    ++array->size;
}
}   // namespace f4m_14005fd20

// @f4 0x14005fdd0
// `anonymous namespace'::hknpBSHeightFieldShape::calcSize   cellhfcollision.cpp:40
namespace f4m_14005fdd0 {
struct Obj_14005fdd0
{
    int hknpBSHeightFieldShape_calcSize();
};

int Obj_14005fdd0::hknpBSHeightFieldShape_calcSize()
{
    return 0x110;
}
}   // namespace f4m_14005fdd0

// @f4 0x14005fde0
// hkArrayBase<unsigned short>::clear   hkarray.inl:90
namespace f4m_14005fde0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_14005fde0

// @f4 0x14005fdf0
// hkArrayBase<unsigned int>::clear   hkarray.inl:90
namespace f4m_14005fdf0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear_2(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_14005fdf0

// @f4 0x14005fe00
// hkArrayBase<hknpMinMaxQuadTree::MinMaxLevel>::clear   hkarray.inl:90
namespace f4m_14005fe00 {
// src: PC_PDB_2019 0x14005fe00
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct MinMaxLevel_14005fe00
{
	hkArray<int, hkContainerHeapAllocator> m_nodes;
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x14005fe00
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<MinMaxLevel_14005fe00>;
}   // namespace f4m_14005fe00

// @f4 0x14005ff70
// hkArrayBase<hkRefPtr<hkReferencedObject const > >::clear   hkarray.inl:90
namespace f4m_14005ff70 {
struct hkReferencedObject_14005ff70 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_14005ff70 {
    const hkReferencedObject_14005ff70* m_pntr;
    ~hkRefPtr_14005ff70() {
        const hkReferencedObject_14005ff70* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase_14005ff70 {
    hkRefPtr_14005ff70* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x14005ff70
void hkArrayBase_14005ff70::clear() {
    hkRefPtr_14005ff70* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_14005ff70();
    }
    m_size = 0;
}
}   // namespace f4m_14005ff70

// @f4 0x140060020
// hkArrayBase<hknpConstraintCinfo>::clear   hkarray.inl:90
namespace f4m_140060020 {
// src: PC_PDB_2019 0x140060020

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void Pad1();
    virtual void Pad2();
    virtual void deleteThis() const;

    mutable uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long newVal;
            do {
                oldVal = *reinterpret_cast<const long*>(&m_referenceCount);
                newVal = (oldVal & ~0xFFFF) | ((oldVal - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(const_cast<uint16_t*>(&m_referenceCount)), newVal, oldVal) != oldVal);
            if ((newVal & 0xFFFF) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hknpConstraintCinfo {
public:
    hkRefPtr<hkReferencedObject> m_constraintData;
    uint64_t m_unk08;
    uint64_t m_unk10;
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

template <>
void hkArrayBase<hknpConstraintCinfo>::clear() {
    hknpConstraintCinfo* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hknpConstraintCinfo();
    }
    m_size = 0;
}
}   // namespace f4m_140060020

// @f4 0x1400600d0
// hkArrayBase<hknpMaterial>::clear   hkarray.inl:90
namespace f4m_1400600d0 {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x1400600d0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hknpMaterial
{
public:
    hkStringPtr m_name;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};


template void hkArrayBase<hknpMaterial>::clear();
}   // namespace f4m_1400600d0

// @f4 0x140060140
// hkArray<unsigned short,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_140060140 {
// src: PC_PDB_2019 0x140060140
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;


template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x140060140
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x140060140
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<unsigned short, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_140060140

// @f4 0x1400601a0
// hkArray<unsigned int,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1400601a0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Object_1400601a0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Object_1400601a0 hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkArray_clearAndDeallocate(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Object_1400601a0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1400601a0

// @f4 0x140060200
// hkArray<hknpMinMaxQuadTree::MinMaxLevel,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_140060200 {
// src: PC_PDB_2019 0x140060200
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

namespace hknpMinMaxQuadTree
{
	struct MinMaxLevel
	{
		hkArray<int, hkContainerHeapAllocator> m_nodes;
		char m_pad[8];
	};
}

template <typename T, typename A>
class hkArray2
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x140060200
template <typename T, typename A>
void hkArray2<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray2<hknpMinMaxQuadTree::MinMaxLevel, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_140060200

// @f4 0x1400603a0
// hkArray<hknpMotionCinfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1400603a0 {
// addr: 0x1400603a0
// src: reasoned name

class Allocator_1400603a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1400603a0 hkContainerHeapAllocator_s_alloc;

struct Buffer_1400603a0 {
    void* data;
    uint32_t field08;
    int32_t count;
};


void hkArray_clearAndDeallocate_2(Buffer_1400603a0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        Allocator_1400603a0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1400603a0

// @f4 0x140060400
// hkArray<hkRefPtr<hkReferencedObject const >,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_140060400 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

// src: PC_PDB_2019 0x140060400
template <>
void hkArray<hkRefPtr<const hkReferencedObject>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<const hkReferencedObject>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_140060400

// @f4 0x1400604d0
// hkArray<hknpConstraintCinfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1400604d0 {
// src: PC_PDB_2019 0x1400604d0
class Referenced
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

class hknpConstraintCinfo
{
public:
	Referenced* m_pntr;
	char m_pad[16];

	~hknpConstraintCinfo()
	{
		if (m_pntr != 0)
			m_pntr->removeReference();
		m_pntr = 0;
	}
};

class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hknpConstraintCinfo, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1400604d0

// @f4 0x1400605a0
// hkArray<hknpMaterial,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1400605a0 {
// src: PC_PDB_2019 0x1400605a0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct Elem_1400605a0
{
	hkStringPtr m_str;
	char m_pad[0x48];

	~Elem_1400605a0() {}
};

template <typename T, typename A>
class hkArray_1400605a0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1400605a0
template <typename T, typename A>
void hkArray_1400605a0<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template void hkArray_1400605a0<Elem_1400605a0, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1400605a0

// @f4 0x140060630
// hkArray<hknpMotionProperties,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_140060630 {
// src: PC_PDB_2019 0x140060630 (twin 0x140060630)

struct hkMemoryAllocator_140060630 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_140060630 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_140060630 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_140060630*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_140060630<Elem_140060630>;
}   // namespace f4m_140060630

// @f4 0x140060870
// `anonymous namespace'::hknpBSHeightFieldShape::getQuadInfoAt   cellhfcollision.cpp:43
namespace f4m_140060870 {
namespace
{
	// Only the members this function uses. Field names are guesses.
	class hknpBSHeightFieldShape
	{
	public:
		virtual void getQuadInfoAt(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut) const;

		uint64_t uiUnknown08;   // meaning unknown
		uint64_t uiUnknown10;   // meaning unknown
		uint64_t uiUnknown18;   // meaning unknown
		uint64_t uiUnknown20;   // meaning unknown
		uint64_t uiUnknown28;   // meaning unknown
		uint64_t uiUnknown30;   // meaning unknown
		uint64_t uiUnknown38;   // meaning unknown
		uint64_t uiUnknown40;   // meaning unknown
		uint64_t uiUnknown48;   // meaning unknown
		uint64_t uiUnknown50;   // meaning unknown
		uint64_t uiUnknown58;   // meaning unknown
		uint64_t uiUnknown60;   // meaning unknown
		uint64_t uiUnknown68;   // meaning unknown
		uint64_t uiUnknown70;   // meaning unknown
		uint64_t uiUnknown78;   // meaning unknown
		uint64_t uiUnknown80;   // meaning unknown
		uint64_t uiUnknown88;   // meaning unknown
		uint64_t uiUnknown90;   // meaning unknown
		uint64_t uiUnknown98;   // meaning unknown
		uint64_t uiUnknownA0;   // meaning unknown
		uint64_t uiUnknownA8;   // meaning unknown
		uint64_t uiUnknownB0;   // meaning unknown
		uint64_t uiUnknownB8;   // meaning unknown
		uint64_t uiUnknownC0;   // meaning unknown
		uint64_t uiUnknownC8;   // meaning unknown
		uint64_t uiUnknownD0;   // meaning unknown
		uint64_t uiUnknownD8;   // meaning unknown
		uint64_t uiUnknownE0;   // meaning unknown
		uint64_t uiUnknownE8;   // meaning unknown
		float* pHeights;              // 0xF0, row-major height samples (guess)
		unsigned short* pShapeTags;   // 0xF8, per-sample shape tags, may be null (guess)
		int iMaxZ;                    // 0x100, highest z index (guess)
		float fBaseHeight;            // 0x104 (guess)
		int iWidth;                   // 0x108, samples per row (guess)

		float GetClampedHeight(int x, int z) const
		{
			int clampedX = hkMath::clamp(x, 0, iWidth - 1);
			int clampedZ = hkMath::clamp(z, 0, iMaxZ);
			return fBaseHeight + pHeights[clampedX + (iMaxZ - clampedZ) * iWidth];
		}
	};

	// src: PC_PDB_2019 0x140060870
	void hknpBSHeightFieldShape::getQuadInfoAt(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut) const
	{
		heightOut->set(GetClampedHeight(x, z), GetClampedHeight(x + 1, z), GetClampedHeight(x, z + 1), GetClampedHeight(x + 1, z + 1));
		if (pShapeTags)
		{
			int tagX = hkMath::clamp(x, 0, iWidth - 1);
			int tagZ = hkMath::clamp(z, 0, iMaxZ);
			*shapeTagOut = pShapeTags[tagX + (iMaxZ - tagZ) * iWidth];
		}
		*triangleFlipOut = 0;
	}
}
}   // namespace f4m_140060870

// @f4 0x140060ac0
// hknpHeightFieldShape::getType   hknpheightfieldshape.h:123
namespace f4m_140060ac0 {
// hknpHeightFieldShape::getType  // src: PC_PDB_2019 0x140060ac0

struct hknpShapeType
{
	enum Enum
	{
		SHAPE_TYPE_HEIGHTFIELD = 9
	};
};

struct hknpHeightFieldShape
{
	virtual hknpShapeType::Enum getType() const;
};

hknpShapeType::Enum hknpHeightFieldShape::getType() const
{
	return hknpShapeType::SHAPE_TYPE_HEIGHTFIELD;
}
}   // namespace f4m_140060ac0

// @f4 0x140060ad0
// hkAabb::includeAabb   hkaabb.inl:93
namespace f4m_140060ad0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)


struct hkAabb
{
    __m128 m_min;
    __m128 m_max;

    void hkAabb_includeAabb(const hkAabb& aabb);
};

void hkAabb::hkAabb_includeAabb(const hkAabb& aabb)
{
    m_min = _mm_min_ps(m_min, aabb.m_min);
    m_max = _mm_max_ps(m_max, aabb.m_max);
}
}   // namespace f4m_140060ad0

// @f4 0x140060af0
// hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>::invalid   hkhandle.h:78
namespace f4m_140060af0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkHandle_invalid(Object* apArg1)
{
    apArg1->m0 = 0x7fffffff;
    return apArg1;
}
}   // namespace f4m_140060af0

// @f4 0x140060b60
// hkArray<hkRefPtr<hkReferencedObject const >,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_140060b60 {
// hkArray<hkRefPtr<hkReferencedObject const>, hkContainerHeapAllocator>::pushBack
// src: PDB 1.10.155 0x140060b60

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void addReference() const;

    mutable int16_t m_referenceCount;   // +0x08
    uint16_t m_memSizeAndFlags;         // +0x0a
};

inline void hkReferencedObject::addReference() const
{
    if (m_memSizeAndFlags == 0)
        return;

    uint32_t oldValue;
    uint32_t newValue;
    do
    {
        oldValue = *reinterpret_cast<const uint32_t*>(&m_referenceCount);
        newValue = (oldValue & 0xffff0000) | ((oldValue + 1) & 0xffff);
    }
    while (static_cast<uint32_t>(_InterlockedCompareExchange(
               reinterpret_cast<long*>(&m_referenceCount),
               static_cast<long>(newValue),
               static_cast<long>(oldValue))) != oldValue);
}

template <class T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}
    hkRefPtr(const hkRefPtr& rhs)
    {
        if (rhs.m_pntr)
            rhs.m_pntr->addReference();
        m_pntr = rhs.m_pntr;
    }

    T* m_pntr;
};

class hkMemoryAllocator;

class hkContainerHeapAllocator
{
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int sizeElem);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <class T, class Allocator>
class hkArray
{
public:
    void pushBack(const T& value);

    T* m_data;                 // +0x00
    int m_size;                // +0x08
    int m_capacityAndFlags;    // +0x0c
};

typedef hkArray<hkRefPtr<const hkReferencedObject>, hkContainerHeapAllocator> hkRefPtrArray;

template <>
void hkRefPtrArray::pushBack(const hkRefPtr<const hkReferencedObject>& value)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkRefPtr<const hkReferencedObject>));

    hkRefPtr<const hkReferencedObject>* slot = &m_data[m_size];
    if (slot)
        new (slot) hkRefPtr<const hkReferencedObject>(value);

    ++m_size;
}
}   // namespace f4m_140060b60

// @f4 0x140060bf0
// hkArray<hknpMaterial,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_140060bf0 {
class Object_1400601a0;

struct Object_140060bf0
{
    uint8_t data[0x50];
};

struct EntryArray_140060bf0
{
    Object_140060bf0* data;
    int32_t size;
    uint32_t capacityBits;
};

extern Object_1400601a0 hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);
void hknpMaterial_ctor_2(Object_140060bf0* dest, const Object_140060bf0* src);

void hkArray_pushBack(EntryArray_140060bf0* array, const Object_140060bf0* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x50);

    Object_140060bf0* slot = array->data + array->size;
    if (slot != 0)
        hknpMaterial_ctor_2(slot, entry);

    array->size++;
}
}   // namespace f4m_140060bf0

// @f4 0x140060c70
// hkRefPtr<hkObjectResource>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_140060c70 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_140060c70 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x140060c70
template <>
void hkRefPtr<Obj_140060c70>::setAndDontIncrementRefCount(Obj_140060c70* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_140060c70

// @f4 0x140060ce0
// hkRefPtr<hknpShape>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_140060ce0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_140060ce0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x140060ce0
template <>
void hkRefPtr<Obj_140060ce0>::setAndDontIncrementRefCount(Obj_140060ce0* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_140060ce0

// @f4 0x140060d70
// hknpShape::setProperty   hknpshape.inl:82
namespace f4m_140060d70 {
struct TlsBlock_140060d70 {
    uint8_t unk00[0x58];
    void* unk58;
};

struct TlsAllocator_140060d70 {
    virtual void* unk00();
    virtual void* unk08(uint32_t size);
};

extern DWORD hkMemoryRouter_s_memoryRouter;

void* hkRefCountedProperties_ctor(void* object);
void hkRefCountedProperties_addPropertyInternal(void* object, uint16_t index, void* value, int unused);

void hknpShape_setProperty(void* self, uint16_t index, void* value)
{
    if (*(void**)((uint8_t*)self + 0x20) == 0)
    {
        TlsBlock_140060d70* tls = (TlsBlock_140060d70*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        TlsAllocator_140060d70* allocator = (TlsAllocator_140060d70*)tls->unk58;
        void* object = allocator->unk08(0x10);
        if (object)
            object = hkRefCountedProperties_ctor(object);
        *(void**)((uint8_t*)self + 0x20) = object;
    }
    hkRefCountedProperties_addPropertyInternal(*(void**)((uint8_t*)self + 0x20), index, value, 0);
}
}   // namespace f4m_140060d70

// @f4 0x1429a2dc0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429a2dd0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429a2dd0

// @f4 0x1429a2de0
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_1429a2df0 {
extern float DEG_1_f;
extern float DEG_90_f;

// Derives one global setting from another at startup.
void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 90.0f;
}
}   // namespace f4m_1429a2df0

// @f4 0x1429a2e00
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429a2e10 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429a2e10

// @f4 0x1429a2e20
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429a2e30 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458cf184;
extern "C" float DAT_1458cf188;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458cf184 = v;
    DAT_1458cf188 = v;
}
}   // namespace f4m_1429a2e30

// @f4 0x1429a2e50
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429a2e60 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458cf174;
extern "C" float DAT_1458cf178;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458cf174 = v;
    DAT_1458cf178 = v;
}
}   // namespace f4m_1429a2e60
