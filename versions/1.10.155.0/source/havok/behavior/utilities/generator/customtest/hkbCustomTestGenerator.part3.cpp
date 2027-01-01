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

// @f4 0x141f4bd60
// hkbCustomTestGeneratorHiddenTypes::hkbCustomTestGeneratorHiddenTypes   hkbcustomtestgenerator.h:26
namespace f4m_141f4bd70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ea2998[];
void hkbReferencePoseGenerator_ctor_3(void*);

void* hkbCustomTestGeneratorHiddenTypes_ctor_3(Object* apArg1)
{
    hkbReferencePoseGenerator_ctor_3(apArg1);
    apArg1->m0 = DAT_142ea2998;
    return apArg1;
}
}   // namespace f4m_141f4bd70

// @f4 0x141f4bd90
// hkbCustomTestGeneratorNestedTypesBase::hkbCustomTestGeneratorNestedTypesBase   hkbcustomtestgenerator.h:251
namespace f4m_141f4bda0 {
// src: PC_PDB_2019 0x141f4bda0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkbCustomIdSelector;
class hkbGenerator;
class hkbModifier;

struct hkbCustomTestGeneratorComplexTypes
{
public:
    hkbCustomTestGeneratorComplexTypes();
    virtual ~hkbCustomTestGeneratorComplexTypes();
    uint8_t pad08[0x178];
};

struct hkRefPtr_hkbGenerator
{
    hkRefPtr_hkbGenerator() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkRefPtr_hkbModifier
{
    hkRefPtr_hkbModifier() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkRefPtr_hkbCustomIdSelector
{
    hkRefPtr_hkbCustomIdSelector() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkArray_bool_hkContainerHeapAllocator
{
    hkArray_bool_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkBool_hkContainerHeapAllocator
{
    hkArray_hkBool_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_char_const_hkContainerHeapAllocator
{
    hkArray_char_const_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkStringPtr_hkContainerHeapAllocator
{
    hkArray_hkStringPtr_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_signed_char_hkContainerHeapAllocator
{
    hkArray_signed_char_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_short_hkContainerHeapAllocator
{
    hkArray_short_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_int_hkContainerHeapAllocator
{
    hkArray_int_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_unsigned_char_hkContainerHeapAllocator
{
    hkArray_unsigned_char_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_unsigned_short_hkContainerHeapAllocator
{
    hkArray_unsigned_short_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_unsigned_int_hkContainerHeapAllocator
{
    hkArray_unsigned_int_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_float_hkContainerHeapAllocator
{
    hkArray_float_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkbGenerator_hkContainerHeapAllocator
{
    hkArray_hkbGenerator_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkRefPtr_hkbGenerator_hkContainerHeapAll_b575
{
    hkArray_hkRefPtr_hkbGenerator_hkContainerHeapAll_b575() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkbModifier_hkContainerHeapAllocator
{
    hkArray_hkbModifier_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkRefPtr_hkbModifier_hkContainerHeapAllo_204a
{
    hkArray_hkRefPtr_hkbModifier_hkContainerHeapAllo_204a() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkbCustomIdSelector_hkContainerHeapAlloc_b2f2
{
    hkArray_hkbCustomIdSelector_hkContainerHeapAlloc_b2f2() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkRefPtr_hkbCustomIdSelector_hkContainer_b4ed
{
    hkArray_hkRefPtr_hkbCustomIdSelector_hkContainer_b4ed() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkbCustomTestGeneratorNestedTypesBase : public hkbCustomTestGeneratorComplexTypes
{
public:
    hkbCustomTestGeneratorNestedTypesBase();

    hkbGenerator* m_nestedTypeHkbGeneratorPtr;   // 180
    hkRefPtr_hkbGenerator m_nestedTypeHkbGeneratorRefPtr;   // 188 hkRefPtr<hkbGenerator>
    hkbModifier* m_nestedTypeHkbModifierPtr;   // 190
    hkRefPtr_hkbModifier m_nestedTypeHkbModifierRefPtr;   // 198 hkRefPtr<hkbModifier>
    hkbCustomIdSelector* m_nestedTypeHkbCustomIdSelectorPtr;   // 1A0
    hkRefPtr_hkbCustomIdSelector m_nestedTypeHkbCustomIdSelectorRefPtr;   // 1A8 hkRefPtr<hkbCustomIdSelector>
    hkArray_bool_hkContainerHeapAllocator m_nestedTypeArrayBool;   // 1B0 hkArray<bool,hkContainerHeapAllocator>
    hkArray_hkBool_hkContainerHeapAllocator m_nestedTypeArrayHkBool;   // 1C0 hkArray<hkBool,hkContainerHeapAllocator>
    hkArray_char_const_hkContainerHeapAllocator m_nestedTypeArrayCString;   // 1D0 hkArray<char const *,hkContainerHeapAllocator>
    hkArray_hkStringPtr_hkContainerHeapAllocator m_nestedTypeArrayHkStringPtr;   // 1E0 hkArray<hkStringPtr,hkContainerHeapAllocator>
    hkArray_signed_char_hkContainerHeapAllocator m_nestedTypeArrayHkInt8;   // 1F0 hkArray<signed char,hkContainerHeapAllocator>
    hkArray_short_hkContainerHeapAllocator m_nestedTypeArrayHkInt16;   // 200 hkArray<short,hkContainerHeapAllocator>
    hkArray_int_hkContainerHeapAllocator m_nestedTypeArrayHkInt32;   // 210 hkArray<int,hkContainerHeapAllocator>
    hkArray_unsigned_char_hkContainerHeapAllocator m_nestedTypeArrayHkUint8;   // 220 hkArray<unsigned char,hkContainerHeapAllocator>
    hkArray_unsigned_short_hkContainerHeapAllocator m_nestedTypeArrayHkUint16;   // 230 hkArray<unsigned short,hkContainerHeapAllocator>
    hkArray_unsigned_int_hkContainerHeapAllocator m_nestedTypeArrayHkUint32;   // 240 hkArray<unsigned int,hkContainerHeapAllocator>
    hkArray_float_hkContainerHeapAllocator m_nestedTypeArrayHkReal;   // 250 hkArray<float,hkContainerHeapAllocator>
    hkArray_hkbGenerator_hkContainerHeapAllocator m_nestedTypeArrayHkbGeneratorPtr;   // 260 hkArray<hkbGenerator *,hkContainerHeapAllocator>
    hkArray_hkRefPtr_hkbGenerator_hkContainerHeapAll_b575 m_nestedTypeArrayHkbGeneratorRefPtr;   // 270 hkArray<hkRefPtr<hkbGenerator>,hkContainerHeapAllocator>
    hkArray_hkbModifier_hkContainerHeapAllocator m_nestedTypeArrayHkbModifierPtr;   // 280 hkArray<hkbModifier *,hkContainerHeapAllocator>
    hkArray_hkRefPtr_hkbModifier_hkContainerHeapAllo_204a m_nestedTypeArrayHkbModifierRefPtr;   // 290 hkArray<hkRefPtr<hkbModifier>,hkContainerHeapAllocator>
    hkArray_hkbCustomIdSelector_hkContainerHeapAlloc_b2f2 m_nestedTypeArrayHkbCustomIdSelectorPtr;   // 2A0 hkArray<hkbCustomIdSelector *,hkContainerHeapAllocator>
    hkArray_hkRefPtr_hkbCustomIdSelector_hkContainer_b4ed m_nestedTypeArrayHkbCustomIdSelectorRefPtr;   // 2B0 hkArray<hkRefPtr<hkbCustomIdSelector>,hkContainerHeapAllocator>
};

hkbCustomTestGeneratorNestedTypesBase::hkbCustomTestGeneratorNestedTypesBase()
    : hkbCustomTestGeneratorComplexTypes(), m_nestedTypeHkbGeneratorPtr(0), m_nestedTypeHkbGeneratorRefPtr(), m_nestedTypeHkbModifierPtr(0), m_nestedTypeHkbModifierRefPtr(), m_nestedTypeHkbCustomIdSelectorPtr(0), m_nestedTypeHkbCustomIdSelectorRefPtr(), m_nestedTypeArrayBool(), m_nestedTypeArrayHkBool(), m_nestedTypeArrayCString(), m_nestedTypeArrayHkStringPtr(), m_nestedTypeArrayHkInt8(), m_nestedTypeArrayHkInt16(), m_nestedTypeArrayHkInt32(), m_nestedTypeArrayHkUint8(), m_nestedTypeArrayHkUint16(), m_nestedTypeArrayHkUint32(), m_nestedTypeArrayHkReal(), m_nestedTypeArrayHkbGeneratorPtr(), m_nestedTypeArrayHkbGeneratorRefPtr(), m_nestedTypeArrayHkbModifierPtr(), m_nestedTypeArrayHkbModifierRefPtr(), m_nestedTypeArrayHkbCustomIdSelectorPtr(), m_nestedTypeArrayHkbCustomIdSelectorRefPtr()
{
}
}   // namespace f4m_141f4bda0

// @f4 0x141f4bf70
// hkbCustomTestGeneratorSimpleTypes::hkbCustomTestGeneratorSimpleTypes   hkbcustomtestgenerator.h:62
namespace f4m_141f4bf80 {
extern uint8_t DAT_142ea2a98[];
extern void hkStringPtr_ctor(uint64_t);
extern void hkbReferencePoseGenerator_ctor_3(void);

uint64_t * hkbCustomTestGeneratorSimpleTypes_ctor_3(uint64_t *argument1)
{
  hkbReferencePoseGenerator_ctor_3();
  argument1[0x13] = 0;
  argument1[0x14] = 0;
  *(uint16_t *)((int64_t)argument1 + 0xa9) = 0;
  argument1[0x16] = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ea2a98);
  hkStringPtr_ctor((uint64_t)(argument1 + 0x17));
  *(uint8_t *)(argument1 + 0x18) = 0;
  *(uint16_t *)((int64_t)argument1 + 0xc2) = 0;
  *(uint32_t *)((int64_t)argument1 + 0xc4) = 0;
  *(uint8_t *)(argument1 + 0x19) = 0;
  *(uint16_t *)((int64_t)argument1 + 0xca) = 0;
  *(uint64_t *)((int64_t)argument1 + 0xcc) = 0;
  *(uint8_t *)(argument1 + 0x1d) = 0;
  *(uint16_t *)((int64_t)argument1 + 0xea) = 0;
  *(uint32_t *)((int64_t)argument1 + 0xec) = 0;
  *(uint8_t *)(argument1 + 0x1e) = 0;
  *(uint16_t *)((int64_t)argument1 + 0xf2) = 0;
  *(uint64_t *)((int64_t)argument1 + 0xf4) = 0;
  return argument1;
}
}   // namespace f4m_141f4bf80

// @f4 0x141f4c310
// hkbCustomTestGenerator::~hkbCustomTestGenerator
namespace f4m_141f4c320 {
struct Object;

struct Object
{
    uint8_t pad0[0x5c8];
    unsigned char m5c8; // +0x5c8
    uint8_t pad5c9[0xf];
    unsigned char m5d8; // +0x5d8
    uint8_t pad5d9[0xf];
    unsigned char m5e8; // +0x5e8
    uint8_t pad5e9[0xf];
    unsigned char m5f8; // +0x5f8
    uint8_t pad5f9[0x57];
    unsigned char m650; // +0x650
    uint8_t pad651[0xf];
    unsigned char m660; // +0x660
};

void hkStringPtr_dtor(void*);
void hkbCustomTestGeneratorBoneTypes_dtor(void*);

void hkbCustomTestGenerator_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m660);
    hkStringPtr_dtor(&apArg1->m650);
    hkStringPtr_dtor(&apArg1->m5f8);
    hkStringPtr_dtor(&apArg1->m5e8);
    hkStringPtr_dtor(&apArg1->m5d8);
    hkStringPtr_dtor(&apArg1->m5c8);
    hkbCustomTestGeneratorBoneTypes_dtor(apArg1);
}
}   // namespace f4m_141f4c320

// @f4 0x141f4c370
// hkbCustomTestGeneratorAnnotatedTypes::~hkbCustomTestGeneratorAnnotatedTypes
namespace f4m_141f4c380 {
struct Object;

struct Object
{
    uint8_t pad0[0x5c8];
    unsigned char m5c8; // +0x5c8
    uint8_t pad5c9[0xf];
    unsigned char m5d8; // +0x5d8
    uint8_t pad5d9[0xf];
    unsigned char m5e8; // +0x5e8
    uint8_t pad5e9[0xf];
    unsigned char m5f8; // +0x5f8
    uint8_t pad5f9[0x57];
    unsigned char m650; // +0x650
    uint8_t pad651[0xf];
    unsigned char m660; // +0x660
};

void hkStringPtr_dtor(void*);
void hkbCustomTestGeneratorBoneTypes_dtor(void*);

void hkbCustomTestGeneratorAnnotatedTypes_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m660);
    hkStringPtr_dtor(&apArg1->m650);
    hkStringPtr_dtor(&apArg1->m5f8);
    hkStringPtr_dtor(&apArg1->m5e8);
    hkStringPtr_dtor(&apArg1->m5d8);
    hkStringPtr_dtor(&apArg1->m5c8);
    hkbCustomTestGeneratorBoneTypes_dtor(apArg1);
}
}   // namespace f4m_141f4c380

// @f4 0x141f4c3d0
// hkbCustomTestGeneratorBoneTypes::~hkbCustomTestGeneratorBoneTypes
namespace f4m_141f4c3e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x5a8];
    void* m5a8; // +0x5a8
    void* m5b0; // +0x5b0
};


void hkbCustomTestGeneratorNestedTypes_dtor(Object*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkbCustomTestGeneratorBoneTypes_dtor(Object* apArg1)
{
    if (apArg1->m5b0 != 0)
    {
        HkRemoveReference(apArg1->m5b0);
    }
    (&apArg1->m5b0)[0] = 0;
    if (apArg1->m5a8 != 0)
    {
        HkRemoveReference(apArg1->m5a8);
    }
    apArg1->m5a8 = 0;
    hkbCustomTestGeneratorNestedTypes_dtor(apArg1);
}
}   // namespace f4m_141f4c3e0

// @f4 0x141f4cce0
// hkbCustomTestGeneratorSimpleTypes::~hkbCustomTestGeneratorSimpleTypes
namespace f4m_141f4ccf0 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void hkStringPtr_dtor(void*);
void hkbGenerator_dtor(void*);

void hkbCustomTestGeneratorSimpleTypes_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->mb8);
    hkbGenerator_dtor(apArg1);
}
}   // namespace f4m_141f4ccf0

// @f4 0x141f4cd10
// hkbCustomTestGenerator::operator new   hkbcustomtestgenerator.h:499
namespace f4m_141f4cd20 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbCustomTestGenerator_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f4cd20

// @f4 0x141f4cd60
// hkbCustomTestGenerator::operator delete   hkbcustomtestgenerator.h:499
namespace f4m_141f4cd70 {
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

void hkbCustomTestGenerator_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f4cd70

// @f4 0x141f4cdb0
// hkbCustomTestGeneratorAnnotatedTypes::operator delete   hkbcustomtestgenerator.h:349
namespace f4m_141f4cdc0 {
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

void hkbCustomTestGeneratorAnnotatedTypes_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f4cdc0

// @f4 0x141f4ce00
// hkbCustomTestGeneratorBoneTypes::operator delete   hkbcustomtestgenerator.h:298
namespace f4m_141f4ce10 {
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

void hkbCustomTestGeneratorBoneTypes_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f4ce10

// @f4 0x141f4ce50
// hkbCustomTestGeneratorComplexTypes::operator delete   hkbcustomtestgenerator.h:130
namespace f4m_141f4ce60 {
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

void hkbCustomTestGeneratorComplexTypes_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f4ce60

// @f4 0x141f4cea0
// hkbCustomTestGeneratorHiddenTypes::operator delete   hkbcustomtestgenerator.h:24
namespace f4m_141f4ceb0 {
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

void hkbCustomTestGeneratorHiddenTypes_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f4ceb0

// @f4 0x141f4cef0
// hkbCustomTestGeneratorNestedTypes::operator delete   hkbcustomtestgenerator.h:285
namespace f4m_141f4cf00 {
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

void hkbCustomTestGeneratorNestedTypes_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f4cf00

// @f4 0x141f4cf40
// hkbCustomTestGeneratorNestedTypesBase::operator delete   hkbcustomtestgenerator.h:249
namespace f4m_141f4cf50 {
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

void hkbCustomTestGeneratorNestedTypesBase_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f4cf50

// @f4 0x141f4cf90
// hkbCustomTestGeneratorSimpleTypes::operator delete   hkbcustomtestgenerator.h:38
namespace f4m_141f4cfa0 {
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

void hkbCustomTestGeneratorSimpleTypes_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f4cfa0

// @f4 0x141f4d320
// hkArray<hkRefPtr<hkbCustomIdSelector>,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_141f4d330 {
class hkMemoryAllocator;
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkResult {
    enum Result {
        HK_SUCCESS = 0,
        HK_FAILURE = 1
    };
    Result m_enum;
    hkResult() {}
    hkResult(Result r) : m_enum(r) {}
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElems, int sizeElem);

    template <typename T>
    static __forceinline void constructWithArray(T* t, int n, const T* tcopy) {
        for (int i = 0; i < n; ++i) {
            ::new (static_cast<void*>(t + i)) T(tcopy[i]);
        }
    }

    template <typename T>
    static __forceinline void destruct(T* t, int n) {
        for (int i = n - 1; i >= 0; --i) {
            static_cast<T*>(t)[i].~T();
        }
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual const void* getClassType() const { return 0; }
    virtual void calcContentStatistics() const {}
    virtual void deleteThisReferencedObject() const {}

    union {
        struct {
            mutable uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        mutable volatile uint32_t m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags == 0) return;
        uint32_t oldVal, newVal;
        do {
            oldVal = m_memSizeAndRefCount;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while ((uint32_t)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, (long)newVal, (long)oldVal) != oldVal);
    }

    void removeReference() const {
        if (m_memSizeAndFlags == 0) return;
        uint32_t oldVal, newVal;
        do {
            oldVal = m_memSizeAndRefCount;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while ((uint32_t)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, (long)newVal, (long)oldVal) != oldVal);
        if ((newVal & 0xffff) == 0) {
            deleteThisReferencedObject();
        }
    }
};

class hkbCustomIdSelector : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;

    __forceinline hkRefPtr() : m_pntr(0) {}
    __forceinline hkRefPtr(T* ptr) : m_pntr(ptr) {
        if (m_pntr) m_pntr->addReference();
    }
    __forceinline hkRefPtr(const hkRefPtr& other) {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        m_pntr = other.m_pntr;
    }
    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    __forceinline hkRefPtr& operator=(const hkRefPtr& other) {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = other.m_pntr;
        return *this;
    }

    T* get() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    T& operator*() const { return *m_pntr; }
};

struct hkContainerHeapAllocator {};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int newCapacity = 2 * capacity;
            int newSize = n < newCapacity ? newCapacity : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return hkResult(hkResult::HK_SUCCESS);
    }

    static __forceinline void copy(T* dst, const T* src, int n) {
        for (int i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& allocator, const hkArrayBase& src) {
        const int oldSize = m_size;
        const int newSize = src.getSize();
        const int copiedSize = newSize > oldSize ? oldSize : newSize;

        _reserve(allocator, newSize);
        hkArrayUtil::destruct(m_data + newSize, oldSize - newSize);
        copy(m_data, src.m_data, copiedSize);
        hkArrayUtil::constructWithArray(m_data + copiedSize, newSize - copiedSize, src.m_data + copiedSize);
        m_size = newSize;
        return *this;
    }
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141f4d330
template <>
hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator>&
hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator>::operator=(
    const hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator>& a)
{
    this->copyFromArray(hkContainerHeapAllocator_s_alloc, a);
    return *this;
}
}   // namespace f4m_141f4d330

// @f4 0x141f4d530
// hkArray<hkRefPtr<hkbModifier>,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_141f4d540 {
// Array copy-assignment for a vector of counted references.  // src: PC_PDB_2019 0x141f4d540
// src: Havok Content Tools 2012.1.0

typedef volatile long LockedLong;

struct hkResult {
    int m_enum;
    hkResult() : m_enum(0) {}
    hkResult(const hkResult& other) : m_enum(other.m_enum) {}
};

class hkMemoryAllocator {
public:
    unsigned char m_reserved[8];
};

struct hkContainerHeapAllocator {
    unsigned char m_reserved[1];
};

extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElements, int itemSize);
};

union hkRefCountBits {
    uint32_t m_raw;
    struct {
        uint16_t m_lo;
        uint16_t m_hi;
    } m_words;
    struct {
        unsigned m_count : 16;
        unsigned m_flags : 16;
    } m_bits;
};

class hkbModifier {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void releaseObject() = 0;
    hkRefCountBits m_refCount;
};

inline void addRefInline(hkbModifier* obj)
{
    if (obj == nullptr || obj->m_refCount.m_words.m_hi == 0)
        return;
    for (;;) {
        const uint32_t oldValue = obj->m_refCount.m_raw;
        hkRefCountBits next;
        next.m_raw = oldValue;
        ++next.m_bits.m_count;
        const uint32_t newValue = next.m_raw;
        if ((uint32_t)_InterlockedCompareExchange(
                (LockedLong*)&obj->m_refCount.m_raw, (long)newValue, (long)oldValue) == oldValue)
            return;
    }
}

inline void removeRefInline(hkbModifier* obj)
{
    if (obj == nullptr || obj->m_refCount.m_words.m_hi == 0)
        return;
    uint32_t newValue;
    for (;;) {
        const uint32_t oldValue = obj->m_refCount.m_raw;
        hkRefCountBits next;
        next.m_raw = oldValue;
        --next.m_bits.m_count;
        newValue = next.m_raw;
        if ((uint32_t)_InterlockedCompareExchange(
                (LockedLong*)&obj->m_refCount.m_raw, (long)newValue, (long)oldValue) == oldValue)
            break;
    }
    if ((uint16_t)newValue == 0)
        obj->releaseObject();
}

template <class T>
class hkRefPtr {
public:
    T* m_ptr;
    hkRefPtr& operator=(const hkRefPtr& other);
};

template <class T>
inline hkRefPtr<T>& hkRefPtr<T>::operator=(const hkRefPtr& other)
{
    hkbModifier* const newObj = other.m_ptr;
    if (newObj != nullptr && newObj->m_refCount.m_words.m_hi != 0) {
        for (;;) {
            const uint32_t oldValue = newObj->m_refCount.m_raw;
            hkRefCountBits next;
            next.m_raw = oldValue;
            ++next.m_bits.m_count;
            const uint32_t newValue = next.m_raw;
            if ((uint32_t)_InterlockedCompareExchange(
                    (LockedLong*)&newObj->m_refCount.m_raw, (long)newValue, (long)oldValue) == oldValue)
                break;
        }
    }
    hkbModifier* const oldObj = m_ptr;
    if (oldObj != nullptr && oldObj->m_refCount.m_words.m_hi != 0) {
        uint32_t newValue;
        for (;;) {
            const uint32_t oldValue = oldObj->m_refCount.m_raw;
            hkRefCountBits next;
            next.m_raw = oldValue;
            --next.m_bits.m_count;
            newValue = next.m_raw;
            if ((uint32_t)_InterlockedCompareExchange(
                    (LockedLong*)&oldObj->m_refCount.m_raw, (long)newValue, (long)oldValue) == oldValue)
                break;
        }
        if ((uint16_t)newValue == 0)
            oldObj->releaseObject();
    }
    m_ptr = other.m_ptr;
    return *this;
}

template <class T, class A>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacity;
    hkArray& operator=(const hkArray& a);
};

hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator>&
hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int srcSize = a.m_size;
    const int oldSize = m_size;
    const int common = srcSize > oldSize ? oldSize : srcSize;
    int capacity = m_capacity & 0x3fffffff;
    if (capacity < srcSize) {
        int requested = srcSize;
        if (requested < capacity + capacity)
            requested = capacity + capacity;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, requested, (int)sizeof(T));
    }

    hkRefPtr<hkbModifier>* const base = m_data + srcSize;
    const int toDestroy = oldSize - srcSize;
    for (int k = toDestroy - 1; k >= 0; --k) {
        hkRefPtr<hkbModifier>* const slot = &base[k];
        removeRefInline(slot->m_ptr);
        slot->m_ptr = nullptr;
    }

    const hkRefPtr<hkbModifier>* const src = a.m_data;
    hkRefPtr<hkbModifier>* const dst = m_data;
    for (int i = 0; i < common; ++i)
        dst[i] = src[i];

    const hkRefPtr<hkbModifier>* const newSrc = a.m_data + common;
    hkRefPtr<hkbModifier>* const newDst = m_data + common;
    const int extra = srcSize - common;
    for (int i = 0; i < extra; ++i) {
        hkRefPtr<hkbModifier>* const target = newDst + i;
        if (target == nullptr)
            continue;
        hkbModifier* const newObj = newSrc[i].m_ptr;
        if (newObj != nullptr && newObj->m_refCount.m_words.m_hi != 0)
            addRefInline(newObj);
        target->m_ptr = newSrc[i].m_ptr;
    }

    m_size = srcSize;
    return *this;
}
}   // namespace f4m_141f4d540

// @f4 0x141f4d9c0
// hkbBindable::operator=
namespace f4m_141f4d9d0 {
// A behavior object whose properties can be bound to variables: its binding set, the cached bindable children and
// two state flags. Assignment copies the reference-counted base and every member.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkbVariableBindingSet : public hkReferencedObject
{
};

class hkbBindable : public hkReferencedObject
{
public:
    hkbBindable& operator=(const hkbBindable& other);

    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*, ContainerHeap> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

// src: PC_PDB_2019 0x141f4d9d0
hkbBindable& hkbBindable::operator=(const hkbBindable& other)
{
    hkReferencedObject::operator=(other);
    m_variableBindingSet = other.m_variableBindingSet;
    m_cachedBindables = other.m_cachedBindables;
    m_areBindablesCached = other.m_areBindablesCached;
    m_hasEnableChanged = other.m_hasEnableChanged;
    return *this;
}
}   // namespace f4m_141f4d9d0

// @f4 0x141f4db00
// hkbCustomTestGeneratorComplexTypes::operator=
namespace f4m_141f4db10 {
typedef void (*Callback1V)(void *);
extern void hkbCustomTestGeneratorSimpleTypes_op_assign(void);
struct __declspec(align(16)) Pair32 { uint64_t first; uint64_t second; uint64_t third; uint64_t fourth; };

int64_t hkbCustomTestGeneratorComplexTypes_op_assign(int64_t argument1,int64_t argument2)
{
  uint32_t value1;
  int64_t value2;
  int64_t *value3;
  uint32_t value5;

  hkbCustomTestGeneratorSimpleTypes_op_assign();
  value2 = *(int64_t *)(argument2 + 0x100);
  if ((value2 != 0) && (*(short *)(value2 + 10) != 0)) {
    do {
      value1 = *(uint32_t *)(value2 + 8);
    } while (_InterlockedCompareExchange((long *)((uint32_t *)(value2 + 8)), (long)((value1 + 1 ^ value1) & 0xffff ^ value1), (long)(value1)) != (long)(value1));
  }
  value3 = *(int64_t **)(argument1 + 0x100);
  if ((value3 != (int64_t *)0x0) && (*(short *)((int64_t)value3 + 10) != 0)) {
    do {
      value1 = *(uint32_t *)(value3 + 1);
      value5 = (value1 - 1 ^ value1) & 0xffff ^ value1;
    } while (_InterlockedCompareExchange((long *)((uint32_t *)(value3 + 1)), (long)(value5), (long)(value1)) != (long)(value1));
    if ((short)value5 == 0) {
      ((Callback1V)(*(uint64_t *)(*value3 + 0x18)))(value3);
    }
  }
  *(uint64_t *)(argument1 + 0x100) = *(uint64_t *)(argument2 + 0x100);
  *(uint8_t *)(argument1 + 0x108) = *(uint8_t *)(argument2 + 0x108);
  *(Pair32 *)(argument1 + 0x110) = *(Pair32 *)(argument2 + 0x110);
  *(uint8_t *)(argument1 + 0x130) = *(uint8_t *)(argument2 + 0x130);
  *(uint16_t *)(argument1 + 0x132) = *(uint16_t *)(argument2 + 0x132);
  *(uint32_t *)(argument1 + 0x134) = *(uint32_t *)(argument2 + 0x134);
  *(uint8_t *)(argument1 + 0x138) = *(uint8_t *)(argument2 + 0x138);
  *(uint16_t *)(argument1 + 0x13a) = *(uint16_t *)(argument2 + 0x13a);
  *(uint32_t *)(argument1 + 0x13c) = *(uint32_t *)(argument2 + 0x13c);
  *(uint8_t *)(argument1 + 0x140) = *(uint8_t *)(argument2 + 0x140);
  *(uint16_t *)(argument1 + 0x142) = *(uint16_t *)(argument2 + 0x142);
  *(uint32_t *)(argument1 + 0x144) = *(uint32_t *)(argument2 + 0x144);
  *(uint8_t *)(argument1 + 0x148) = *(uint8_t *)(argument2 + 0x148);
  *(uint16_t *)(argument1 + 0x14a) = *(uint16_t *)(argument2 + 0x14a);
  *(uint32_t *)(argument1 + 0x14c) = *(uint32_t *)(argument2 + 0x14c);
  *(uint8_t *)(argument1 + 0x150) = *(uint8_t *)(argument2 + 0x150);
  *(uint16_t *)(argument1 + 0x152) = *(uint16_t *)(argument2 + 0x152);
  *(uint32_t *)(argument1 + 0x154) = *(uint32_t *)(argument2 + 0x154);
  *(uint8_t *)(argument1 + 0x158) = *(uint8_t *)(argument2 + 0x158);
  *(uint16_t *)(argument1 + 0x15a) = *(uint16_t *)(argument2 + 0x15a);
  *(uint32_t *)(argument1 + 0x15c) = *(uint32_t *)(argument2 + 0x15c);
  *(uint8_t *)(argument1 + 0x160) = *(uint8_t *)(argument2 + 0x160);
  *(uint16_t *)(argument1 + 0x162) = *(uint16_t *)(argument2 + 0x162);
  *(uint32_t *)(argument1 + 0x164) = *(uint32_t *)(argument2 + 0x164);
  *(uint8_t *)(argument1 + 0x168) = *(uint8_t *)(argument2 + 0x168);
  *(uint16_t *)(argument1 + 0x16a) = *(uint16_t *)(argument2 + 0x16a);
  *(uint32_t *)(argument1 + 0x16c) = *(uint32_t *)(argument2 + 0x16c);
  *(uint8_t *)(argument1 + 0x170) = *(uint8_t *)(argument2 + 0x170);
  return argument1;
}
}   // namespace f4m_141f4db10

// @f4 0x141f4dd10
// hkbCustomTestGeneratorHiddenTypes::operator=
namespace f4m_141f4dd20 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x88];
    void* m88; // +0x88
    unsigned char m90; // +0x90
    unsigned char m91; // +0x91
    unsigned char m92; // +0x92
};

struct Object2
{
    uint8_t pad0[0x88];
    void* m88; // +0x88
    unsigned char m90; // +0x90
    unsigned char m91; // +0x91
    unsigned char m92; // +0x92
};

void hkbGenerator_op_assign(void*, void*);

void* hkbCustomTestGeneratorHiddenTypes_op_assign(Object2* apArg1, Object* apArg2)
{
    hkbGenerator_op_assign(apArg1, apArg2);
    apArg1->m88 = apArg2->m88;
    apArg1->m90 = apArg2->m90;
    apArg1->m91 = apArg2->m91;
    apArg1->m92 = apArg2->m92;
    return apArg1;
}
}   // namespace f4m_141f4dd20

// @f4 0x141f4ef20
// hkbCustomTestGeneratorSimpleTypes::operator=
namespace f4m_141f4ef30 {
extern void hkStringPtr_op_assign(uint64_t, uint64_t);
extern void hkbGenerator_op_assign(void);

int64_t hkbCustomTestGeneratorSimpleTypes_op_assign(int64_t argument1,int64_t argument2)
{
  hkbGenerator_op_assign();
  *(uint64_t *)(argument1 + 0x88) = *(uint64_t *)(argument2 + 0x88);
  *(uint8_t *)(argument1 + 0x90) = *(uint8_t *)(argument2 + 0x90);
  *(uint8_t *)(argument1 + 0x91) = *(uint8_t *)(argument2 + 0x91);
  *(uint8_t *)(argument1 + 0x92) = *(uint8_t *)(argument2 + 0x92);
  *(uint64_t *)(argument1 + 0x98) = *(uint64_t *)(argument2 + 0x98);
  *(uint64_t *)(argument1 + 0xa0) = *(uint64_t *)(argument2 + 0xa0);
  *(uint8_t *)(argument1 + 0xa8) = *(uint8_t *)(argument2 + 0xa8);
  *(uint8_t *)(argument1 + 0xa9) = *(uint8_t *)(argument2 + 0xa9);
  *(uint8_t *)(argument1 + 0xaa) = *(uint8_t *)(argument2 + 0xaa);
  *(uint64_t *)(argument1 + 0xb0) = *(uint64_t *)(argument2 + 0xb0);
  hkStringPtr_op_assign((uint64_t)(argument1 + 0xb8), (uint64_t)(argument2 + 0xb8));
  *(uint8_t *)(argument1 + 0xc0) = *(uint8_t *)(argument2 + 0xc0);
  *(uint16_t *)(argument1 + 0xc2) = *(uint16_t *)(argument2 + 0xc2);
  *(uint32_t *)(argument1 + 0xc4) = *(uint32_t *)(argument2 + 0xc4);
  *(uint8_t *)(argument1 + 200) = *(uint8_t *)(argument2 + 200);
  *(uint16_t *)(argument1 + 0xca) = *(uint16_t *)(argument2 + 0xca);
  *(uint32_t *)(argument1 + 0xcc) = *(uint32_t *)(argument2 + 0xcc);
  *(uint32_t *)(argument1 + 0xd0) = *(uint32_t *)(argument2 + 0xd0);
  *(uint8_t *)(argument1 + 0xd4) = *(uint8_t *)(argument2 + 0xd4);
  *(uint16_t *)(argument1 + 0xd6) = *(uint16_t *)(argument2 + 0xd6);
  *(uint32_t *)(argument1 + 0xd8) = *(uint32_t *)(argument2 + 0xd8);
  *(uint8_t *)(argument1 + 0xdc) = *(uint8_t *)(argument2 + 0xdc);
  *(uint16_t *)(argument1 + 0xde) = *(uint16_t *)(argument2 + 0xde);
  *(uint32_t *)(argument1 + 0xe0) = *(uint32_t *)(argument2 + 0xe0);
  *(uint32_t *)(argument1 + 0xe4) = *(uint32_t *)(argument2 + 0xe4);
  *(uint8_t *)(argument1 + 0xe8) = *(uint8_t *)(argument2 + 0xe8);
  *(uint16_t *)(argument1 + 0xea) = *(uint16_t *)(argument2 + 0xea);
  *(uint32_t *)(argument1 + 0xec) = *(uint32_t *)(argument2 + 0xec);
  *(uint8_t *)(argument1 + 0xf0) = *(uint8_t *)(argument2 + 0xf0);
  *(uint16_t *)(argument1 + 0xf2) = *(uint16_t *)(argument2 + 0xf2);
  *(uint32_t *)(argument1 + 0xf4) = *(uint32_t *)(argument2 + 0xf4);
  *(uint32_t *)(argument1 + 0xf8) = *(uint32_t *)(argument2 + 0xf8);
  *(uint8_t *)(argument1 + 0xfc) = *(uint8_t *)(argument2 + 0xfc);
  return argument1;
}
}   // namespace f4m_141f4ef30

// @f4 0x141f4f100
// hkbGenerator::operator=
namespace f4m_141f4f110 {
extern void hkStringPtr_op_assign(uint64_t, uint64_t);
extern void hkbBindable_op_assign(void);

int64_t hkbGenerator_op_assign(int64_t argument1,int64_t argument2)
{
  hkbBindable_op_assign();
  *(uint64_t *)(argument1 + 0x30) = *(uint64_t *)(argument2 + 0x30);
  hkStringPtr_op_assign((uint64_t)(argument1 + 0x38), (uint64_t)(argument2 + 0x38));
  *(uint16_t *)(argument1 + 0x40) = *(uint16_t *)(argument2 + 0x40);
  *(uint8_t *)(argument1 + 0x42) = *(uint8_t *)(argument2 + 0x42);
  *(uint8_t *)(argument1 + 0x43) = *(uint8_t *)(argument2 + 0x43);
  *(uint64_t *)(argument1 + 0x48) = *(uint64_t *)(argument2 + 0x48);
  *(uint32_t *)(argument1 + 0x50) = *(uint32_t *)(argument2 + 0x50);
  *(uint32_t *)(argument1 + 0x54) = *(uint32_t *)(argument2 + 0x54);
  *(uint32_t *)(argument1 + 0x58) = *(uint32_t *)(argument2 + 0x58);
  *(uint32_t *)(argument1 + 0x5c) = *(uint32_t *)(argument2 + 0x5c);
  *(uint32_t *)(argument1 + 0x60) = *(uint32_t *)(argument2 + 0x60);
  *(uint32_t *)(argument1 + 100) = *(uint32_t *)(argument2 + 100);
  *(uint32_t *)(argument1 + 0x68) = *(uint32_t *)(argument2 + 0x68);
  *(uint32_t *)(argument1 + 0x6c) = *(uint32_t *)(argument2 + 0x6c);
  *(uint32_t *)(argument1 + 0x70) = *(uint32_t *)(argument2 + 0x70);
  *(uint32_t *)(argument1 + 0x74) = *(uint32_t *)(argument2 + 0x74);
  *(uint64_t *)(argument1 + 0x78) = *(uint64_t *)(argument2 + 0x78);
  *(uint8_t *)(argument1 + 0x80) = *(uint8_t *)(argument2 + 0x80);
  *(uint8_t *)(argument1 + 0x81) = *(uint8_t *)(argument2 + 0x81);
  *(uint8_t *)(argument1 + 0x82) = *(uint8_t *)(argument2 + 0x82);
  *(uint8_t *)(argument1 + 0x83) = *(uint8_t *)(argument2 + 0x83);
  return argument1;
}
}   // namespace f4m_141f4f110

// @f4 0x141f4f1d0
// hkbNode::operator=
namespace f4m_141f4f1e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    unsigned short m40; // +0x40
    unsigned char m42; // +0x42
    unsigned char m43; // +0x43
    uint8_t pad44[0x4];
    void* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    unsigned short m40; // +0x40
    unsigned char m42; // +0x42
    unsigned char m43; // +0x43
    uint8_t pad44[0x4];
    void* m48; // +0x48
};

void hkStringPtr_op_assign(void*, void*);
void hkbBindable_op_assign(void*, void*);

void* hkbNode_op_assign(Object2* apArg1, Object* apArg2)
{
    hkbBindable_op_assign(apArg1, apArg2);
    apArg1->m30 = apArg2->m30;
    hkStringPtr_op_assign(&apArg1->m38, &apArg2->m38);
    apArg1->m40 = apArg2->m40;
    apArg1->m42 = apArg2->m42;
    apArg1->m43 = apArg2->m43;
    apArg1->m48 = apArg2->m48;
    return apArg1;
}
}   // namespace f4m_141f4f1e0

// @f4 0x141f4f230
// hkbReferencePoseGenerator::operator=
namespace f4m_141f4f240 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x88];
    void* m88; // +0x88
};

struct Object2
{
    uint8_t pad0[0x88];
    void* m88; // +0x88
};

void hkbGenerator_op_assign(void*, void*);

void* hkbReferencePoseGenerator_op_assign(Object2* apArg1, Object* apArg2)
{
    hkbGenerator_op_assign(apArg1, apArg2);
    apArg1->m88 = apArg2->m88;
    return apArg1;
}
}   // namespace f4m_141f4f240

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

// @f4 0x141f4f570
// hkbCustomTestGeneratorHiddenTypes::`scalar deleting destructor'
namespace f4m_141f4f580 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbGenerator_dtor(void* self);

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

hkObj* target_141f4f580(hkObj* self, uint32_t flags) {
    hkbGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x98 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f4f580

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

// @f4 0x141f4f630
// hkbCustomTestGeneratorNestedTypesBase::`scalar deleting destructor'
namespace f4m_141f4f640 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbCustomTestGeneratorNestedTypesBase_dtor(void* self);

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

hkObj* target_141f4f640(hkObj* self, uint32_t flags) {
    hkbCustomTestGeneratorNestedTypesBase_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x2c0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f4f640

// @f4 0x141f4f690
// hkbCustomTestGeneratorSimpleTypes::`scalar deleting destructor'
namespace f4m_141f4f6a0 {
extern DWORD hkMemoryRouter_s_memoryRouter;

void hkStringPtr_dtor(void* p);
void hkbGenerator_dtor(void* p);

struct TlsHolder_141f4f6a0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
};

struct TlsObject_141f4f6a0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t id);
};

struct Object_141f4f6a0 {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t id;          
};

Object_141f4f6a0* hkbCustomTestGeneratorSimpleTypes_scalar_deleting_destructor(Object_141f4f6a0* object, int flags)
{
    hkStringPtr_dtor((char*)object + 0xb8);
    hkbGenerator_dtor(object);

    if (flags & 1) {
        uint32_t id = 0x100;
        uint16_t raw = object->id;
        if (raw != 0xffff)
            id = raw;

        TlsHolder_141f4f6a0* holder = (TlsHolder_141f4f6a0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        TlsObject_141f4f6a0* tls = (TlsObject_141f4f6a0*)holder->unk58;
        tls->unk10(object, id);
    }

    return object;
}
}   // namespace f4m_141f4f6a0

// @f4 0x141f4ffc0
// hkArrayBase<hkbCustomTestGeneratorNestedTypesBase>::copy   hkarray.inl:99
namespace f4m_141f4ffd0 {
void hkbCustomTestGeneratorNestedTypesBase_op_assign(unsigned __int64, unsigned __int64);

void hkArrayBase_copy(unsigned __int64 apArg1, unsigned __int64 apArg2, int apArg3)
{
    if (apArg3 > 0)
    {
        unsigned __int64 cur = apArg1;
        unsigned __int64 cur2 = (unsigned int)apArg3;
        do
        {
            hkbCustomTestGeneratorNestedTypesBase_op_assign(cur, (apArg2 - apArg1) + cur);
            cur = cur + 0x2c0;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
}
}   // namespace f4m_141f4ffd0

// @f4 0x141f50540
// hkArrayBase<hkRefPtr<hkbCustomIdSelector> >::copyFromArray   hkarray.inl:137
namespace f4m_141f50550 {
struct hkResult_141f50550 {
    int32_t m_enum;
};

struct hkReferencedObject_141f50550 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141f50550 {
    const hkReferencedObject_141f50550* m_pntr;

    __forceinline hkRefPtr_141f50550(const hkRefPtr_141f50550& rp) {
        const hkReferencedObject_141f50550* p = rp.m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr_141f50550() {
        const hkReferencedObject_141f50550* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((int16_t)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }

    __forceinline void operator=(const hkRefPtr_141f50550& rp) {
        const hkReferencedObject_141f50550* p = rp.m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
        }
        const hkReferencedObject_141f50550* old = m_pntr;
        if (old && old->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = old->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&old->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((int16_t)nextVal == 0) {
                old->deleteThis();
            }
        }
        m_pntr = rp.m_pntr;
    }
};

struct hkMemoryAllocator_141f50550 {
    void* vtbl;
};

extern "C" void hkArrayUtil_reserve(hkResult_141f50550* outRes, hkMemoryAllocator_141f50550& alloc, void* arr, int32_t numElem, int32_t sizeElem);

struct hkArrayBase_141f50550 {
    hkRefPtr_141f50550* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    hkArrayBase_141f50550& copyFromArray(hkMemoryAllocator_141f50550& alloc, const hkArrayBase_141f50550& other);
};

// src: PC_PDB_2019 0x141f50550
hkArrayBase_141f50550& hkArrayBase_141f50550::copyFromArray(hkMemoryAllocator_141f50550& alloc, const hkArrayBase_141f50550& other) {
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t minSize = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t doubled = cap + cap;
        int32_t req = (newSize < doubled) ? doubled : newSize;
        hkResult_141f50550 res;
        hkArrayUtil_reserve(&res, alloc, this, req, (int32_t)sizeof(hkRefPtr_141f50550));
    }
    hkRefPtr_141f50550* destroyBase = m_data + newSize;
    for (int32_t i = oldSize - newSize - 1; i >= 0; --i) {
        destroyBase[i].~hkRefPtr_141f50550();
    }
    const hkRefPtr_141f50550* srcAssign = other.m_data;
    hkRefPtr_141f50550* dstAssign = m_data;
    for (int32_t i = 0; i < minSize; ++i) {
        dstAssign[i] = srcAssign[i];
    }
    const hkRefPtr_141f50550* src = other.m_data + minSize;
    hkRefPtr_141f50550* dst = m_data + minSize;
    int32_t extra = newSize - minSize;
    for (int32_t i = 0; i < extra; ++i) {
        new (dst + i) hkRefPtr_141f50550(src[i]);
    }
    m_size = newSize;
    return *this;
}
}   // namespace f4m_141f50550

// @f4 0x141f50740
// hkArrayBase<hkRefPtr<hkbModifier> >::copyFromArray   hkarray.inl:137
namespace f4m_141f50750 {
struct hkResult_141f50750 {
    int32_t m_enum;
};

struct hkReferencedObject_141f50750 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141f50750 {
    const hkReferencedObject_141f50750* m_pntr;

    __forceinline hkRefPtr_141f50750(const hkRefPtr_141f50750& rp) {
        const hkReferencedObject_141f50750* p = rp.m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr_141f50750() {
        const hkReferencedObject_141f50750* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((int16_t)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }

    __forceinline void operator=(const hkRefPtr_141f50750& rp) {
        const hkReferencedObject_141f50750* p = rp.m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
        }
        const hkReferencedObject_141f50750* old = m_pntr;
        if (old && old->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = old->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&old->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((int16_t)nextVal == 0) {
                old->deleteThis();
            }
        }
        m_pntr = rp.m_pntr;
    }
};

struct hkMemoryAllocator_141f50750 {
    void* vtbl;
};

extern "C" void hkArrayUtil_reserve(hkResult_141f50750* outRes, hkMemoryAllocator_141f50750& alloc, void* arr, int32_t numElem, int32_t sizeElem);

struct hkArrayBase_141f50750 {
    hkRefPtr_141f50750* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    hkArrayBase_141f50750& copyFromArray(hkMemoryAllocator_141f50750& alloc, const hkArrayBase_141f50750& other);
};

// src: PC_PDB_2019 0x141f50750
hkArrayBase_141f50750& hkArrayBase_141f50750::copyFromArray(hkMemoryAllocator_141f50750& alloc, const hkArrayBase_141f50750& other) {
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t minSize = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t doubled = cap + cap;
        int32_t req = (newSize < doubled) ? doubled : newSize;
        hkResult_141f50750 res;
        hkArrayUtil_reserve(&res, alloc, this, req, (int32_t)sizeof(hkRefPtr_141f50750));
    }
    hkRefPtr_141f50750* destroyBase = m_data + newSize;
    for (int32_t i = oldSize - newSize - 1; i >= 0; --i) {
        destroyBase[i].~hkRefPtr_141f50750();
    }
    const hkRefPtr_141f50750* srcAssign = other.m_data;
    hkRefPtr_141f50750* dstAssign = m_data;
    for (int32_t i = 0; i < minSize; ++i) {
        dstAssign[i] = srcAssign[i];
    }
    const hkRefPtr_141f50750* src = other.m_data + minSize;
    hkRefPtr_141f50750* dst = m_data + minSize;
    int32_t extra = newSize - minSize;
    for (int32_t i = 0; i < extra; ++i) {
        new (dst + i) hkRefPtr_141f50750(src[i]);
    }
    m_size = newSize;
    return *this;
}
}   // namespace f4m_141f50750
