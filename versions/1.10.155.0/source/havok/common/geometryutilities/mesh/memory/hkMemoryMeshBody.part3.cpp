#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x141ac2ca0
// hkMemoryMeshBody::`scalar deleting destructor'
namespace f4m_141ac2cb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryMeshBody_dtor(void* self);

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

hkObj* target_141ac2cb0(hkObj* self, uint32_t flags) {
    hkMemoryMeshBody_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ac2cb0

// @f4 0x141ac2f50
// hkMemoryMeshBody::completeUpdate   hkmemorymeshbody.h:73
namespace f4m_141ac2f60 {
// Empty stub: returns immediately without touching any state.
void hkMemoryMeshBody_completeUpdate() {
}
}   // namespace f4m_141ac2f60

// @f4 0x141ac2f60
// hkMemoryMeshBody::completeUpdate   hkmemorymeshbody.h:72
namespace f4m_141ac2f70 {
// Empty stub: returns immediately without touching any state.
void hkMemoryMeshBody_completeUpdate_2() {
}
}   // namespace f4m_141ac2f70

// @f4 0x141ac2f80
// hkIndexedTransformSet::getIndexMappings   hkindexedtransformset.h:126
namespace f4m_141ac2f90 {
// An object whose word at 0x50 is handed out by address.
struct Word50Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
    uint64_t unk30; // 030
    uint64_t unk38; // 038
    uint64_t unk40; // 040
    uint64_t unk48; // 048
    uint64_t unk50; // 050
};

uint64_t* hkIndexedTransformSet_getIndexMappings(Word50Holder* object)
{
    return &object->unk50;
}
}   // namespace f4m_141ac2f90

// @f4 0x141ac2f90
// hkMemoryMeshBody::getIndexMappings   hkmemorymeshbody.h:67
namespace f4m_141ac2fa0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    Object2* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};


void* hkMemoryMeshBody_getIndexMappings(Object* apArg1)
{
    return apArg1->m50->m50;
}
}   // namespace f4m_141ac2fa0

// @f4 0x141ac2fa0
// hkMeshBody::getIndexMappings   hkmeshbody.h:105
namespace f4m_141ac2fb0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkMeshBody_getIndexMappings();
};

int BGSActionData::hkMeshBody_getIndexMappings() {
    return 0;
}
}   // namespace f4m_141ac2fb0

// @f4 0x141ac2fb0
// hkMemoryMeshBody::getIndexTransformNames   hkmemorymeshbody.h:65
namespace f4m_141ac2fc0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    Object2* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};


void* hkMemoryMeshBody_getIndexTransformNames(Object* apArg1)
{
    return apArg1->m50->m40;
}
}   // namespace f4m_141ac2fc0

// @f4 0x141ac2fc0
// hkMeshBody::getIndexTransformNames   hkmeshbody.h:103
namespace f4m_141ac2fd0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkMeshBody_getIndexTransformNames();
};

int BGSActionData::hkMeshBody_getIndexTransformNames() {
    return 0;
}
}   // namespace f4m_141ac2fd0

// @f4 0x141ac2fd0
// hkMemoryMeshBody::getIndexTransformsOrder   hkmemorymeshbody.h:63
namespace f4m_141ac2fe0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    Object2* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};


void* hkMemoryMeshBody_getIndexTransformsOrder(Object* apArg1)
{
    return apArg1->m50->m30;
}
}   // namespace f4m_141ac2fe0

// @f4 0x141ac2fe0
// hkMeshBody::getIndexTransformsOrder   hkmeshbody.h:101
namespace f4m_141ac2ff0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkMeshBody_getIndexTransformsOrder();
};

int BGSActionData::hkMeshBody_getIndexTransformsOrder() {
    return 0;
}
}   // namespace f4m_141ac2ff0

// @f4 0x141ac2ff0
// hkMemoryMeshBody::getIndexedInverseTransforms   hkmemorymeshbody.h:60
namespace f4m_141ac3000 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

void hkIndexedTransformSet_getInverseMatrices(void*);

void hkMemoryMeshBody_getIndexedInverseTransforms(Object* apArg1)
{
    hkIndexedTransformSet_getInverseMatrices(apArg1->m50);
}
}   // namespace f4m_141ac3000

// @f4 0x141ac3000
// hkMemoryMeshBody::getIndexedTransforms   hkmemorymeshbody.h:58
namespace f4m_141ac3010 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

void hkIndexedTransformSet_getMatrices(void*);

void hkMemoryMeshBody_getIndexedTransforms(Object* apArg1)
{
    hkIndexedTransformSet_getMatrices(apArg1->m50);
}
}   // namespace f4m_141ac3010

// @f4 0x141ac3010
// hkMemoryMeshBody::getMeshShape   hkmemorymeshbody.h:39
namespace f4m_141ac3020 {
struct Obj_141ac3020
{
    char pad[88];
    void* f;
    void* hkMemoryMeshBody_getMeshShape();
};

void* Obj_141ac3020::hkMemoryMeshBody_getMeshShape()
{
    return f;
}
}   // namespace f4m_141ac3020

// @f4 0x141ac3020
// hkMemoryMeshBody::getName   hkmemorymeshbody.h:75
namespace f4m_141ac3030 {
struct UnkObject_141ac3030 {
    uint8_t unk00[0x70];
    uint64_t unk70;
};

uint64_t hkMemoryMeshBody_getName(UnkObject_141ac3030* obj)
{
    return obj->unk70 & ~1ull;
}
}   // namespace f4m_141ac3030

// @f4 0x141ac3030
// hkMeshBody::getName   hkmeshbody.h:122
namespace f4m_141ac3040 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkMeshBody_getName();
};

int BGSActionData::hkMeshBody_getName() {
    return 0;
}
}   // namespace f4m_141ac3040

// @f4 0x141ac3040
// hkMemoryMeshBody::getNumIndexMappings   hkmemorymeshbody.h:69
namespace f4m_141ac3050 {
struct Inner_141ac3050 {
    char pad00[0x58];
    uint32_t value;
};

struct Outer_141ac3050 {
    char pad00[0x50];
    Inner_141ac3050* inner;
};

uint32_t hkMemoryMeshBody_getNumIndexMappings(Outer_141ac3050* object)
{
    Inner_141ac3050* inner = object->inner;
    if (inner == 0)
        return 0;
    return inner->value;
}
}   // namespace f4m_141ac3050

// @f4 0x141ac3060
// hkMemoryMeshBody::getNumIndexedTransforms   hkmemorymeshbody.h:54
namespace f4m_141ac3070 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkIndexedTransformSet
{
    uint8_t unknown000[0x18];
    uint32_t count;
};

struct hkMemoryMeshBody
{
    uint8_t unknown000[0x50];
    hkIndexedTransformSet* transformSet;
};

int hkMemoryMeshBody_getNumIndexedTransforms(hkMemoryMeshBody* const object)
{
    hkIndexedTransformSet* transformSet = object->transformSet;
    if (transformSet != nullptr)
    {
        return transformSet->count;
    }
    return 0;
}
}   // namespace f4m_141ac3070

// @f4 0x141ac3080
// hkMemoryMeshBody::getTransform   hkmemorymeshbody.h:42
namespace f4m_141ac3090 {
struct SourceData {
    uint8_t unknown000[0x10];
    __m128 unknown010;
    __m128 unknown020;
    __m128 unknown030;
    __m128 unknown040;
};

void hkMemoryMeshBody_getTransform(SourceData* source, __m128* destination)
{
    destination[0] = source->unknown010;
    destination[1] = source->unknown020;
    destination[2] = source->unknown030;
    destination[3] = source->unknown040;
}
}   // namespace f4m_141ac3090

// @f4 0x141ac30a0
// hkMemoryMeshBody::getVertexBuffer   hkmemorymeshbody.h:51
namespace f4m_141ac30b0 {
// src: PC_PDB_2019 0x141ac30b0
// hkMemoryMeshBody::getVertexBuffer

class hkMeshVertexBuffer;
class hkIndexedTransformSet;
class hkMeshShape;

struct hkMatrix4f
{
    float m_values[16];
};

template <class T>
class hkRefPtr
{
private:
    T* m_p;
};

template <class T, class A>
class hkArray
{
public:
    T& operator[](int index)
    {
        return m_data[index];
    }

private:
    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

struct hkContainerHeapAllocator
{
};

class hkMeshBody
{
public:
    virtual ~hkMeshBody();

private:
    void* m_userData;           // 0x08
};

class hkMemoryMeshBody : public hkMeshBody
{
public:
    virtual void reservedSlot();
    virtual hkMeshVertexBuffer* getVertexBuffer(int sectionIndex);

private:
    hkMatrix4f m_transform;                                                 // 0x10
    hkRefPtr<hkIndexedTransformSet> m_transformSet;                         // 0x50
    hkRefPtr<const hkMeshShape> m_shape;                                    // 0x58
    hkArray<hkMeshVertexBuffer*, hkContainerHeapAllocator> m_vertexBuffers; // 0x60
};

hkMeshVertexBuffer* hkMemoryMeshBody::getVertexBuffer(int sectionIndex)
{
    return m_vertexBuffers[sectionIndex];
}
}   // namespace f4m_141ac30b0

// @f4 0x141ac3150
// hkMemoryMeshBody::setIndexedTransforms   hkmemorymeshbody.h:56
namespace f4m_141ac3160 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

void hkIndexedTransformSet_setMatrices(void*);

void hkMemoryMeshBody_setIndexedTransforms(Object* apArg1)
{
    hkIndexedTransformSet_setMatrices(apArg1->m50);
}
}   // namespace f4m_141ac3160

// @f4 0x141ac3160
// hkMemoryMeshBody::setName   hkmemorymeshbody.h:76
namespace f4m_141ac3170 {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

void hkStringPtr_op_assign(void*);

void hkMemoryMeshBody_setName(Object* apArg1)
{
    hkStringPtr_op_assign(&apArg1->m70);
}
}   // namespace f4m_141ac3170

// @f4 0x141ac3180
// hkMemoryMeshBody::setPickingData   hkmemorymeshbody.h:48
namespace f4m_141ac3190 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkMemoryMeshBody_setPickingData(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_141ac3190

// @f4 0x141ac3190
// hkMeshBody::setPickingData   hkmeshbody.h:111
namespace f4m_141ac31a0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkMeshBody_setPickingData(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_141ac31a0

// @f4 0x141ac3200
// hkMemoryMeshBody::setTransform   hkmemorymeshbody.h:45
namespace f4m_141ac3210 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkTransformf
{
    __m128 data[4];
};

class hkSimpleLocalFrame
{
public:
    uint8_t base[0x10];
    hkTransformf m_transform;
    uint8_t unknown050[0x30];
};

void hkMemoryMeshBody_setTransform(hkSimpleLocalFrame* object, const hkTransformf& transform)
{
    object->m_transform = transform;
}
}   // namespace f4m_141ac3210
