#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <xmmintrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <emmintrin.h>
#include "havok_base.h"

// @f4 0x141f49900
// hkbCustomTestGeneratorHiddenTypes::hkbCustomTestGeneratorHiddenTypes   hkbcustomtestgenerator.cpp:16
namespace f4m_141f49910 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void hkbReferencePoseGenerator_ctor(ConstructedObject* object);

extern const char DAT_142ea2998;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* hkbCustomTestGeneratorHiddenTypes_ctor(ConstructedObject* object)
{
    hkbReferencePoseGenerator_ctor(object);
    object->vtable = &DAT_142ea2998;
    return object;
}
}   // namespace f4m_141f49910

// @f4 0x141f49930
// hkbCustomTestGeneratorHiddenTypes::hkbCustomTestGeneratorHiddenTypes   hkbcustomtestgenerator.cpp:19
namespace f4m_141f49940 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ea2998[];
void hkbReferencePoseGenerator_ctor_2(void*);

void* hkbCustomTestGeneratorHiddenTypes_ctor_2(Object* apArg1)
{
    hkbReferencePoseGenerator_ctor_2(apArg1);
    apArg1->m0 = DAT_142ea2998;
    return apArg1;
}
}   // namespace f4m_141f49940

// @f4 0x141f49960
// hkbCustomTestGeneratorSimpleTypes::hkbCustomTestGeneratorSimpleTypes   hkbcustomtestgenerator.cpp:25
namespace f4m_141f49970 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xa0];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x7];
    void* mb0; // +0xb0
    unsigned char mb8; // +0xb8
};

struct Object2
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x7];
    void* mb0; // +0xb0
    unsigned char mb8; // +0xb8
};

extern unsigned char DAT_142ea2a98[];
void hkStringPtr_ctor(void*);
void hkStringPtr_op_assign(void*, void*);
void hkString_memCpy(void*, void*, int);
void hkbCustomTestGeneratorHiddenTypes_ctor(void*, void*);

void* hkbCustomTestGeneratorSimpleTypes_ctor(Object* apArg1, Object2* apArg2)
{
    hkbCustomTestGeneratorHiddenTypes_ctor(apArg1, apArg2);
    apArg1->m0 = DAT_142ea2a98;
    hkStringPtr_ctor(&apArg1->mb8);
    hkString_memCpy(&apArg1->ma8, &apArg2->ma8, 0x55);
    apArg1->mb0 = apArg2->mb0;
    hkStringPtr_op_assign(&apArg1->mb8, &apArg2->mb8);
    return apArg1;
}
}   // namespace f4m_141f49970

// @f4 0x141f49a30
// hkbCustomTestGeneratorComplexTypes::hkbCustomTestGeneratorComplexTypes   hkbcustomtestgenerator.cpp:45
namespace f4m_141f49a40 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xf8];
    void* m100; // +0x100
    unsigned char m108; // +0x108
};

struct Object2
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
    unsigned char m108; // +0x108
};


extern unsigned char DAT_142ea2b98[];
void hkString_memCpy(void*, void*, int);
void hkbCustomTestGeneratorSimpleTypes_ctor(void*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* hkbCustomTestGeneratorComplexTypes_ctor(Object* apArg1, Object2* apArg2)
{
    hkbCustomTestGeneratorSimpleTypes_ctor(apArg1, apArg2);
    apArg1->m0 = DAT_142ea2b98;
    if (apArg2->m100 != 0)
    {
        HkAddReference(apArg2->m100);
    }
    apArg1->m100 = apArg2->m100;
    hkString_memCpy(&apArg1->m108, &apArg2->m108, 0x69);
    return apArg1;
}
}   // namespace f4m_141f49a40

// @f4 0x141f49ad0
// hkbCustomTestGeneratorComplexTypes::hkbCustomTestGeneratorComplexTypes   hkbcustomtestgenerator.cpp:51
namespace f4m_141f49ae0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ea2b98[];
void hkbCustomTestGeneratorSimpleTypes_ctor_2(void*);

void* hkbCustomTestGeneratorComplexTypes_ctor_2(Object* apArg1)
{
    hkbCustomTestGeneratorSimpleTypes_ctor_2(apArg1);
    apArg1->m0 = DAT_142ea2b98;
    return apArg1;
}
}   // namespace f4m_141f49ae0

// @f4 0x141f4adb0
// hkbCustomTestGeneratorNestedTypesBase::hkbCustomTestGeneratorNestedTypesBase   hkbcustomtestgenerator.cpp:104
namespace f4m_141f4adc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ea2c98[];
void hkbCustomTestGeneratorComplexTypes_ctor_2(void*);

void* hkbCustomTestGeneratorNestedTypesBase_ctor(Object* apArg1)
{
    hkbCustomTestGeneratorComplexTypes_ctor_2(apArg1);
    apArg1->m0 = DAT_142ea2c98;
    return apArg1;
}
}   // namespace f4m_141f4adc0

// @f4 0x141f4b270
// hkbCustomTestGeneratorBoneTypes::hkbCustomTestGeneratorBoneTypes   hkbcustomtestgenerator.cpp:153
namespace f4m_141f4b280 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ea2e98[];
void hkbCustomTestGeneratorNestedTypes_ctor(void*);

void* hkbCustomTestGeneratorBoneTypes_ctor(Object* apArg1)
{
    hkbCustomTestGeneratorNestedTypes_ctor(apArg1);
    apArg1->m0 = DAT_142ea2e98;
    return apArg1;
}
}   // namespace f4m_141f4b280

// @f4 0x141f4b2a0
// hkbCustomTestGeneratorAnnotatedTypes::hkbCustomTestGeneratorAnnotatedTypes   hkbcustomtestgenerator.cpp:167
namespace f4m_141f4b2b0 {
extern uint8_t DAT_142ea2f98[];
extern void hkStringPtr_ctor(uint64_t);
extern void hkStringPtr_ctor_2(uint64_t, uint64_t);
extern void hkStringPtr_op_assign(uint64_t, uint64_t);
extern void hkString_memCpy(uint64_t, uint64_t, uint64_t);
extern void hkbCustomTestGeneratorBoneTypes_ctor_2(void);

uint64_t * hkbCustomTestGeneratorAnnotatedTypes_ctor(uint64_t *argument1,int64_t argument2)
{
  hkbCustomTestGeneratorBoneTypes_ctor_2();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ea2f98);
  argument1[0xb8] = *(uint64_t *)(argument2 + 0x5c0);
  hkStringPtr_ctor_2((uint64_t)(argument1 + 0xb9), (uint64_t)(argument2 + 0x5c8));
  argument1[0xba] = *(uint64_t *)(argument2 + 0x5d0);
  hkStringPtr_ctor_2((uint64_t)(argument1 + 0xbb), (uint64_t)(argument2 + 0x5d8));
  argument1[0xbc] = *(uint64_t *)(argument2 + 0x5e0);
  hkStringPtr_ctor_2((uint64_t)(argument1 + 0xbd), (uint64_t)(argument2 + 0x5e8));
  argument1[0xbe] = *(uint64_t *)(argument2 + 0x5f0);
  hkStringPtr_ctor_2((uint64_t)(argument1 + 0xbf), (uint64_t)(argument2 + 0x5f8));
  hkStringPtr_ctor((uint64_t)(argument1 + 0xca));
  hkStringPtr_ctor((uint64_t)(argument1 + 0xcc));
  hkString_memCpy((uint64_t)(argument1 + 0xc0), (uint64_t)(argument2 + 0x600), (uint64_t)(0x79));
  argument1[0xc9] = *(uint64_t *)(argument2 + 0x648);
  hkStringPtr_op_assign((uint64_t)(argument1 + 0xca), (uint64_t)(argument2 + 0x650));
  argument1[0xcb] = *(uint64_t *)(argument2 + 0x658);
  hkStringPtr_op_assign((uint64_t)(argument1 + 0xcc), (uint64_t)(argument2 + 0x660));
  return argument1;
}
}   // namespace f4m_141f4b2b0

// @f4 0x141f4b470
// hkbCustomTestGenerator::hkbCustomTestGenerator   hkbcustomtestgenerator.cpp:190
namespace f4m_141f4b480 {
struct hkbCustomTestGeneratorAnnotatedTypes {
    virtual ~hkbCustomTestGeneratorAnnotatedTypes();
    hkbCustomTestGeneratorAnnotatedTypes(const hkbCustomTestGeneratorAnnotatedTypes& other);
};

class hkbCustomTestGenerator : public hkbCustomTestGeneratorAnnotatedTypes {
public:
    hkbCustomTestGenerator(const hkbCustomTestGenerator& other);
};

// src: RTTI (copy constructor of hkbCustomTestGenerator; base call targets 0x141f4b2b0)
hkbCustomTestGenerator::hkbCustomTestGenerator(const hkbCustomTestGenerator& other)
    : hkbCustomTestGeneratorAnnotatedTypes(other) {}
}   // namespace f4m_141f4b480

// @f4 0x141f4b4a0
// hkbCustomTestGenerator::hkbCustomTestGenerator   hkbcustomtestgenerator.cpp:193
namespace f4m_141f4b4b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ea3098[];
void hkbCustomTestGeneratorAnnotatedTypes_ctor_2(void*);

void* hkbCustomTestGenerator_ctor(Object* apArg1)
{
    hkbCustomTestGeneratorAnnotatedTypes_ctor_2(apArg1);
    apArg1->m0 = DAT_142ea3098;
    return apArg1;
}
}   // namespace f4m_141f4b4b0

// @f4 0x141f4b4d0
// hkbCustomTestGenerator::collectBindables   hkbcustomtestgenerator.cpp:196
namespace f4m_141f4b4e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    virtual void vf0(void*);
};

struct Object2
{
    uint8_t pad0[0x5a8];
    Object4* m5a8; // +0x5a8
    Object3* m5b0; // +0x5b0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(Object*);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(Object*);
};


void hkbCustomTestGenerator_collectBindables(Object2* apArg1, Object* apArg2)
{
    apArg2->vf0(apArg1);
    if (apArg1->m5b0 != 0)
    {
        apArg1->m5b0->vf4(apArg2);
    }
    if (apArg1->m5a8 != 0)
    {
        apArg1->m5a8->vf4(apArg2);
    }
}
}   // namespace f4m_141f4b4e0

// @f4 0x141f4b530
// hkbCustomTestGenerator::cloneNode   hkbcustomtestgenerator.cpp:213
namespace f4m_141f4b540 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbCustomTestGenerator_ctor_2(uint64_t, uint64_t);

void hkbCustomTestGenerator_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x690));
  if (value1 == 0) {
    return;
  }
  hkbCustomTestGenerator_ctor_2((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141f4b540

// @f4 0x141f4bc70
// hkbCustomTestGeneratorComplexTypes::hkbCustomTestGeneratorComplexTypes   hkbcustomtestgenerator.h:157
namespace f4m_141f4bc80 {
extern const __m128 DAT_143828650;

template <class T> struct hkVal { T v; hkVal(T x) throw() : v(x) {} };

class hkbCustomTestGeneratorSimpleTypes
{
public:
    hkbCustomTestGeneratorSimpleTypes() throw();
    virtual ~hkbCustomTestGeneratorSimpleTypes();
    uint8_t pad08[0xf8];
};

class hkbCustomTestGeneratorComplexTypes : public hkbCustomTestGeneratorSimpleTypes
{
public:
    hkbCustomTestGeneratorComplexTypes();
    virtual ~hkbCustomTestGeneratorComplexTypes();

    hkVal<void*> m_complexTypeHkObjectPtr;       // 0x100
    bool m_complexHiddenTypeCopyStart;     // 0x108
    __m128 m_complexTypeHkQuaternion;      // 0x110
    __m128 m_complexTypeHkVector4;         // 0x120
    hkVal<int8_t> enumInt8;                       // 0x130
    hkVal<int16_t> enumInt16;
    hkVal<int32_t> enumInt32;
    hkVal<uint8_t> enumUint8;
    hkVal<uint16_t> enumUint16;
    hkVal<uint32_t> enumUint32;
    hkVal<int8_t> enumInt8Invalid;
    hkVal<int16_t> enumInt16Invalid;
    hkVal<int32_t> enumInt32Invalid;
    hkVal<uint8_t> enumUint8Invalid;
    hkVal<uint16_t> enumUint16Invalid;
    hkVal<uint32_t> enumUint32Invalid;
    hkVal<int8_t> flagsInt8;
    hkVal<int16_t> flagsInt16;
    hkVal<int32_t> flagsInt32;
    hkVal<uint8_t> flagsUint8;
    hkVal<uint16_t> flagsUint16;
    hkVal<uint32_t> flagsUint32;
    hkVal<int8_t> flagsInt8Invalid;
    hkVal<int16_t> flagsInt16Invalid;
    hkVal<int32_t> flagsInt32Invalid;
    hkVal<uint8_t> flagsUint8Invalid;
    hkVal<uint16_t> flagsUint16Invalid;
    hkVal<uint32_t> flagsUint32Invalid;
    bool m_complexHiddenTypeCopyEnd;       // 0x170
};

// src: PC_PDB_2019 0x141f4bc80
hkbCustomTestGeneratorComplexTypes::hkbCustomTestGeneratorComplexTypes()
    : m_complexTypeHkObjectPtr(0),
      enumInt8(0), enumInt16(0), enumInt32(0), enumUint8(0), enumUint16(0), enumUint32(0),
      enumInt8Invalid(7), enumInt16Invalid(7), enumInt32Invalid(7),
      enumUint8Invalid(7), enumUint16Invalid(7), enumUint32Invalid(7),
      flagsInt8(0), flagsInt16(0), flagsInt32(0), flagsUint8(0), flagsUint16(0), flagsUint32(0),
      flagsInt8Invalid(-1), flagsInt16Invalid(-1), flagsInt32Invalid(-1),
      flagsUint8Invalid(0xff), flagsUint16Invalid(0xffff), flagsUint32Invalid(0xffffffff)
{
    m_complexTypeHkQuaternion = DAT_143828650;
    m_complexTypeHkVector4 = _mm_setzero_ps();
}
}   // namespace f4m_141f4bc80

// @f4 0x141f4f4b0
// hkbCustomTestGeneratorBoneTypes::`scalar deleting destructor'
namespace f4m_141f4f4c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbCustomTestGeneratorBoneTypes_dtor(void* self);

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

hkObj* target_141f4f4c0(hkObj* self, uint32_t flags) {
    hkbCustomTestGeneratorBoneTypes_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x5c0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f4f4c0

// @f4 0x141f4f510
// hkbCustomTestGeneratorComplexTypes::`scalar deleting destructor'
namespace f4m_141f4f520 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbCustomTestGeneratorComplexTypes_dtor(void* self);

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

hkObj* target_141f4f520(hkObj* self, uint32_t flags) {
    hkbCustomTestGeneratorComplexTypes_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x180 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f4f520

// @f4 0x141f4f5d0
// hkbCustomTestGeneratorNestedTypes::`scalar deleting destructor'
namespace f4m_141f4f5e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbCustomTestGeneratorNestedTypes_dtor(void* self);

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

hkObj* target_141f4f5e0(hkObj* self, uint32_t flags) {
    hkbCustomTestGeneratorNestedTypes_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x590 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f4f5e0
