#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <new>

// @f4 0x141ec1b30
// hclSimClothData::~hclSimClothData   hclsimclothdata.cpp:76
namespace f4m_141ec1b40 {
// hclSimClothData::~hclSimClothData (src: RTTI vtable name stored first). Releases the
// referenced objects held in five pointer arrays, then the member arrays are freed.

class MemoryAllocator {
public:
    virtual ~MemoryAllocator();
    virtual void* BlockAlloc(int n);
    virtual void BlockFree(void* p, int n);
    virtual void* BufAlloc(int& n);
    virtual void BufFree(void* p, int n);
};
extern char hkContainerHeapAllocator_s_alloc[];

template <class T>
struct HkArray {
    T* data;
    int32_t size;
    int32_t capacityAndFlags;
    ~HkArray()
    {
        size = 0;
        if (capacityAndFlags >= 0)
            ((MemoryAllocator*)hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThisReferencedObject();
    union {
        uint32_t memSizeAndRefCount;  // +0x08
        struct {
            uint16_t refCount;        // +0x08
            uint16_t memSize;         // +0x0a
        };
    };
};

struct StringPtr_FUN_1414b01c0 {
    const char* text;
    ~StringPtr_FUN_1414b01c0();
};

struct Vector16 {
    float v[4];
};

struct Block64 {
    float v[16];
};

static inline void RemoveReference(hkReferencedObject* obj)
{
    if (obj->memSize != 0) {
        uint32_t old;
        uint32_t next;
        do {
            old = obj->memSizeAndRefCount;
            next = ((old - 1) ^ old) & 0xffff ^ old;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&obj->memSizeAndRefCount, next, old) != old);
        if ((uint16_t)next == 0)
            obj->DeleteThisReferencedObject();
    }
}

class hclSimClothData : public hkReferencedObject {
public:
    virtual ~hclSimClothData();

    uint8_t unk10[0x20];
    StringPtr_FUN_1414b01c0 name;                 // +0x30
    HkArray<Vector16> array38;                    // +0x38
    HkArray<uint16_t> array48;                    // +0x48
    HkArray<uint16_t> array58;                    // +0x58
    HkArray<uint8_t> array68;                     // +0x68
    uint8_t unk78[0x10];
    HkArray<uint32_t> array88;                    // +0x88
    HkArray<Block64> array98;                     // +0x98
    HkArray<hkReferencedObject*> objectsA8;       // +0xa8
    HkArray<hkReferencedObject*> objectsB8;       // +0xb8
    HkArray<hkReferencedObject*> objectsC8;       // +0xc8
    HkArray<hkReferencedObject*> objectsD8;       // +0xd8
    HkArray<hkReferencedObject*> objectsE8;       // +0xe8
    HkArray<uint32_t> arrayF8;                    // +0xf8
    HkArray<uint8_t> array108;                    // +0x108
    HkArray<uint64_t> array118;                   // +0x118
};

hclSimClothData::~hclSimClothData()
{
    for (int i = 0; i < objectsB8.size; ++i)
        RemoveReference(objectsB8.data[i]);
    for (int i = 0; i < objectsD8.size; ++i)
        RemoveReference(objectsD8.data[i]);
    for (int i = 0; i < objectsA8.size; ++i)
        RemoveReference(objectsA8.data[i]);
    for (int i = 0; i < objectsE8.size; ++i)
        RemoveReference(objectsE8.data[i]);
    for (int i = 0; i < objectsC8.size; ++i)
        RemoveReference(objectsC8.data[i]);
}
}   // namespace f4m_141ec1b40
