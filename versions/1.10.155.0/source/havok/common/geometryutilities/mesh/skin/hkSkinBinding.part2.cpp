#include "f4_common.h"
#include <intrin.h>

// @f4 0x141f62500
// hkSkinBinding::hkSkinBinding   hkskinbinding.cpp:18
namespace f4m_141f62510 {
struct hkContainerHeapAllocator;
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <class T>
struct hkArray {
    __forceinline hkArray() : data(0), size(0), capacityAndFlags(0x80000000) {}

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

class hkSkinBinding;
struct hkaSkeleton;
void hkArrayBase_append(hkArray<int16_t>* array, hkContainerHeapAllocator* allocator, const int16_t* data, int32_t count);
void hkArrayBase_append_2(hkArray<void*>* array, hkContainerHeapAllocator* allocator, const void* data, int32_t count);

class __declspec(novtable) hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class __declspec(novtable) hkRefObject : public hkBaseObject {
public:
    __forceinline hkRefObject() : memSizeAndRefCount(0xffff0001) {}

    uint32_t memSizeAndRefCount;
};

typedef volatile long hkAtomicCount;

struct hkaSkeleton {
    __forceinline void addReference() {
        if (memSize != 0) {
            long old;
            long next;
            do {
                old = memSizeAndRefCount;
                next = ((old + 1) ^ old) & 0xffff ^ old;
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, next, old) != old);
        }
    }

    uint64_t vtable;
    union {
        hkAtomicCount memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

template <class T>
struct hkRefPtr {
    __forceinline hkRefPtr(T* object) {
        if (object) {
            object->addReference();
        }
        this->object = object;
    }

    T* object;
};

class hkSkinBinding : public hkRefObject {
public:
    __forceinline hkSkinBinding(hkaSkeleton* skeleton, const int16_t* mapping, const void* transforms, int32_t count) : skeleton(skeleton) {
        hkArrayBase_append(&boneMapping, &hkContainerHeapAllocator_s_alloc, mapping, count);
        hkArrayBase_append_2(&this->transforms, &hkContainerHeapAllocator_s_alloc, transforms, count);
    }
    virtual ~hkSkinBinding();

    hkRefPtr<hkaSkeleton> skeleton;
    hkArray<int16_t> boneMapping;
    hkArray<void*> transforms;
};

// src: RTTI (hkSkinBinding ctor)
hkSkinBinding hkSkinBinding_ctor(hkaSkeleton* skeleton, const int16_t* mapping, const void* transforms, int32_t count) {
    return hkSkinBinding(skeleton, mapping, transforms, count);
}
}   // namespace f4m_141f62510
