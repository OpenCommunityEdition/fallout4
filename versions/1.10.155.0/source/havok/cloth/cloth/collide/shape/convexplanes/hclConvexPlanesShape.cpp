#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141f84b40
// hclConvexPlanesShape::hclConvexPlanesShape   hclconvexplanesshape.cpp:39
namespace f4m_141f84b50 {
class Allocator_141f8cb90;

extern Allocator_141f8cb90 hkContainerHeapAllocator_s_alloc;
extern uint8_t DAT_142e882f8[];

class Allocator_141f84b50 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int32_t& byteCount);
    virtual void unk20(void* block, uint32_t byteCount);
};

struct Source_141f84b50 {
    __m128* data;       
    int32_t count;      
};

struct Plane4_141f84b50 {
    float unk00;        
    float unk04;        
    float unk08;        
    float unk0c;        
};

struct Object_141f84b50 {
    void* vptr;                         
    uint32_t unk08;                     
    uint32_t unk0c;                     
    uint32_t unk10;                     
    uint32_t unk14;                     
    __m128* data;                       
    int32_t size;                       
    int32_t capacity;                   
    uint64_t unk28;                     
    uint64_t unk30;                     
    uint64_t unk38;                     
    uint64_t unk40;                     
    uint64_t unk48;                     
    uint64_t unk50;                     
    uint64_t unk58;                     
    uint64_t unk60;                     
    uint64_t unk68;                     
    uint64_t unk70;                     
    uint64_t unk78;                     
    uint64_t unk80;                     
    uint64_t unk88;                     
    uint64_t unk90;                     
    uint64_t unk98;                     
    uint64_t unka0;                     
    uint64_t unka8;                     
    Plane4_141f84b50 plane0;            
    Plane4_141f84b50 plane1;            
    Plane4_141f84b50 plane2;            
};

Object_141f84b50* hclConvexPlanesShape_ctor(Object_141f84b50* object, Source_141f84b50* source, const __m128* first, const __m128* second)
{
    object->unk08 = 0xffff0001;
    object->unk10 = 0xb;
    (&object->vptr)[0] = DAT_142e882f8;
    object->capacity = 0x80000000;
    object->data = 0;
    object->size = 0;

    _mm_storeu_ps(&object->plane0.unk00, first[0]);
    _mm_storeu_ps(&object->plane1.unk00, first[1]);
    _mm_storeu_ps(&object->plane2.unk00, second[0]);

    Allocator_141f84b50* allocator = reinterpret_cast<Allocator_141f84b50*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
    uint32_t cap = (uint32_t)object->capacity & 0x3fffffff;
    if ((int32_t)cap < source->count)
    {
        if (object->capacity >= 0)
            allocator->unk20(object->data, cap * 16);
        int32_t byteCount = source->count * 16;
        object->data = static_cast<__m128*>(allocator->unk18(byteCount));
        object->capacity = byteCount / 16;
    }

    int32_t count = source->count;
    __m128* destination = object->data;
    object->size = count;
    __m128* origin = source->data;
    for (int i = 0; i < count; ++i)
        destination[i] = origin[i];

    return object;
}
}   // namespace f4m_141f84b50

// @f4 0x141f84c50
// hclConvexPlanesShape::~hclConvexPlanesShape   hclconvexplanesshape.cpp:87
namespace f4m_141f84c60 {
class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Plane_141f84c60 { float v[4]; };

struct PlaneArray_141f84c60
{
    ~PlaneArray_141f84c60() throw()
    {
        count = 0;
        const uint32_t capacity = capacityAndFlags;
        if ((int32_t)capacity >= 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(planes, (capacity & 0x3fffffff) * sizeof(Plane_141f84c60));
        }
        planes = 0;
        capacityAndFlags = 0x80000000;
    }

    Plane_141f84c60* planes;    // 0x18
    int count;                  // 0x20
    uint32_t capacityAndFlags;  // 0x24
};

// src: RTTI (class name)
class hclConvexPlanesShape : public hkBaseObject
{
public:
    virtual ~hclConvexPlanesShape() throw() {}

    char pad08[0x10];
    PlaneArray_141f84c60 planes;
};

void hclConvexPlanesShape_dtor(hclConvexPlanesShape* shape)
{
    shape->hclConvexPlanesShape::~hclConvexPlanesShape();
}
}   // namespace f4m_141f84c60

// @f4 0x141f84f00
// hclConvexPlanesShape::createTransformedShape   hclconvexplanesshape.cpp:164
namespace f4m_141f84f10 {
struct Transform_141f84f10
{
    float values[4];
};

struct Node_141f84f10
{
    uint8_t unk00[0x30];
    uint8_t unk30[0x40];
    Transform_141f84f10 unk70;
    Transform_141f84f10 unk80;
    Transform_141f84f10 unk90;
    Transform_141f84f10 unkA0;
};

void hkString_memCpy(Node_141f84f10* self, void* arg, uint32_t size);
void hkTransformf_setInverse(void* target, const void* source);

Node_141f84f10* hclConvexPlanesShape_createTransformedShape(void* arg1, const Transform_141f84f10* source, Node_141f84f10* node)
{
    hkString_memCpy(node, arg1, 0xe0);
    __m128* dst = (__m128*)&node->unk70;
    const __m128* src = (const __m128*)source;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    hkTransformf_setInverse(&node->unk30, source);
    return node;
}
}   // namespace f4m_141f84f10
