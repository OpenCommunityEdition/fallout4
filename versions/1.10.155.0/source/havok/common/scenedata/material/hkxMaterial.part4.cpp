#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141ab5f70
// hkxMaterial::addProperty   hkxmaterial.cpp:38
namespace f4m_141ab5f80 {
class hkMemoryAllocator { public: virtual void Slot0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator singleton

struct hkResult {
    hkResult(int e = 0) : m_enum(e) {}
    int m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int numElem, int elemSize);
};

class hkBool
{
public:
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkResult reserve(int n)
    {
        if (getCapacity() < n) {
            int c = getCapacity() * 2;
            return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, n < c ? c : n, sizeof(T));
        }
        return hkResult(0);
    }
    T* expandBy(int n)
    {
        int s = m_size;
        reserve(n + s);
        m_size += n;
        return m_data + s;
    }
};

class hkxMaterial
{
public:
    struct Property { int m_key; int m_value; };

    hkBool hasProperty(int key) const;
    void addProperty(int key, int value);

    char pad00[200];
    hkArray<Property> m_properties;   // 0xc8
};

// src: PC_PDB_2019 0x141ab5f80
void hkxMaterial::addProperty(int key, int value)
{
    if (!hasProperty(key))
    {
        Property* p = m_properties.expandBy(1);
        p->m_key = key;
        p->m_value = value;
    }
}
}   // namespace f4m_141ab5f80

// @f4 0x141ab6010
// hkxMaterial::getProperty   hkxmaterial.cpp:50
namespace f4m_141ab6020 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkxMaterialProperty
{
    int32_t unknown000;
    int32_t unknown004;
};

class hkxMaterial
{
public:
    unsigned int hkxMaterial_getProperty(int propertyName) const;

    uint8_t unknown000[0xc8];
    hkxMaterialProperty* properties;
    int32_t propertyCount;
};

unsigned int hkxMaterial::hkxMaterial_getProperty(int propertyName) const
{
    int32_t last = propertyCount - 1;
    int64_t index = last;
    if (last < 0)
        return -1;

    hkxMaterialProperty* property = properties + index;
    do
    {
        if (property->unknown000 == propertyName)
            return property->unknown004;
        --property;
        --index;
    } while (index >= 0);

    return -1;
}
}   // namespace f4m_141ab6020

// @f4 0x141ab6050
// hkxMaterial::hasProperty   hkxmaterial.cpp:67
namespace f4m_141ab6060 {
// src: PC_PDB_2019 0x141ab6060

class hkBool
{
public:
    hkBool(bool value) : m_bool(value ? 1 : 0) {}

    char m_bool;
};

class hkxMaterial
{
public:
    struct Property
    {
        uint32_t m_key;
        uint32_t m_value;
    };

    char m_baseData[0xc8];
    Property* m_properties;
    int m_propertyCount;
    int m_propertyCapacityAndFlags;

    hkBool hasProperty(int key) const;
};

hkBool hkxMaterial::hasProperty(int key) const
{
    for (int i = m_propertyCount - 1; i >= 0; i--)
    {
        if (m_properties[i].m_key == (uint32_t)key)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141ab6060

// @f4 0x141ab6620
// hkxMaterial::TextureStage::operator=
namespace f4m_141ab6630 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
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

void* hkxMaterial_TextureStage_op_assign(Object2* apArg1, Object* apArg2)
{
    if ((void*)apArg1 != (void*)apArg2)
    {
        void* value2 = apArg2->m0;
        if (apArg2->m0 != 0)
        {
            void* value = apArg2->m0;
            HkAddReference(apArg2->m0);
            value2 = value;
        }
        if (apArg1->m0 != 0)
        {
            HkRemoveReference(apArg1->m0);
        }
        apArg1->m0 = value2;
    }
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    return apArg1;
}
}   // namespace f4m_141ab6630
