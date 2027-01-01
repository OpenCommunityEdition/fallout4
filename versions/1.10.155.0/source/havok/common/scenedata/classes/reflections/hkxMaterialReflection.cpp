#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <stdint.h>
#include <cstdint>

// @f4 0x141a97bd0
// finishLoadedObjecthkxMaterialTextureStage   hkxmaterialreflection.cpp:175
namespace f4m_141a97be0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkxMaterialTextureStage_f() {
}
}   // namespace f4m_141a97be0

// @f4 0x141a97be0
// cleanupLoadedObjecthkxMaterialTextureStage   hkxmaterialreflection.cpp:181
namespace f4m_141a97bf0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141a97bf0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141a97bf0();
};

hkRefPtr_141a97bf0::~hkRefPtr_141a97bf0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141a97bf0

// @f4 0x141a97c50
// finishLoadedObjecthkxMaterialProperty   hkxmaterialreflection.cpp:227
namespace f4m_141a97c60 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkxMaterialProperty_f() {
}
}   // namespace f4m_141a97c60

// @f4 0x141a97c60
// cleanupLoadedObjecthkxMaterialProperty   hkxmaterialreflection.cpp:233
namespace f4m_141a97c70 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkxMaterialProperty_f() {
}
}   // namespace f4m_141a97c70

// @f4 0x141a97c70
// finishLoadedObjecthkxMaterial   hkxmaterialreflection.cpp:320
namespace f4m_141a97c80 {
extern void* DAT_142e04888;

void hkStringPtr_ctor(void* ptr);

void finishLoadedObjecthkxMaterial_f(void* self)
{
    if (self != 0)
    {
        *(void**)self = &DAT_142e04888;
        hkStringPtr_ctor((char*)self + 0x20);
    }
}
}   // namespace f4m_141a97c80

// @f4 0x141a97ca0
// cleanupLoadedObjecthkxMaterial   hkxmaterialreflection.cpp:326
namespace f4m_141a97cb0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkxMaterial_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141a97cb0

// @f4 0x141a97cb0
// getVtablehkxMaterial   hkxmaterialreflection.cpp:330
namespace f4m_141a97cc0 {
extern "C" void hkStringPtr_ctor(void* self, int flag);
extern "C" char DAT_142e04888;

struct hkObj
{
    void* m_vtable;
    char m_pad[0x20];
    char m_rest[0xb0];
};

// src: PC_PDB_2019 0x141a97cc0
void* getVtablehkxMaterial_f()
{
    hkObj obj;
    obj.m_vtable = &DAT_142e04888;
    hkStringPtr_ctor((char*)&obj + 0x20, 0);
    return obj.m_vtable;
}
}   // namespace f4m_141a97cc0

// @f4 0x141a97cf0
// hkArrayUtil::destruct<hkxMaterial::TextureStage>   hkarrayutil.inl:66
namespace f4m_141a97d00 {
// hkArrayUtil_destruct: destroys a run of 16-byte entries that each hold a reference-counted object pointer, from the last
// to the first, releasing each reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for such entries).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

struct Entry
{
    hkRefPtr<hkReferencedObject> object;
    uint8_t unknown008[0x8];
};

template void hkArrayUtil::hkArrayUtil_destruct<Entry>(Entry* t, int n);
}   // namespace f4m_141a97d00

// @f4 0x141a97d70
// hkArrayUtil::destruct<hkRefPtr<hkxMaterial> >   hkarrayutil.inl:66
namespace f4m_141a97d80 {
// hkArrayUtil_destruct_2: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_2(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_2<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_141a97d80

// @f4 0x141a97ed0
// hkArray<hkxMaterial::Property,hkContainerHeapAllocator>::~hkArray<hkxMaterial::Property,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a97ee0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a97ee0)

struct hkMemoryAllocator_141a97ee0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a97ee0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141a97ee0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a97ee0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a97ee0<Elem_141a97ee0>;
}   // namespace f4m_141a97ee0

// @f4 0x141a97f30
// hkArray<hkxMaterial::TextureStage,hkContainerHeapAllocator>::~hkArray<hkxMaterial::TextureStage,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a97f40 {
// src: PC_PDB_2019 0x141a97f40
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct Elem_141a97f40
{
	hkReferencedObject* m_ref;
	char m_tail[8];

	~Elem_141a97f40()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141a97f40
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem_141a97f40, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141a97f40

// @f4 0x141a98000
// hkArray<hkRefPtr<hkxMaterial>,hkContainerHeapAllocator>::~hkArray<hkRefPtr<hkxMaterial>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a98010 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkxMaterial : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141a98010
template <>
hkArray<hkRefPtr<hkxMaterial>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace f4m_141a98010

// @f4 0x141a98100
// hkxMaterial::TextureStage::~TextureStage
namespace f4m_141a98110 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141a98110 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141a98110();
};

hkRefPtr_141a98110::~hkRefPtr_141a98110() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141a98110

// @f4 0x141a981a0
// hkxMaterial::TextureStage::operator delete   hkxmaterial.h:114
namespace f4m_141a981b0 {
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

void hkxMaterial_TextureStage_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141a981b0

// @f4 0x141a981e0
// hkxMaterial::operator delete   hkxmaterial.h:27
namespace f4m_141a981f0 {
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

void hkxMaterial_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a981f0

// @f4 0x141a98230
// hkRefPtr<hkxMaterial>::`scalar deleting destructor'
namespace f4m_141a98240 {
// src: PC_PDB_2019 0x141a98240

struct hkRefObj_141a98240 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr_141a98240 {
    hkRefObj_141a98240* m_pntr;
};

hkRefPtr_141a98240* target_141a98240(hkRefPtr_141a98240* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace f4m_141a98240

// @f4 0x141a982a0
// hkxMaterial::TextureStage::`scalar deleting destructor'
namespace f4m_141a982b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

struct TextureStage_141a982b0
{
    ~TextureStage_141a982b0()
    {
        if (m_texture)
            m_texture->removeReference();
        m_texture = 0;
    }

    void operator delete(void* p, size_t nbytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes);
    }

    // src: PC_PDB_2019 0x141a982b0
    void* hkxMaterial_TextureStage_scalar_deleting_destructor(uint32_t flags);

    hkReferencedObject* m_texture;  // 0x00
    int m_usageHint;                // 0x08
    int m_tcoordChannel;            // 0x0c
};

void* TextureStage_141a982b0::hkxMaterial_TextureStage_scalar_deleting_destructor(uint32_t flags)
{
    this->~TextureStage_141a982b0();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace f4m_141a982b0

// @f4 0x141a98330
// hkxMaterial::`scalar deleting destructor'
namespace f4m_141a98340 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t pad0c;
};
class hkxMaterial : public hkReferencedObject {
public:
    virtual ~hkxMaterial();
    uint8_t m_state[0xd0];
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSizeAndFlags == 0xffff ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
    }
    void* hkxMaterial_scalar_deleting_destructor(unsigned int flags);   // scalar deleting destructor (unnamed)
};

// unnamed vector deleting destructor of hkxMaterial (sizeof == 0xe0)
void* hkxMaterial::hkxMaterial_scalar_deleting_destructor(unsigned int flags) {
    this->hkxMaterial::~hkxMaterial();
    if (flags & 1)
        hkxMaterial::operator delete(this, sizeof(hkxMaterial));
    return this;
}
}   // namespace f4m_141a98340

// @f4 0x141a98390
// hkArrayBase<hkxMaterial::Property>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a983a0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141a983a0

// @f4 0x141a983f0
// hkArrayBase<hkxMaterial::TextureStage>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a98400 {
// src: PC_PDB_2019 0x141a98400
// hkArrayBase<hkxMaterial::TextureStage>::_clearAndDeallocate
// Destroys the elements of the array, releases its storage through the allocator
// and leaves the array empty with the "do not deallocate" flag set.

typedef unsigned int hkUint32;

// Every Havok reference counted object stores its memory size and its reference count
// in one 32-bit word: the size in the high half, the count in the low half.
class hkReferencedObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xFFFF0001) {}
    virtual ~hkReferencedObject() {}

    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;

    void removeReference() const;

protected:
    virtual void deleteThisReferencedObject() const;

private:
    mutable hkUint32 m_memSizeAndRefCount;
};

__forceinline void hkReferencedObject::removeReference() const
{
    if (((m_memSizeAndRefCount >> 16) & 0xFFFF) == 0)
    {
        return;
    }

    hkUint32 oldValue;
    hkUint32 newValue;
    do
    {
        oldValue = m_memSizeAndRefCount;
        newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
    } while ((hkUint32)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, (long)newValue, (long)oldValue) != oldValue);

    if ((newValue & 0xFFFF) == 0)
    {
        deleteThisReferencedObject();
    }
}

// Owning pointer to a reference counted object.
template <typename T>
class hkRefPtr
{
public:
    __forceinline hkRefPtr() : m_ptr(0) {}

    __forceinline ~hkRefPtr()
    {
        removeReference();
        m_ptr = 0;
    }

private:
    __forceinline void removeReference() const
    {
        if (m_ptr)
        {
            m_ptr->removeReference();
        }
    }

    T* m_ptr;
};

namespace hkxMaterial
{
    // One texture stage of a material: a reference to its texture plus usage tags.
    struct TextureStage
    {
        hkRefPtr<hkReferencedObject> m_texture;
        hkUint32 m_usage;
        hkUint32 m_padding;
    };
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}

    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    template <typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        FLAG_MASK = 0xC0000000,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    __forceinline int getCapacity() const
    {
        return m_capacityAndFlags & CAPACITY_MASK;
    }

protected:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    clear();

    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        int numBytes = getCapacity() * (int)sizeof(T);
        allocator.bufFree(m_data, numBytes);
    }

    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template void hkArrayBase<hkxMaterial::TextureStage>::_clearAndDeallocate(hkMemoryAllocator& allocator);
}   // namespace f4m_141a98400

// @f4 0x141a984c0
// hkArrayBase<hkRefPtr<hkxMaterial> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a984d0 {
struct hkReferencedObject_141a984d0 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141a984d0 {
    const hkReferencedObject_141a984d0* m_pntr;
    ~hkRefPtr_141a984d0() {
        const hkReferencedObject_141a984d0* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator_141a984d0 {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase_141a984d0 {
    hkRefPtr_141a984d0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141a984d0& alloc);
};

// src: PC_PDB_2019 0x141a984d0
void hkArrayBase_141a984d0::_clearAndDeallocate(hkMemoryAllocator_141a984d0& alloc) {
    hkRefPtr_141a984d0* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141a984d0();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr_141a984d0));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141a984d0

// @f4 0x141a985a0
// hkArrayBase<hkxMaterial::TextureStage>::clear   hkarray.inl:90
namespace f4m_141a985b0 {
// src: PC_PDB_2019 0x141a985b0
class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

namespace hkxMaterial
{
	struct TextureStage
	{
		hkReferencedObject* m_ptr;
		char m_pad[8];

		~TextureStage()
		{
			if (m_ptr != 0)
				m_ptr->removeReference();
			m_ptr = 0;
		}
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x141a985b0
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<hkxMaterial::TextureStage>;
}   // namespace f4m_141a985b0

// @f4 0x141a98650
// hkArrayBase<hkRefPtr<hkxMaterial> >::clear   hkarray.inl:90
namespace f4m_141a98660 {
struct hkReferencedObject_141a98660 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141a98660 {
    const hkReferencedObject_141a98660* m_pntr;
    ~hkRefPtr_141a98660() {
        const hkReferencedObject_141a98660* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase_141a98660 {
    hkRefPtr_141a98660* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141a98660
void hkArrayBase_141a98660::clear() {
    hkRefPtr_141a98660* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141a98660();
    }
    m_size = 0;
}
}   // namespace f4m_141a98660

// @f4 0x141a98700
// hkArray<hkxMaterial::Property,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141a98710 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a98710)

struct hkMemoryAllocator_141a98710 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a98710 {
    uint64_t f;
};

template <typename T>
struct hkArray_141a98710 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a98710*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a98710<Elem_141a98710>;
}   // namespace f4m_141a98710

// @f4 0x141a98760
// hkArray<hkxMaterial::TextureStage,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141a98770 {
// src: PC_PDB_2019 0x141a98770
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct Elem_141a98770
{
	hkReferencedObject* m_ref;
	char m_tail[8];

	~Elem_141a98770()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141a98770
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem_141a98770, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141a98770

// @f4 0x141a98830
// hkArray<hkRefPtr<hkxMaterial>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141a98840 {
struct hkMemoryAllocator;

struct hkMemoryAllocatorVtbl
{
    void* slots[4];
    void (*bufFree)(hkMemoryAllocator* self, void* p, int numBytes);   // 0x20
};

struct hkMemoryAllocator
{
    hkMemoryAllocatorVtbl* vtbl;
    void bufFree(void* p, int numBytes) { vtbl->bufFree(this, p, numBytes); }
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkxMaterial : public hkReferencedObject
{
};

struct hkRefPtr_hkxMaterial
{
    ~hkRefPtr_hkxMaterial()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    hkxMaterial* m_pntr;
};

struct hkArray_hkRefPtr_hkxMaterial
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void hkArray_clearAndDeallocate();

    hkRefPtr_hkxMaterial* m_data;   // 0x00
    int m_size;                     // 0x08
    int m_capacityAndFlags;         // 0x0C
};

void hkArray_hkRefPtr_hkxMaterial::hkArray_clearAndDeallocate()
{
    hkRefPtr_hkxMaterial* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~hkRefPtr_hkxMaterial();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator_s_alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr_hkxMaterial));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141a98840

// @f4 0x142ae9d10
// `dynamic initializer for 'hkxMaterial::Members''   hkxmaterialreflection.cpp:265
namespace f4m_142ae9d20 {
extern uint64_t hkxMaterialUVMappingAlgorithmEnum;
extern uint64_t DAT_143840368;
extern uint64_t hkxMaterialTransparencyEnum;
extern uint64_t DAT_1438403e0;

// src: REASONED; Copies two static values in order.
void init_Members() {
    DAT_143840368 = hkxMaterialUVMappingAlgorithmEnum;
    DAT_1438403e0 = hkxMaterialTransparencyEnum;
}
}   // namespace f4m_142ae9d20

// @f4 0x142ae9d30
// `dynamic initializer for 'hkxMaterialClass''   hkxmaterialreflection.cpp:310
namespace f4m_142ae9d40 {
extern unsigned char hkxMaterialEnums[];
extern unsigned char hkxMaterial_Default[];
extern unsigned char hkxMaterial_Members[];
extern unsigned char hkxAttributeHolderClass[];
extern unsigned char hkxMaterialClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkxMaterialClass()
{
    hkClass_ctor(hkxMaterialClass_f, "hkxMaterial", hkxAttributeHolderClass, 224, 0, 0, hkxMaterialEnums, 4, hkxMaterial_Members, 17, hkxMaterial_Default, 0, 0, 5);
}
}   // namespace f4m_142ae9d40

// @f4 0x142ae9db0
// `dynamic initializer for 'hkxMaterialPropertyClass''   hkxmaterialreflection.cpp:217
namespace f4m_142ae9dc0 {
extern const char hkxMaterial_PropertyClass_Members[];
extern unsigned char hkxMaterialPropertyClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void init_hkxMaterialPropertyClass()
{
    hkClass_ctor(hkxMaterialPropertyClass_f, "hkxMaterialProperty", 0, 8, 0, 0, 0, 0, hkxMaterial_PropertyClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae9dc0

// @f4 0x142ae9e10
// `dynamic initializer for 'hkxMaterialTextureStageClass''   hkxmaterialreflection.cpp:165
namespace f4m_142ae9e20 {
struct hkClass
{
    uint8_t classData[0x50];
};
struct hkClassMember;
struct hkClassEnum;
struct hkCustomAttributes;

extern hkClass hkxMaterialTextureStageClass_f;
extern hkClassMember hkxMaterial_TextureStageClass_Members_f;
extern const uint8_t hkxMaterialTextureStage_Default[];

void hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int objectSize, const hkClass** interfaces,
                   int interfaceCount, const hkClassEnum* enums, int enumCount, const hkClassMember* members,
                   int memberCount, const void* defaults, const hkCustomAttributes* attributes, uint32_t flags,
                   uint32_t version);

// Static initializer: builds the reflection class of hkxMaterialTextureStage.
void init_hkxMaterialTextureStageClass()
{
    hkClass_ctor(&hkxMaterialTextureStageClass_f, "hkxMaterialTextureStage", 0, 0x10, 0, 0, 0, 0, &hkxMaterial_TextureStageClass_Members_f, 3, hkxMaterialTextureStage_Default, 0, 0,
                  1);
}
}   // namespace f4m_142ae9e20

// @f4 0x142ae9e80
// `dynamic initializer for 'hkxMaterialTypeInfo''   hkxmaterialreflection.cpp:352
namespace f4m_142ae9e90 {
extern const void* hkxMaterialTypeInfo_f;
extern const void* DAT_145b0c428;
extern void (*DAT_145b0c430)();
extern void (*DAT_145b0c438)();
extern void* DAT_145b0c440;
extern unsigned __int64 DAT_145b0c448;
extern char DAT_142de0460[];
extern char DAT_142e04938[];
void* getVtablehkxMaterial_f();
void finishLoadedObjecthkxMaterial_f();
void cleanupLoadedObjecthkxMaterial_f();

void init_hkxMaterialTypeInfo()
{
	void* pResult = getVtablehkxMaterial_f();
	hkxMaterialTypeInfo_f = DAT_142de0460;
	DAT_145b0c428 = DAT_142e04938;
	DAT_145b0c430 = finishLoadedObjecthkxMaterial_f;
	DAT_145b0c438 = cleanupLoadedObjecthkxMaterial_f;
	DAT_145b0c440 = pResult;
	DAT_145b0c448 = 0xe0;
}
}   // namespace f4m_142ae9e90

// @f4 0x142ae9ee0
// `dynamic initializer for 'hkxMaterial_TextureStageClass_Members''   hkxmaterialreflection.cpp:127
namespace f4m_142ae9ef0 {
extern uint64_t hkxMaterialTextureTypeEnum;
extern uint64_t DAT_143840488;

void init_hkxMaterial_TextureStageClass_Members()
{
    DAT_143840488 = hkxMaterialTextureTypeEnum;
}
}   // namespace f4m_142ae9ef0
