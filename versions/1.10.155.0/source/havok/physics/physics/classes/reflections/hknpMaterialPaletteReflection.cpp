#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141e066d0
// hknpMaterialPalette::staticClass   hknpmaterialpalettereflection.cpp:63
namespace f4m_141e066e0 {
extern unsigned char hknpMaterialPaletteClass_f[];

void* hknpMaterialPalette_staticClass()
{
    return hknpMaterialPaletteClass_f;
}
}   // namespace f4m_141e066e0

// @f4 0x141e066e0
// finishLoadedObjecthknpMaterialPalette   hknpmaterialpalettereflection.cpp:70
namespace f4m_141e066f0 {
extern uint8_t DAT_142e918f8;

void finishLoadedObjecthknpMaterialPalette_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e918f8;
    }
}
}   // namespace f4m_141e066f0

// @f4 0x141e06700
// cleanupLoadedObjecthknpMaterialPalette   hknpmaterialpalettereflection.cpp:76
namespace f4m_141e06710 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpMaterialPalette_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e06710

// @f4 0x141e06710
// getVtablehknpMaterialPalette   hknpmaterialpalettereflection.cpp:80
namespace f4m_141e06720 {
extern unsigned char DAT_142e918f8[];

void* getVtablehknpMaterialPalette_f()
{
    return DAT_142e918f8;
}
}   // namespace f4m_141e06720

// @f4 0x141e068e0
// hknpMaterialPalette::~hknpMaterialPalette
namespace f4m_141e068f0 {
// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes) throw();
};

// hkContainerHeapAllocator::s_alloc
class hkContainerHeapAllocatorImpl : public hkMemoryAllocator
{
public:
    virtual ~hkContainerHeapAllocatorImpl();
};
extern hkContainerHeapAllocatorImpl hkContainerHeapAllocator_s_alloc;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (hkBaseObject)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() {}
    virtual const void* getClassType() const;
    virtual void __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const throw();  // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable long m_countAndSize;  // 08
        struct
        {
            short m_referenceCount;            // 08
            unsigned short m_memSizeAndFlags;  // 0a
        };
    };
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// src: Havok (hkArrayUtil::destruct)
namespace hkArrayUtil
{
    template <class T>
    __forceinline void destruct(T* t, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            t[i].~T();
    }
}

// src: Havok (hkArray layout and flags)
template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    __forceinline ~hkArray() { clearAndDeallocate(); }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    __forceinline void releaseMemory()
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    }

    __forceinline void clearAndDeallocate()
    {
        clear();
        releaseMemory();
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (hkStringPtr)
class hkStringPtr
{
public:
    ~hkStringPtr() throw();

    const char* m_stringAndFlag;
};

class hknpMaterial : public hkReferencedObject
{
};

// src: Havok (hknpMaterialDescriptor, 24 bytes)
struct hknpMaterialDescriptor
{
    hkStringPtr m_name;                   // 00
    hkRefPtr<hknpMaterial> m_material;    // 08
    unsigned short m_materialId;          // 10
};

// src: PC_PDB_2019 (class hknpMaterialPalette, 32 bytes)
class __declspec(novtable) hknpMaterialPalette : public hkReferencedObject
{
public:
    virtual ~hknpMaterialPalette() throw();

    hkArray<hknpMaterialDescriptor, hkContainerHeapAllocator> m_entries;  // 10
};

// src: PC_PDB_2019 0x141e068f0
hknpMaterialPalette::~hknpMaterialPalette() throw()
{
}
}   // namespace f4m_141e068f0

// @f4 0x141e069d0
// hknpMaterialPalette::operator delete   hknpmaterialpalette.h:26
namespace f4m_141e069e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpMaterialPalette_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e069e0

// @f4 0x141e06a20
// hknpMaterialPalette::`scalar deleting destructor'
namespace f4m_141e06a30 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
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
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void hknpMaterialPalette_dtor(hkReferencedObject* self);

void* hknpMaterialPalette_scalar_deleting_destructor(hkReferencedObject* self, unsigned int flags)
{
    hknpMaterialPalette_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141e06a30

// @f4 0x142b11490
// `dynamic initializer for 'hknpMaterialPaletteClass''   hknpmaterialpalettereflection.cpp:60
namespace f4m_142b114a0 {
extern unsigned char hknpMaterialPalette_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpMaterialPaletteClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpMaterialPaletteClass()
{
    hkClass_ctor(hknpMaterialPaletteClass_f, "hknpMaterialPalette", hkReferencedObjectClass_f, 32, 0, 0, 0, 0, hknpMaterialPalette_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b114a0

// @f4 0x142b11500
// `dynamic initializer for 'hknpMaterialPaletteTypeInfo''   hknpmaterialpalettereflection.cpp:102
namespace f4m_142b11510 {
extern const char* hknpMaterialPaletteTypeInfo_f;
extern const char* DAT_1465750b8;
extern void* DAT_1465750c0;
extern void* DAT_1465750c8;
extern void* DAT_1465750d0;
extern unsigned __int64 DAT_1465750d8;
void* getVtablehknpMaterialPalette_f();
void finishLoadedObjecthknpMaterialPalette_f(void* apObject);
void cleanupLoadedObjecthknpMaterialPalette_f(void* apObject);

void init_hknpMaterialPaletteTypeInfo()
{
	void* pType = getVtablehknpMaterialPalette_f();
	hknpMaterialPaletteTypeInfo_f = "hknpMaterialPalette";
	DAT_1465750b8 = "!hknpMaterialPalette";
	DAT_1465750c0 = finishLoadedObjecthknpMaterialPalette_f;
	DAT_1465750c8 = cleanupLoadedObjecthknpMaterialPalette_f;
	DAT_1465750d0 = pType;
	DAT_1465750d8 = 0x20;
}
}   // namespace f4m_142b11510
