#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <cstdint>
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x1419c4730
// hkArrayBase<hknpConstraintCinfo>::_pushBack   hkarray.inl:274
namespace f4m_1419c4740 {
class hkMemoryAllocator;
struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld + 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
        }
    }
    union {
        mutable volatile long m_refCountWord;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};
template <class T>
class hkRefPtr {
public:
    hkRefPtr(const hkRefPtr& rp) {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    T* m_pntr;
};
class hkpConstraintData : public hkReferencedObject {};
struct hknpBodyId { hknpBodyId(const hknpBodyId& o) : m_serialAndIndex(o.m_serialAndIndex) {} uint32_t m_serialAndIndex; };
template <class E, class S> class hkFlags { public: hkFlags(const hkFlags& o) : m_storage(o.m_storage) {} S m_storage; };
namespace hknpConstraint { enum FlagsEnum { NO_FLAGS = 0 }; }
class hknpConstraintCinfo {
public:
    hkRefPtr<hkpConstraintData> m_constraintData;                  // 00
    hknpBodyId m_bodyA;                                            // 08
    hknpBodyId m_bodyB;                                            // 0c
    hkFlags<hknpConstraint::FlagsEnum, unsigned char> m_flags;     // 10
};
template <typename T>
class hkArrayBase {
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1419c4740
template <>
void hkArrayBase<hknpConstraintCinfo>::_pushBack(hkMemoryAllocator& alloc, const hknpConstraintCinfo& t) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hknpConstraintCinfo));
    new (m_data + m_size) hknpConstraintCinfo(t);
    m_size++;
}
}   // namespace f4m_1419c4740

// @f4 0x1419c4b30
// hkArray<hknpConstraintCinfo,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1419c4b40 {
struct Object;
struct Object2;
struct Object3;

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
    unsigned char m10; // +0x10
};

struct Object3
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
};


extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkArrayUtil_reserveMore(void*, Object*, int);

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

void hkArray_pushBack_2(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 0x18);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24) != 0)
    {
        Object3* value6 = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24);
        if (apArg2->m0 != 0)
        {
            void* value4 = (uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24;
            HkAddReference(apArg2->m0);
            value6 = (Object3*)value4;
        }
        value6->m0 = apArg2->m0;
        value6->m8 = apArg2->m8;
        value6->mc = apArg2->mc;
        value6->m10 = apArg2->m10;
    }
    ++apArg1->m8;
}
}   // namespace f4m_1419c4b40
