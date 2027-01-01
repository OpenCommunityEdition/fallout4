#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x141f625d0
// hkSkinBinding::hkSkinBinding   hkskinbinding.cpp:31
namespace f4m_141f625e0 {
struct DispatchObject141f625e0 { const void* dispatch; };
extern const char DAT_142ea4148[];

DispatchObject141f625e0* hkSkinBinding_ctor(DispatchObject141f625e0* self)
{
    self->dispatch = DAT_142ea4148;
    return self;
}
}   // namespace f4m_141f625e0

// @f4 0x141f625f0
// hkSkinBinding::getNumSections   hkskinbinding.cpp:37
namespace f4m_141f62600 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
};


void hkSkinBinding_getNumSections(Object* apArg1)
{
    apArg1->m10->vf4();
}
}   // namespace f4m_141f62600

// @f4 0x141f62610
// hkSkinBinding::lockSection   hkskinbinding.cpp:45
namespace f4m_141f62620 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
};


void hkSkinBinding_lockSection(Object* apArg1)
{
    apArg1->m10->vf5();
}
}   // namespace f4m_141f62620

// @f4 0x141f62630
// hkSkinBinding::unlockSection   hkskinbinding.cpp:54
namespace f4m_141f62640 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
};


void hkSkinBinding_unlockSection(Object* apArg1)
{
    apArg1->m10->vf6();
}
}   // namespace f4m_141f62640

// @f4 0x141f62650
// hkSkinBinding::getName   hkskinbinding.cpp:62
namespace f4m_141f62660 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
};


void hkSkinBinding_getName(Object* apArg1)
{
    apArg1->m10->vf7();
}
}   // namespace f4m_141f62660

// @f4 0x141f62670
// hkSkinBinding::setName   hkskinbinding.cpp:70
namespace f4m_141f62680 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
};


void hkSkinBinding_setName(Object* apArg1)
{
    apArg1->m10->vf8();
}
}   // namespace f4m_141f62680

// @f4 0x141f62690
// hkSkinBinding::getClassType   hkskinbinding.cpp:78
namespace f4m_141f626a0 {
extern unsigned char hkSkinBindingClass[];

void* hkSkinBinding_getClassType()
{
    return hkSkinBindingClass;
}
}   // namespace f4m_141f626a0

// @f4 0x141f626a0
// hkSkinBinding::findBone   hkskinbinding.cpp:86
namespace f4m_141f626b0 {
// Havok string helpers.
namespace hkString {
    int strCmp(const char* a, const char* b);
}

// A string owned when the low bit of the pointer is set.
class hkStringPtr {
public:
    const char* cString() const { return (const char*)((uintptr_t)m_stringAndFlag & ~(uintptr_t)1); }

    const char* m_stringAndFlag;
};

template <class T, class Allocator>
class hkArray {
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator {};
struct hkMatrix4f { float m[16]; };

// The base shape class.  src: PC_PDB_2019
class hkMeshShape {
public:
    void* m_vtable;
    uint32_t m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr {
public:
    T* m_pntr;
};

// A mesh shape with a skeleton binding.  src: PC_PDB_2019
class hkSkinBinding : public hkMeshShape {
public:
    int findBone(const char* name) const;

    hkRefPtr<hkMeshShape> m_skin;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_worldFromBoneTransforms;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_boneNames;
};

// src: PC_PDB_2019 0x141f626b0
int hkSkinBinding::findBone(const char* name) const
{
    for (int i = m_boneNames.getSize() - 1; i >= 0; i--) {
        const char* boneName = m_boneNames[i].cString();
        if (boneName && name && hkString::strCmp(boneName, name) == 0)
            return i;
    }
    return -1;
}
}   // namespace f4m_141f626b0

// @f4 0x141f628d0
// hkSkinBinding::`scalar deleting destructor'
namespace f4m_141f628e0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint64_t pad00[11];
    hkMemoryAllocator* m_heap;
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_pad08;
    uint16_t m_memSizeAndFlags;
    uint32_t m_referenceCount;
};

class hkSkinBinding : public hkReferencedObject {
public:
    uint64_t pad10[5];

    virtual ~hkSkinBinding();

    static void operator delete(void* p) {
        hkSkinBinding* obj = static_cast<hkSkinBinding*>(p);
        uint16_t memSize = obj->m_memSizeAndFlags;
        int size = sizeof(hkSkinBinding);
        if (memSize != 0xffff) {
            size = memSize;
        }
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(obj, size);
    }
};

// src: PC_PDB_2019 0x141f628e0
void* hkSkinBinding_scalar_deleting_destructor(hkSkinBinding* self, unsigned int flags) {
    self->hkSkinBinding::~hkSkinBinding();
    if (flags & 1) {
        hkSkinBinding::operator delete(self);
    }
    return self;
}
}   // namespace f4m_141f628e0
