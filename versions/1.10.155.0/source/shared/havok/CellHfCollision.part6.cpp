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
