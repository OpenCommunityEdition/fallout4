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

// @f4 0x141994900
// hkArray<hkFreeListArrayElement<hknpMaterial>,hkContainerHeapAllocator>::hkArray<hkFreeListArrayElement<hknpMaterial>,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141994910 {
// src: PC_PDB_2019 0x141994910  hkFreeListArray<hknpMaterial,hknpMaterialId,8,hknpMaterial::FreeListArrayOperations>::hkFreeListArray<hknpMaterial,hknpMaterialId,8,hknpMaterial::FreeListArrayOperations>(hkFinishLoadedObjectFlag f)
struct hkArray_ctor
{
    hkArray_ctor();
};

hkArray_ctor::hkArray_ctor()
{
}
}   // namespace f4m_141994910

// @f4 0x141994910
// hkArrayBase<hkFreeListArrayElement<hknpMaterial> >::hkArrayBase<hkFreeListArrayElement<hknpMaterial> >   hkarray.h:291
namespace f4m_141994920 {
// src: PC_PDB_2019 0x141994920  hkArrayBase<hkFreeListArrayElement<hknpMaterial> >::hkArrayBase<hkFreeListArrayElement<hknpMaterial> >(hkFinishLoadedObjectFlag f)
struct hkArrayBase_ctor
{
    hkArrayBase_ctor();
};

hkArrayBase_ctor::hkArrayBase_ctor()
{
}
}   // namespace f4m_141994920

// @f4 0x141994920
// hkFreeListArray<hknpMaterial,hknpMaterialId,8,hknpMaterial::FreeListArrayOperations>::hkFreeListArray<hknpMaterial,hknpMaterialId,8,hknpMaterial::FreeListArrayOperations>   hkfreelistarray.h:78
namespace f4m_141994930 {
// src: PC_PDB_2019 0x141994930  
struct hkFreeListArray_ctor
{
    hkFreeListArray_ctor();
};

hkFreeListArray_ctor::hkFreeListArray_ctor()
{
}
}   // namespace f4m_141994930

// @f4 0x141994930
// hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance>::operator new   hkfreelistarray.h:75
namespace f4m_141994940 {
// src: PC_PDB_2019 0x141994940  static void* hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance>::operator new(unsigned __int64, void* p)
void* hkFreeListArray_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141994940

// @f4 0x141994940
// hkFreeListArray<hknpMaterial,hknpMaterialId,8,hknpMaterial::FreeListArrayOperations>::operator new   hkfreelistarray.h:75
namespace f4m_141994950 {
// src: PC_PDB_2019 0x141994950  static void* hkFreeListArray<hknpMotionProperties,hknpMotionPropertiesId,8,hknpMotionProperties::FreeListArrayOperations>::operator new(unsigned __int64, void* p)
void* hkFreeListArray_op_new_2(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141994950

// @f4 0x141994950
// hkFreeListArray<hknpMotionProperties,hknpMotionPropertiesId,8,hknpMotionProperties::FreeListArrayOperations>::operator new   hkfreelistarray.h:75
namespace f4m_141994960 {
// src: PC_PDB_2019 0x141994960  static void* hkFreeListArray<hknpMotionProperties,hknpMotionPropertiesId,8,hknpMotionProperties::FreeListArrayOperations>::operator new(unsigned __int64, void* p)
void* hkFreeListArray_op_new_3(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141994960

// @f4 0x141994960
// hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance>::operator delete   hkfreelistarray.h:75
namespace f4m_141994970 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkFreeListArray_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141994970

// @f4 0x1419949a0
// hkFreeListArray<hknpMaterial,hknpMaterialId,8,hknpMaterial::FreeListArrayOperations>::operator delete   hkfreelistarray.h:75
namespace f4m_1419949b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkFreeListArray_op_delete_2(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1419949b0

// @f4 0x1419949e0
// hkFreeListArray<hknpMotionProperties,hknpMotionPropertiesId,8,hknpMotionProperties::FreeListArrayOperations>::operator delete   hkfreelistarray.h:75
namespace f4m_1419949f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkFreeListArray_op_delete_3(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1419949f0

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

// @f4 0x142ae3cf0
// `dynamic initializer for 'hkFreeListArrayhknpMaterialhknpMaterialId8hknpMaterialFreeListArrayOperationsClass''   hkfreelistarrayreflection.cpp:66
namespace f4m_142ae3d00 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkFreeListArray_Members[];
extern char DAT_142de2950[];
extern unsigned char hkFreeListArrayhknpMaterialhknpMaterialId8hknpMaterialFreeListArrayOperationsClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkFreeListArrayhknpMaterialhknpMaterialId8hknpMaterialFreeListArrayOperationsClass()
{
    hkClass_ctor(hkFreeListArrayhknpMaterialhknpMaterialId8hknpMaterialFreeListArrayOperationsClass_f, DAT_142de2950, 0, 24,
                  0, 0, 0, 0, hkFreeListArray_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3d00

// @f4 0x142ae3d50
// `dynamic initializer for 'hkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFreeListArrayOperationsClass''   hkfreelistarrayreflection.cpp:120
namespace f4m_142ae3d60 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFreeListArra;
extern hkClassMember const hkFreeListArray_Members_2[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFreeListArrayOperations"); named like the bound hkClassInit_ siblings
void hkClassInit_hkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFreeListArrayOperations()
{
    hkClass_ctor(&hkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFreeListArra, "hkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFreeListArrayOperations", 0, 24, 0, 0, 0, 0, hkFreeListArray_Members_2, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3d60

// @f4 0x142ae3db0
// `dynamic initializer for 'hkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant8hknpShapeInstanceClass''   hkfreelistarrayreflection.cpp:174
namespace f4m_142ae3dc0 {
extern char hkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant8hknpShap;
extern char DAT_142de2ae0;
extern char hkFreeListArray_Members_3;

extern void hkClass_ctor(
    void*, void*, int, int,
    uint64_t, uint32_t, uint64_t, uint32_t,
    void*, uint32_t, uint64_t, uint64_t,
    uint32_t, uint32_t);

void init_hkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant8hkn()
{
    hkClass_ctor(
        &hkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant8hknpShap,
        &DAT_142de2ae0,
        0,
        0x18,
        0,
        0,
        0,
        0,
        &hkFreeListArray_Members_3,
        2,
        0,
        0,
        0,
        0);
}
}   // namespace f4m_142ae3dc0
