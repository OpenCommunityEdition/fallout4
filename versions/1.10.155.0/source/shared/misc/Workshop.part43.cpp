#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x140253080
// hknpTriangleShape::createTriangleShape   hknptriangleshape.inl:13
namespace f4m_140253090 {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hknpTriangleShape
{
public:
    static hknpTriangleShape* createEmptyTriangleShape(float radius);
    void setVertices(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c);

    static hknpTriangleShape* createTriangleShape(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c, float radius);
};

// src: PC_PDB_2019 0x140253090
hknpTriangleShape* hknpTriangleShape::createTriangleShape(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c, float radius)
{
    hknpTriangleShape* shape = createEmptyTriangleShape(radius);
    shape->setVertices(a, b, c);
    return shape;
}
}   // namespace f4m_140253090

// @f4 0x1402530e0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_054c0f92026acdc3af737f9060c8d16c>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_   xmemory0:585
namespace f4m_1402530f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_1402530f0

// @f4 0x140253120
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_0fbe6c20cb848d3946f7eb3dad25598a>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridConnection const &,std::_   xmemory0:585
namespace f4m_140253130 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_2(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_140253130

// @f4 0x140253160
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_1e2e2f3207944ac8aaf62ff35af4ee45>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_   xmemory0:585
namespace f4m_140253170 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_3(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_140253170

// @f4 0x1402531a0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_8ecb0e8b234fd35dc5ae505953507ccb>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_   xmemory0:585
namespace f4m_1402531b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_4(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_1402531b0

// @f4 0x1402531e0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_929d9fe29ecc0b2964e28461ef73ac26>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridConnection const &,std::_   xmemory0:585
namespace f4m_1402531f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_5(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_1402531f0

// @f4 0x140253220
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_9656ec2329d67b8d2c13d09269547511>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridConnection const &,std::_   xmemory0:585
namespace f4m_140253230 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_6(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_140253230

// @f4 0x140253260
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_99b9e662d59d0132ee41231142149a68>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridConnection const &,std::_   xmemory0:585
namespace f4m_140253270 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_7(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_140253270

// @f4 0x1402532a0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_a3113fde1043ec947d3abfa6f74f6964>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_   xmemory0:585
namespace f4m_1402532b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_8(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_1402532b0

// @f4 0x1402532e0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_ad2bacf630a3b2a6c2dc56862e4d85e3>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_   xmemory0:585
namespace f4m_1402532f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_9(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_1402532f0

// @f4 0x140253320
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_c29ad068b1cc55bbae20d4bf0f356e1f>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_   xmemory0:585
namespace f4m_140253330 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_10(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_140253330

// @f4 0x140253360
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_e0e0472162cfbe6e8d034c0e6eba28aa>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_   xmemory0:585
namespace f4m_140253370 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_11(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_140253370

// @f4 0x1402533a0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_f84b8c60e39bd2e01c8ba533b9b1d54f>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_   xmemory0:585
namespace f4m_1402533b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_12(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_1402533b0

// @f4 0x140253c50
// hkArray<hknpBodyCinfo,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_140253c60 {
// addr: 0x140253c60
// src: reasoned from PC_PDB_2019 0x140253c60
// hkArray<hknpBodyCinfo,hkContainerHeapAllocator>::expandOne

struct hknpBodyCinfo_140253c60
{
    uint64_t m_storage[12];
};

struct hkArrayBodyCinfo_140253c60
{
    hknpBodyCinfo_140253c60* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

// hkArrayUtil::_reserveMore
void hkArrayUtil_reserveMore(void* allocator, void* array, int sizeElem);
// hknpBodyCinfo constructor
void hknpBodyCinfo_ctor(hknpBodyCinfo_140253c60* self);

hknpBodyCinfo_140253c60* hkArray_expandOne(hkArrayBodyCinfo_140253c60* array)
{
    if (array->m_size == (int32_t)(array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x60);

    hknpBodyCinfo_140253c60* slot = array->m_data + array->m_size;
    if (slot != 0)
        hknpBodyCinfo_ctor(slot);

    return array->m_data + array->m_size++;
}
}   // namespace f4m_140253c60

// @f4 0x140253cb0
// hkArray<hknpShapeInstance,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_140253cc0 {
struct Object_140253cc0
{
    __m128 unk00;                   
    __m128 unk10;                   
    __m128 unk20;                   
    __m128 unk30;                   
    __m128 unk40;                   
    uint64_t unk50;                 
    uint32_t unk58;                 
    uint32_t unk5c;                 
    uint64_t unk60;                 
    uint64_t unk68;                 
    uint64_t unk70;                 
    uint64_t unk78;                 
};

struct EntryArray_140253cc0
{
    Object_140253cc0* data;          
    int32_t size;                   
    uint32_t flags;                 
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;
extern __m128 DAT_143828650;
extern __m128 DAT_143828480;
void hkArrayUtil_reserveMore(void*,void*,int);
void hkString_memSet(uint32_t* object, uint32_t a, uint32_t b);

Object_140253cc0* hkArray_expandOne_2(EntryArray_140253cc0* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc), (void*)array, 0x80);

    Object_140253cc0* entry = array->data + array->size;
    if (entry != 0)
    {
        __m128 v0 = DAT_143828620;
        __m128 v1 = DAT_143828630;
        __m128 v2 = DAT_143828640;
        __m128 v3 = DAT_143828650;
        entry->unk00 = v0;
        entry->unk10 = v1;
        entry->unk20 = v2;
        entry->unk30 = v3;
        entry->unk40 = DAT_143828480;
        (&entry->unk50)[0] = 0;
        entry->unk58 = 0xffffffff;
        entry->unk00.m128_u32[3] = 0x3f000040;
        hkString_memSet(&entry->unk5c, 0, 30);
    }

    return array->data + array->size++;
}
}   // namespace f4m_140253cc0
