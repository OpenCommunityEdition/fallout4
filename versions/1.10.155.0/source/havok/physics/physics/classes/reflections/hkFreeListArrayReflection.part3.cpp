#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141994840
// finishLoadedObjecthkFreeListArrayhknpMaterialhknpMaterialId8hknpMaterialFreeListArrayOperations   hkfreelistarrayreflection.cpp:72
namespace f4m_141994850 {
void finishLoadedObjecthkFreeListArrayhknpMaterialhknpMaterialId8hknpMaterialFreeListArrayOpera()
{
}
}   // namespace f4m_141994850

// @f4 0x141994850
// cleanupLoadedObjecthkFreeListArrayhknpMaterialhknpMaterialId8hknpMaterialFreeListArrayOperations   hkfreelistarrayreflection.cpp:78
namespace f4m_141994860 {
// src: PC_PDB_2019 0x141994860

// The container's scalar deleting destructor releases a reflection-loaded object.
extern "C" void hkFreeListArray_scalar_deleting_destructor(void* p, int flags);

void cleanupLoadedObjecthkFreeListArrayhknpMaterialhknpMaterialId8hknpMaterialFreeListArrayOperations(void* p)
{
    hkFreeListArray_scalar_deleting_destructor(p, 0);
}
}   // namespace f4m_141994860

// @f4 0x141994860
// finishLoadedObjecthkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFreeListArrayOperations   hkfreelistarrayreflection.cpp:126
namespace f4m_141994870 {
void finishLoadedObjecthkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionProp()
{
}
}   // namespace f4m_141994870

// @f4 0x141994870
// cleanupLoadedObjecthkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFreeListArrayOperations   hkfreelistarrayreflection.cpp:132
namespace f4m_141994880 {
class Allocator_141994880 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

struct ValueBuffer_141994880 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void cleanupLoadedObjecthkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPro(ValueBuffer_141994880* buffer)
{
    uint32_t* slot = &buffer->unk08;
    *slot = 0;
    int32_t count = buffer->count;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 64;
        Allocator_141994880* allocator = reinterpret_cast<Allocator_141994880*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141994880

// @f4 0x1419948e0
// finishLoadedObjecthkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant8hknpShapeInstance   hkfreelistarrayreflection.cpp:180
namespace f4m_1419948f0 {
void finishLoadedObjecthkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDis()
{
}
}   // namespace f4m_1419948f0

// @f4 0x1419948f0
// cleanupLoadedObjecthkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant8hknpShapeInstance   hkfreelistarrayreflection.cpp:186
namespace f4m_141994900 {
extern void* hkFreeListArray_scalar_deleting_destructor_2(void* object, unsigned int flags);
// src: PC_PDB_2019 0x141994900
void cleanupLoadedObjecthkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant8hknpShapeInstance(void* object) { hkFreeListArray_scalar_deleting_destructor_2(object, 0); }
}   // namespace f4m_141994900

// @f4 0x141994a20
// hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance>::`scalar deleting destructor'
namespace f4m_141994a30 {
extern "C" {
__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;
}

struct HkAlloc {
    void** vtbl;
    void BlockFree(void* p, int32_t sz) {
        typedef void (*Fn)(HkAlloc*, void*, int32_t);
        ((Fn)vtbl[2])(this, p, sz);
    }
    void BufFree(void* p, int32_t sz) {
        typedef void (*Fn)(HkAlloc*, void*, int32_t);
        ((Fn)vtbl[4])(this, p, sz);
    }
};
extern "C" HkAlloc hkContainerHeapAllocator_s_alloc;

struct HkThreadMem {
    uint8_t pad0[0x58];
    HkAlloc* heapAlloc;
};

struct HkRefObj {
    void** vtbl;
    union {
        long raw;
        struct {
            uint16_t memSizeAndFlags;
            uint16_t refCount;
        } s;
    } ref;
    void DeleteThis() {
        typedef void (*Fn)(HkRefObj*);
        ((Fn)vtbl[3])(this);
    }
    void RemoveReference() {
        if (ref.s.refCount != 0) {
            long cur, next;
            do {
                cur = ref.raw;
                next = (cur & ~0xffff) | ((cur - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&ref.raw, next, cur) != cur);
            if ((uint16_t)next == 0) {
                DeleteThis();
            }
        }
    }
};

struct ArrayElem {
    uint8_t pad0[0x50];
    HkRefObj* obj;
    uint8_t pad58[8];
    uint8_t flag60;
    uint8_t pad61[0x1f];
};

struct ArrayOwner {
    ArrayElem* data;
    int32_t size;
    int32_t capAndFlags;
};

extern "C" ArrayOwner* hkFreeListArray_scalar_deleting_destructor_2(ArrayOwner* self, uint32_t flags) {
    for (int32_t i = 0; i < self->size; ++i) {
        ArrayElem* e = &self->data[i];
        if (!e->flag60) {
            if (e->obj) {
                e->obj->RemoveReference();
            }
            e->obj = 0;
        }
    }
    int32_t& sizeRef = self->size;
    sizeRef = 0;
    if ((self->capAndFlags & 0x80000000) == 0) {
        hkContainerHeapAllocator_s_alloc.BufFree(self->data, (self->capAndFlags & 0x3fffffff) * sizeof(ArrayElem));
    }
    self->data = 0;
    self->capAndFlags = 0x80000000;
    if (flags & 1) {
        HkThreadMem* tm = (HkThreadMem*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tm->heapAlloc->BlockFree(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141994a30

// @f4 0x141994c00
// hkFreeListArray<hknpMotionProperties,hknpMotionPropertiesId,8,hknpMotionProperties::FreeListArrayOperations>::`scalar deleting destructor'
namespace f4m_141994c10 {
struct hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hkFreeListArrayElement_hknpMotionProperties;
struct Allocator_141994c10;
struct ThreadContext_141994c10;
struct Deleter_141994c10;

struct hkArray_hkFreeListArrayElement_hknpMotionProperties
{
    hkFreeListArrayElement_hknpMotionProperties* m0;
    int m8;
    int mc;
};

struct hkFreeListArray_hknpMotionProperties_hknpMotionPropertiesId_8
{
    hkArray_hkFreeListArrayElement_hknpMotionProperties m_elements;
    int m_firstFree;
    int pad14;
};

struct Allocator_141994c10
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct ThreadContext_141994c10
{
    uint8_t pad0[0x58];
    Deleter_141994c10* m58;
};

struct Deleter_141994c10
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(hkFreeListArray_hknpMotionProperties_hknpMotionPropertiesId_8*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" ThreadContext_141994c10* (__stdcall *imp_TlsGetValue)(int);

// src: PC_PDB_2019 0x141994c10
void* hkFreeListArray_hknpMotionProperties_hknpMotionPropertiesId_8_ScalarDeletingDestructor(hkFreeListArray_hknpMotionProperties_hknpMotionPropertiesId_8* self, unsigned int flags)
{
    int& count = self->m_elements.m8;
    count = 0;
    int capacity = self->m_elements.mc;
    if (capacity >= 0)
    {
        ((Allocator_141994c10*)hkContainerHeapAllocator_s_alloc)->vf4(self->m_elements.m0, (capacity & 0x3fffffff) * 0x40);
    }
    self->m_elements.m0 = nullptr;
    self->m_elements.mc = 0x80000000;
    if ((flags & 1) != 0)
    {
        ThreadContext_141994c10* context = imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
        context->m58->vf2(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141994c10
