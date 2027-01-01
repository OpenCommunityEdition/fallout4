#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x14174c630
// hkRootLevelContainer::staticClass   hkrootlevelcontainerreflection.cpp:115
namespace f4m_14174c640 {
extern unsigned char hkRootLevelContainerClass_f[];

void* hkRootLevelContainer_staticClass()
{
    return hkRootLevelContainerClass_f;
}
}   // namespace f4m_14174c640

// @f4 0x14174c640
// hkRootLevelContainer::NamedVariant::staticClass   hkrootlevelcontainerreflection.cpp:63
namespace f4m_14174c650 {
extern unsigned char hkRootLevelContainerNamedVariantClass_f[];

void* hkRootLevelContainer_NamedVariant_staticClass()
{
    return hkRootLevelContainerNamedVariantClass_f;
}
}   // namespace f4m_14174c650

// @f4 0x14174c650
// finishLoadedObjecthkRootLevelContainerNamedVariant   hkrootlevelcontainerreflection.cpp:70
namespace f4m_14174c660 {
void hkRootLevelContainer_NamedVariant_ctor(void* param);

void finishLoadedObjecthkRootLevelContainerNamedVariant_f(void* param)
{
    if (param != nullptr)
    {
        hkRootLevelContainer_NamedVariant_ctor(param);
    }
}
}   // namespace f4m_14174c660

// @f4 0x14174c670
// cleanupLoadedObjecthkRootLevelContainerNamedVariant   hkrootlevelcontainerreflection.cpp:76
namespace f4m_14174c680 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};


void hkStringPtr_dtor(void*);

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

void cleanupLoadedObjecthkRootLevelContainerNamedVariant_f(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    hkStringPtr_dtor(&apArg1->m8);
    hkStringPtr_dtor(apArg1);
}
}   // namespace f4m_14174c680

// @f4 0x14174c6e0
// finishLoadedObjecthkRootLevelContainer   hkrootlevelcontainerreflection.cpp:122
namespace f4m_14174c6f0 {
void hkRootLevelContainer_ctor(void* param);

void finishLoadedObjecthkRootLevelContainer_f(void* param)
{
    if (param != nullptr)
    {
        hkRootLevelContainer_ctor(param);
    }
}
}   // namespace f4m_14174c6f0

// @f4 0x14174c700
// cleanupLoadedObjecthkRootLevelContainer   hkrootlevelcontainerreflection.cpp:128
namespace f4m_14174c710 {
// src: PC_PDB_2019 0x14174c710
// The reflection cleanup invokes the object's scalar deleting destructor with
// the "keep allocation" flag cleared.
extern "C" void hkRootLevelContainer_scalar_deleting_destructor(void* p, int flags);

void cleanupLoadedObjecthkRootLevelContainer_f(void* p)
{
    hkRootLevelContainer_scalar_deleting_destructor(p, 0);
}
}   // namespace f4m_14174c710

// @f4 0x14174c810
// hkRootLevelContainer::operator delete   hkrootlevelcontainer.h:21
namespace f4m_14174c820 {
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

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkRootLevelContainer_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_14174c820

// @f4 0x142ae18e0
// `dynamic initializer for 'hkRootLevelContainerClass''   hkrootlevelcontainerreflection.cpp:112
namespace f4m_142ae18f0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkRootLevelContainerClass_Members[];
extern unsigned char hkRootLevelContainerClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkRootLevelContainerClass()
{
    hkClass_ctor(hkRootLevelContainerClass_f, "hkRootLevelContainer", 0, 16,
                  0, 0, 0, 0, hkRootLevelContainerClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae18f0

// @f4 0x142ae1940
// `dynamic initializer for 'hkRootLevelContainerNamedVariantClass''   hkrootlevelcontainerreflection.cpp:60
namespace f4m_142ae1950 {
extern unsigned char hkRootLevelContainer_NamedVariant_Members[];
extern unsigned char hkRootLevelContainerNamedVariantClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkRootLevelContainerNamedVariantClass()
{
    hkClass_ctor(hkRootLevelContainerNamedVariantClass_f, "hkRootLevelContainerNamedVariant", 0, 24, 0, 0, 0, 0, hkRootLevelContainer_NamedVariant_Members, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142ae1950
