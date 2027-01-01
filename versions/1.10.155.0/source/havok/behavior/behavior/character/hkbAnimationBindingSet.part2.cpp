#include "f4_common.h"
#include <intrin.h>

// @f4 0x1418784b0
// hkbAnimationBindingWithTriggers::~hkbAnimationBindingWithTriggers   hkbanimationbindingset.cpp:19
namespace f4m_1418784c0 {
// src: PC_PDB_2019 0x1418784c0

extern "C" void* hkContainerHeapAllocator_s_alloc[];

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void destroy() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;

    void removeReference() const {
        if (m_referenceCount != 0) {
            long* p = (long*)&m_memSizeAndFlags;
            long cur, next;
            do {
                cur = *p;
                next = (cur & ~0xffffL) | ((cur - 1) & 0xffffL);
            } while (_InterlockedCompareExchange(p, next, cur) != cur);
            if ((next & 0xffff) == 0) {
                ((hkReferencedObject*)this)->destroy();
            }
        }
    }
};

class hkbAnimationBinding : public hkReferencedObject {
public:
    int m_dummy;
};

template <typename T>
struct hkRefPtr {
    T* m_pntr;
    ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
    void set(T* p) {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = p;
    }
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    ~hkStringPtr();
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline ~hkArray() {
        T* p = m_data;
        for (long long i = m_size - 1; i >= 0; --i) {
            p[i].~T();
        }
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

struct hkbTrigger {
    unsigned long long m_fields[2];
    hkRefPtr<hkbAnimationBinding> m_event;
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject {
public:
    hkRefPtr<hkbAnimationBinding> m_binding;
    hkArray<hkbTrigger> m_triggers;
    hkStringPtr m_animationPath;

    virtual ~hkbAnimationBindingWithTriggers();
};

hkbAnimationBindingWithTriggers::~hkbAnimationBindingWithTriggers() {
    m_binding.set(0);
}
}   // namespace f4m_1418784c0
