#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <new>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141f59960
// hkMemoryMeshMaterial::hkMemoryMeshMaterial   hkmemorymeshmaterial.cpp:21
namespace f4m_141f59970 {
extern __m128 DAT_143828480;
extern __m128 DAT_143828650;
extern "C" {
    extern void* DAT_142ea39a8[];
}

void hkStringPtr_ctor(void* base);

struct BaseSubobject_141f59970
{
    uint64_t unk00;               
};

struct MeshMaterial_141f59970
{
    void* vtable;                 
    uint32_t unk08;               
    uint32_t unk0c;               
    BaseSubobject_141f59970 base; 
    uint64_t unk18;               
    uint32_t unk20;               
    uint32_t unk24;               
    uint64_t unk28;               
    __m128 unk30;                 
    __m128 unk40;                 
    __m128 unk50;                 
    __m128 unk60;                 
    uint64_t unk70;               
    uint64_t unk78;               
};

MeshMaterial_141f59970* hkMemoryMeshMaterial_ctor(MeshMaterial_141f59970* material)
{
    material->vtable = DAT_142ea39a8;
    material->unk08 = 0xffff0001;
    hkStringPtr_ctor(&material->base);
    material->unk24 = 0x80000000;
    memset(&material->unk18, 0, 8);
    material->unk20 = 0;
    memset(&material->unk70, 0, 8);
    memset(&material->unk78, 0, 8);
    material->unk30 = DAT_143828480;
    material->unk40 = DAT_143828650;
    material->unk50 = DAT_143828650;
    material->unk60 = _mm_setzero_ps();
    return material;
}
}   // namespace f4m_141f59970

// @f4 0x141f59b00
// hkMemoryMeshMaterial::operator=   hkmemorymeshmaterial.cpp:200
namespace f4m_141f59b10 {
// Assigning a memory mesh material: name, colors, displacement and tessellation settings, then the texture list
// is emptied and refilled with the source's textures.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkMeshTexture : public hkReferencedObject
{
};

class hkMeshMaterial : public hkReferencedObject
{
};

class hkMemoryMeshMaterial : public hkMeshMaterial
{
public:
    hkMemoryMeshMaterial& operator=(const hkMemoryMeshMaterial& other);

    hkStringPtr m_materialName;
    hkArray<hkRefPtr<hkMeshTexture>, ContainerHeap> m_textures;
    hkVector4f m_diffuseColor;
    hkVector4f m_ambientColor;
    hkVector4f m_specularColor;
    hkVector4f m_emissiveColor;
    hkUlong m_userData;
    hkReal m_tesselationFactor;
    hkReal m_displacementAmount;
};

// src: PC_PDB_2019 0x141f59b10
hkMemoryMeshMaterial& hkMemoryMeshMaterial::operator=(const hkMemoryMeshMaterial& other)
{
    m_materialName = other.m_materialName;
    m_diffuseColor = other.m_diffuseColor;
    m_ambientColor = other.m_ambientColor;
    m_specularColor = other.m_specularColor;
    m_emissiveColor = other.m_emissiveColor;
    m_displacementAmount = other.m_displacementAmount;
    m_tesselationFactor = other.m_tesselationFactor;

    m_textures.setSize(0);
    m_textures.append(other.m_textures);
    return *this;
}
}   // namespace f4m_141f59b10

// @f4 0x141f59c60
// hkMemoryMeshMaterial::createCompatibleVertexFormat   hkmemorymeshmaterial.cpp:39
namespace f4m_141f59c70 {
struct Object;

struct Object
{
    int m0; // +0x0
};

void hkVertexFormat_op_assign(void*, void*, void*, void*);

void* hkMemoryMeshMaterial_createCompatibleVertexFormat(void* apArg1, Object* apArg2, void* apArg3, void* apArg4)
{
    hkVertexFormat_op_assign(apArg4, apArg3, apArg3, apArg4);
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_141f59c70

// @f4 0x141f59c90
// hkMemoryMeshMaterial::createCompatibleVertexBuffer   hkmemorymeshmaterial.cpp:46
namespace f4m_141f59ca0 {
struct Obj
{
    unsigned __int64 m_data;
    unsigned short m_low;
    unsigned short m_state;
};

// src: PC_PDB_2019 0x141f59ca0
Obj* hkMemoryMeshMaterial_createCompatibleVertexBuffer(void* self, Obj* value)
{
    if (value->m_state != 0)
    {
        long* counter = (long*)&value->m_low;
        unsigned long expected;
        unsigned long desired;
        do
        {
            expected = *(unsigned long*)counter;
            unsigned long mixed = (expected + 1) ^ expected;
            desired = (mixed & 0xffff) ^ expected;
        } while (_InterlockedCompareExchange(counter, (long)desired, (long)expected) != (long)expected);
    }
    return value;
}
}   // namespace f4m_141f59ca0

// @f4 0x141f59cd0
// hkMemoryMeshMaterial::isCompatible   hkmemorymeshmaterial.cpp:53
namespace f4m_141f59ce0 {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint8_t hkMemoryMeshVertexBufferClass[];
extern void hkClass_equals(uint64_t, uint64_t);

void hkMemoryMeshMaterial_isCompatible(uint64_t argument1,int64_t *argument2)
{
  uint64_t value1;

  value1 = ((Callback1R)(*(uint64_t *)(*argument2 + 0x10)))((uint64_t)(argument2));
  hkClass_equals((uint64_t)(hkMemoryMeshVertexBufferClass), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141f59ce0

// @f4 0x141f59e40
// hkMemoryMeshMaterial::setName   hkmemorymeshmaterial.cpp:58
namespace f4m_141f59e50 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkStringPtr_op_assign(void*);

void hkMemoryMeshMaterial_setName(Object* apArg1)
{
    hkStringPtr_op_assign(&apArg1->m10);
}
}   // namespace f4m_141f59e50

// @f4 0x141f59e50
// hkMemoryMeshMaterial::getName   hkmemorymeshmaterial.cpp:63
namespace f4m_141f59e60 {
struct UnkObject_141f59e60 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

uint64_t hkMemoryMeshMaterial_getName(UnkObject_141f59e60* obj)
{
    return obj->unk10 & ~(uint64_t)1;
}
}   // namespace f4m_141f59e60

// @f4 0x141f59e60
// hkMemoryMeshMaterial::getNumTextures   hkmemorymeshmaterial.cpp:68
namespace f4m_141f59e70 {
// src: PC_PDB_2019 0x141f59e70
class hkMemoryMeshMaterial {
public:
    virtual int getNumTextures() const;
};

int hkMemoryMeshMaterial::getNumTextures() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x20);
}
}   // namespace f4m_141f59e70

// @f4 0x141f59e70
// hkMemoryMeshMaterial::getTexture   hkmemorymeshmaterial.cpp:73
namespace f4m_141f59e80 {
struct TableHolder_141f59e80
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    void** items;        
};

void* hkMemoryMeshMaterial_getTexture(TableHolder_141f59e80* holder, int index)
{
    return holder->items[index];
}
}   // namespace f4m_141f59e80

// @f4 0x141f59e90
// hkMemoryMeshMaterial::addTexture   hkmemorymeshmaterial.cpp:112
namespace f4m_141f59ea0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint64_t hkMemoryMeshMaterial_reserveTextureSlot(void);

void hkMemoryMeshMaterial_addTexture(int64_t *argument1,uint64_t argument2)
{
  uint32_t value1;

  value1 = (uint32_t)hkMemoryMeshMaterial_reserveTextureSlot();
                     ((Callback3V)(*(uint64_t *)(*argument1 + 0x68)))((uint64_t)(argument1), (uint64_t)(value1), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_141f59ea0

// @f4 0x141f59ed0
// hkMemoryMeshMaterial::setTexture   hkmemorymeshmaterial.cpp:121
namespace f4m_141f59ee0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
};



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

void hkMemoryMeshMaterial_setTexture(Object* apArg1, int apArg2, void* apArg3)
{
    Object2* value3 = (Object2*)((uint8_t*)apArg1->m18 + (__int64)apArg2 * 8);
    if (apArg3 != 0)
    {
        void* value2 = (uint8_t*)apArg1->m18 + (__int64)apArg2 * 8;
        HkAddReference(apArg3);
        value3 = (Object2*)value2;
    }
    if (value3->m0 != 0)
    {
        HkRemoveReference(value3->m0);
    }
    value3->m0 = apArg3;
}
}   // namespace f4m_141f59ee0

// @f4 0x141f59f70
// hkMemoryMeshMaterial::getColors   hkmemorymeshmaterial.cpp:126
namespace f4m_141f59f80 {
struct Matrix_141f59f80
{
    uint8_t unk00[0x30];       
    __m128 row0;               
    __m128 row1;               
    __m128 row2;               
    __m128 row3;               
};

void hkMemoryMeshMaterial_getColors(const Matrix_141f59f80* src, __m128* out0, __m128* out1, __m128* out2, __m128* out3)
{
    *out0 = src->row0;
    *out1 = src->row1;
    *out2 = src->row2;
    *out3 = src->row3;
}
}   // namespace f4m_141f59f80

// @f4 0x141f59fa0
// hkMemoryMeshMaterial::setColors   hkmemorymeshmaterial.cpp:134
namespace f4m_141f59fb0 {
struct Target_141f59fb0 {
    uint8_t unk00[0x30];
    __m128 a;   
    __m128 b;   
    __m128 c;   
    __m128 d;   
};

void hkMemoryMeshMaterial_setColors(Target_141f59fb0* target, const __m128* a, const __m128* b,
                   const __m128* c, const __m128* d)
{
    target->a = *a;
    target->b = *b;
    target->c = *c;
    target->d = *d;
}
}   // namespace f4m_141f59fb0

// @f4 0x141f5a7b0
// hkMemoryMeshMaterial::`scalar deleting destructor'
namespace f4m_141f5a7c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryMeshMaterial_dtor(void* self);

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

hkObj* target_141f5a7c0(hkObj* self, uint32_t flags) {
    hkMemoryMeshMaterial_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f5a7c0

// @f4 0x141f5aa10
// hkArrayBase<hkRefPtr<hkMeshTexture> >::_insertAt   hkarray.inl:436
namespace f4m_141f5aa20 {
// src: PC_PDB_2019 0x141f5aa20

class hkMemoryAllocator;
class hkMeshTexture;

// A counted reference to an engine object.
template <class T>
class hkRefPtr
{
public:
    T* m_pntr; // 0x00
};

// The engine's dynamic array base: the storage, its size and its capacity with
// flags.
template <class T>
class hkArrayBase
{
public:
    void _insertAt(hkMemoryAllocator& alloc, int i, T const& t);
    void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);

private:
    T* m_data;              // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

// Inserts one element: the reference overload forwards to the counted one.
template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int i, T const& t)
{
    _insertAt(alloc, i, &t, 1);
}

template void hkArrayBase<hkRefPtr<hkMeshTexture> >::_insertAt(hkMemoryAllocator& alloc, int i,
                                                               hkRefPtr<hkMeshTexture> const& t);
}   // namespace f4m_141f5aa20

// @f4 0x141f5b010
// hkMemoryMeshMaterial::getClassType   hkmemorymeshmaterial.h:40
namespace f4m_141f5b020 {
extern unsigned char hkMemoryMeshMaterialClass[];

void* hkMemoryMeshMaterial_getClassType()
{
    return hkMemoryMeshMaterialClass;
}
}   // namespace f4m_141f5b020

// @f4 0x141f5b020
// hkMemoryMeshMaterial::getDisplacementAmount   hkmemorymeshmaterial.h:83
namespace f4m_141f5b030 {
struct hkMemoryMeshMaterial {
    float f00, f04, f08, f0c, f10, f14, f18, f1c;
    float f20, f24, f28, f2c, f30, f34, f38, f3c;
    float f40, f44, f48, f4c, f50, f54, f58, f5c;
    float f60, f64, f68, f6c, f70, f74, f78;
    float f7c;
};

float hkMemoryMeshMaterial_getDisplacementAmount(hkMemoryMeshMaterial* p) {
    return p->f7c;
}
}   // namespace f4m_141f5b030

// @f4 0x141f5b050
// hkMemoryMeshMaterial::getTesselationFactor   hkmemorymeshmaterial.h:79
namespace f4m_141f5b060 {
struct Record_141f5b060
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    float value;
};
float hkMemoryMeshMaterial_getTesselationFactor(const Record_141f5b060* record)
{
    return record->value;
}
}   // namespace f4m_141f5b060

// @f4 0x141f5b070
// hkMemoryMeshMaterial::getUserData   hkmemorymeshmaterial.h:73
namespace f4m_141f5b080 {
class hkMemoryMeshMaterial {
public:
    virtual unsigned __int64 getUserData() const;
};

unsigned __int64 hkMemoryMeshMaterial::getUserData() const
{
    return *reinterpret_cast<const unsigned __int64*>(reinterpret_cast<const char*>(this) + 0x70);
}
}   // namespace f4m_141f5b080

// @f4 0x141f5b090
// hkArray<hkRefPtr<hkMeshTexture>,hkContainerHeapAllocator>::insertAt   hkarray.h:354
namespace f4m_141f5b0a0 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayBase_insertAt(void*, void*, int, void*);

void hkArray_insertAt(void* apArg1, int apArg2, void* apArg3)
{
    hkArrayBase_insertAt(apArg1, hkContainerHeapAllocator_s_alloc, apArg2, apArg3);
}
}   // namespace f4m_141f5b0a0

// @f4 0x141f5b0b0
// hkMemoryMeshMaterial::setDisplacementAmount   hkmemorymeshmaterial.h:84
namespace f4m_141f5b0c0 {
class hkMemoryMeshMaterial { public: unsigned int prefix[29]; float displacementAmount; virtual void setDisplacementAmount(float f); };
// src: PC_PDB_2019 0x141f5b0c0
void hkMemoryMeshMaterial::setDisplacementAmount(float f) { displacementAmount = f; }
}   // namespace f4m_141f5b0c0

// @f4 0x141f5b310
// hkMemoryMeshMaterial::setTesselationFactor   hkmemorymeshmaterial.h:80
namespace f4m_141f5b320 {
// Stand-in layout for hkMemoryMeshMaterial (size 128). Only the field written by
// this method is given its real name; the rest keep their offsets.
class hkMemoryMeshMaterial {
public:
    virtual void setTesselationFactor(float f);

    unsigned __int64 unk08;          //  8
    unsigned __int64 m_materialName; // 16
    unsigned __int64 unk18;          // 24
    unsigned __int64 unk20;          // 32
    unsigned __int64 unk28;          // 40
    unsigned __int64 unk30;          // 48
    unsigned __int64 unk38;          // 56
    unsigned __int64 unk40;          // 64
    unsigned __int64 unk48;          // 72
    unsigned __int64 unk50;          // 80
    unsigned __int64 unk58;          // 88
    unsigned __int64 unk60;          // 96
    unsigned __int64 unk68;          //104
    unsigned __int64 m_userData;     //112
    float m_tesselationFactor;       //120
    float m_displacementAmount;      //124
};

// src: PC_PDB_2019 0x141f5b320
void hkMemoryMeshMaterial::setTesselationFactor(float f)
{
    m_tesselationFactor = f;
}
}   // namespace f4m_141f5b320

// @f4 0x141f5b330
// hkMemoryMeshMaterial::setUserData   hkmemorymeshmaterial.h:76
namespace f4m_141f5b340 {
class hkMemoryMeshMaterial {
public:
    virtual void setUserData(unsigned __int64);
};

void hkMemoryMeshMaterial::setUserData(unsigned __int64 value)
{
    *reinterpret_cast<unsigned __int64*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x70) = value;
}
}   // namespace f4m_141f5b340
