#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <malloc.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417fb3f0
// hkStaticClassNameRegistry::hkStaticClassNameRegistry   hkstaticclassnameregistry.cpp:20
namespace f4m_1417fb400 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
};

extern unsigned char DAT_142dca788[];

Object* hkStaticClassNameRegistry_ctor(Object* apArg1, void* apArg2, int apArg3, void* apArg4)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m18 = apArg2;
    apArg1->m0 = DAT_142dca788;
    apArg1->m20 = apArg3;
    apArg1->m24 = 1;
    apArg1->m10 = apArg4;
    return apArg1;
}
}   // namespace f4m_1417fb400

// @f4 0x1417fb420
// hkStaticClassNameRegistry::getName   hkstaticclassnameregistry.cpp:25
namespace f4m_1417fb430 {
// hkStaticClassNameRegistry_getName: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t hkStaticClassNameRegistry_getName(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1417fb430

// @f4 0x1417fb430
// hkStaticClassNameRegistry::getClassByName   hkstaticclassnameregistry.cpp:45
namespace f4m_1417fb440 {
struct hkClass;

class hkStaticClassNameRegistry
{
public:
    virtual const hkClass* getClassByName(const char* className) const; // src: PC_PDB_2019 0x1417fb440

private:
    unsigned int m_refCount;
    unsigned char pad[4];
    const char* m_name;
    const hkClass* const* m_classes;
    int m_classVersion;
    unsigned int m_ready;
};

extern "C" {
void hkStaticClassNameRegistry_checkIfReady(void* thisPtr); // hkStaticClassNameRegistry::checkIfReady
const char* hkClass_getName(const hkClass* cls); // hkClass::getName
int hkString_strCmp(const char* lhs, const char* rhs); // hkString::strCmp
}

const hkClass* hkStaticClassNameRegistry::getClassByName(const char* className) const
{
    hkStaticClassNameRegistry_checkIfReady(const_cast<hkStaticClassNameRegistry*>(this));
    int index = 0;
    while (m_classes[index] != nullptr)
    {
        const char* name = hkClass_getName(m_classes[index]);
        if (hkString_strCmp(className, name) == 0)
            return m_classes[index];
        ++index;
    }
    return nullptr;
}
}   // namespace f4m_1417fb440

// @f4 0x1417fb4c0
// hkStaticClassNameRegistry::getClasses   hkstaticclassnameregistry.cpp:30
namespace f4m_1417fb4d0 {
// src: PC_PDB_2019 0x1417fb4d0

class hkClass;
struct hkContainerHeapAllocator;
class hkMemoryAllocator;
struct hkResult {
    enum Result { HK_SUCCESS = 0, HK_FAILURE = 1 };
    Result m_enum;
    hkResult() : m_enum(HK_SUCCESS) {}
    hkResult(const hkResult& o) : m_enum(o.m_enum) {}
    ~hkResult() {}
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int n, int elemSize);
};

template <typename T, typename A>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkStaticClassNameRegistry {
    char pad[8];
    const char* m_name;
    const hkClass** m_classes;
    int m_classVersion;
    unsigned int m_ready;
    void checkIfReady() const;
public:
    virtual void getClasses(hkArray<const hkClass*, hkContainerHeapAllocator>& classes) const;
};

void hkStaticClassNameRegistry::getClasses(hkArray<const hkClass*, hkContainerHeapAllocator>& classes) const
{
    checkIfReady();

    int n = 0;
    const hkClass* const* p = m_classes;
    while (*p)
    {
        ++p;
        ++n;
    }

    int oldSize = classes.m_size;
    int needed = oldSize + n;
    int cap = classes.m_capacityAndFlags & 0x3fffffff;
    if (cap < needed)
    {
        int newCap = cap * 2;
        if (needed < newCap)
            needed = newCap;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, &classes, needed, 8);
    }

    classes.m_size += n;

    const hkClass** dst = classes.m_data + oldSize;
    for (int i = 0; m_classes[i]; ++i)
        dst[i] = m_classes[i];
}
}   // namespace f4m_1417fb4d0

// @f4 0x1417fb590
// hkStaticClassNameRegistry::checkIfReady   hkstaticclassnameregistry.cpp:58
namespace f4m_1417fb5a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
};

void hkVersionUtil_recomputeClassMemberOffsets(void*, int);

void hkStaticClassNameRegistry_checkIfReady(Object* apArg1)
{
    if (apArg1->m24 == 0)
    {
        hkVersionUtil_recomputeClassMemberOffsets(apArg1->m18, apArg1->m20);
        apArg1->m24 = 1;
    }
}
}   // namespace f4m_1417fb5a0
