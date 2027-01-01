#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141ab89c0
// finishLoadedObjecthkxEnumItem   hkxsparselyanimatedenumreflection.cpp:69
namespace f4m_141ab89d0 {
void hkStringPtr_ctor(void* ptr);

void finishLoadedObjecthkxEnumItem_f(void* object)
{
    if (object != 0)
        hkStringPtr_ctor((uint8_t*)object + 8);
}
}   // namespace f4m_141ab89d0

// @f4 0x141ab89e0
// cleanupLoadedObjecthkxEnumItem   hkxsparselyanimatedenumreflection.cpp:75
namespace f4m_141ab89f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_dtor(void*);

void cleanupLoadedObjecthkxEnumItem_f(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m8);
}
}   // namespace f4m_141ab89f0

// @f4 0x141ab89f0
// finishLoadedObjecthkxEnum   hkxsparselyanimatedenumreflection.cpp:122
namespace f4m_141ab8a00 {
extern uint8_t DAT_142e073e8;

void finishLoadedObjecthkxEnum_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e073e8;
    }
}
}   // namespace f4m_141ab8a00

// @f4 0x141ab8a10
// cleanupLoadedObjecthkxEnum   hkxsparselyanimatedenumreflection.cpp:128
namespace f4m_141ab8a20 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkxEnum_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab8a20

// @f4 0x141ab8a20
// getVtablehkxEnum   hkxsparselyanimatedenumreflection.cpp:132
namespace f4m_141ab8a30 {
extern unsigned char DAT_142e073e8[];

void* getVtablehkxEnum_f()
{
    return DAT_142e073e8;
}
}   // namespace f4m_141ab8a30

// @f4 0x141ab8a30
// finishLoadedObjecthkxSparselyAnimatedEnum   hkxsparselyanimatedenumreflection.cpp:191
namespace f4m_141ab8a40 {
extern uint8_t DAT_142e07410;

void finishLoadedObjecthkxSparselyAnimatedEnum_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e07410;
    }
}
}   // namespace f4m_141ab8a40

// @f4 0x141ab8a50
// cleanupLoadedObjecthkxSparselyAnimatedEnum   hkxsparselyanimatedenumreflection.cpp:197
namespace f4m_141ab8a60 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkxSparselyAnimatedEnum_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab8a60

// @f4 0x141ab8a60
// getVtablehkxSparselyAnimatedEnum   hkxsparselyanimatedenumreflection.cpp:201
namespace f4m_141ab8a70 {
extern unsigned char DAT_142e07410[];

void* getVtablehkxSparselyAnimatedEnum_f()
{
    return DAT_142e07410;
}
}   // namespace f4m_141ab8a70

// @f4 0x141ab8a70
// hkArrayUtil::destruct<hkxEnum::Item>   hkarrayutil.inl:66
namespace f4m_141ab8a80 {
void hkStringPtr_dtor(void* entry);

struct Entry_141ab8a80 {
    char unk00[0x10];
};

struct Table_141ab8a80 {
    uint64_t unk00;
    Entry_141ab8a80 entries[1];
};

void hkArrayUtil_destruct(Table_141ab8a80* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        hkStringPtr_dtor(&table->entries[index]);
    }
}
}   // namespace f4m_141ab8a80

// @f4 0x141ab8ae0
// hkxEnum::Item::Item   hkxsparselyanimatedenum.h:49
namespace f4m_141ab8af0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor(void*);

void* hkxEnum_Item_ctor(Object* apArg1)
{
    hkStringPtr_ctor(&apArg1->m8);
    return apArg1;
}
}   // namespace f4m_141ab8af0

// @f4 0x141ab8b20
// hkArray<hkxEnum::Item,hkContainerHeapAllocator>::~hkArray<hkxEnum::Item,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141ab8b30 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
class hkStringPtr { public: ~hkStringPtr(); const char* m_stringAndFlag; };
template <typename T, typename Allocator>
class hkArray {
public:
    ~hkArray();
    void clear() {
        T* p = m_data;
        for (int i = m_size - 1; i >= 0; --i)
            p[i].~T();
        m_size = 0;
    }
    void releaseMemory() {
        if ((m_capacityAndFlags & 0x80000000) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkxEnum { public: struct Item { int m_value; hkStringPtr m_name; }; };
typedef hkxEnum::Item V4Info;

// src: PC_PDB_2019 0x141ab8b30
template <>
hkArray<V4Info, hkContainerHeapAllocator>::~hkArray() {
    clear();
    releaseMemory();
}
}   // namespace f4m_141ab8b30

// @f4 0x141ab8bc0
// hkRefPtr<hkxEnum>::~hkRefPtr<hkxEnum>   hkrefptr.inl:61
namespace f4m_141ab8bd0 {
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

struct hkRefPtr_141ab8bd0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141ab8bd0();
};

hkRefPtr_141ab8bd0::~hkRefPtr_141ab8bd0() {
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
}   // namespace f4m_141ab8bd0

// @f4 0x141ab8cd0
// hkxSparselyAnimatedEnum::~hkxSparselyAnimatedEnum
namespace f4m_141ab8ce0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};


void hkxSparselyAnimatedInt_dtor(void*);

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

void hkxSparselyAnimatedEnum_dtor(Object* apArg1)
{
    if (apArg1->m30 != 0)
    {
        HkRemoveReference(apArg1->m30);
    }
    apArg1->m30 = 0;
    hkxSparselyAnimatedInt_dtor(apArg1);
}
}   // namespace f4m_141ab8ce0

// @f4 0x141ab8d60
// hkxEnum::Item::operator delete   hkxsparselyanimatedenum.h:44
namespace f4m_141ab8d70 {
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

void hkxEnum_Item_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141ab8d70

// @f4 0x141ab8da0
// hkxEnum::operator delete   hkxsparselyanimatedenum.h:26
namespace f4m_141ab8db0 {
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

void hkxEnum_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ab8db0

// @f4 0x141ab8df0
// hkxSparselyAnimatedEnum::operator delete   hkxsparselyanimatedenum.h:68
namespace f4m_141ab8e00 {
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

void hkxSparselyAnimatedEnum_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ab8e00

// @f4 0x141ab8e40
// hkxEnum::Item::`scalar deleting destructor'
namespace f4m_141ab8e50 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
void hkStringPtr_dtor(void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkxEnum_Item_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    hkStringPtr_dtor(&apArg1->m8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (apArg1 != 0)
        {
            TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->vf2(apArg1, 0x10);
        }
    }
    return apArg1;
}
}   // namespace f4m_141ab8e50

// @f4 0x141ab8e90
// hkxEnum::`scalar deleting destructor'
namespace f4m_141ab8ea0 {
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

extern void hkxEnum_dtor(hkReferencedObject* self);

void* hkxEnum_scalar_deleting_destructor(hkReferencedObject* self, unsigned int flags)
{
    hkxEnum_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141ab8ea0

// @f4 0x141ab8ef0
// hkxSparselyAnimatedEnum::`scalar deleting destructor'
namespace f4m_141ab8f00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    uint8_t pad8[0x2];
    unsigned short ma;
    uint8_t padc[0x24];
    void* m30;
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c4a7c0[];
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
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

extern "C" void hkxSparselyAnimatedInt_dtor(Object* a);

Object* hkxSparselyAnimatedEnum_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m30 != 0)
    {
        HkRemoveReference(apArg1->m30);
    }
    apArg1->m30 = 0;
    hkxSparselyAnimatedInt_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        int value = 0x38;
        if (apArg1->ma != 0xffff)
        {
            value = apArg1->ma;
        }
        Object2* result = (Object2*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result->m58->vf2(apArg1, value);
    }
    return apArg1;
}
}   // namespace f4m_141ab8f00

// @f4 0x141ab8fa0
// hkArrayBase<hkxEnum::Item>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141ab8fb0 {
// src: PC_PDB_2019 0x141ab8fb0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void destroy();
};

namespace hkxEnum
{
	struct Item
	{
	public:
		char m_head[8];
		hkStringPtr m_name;
		};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141ab8fb0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkxEnum::Item>;
}   // namespace f4m_141ab8fb0

// @f4 0x141ab9030
// hkArrayBase<hkxEnum::Item>::clear   hkarray.inl:90
namespace f4m_141ab9040 {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141ab9040
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkxEnum { struct Item
{
    uint64_t unk00;
    hkStringPtr m_string08;
};
} 

template void hkArrayBase<hkxEnum::Item>::clear();
}   // namespace f4m_141ab9040

// @f4 0x141ab9090
// hkArray<hkxEnum::Item,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141ab90a0 {
// src: PC_PDB_2019 0x141ab90a0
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

namespace hkxEnum
{
	struct Item
	{
	public:
		char m_head[8];
		hkStringPtr m_member;

		~Item() {}
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141ab90a0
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

template hkArray<hkxEnum::Item, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141ab90a0

// @f4 0x142aea810
// `dynamic initializer for 'hkxEnumClass''   hkxsparselyanimatedenumreflection.cpp:112
namespace f4m_142aea820 {
extern unsigned char hkxEnumClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkxEnumClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkxEnumClass()
{
    hkClass_ctor(hkxEnumClass_f, "hkxEnum", hkReferencedObjectClass_f, 32, 0, 0, 0, 0, hkxEnumClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142aea820

// @f4 0x142aea880
// `dynamic initializer for 'hkxEnumItemClass''   hkxsparselyanimatedenumreflection.cpp:59
namespace f4m_142aea890 {
extern unsigned char hkxEnum_ItemClass_Members[];
extern unsigned char hkxEnumItemClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkxEnumItemClass()
{
    hkClass_ctor(hkxEnumItemClass_f, "hkxEnumItem", 0, 16, 0, 0, 0, 0, hkxEnum_ItemClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142aea890

// @f4 0x142aea8e0
// `dynamic initializer for 'hkxEnumTypeInfo''   hkxsparselyanimatedenumreflection.cpp:154
namespace f4m_142aea8f0 {
extern const char* hkxEnumTypeInfo_f;
extern const char* DAT_145b0cb18;
extern void* DAT_145b0cb20;
extern void* DAT_145b0cb28;
extern void* DAT_145b0cb30;
extern unsigned __int64 DAT_145b0cb38;
void* getVtablehkxEnum_f();
void finishLoadedObjecthkxEnum_f(void* apObject);
void cleanupLoadedObjecthkxEnum_f(void* apObject);

void init_hkxEnumTypeInfo()
{
	void* pType = getVtablehkxEnum_f();
	hkxEnumTypeInfo_f = "hkxEnum";
	DAT_145b0cb18 = "!hkxEnum";
	DAT_145b0cb20 = finishLoadedObjecthkxEnum_f;
	DAT_145b0cb28 = cleanupLoadedObjecthkxEnum_f;
	DAT_145b0cb30 = pType;
	DAT_145b0cb38 = 0x20;
}
}   // namespace f4m_142aea8f0

// @f4 0x142aea940
// `dynamic initializer for 'hkxSparselyAnimatedEnumClass''   hkxsparselyanimatedenumreflection.cpp:181
namespace f4m_142aea950 {
extern unsigned char hkxSparselyAnimatedEnumClass_Members[];
extern unsigned char hkxSparselyAnimatedIntClass[];
extern unsigned char hkxSparselyAnimatedEnumClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxSparselyAnimatedEnumClass()
{
    hkClass_ctor(hkxSparselyAnimatedEnumClass_f, "hkxSparselyAnimatedEnum", hkxSparselyAnimatedIntClass, 56, 0, 0, 0, 0, hkxSparselyAnimatedEnumClass_Members, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142aea950

// @f4 0x142aea9b0
// `dynamic initializer for 'hkxSparselyAnimatedEnumTypeInfo''   hkxsparselyanimatedenumreflection.cpp:223
namespace f4m_142aea9c0 {
extern const char* hkxSparselyAnimatedEnumTypeInfo_f;
extern const char* DAT_145b0cb98;
extern void* DAT_145b0cba0;
extern void* DAT_145b0cba8;
extern void* DAT_145b0cbb0;
extern unsigned __int64 DAT_145b0cbb8;
void* getVtablehkxSparselyAnimatedEnum_f();
void finishLoadedObjecthkxSparselyAnimatedEnum_f(void* apObject);
void cleanupLoadedObjecthkxSparselyAnimatedEnum_f(void* apObject);

void init_hkxSparselyAnimatedEnumTypeInfo()
{
	void* pType = getVtablehkxSparselyAnimatedEnum_f();
	hkxSparselyAnimatedEnumTypeInfo_f = "hkxSparselyAnimatedEnum";
	DAT_145b0cb98 = "!hkxSparselyAnimatedEnum";
	DAT_145b0cba0 = finishLoadedObjecthkxSparselyAnimatedEnum_f;
	DAT_145b0cba8 = cleanupLoadedObjecthkxSparselyAnimatedEnum_f;
	DAT_145b0cbb0 = pType;
	DAT_145b0cbb8 = 0x38;
}
}   // namespace f4m_142aea9c0
