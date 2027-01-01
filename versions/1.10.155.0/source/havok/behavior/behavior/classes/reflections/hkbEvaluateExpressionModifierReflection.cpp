#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141de1d50
// finishLoadedObjecthkbEvaluateExpressionModifierInternalExpressionData   hkbevaluateexpressionmodifierreflection.cpp:71
namespace f4m_141de1d60 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbEvaluateExpressionModifierInternalExpressionData_f() {
}
}   // namespace f4m_141de1d60

// @f4 0x141de1d60
// cleanupLoadedObjecthkbEvaluateExpressionModifierInternalExpressionData   hkbevaluateexpressionmodifierreflection.cpp:77
namespace f4m_141de1d70 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbEvaluateExpressionModifierInternalExpressionData_f() {
}
}   // namespace f4m_141de1d70

// @f4 0x141de1d90
// cleanupLoadedObjecthkbEvaluateExpressionModifier   hkbevaluateexpressionmodifierreflection.cpp:146
namespace f4m_141de1da0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbEvaluateExpressionModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1da0

// @f4 0x141de1da0
// getVtablehkbEvaluateExpressionModifier   hkbevaluateexpressionmodifierreflection.cpp:150
namespace f4m_141de1db0 {
// src: REASONED 0x141de1db0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbEvaluateExpressionModifier
{
public:
    hkbEvaluateExpressionModifier(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[120];
};

void* getDefaulthkbEvaluateExpressionModifierName()
{
    hkbEvaluateExpressionModifier data(hkFinishLoadedObjectFlag(false));
    return data.m_name;
}
}   // namespace f4m_141de1db0

// @f4 0x141de1df0
// cleanupLoadedObjecthkbExpressionData   hkbevaluateexpressionmodifierreflection.cpp:289
namespace f4m_141de1e00 {
void hkStringPtr_dtor();

void cleanupLoadedObjecthkbExpressionData_f(void)
{
    hkStringPtr_dtor();
    return;
}
}   // namespace f4m_141de1e00

// @f4 0x141de1e00
// finishLoadedObjecthkbExpressionDataArray   hkbevaluateexpressionmodifierreflection.cpp:347
namespace f4m_141de1e10 {
extern uint8_t DAT_142e4f9e0;

void finishLoadedObjecthkbExpressionDataArray_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4f9e0;
    }
}
}   // namespace f4m_141de1e10

// @f4 0x141de1e20
// cleanupLoadedObjecthkbExpressionDataArray   hkbevaluateexpressionmodifierreflection.cpp:353
namespace f4m_141de1e30 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbExpressionDataArray_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1e30

// @f4 0x141de1e30
// getVtablehkbExpressionDataArray   hkbevaluateexpressionmodifierreflection.cpp:357
namespace f4m_141de1e40 {
extern unsigned char DAT_142e4f9e0[];

void* getVtablehkbExpressionDataArray_f()
{
    return DAT_142e4f9e0;
}
}   // namespace f4m_141de1e40

// @f4 0x141de1e40
// hkArrayUtil::destruct<hkbExpressionData>   hkarrayutil.inl:66
namespace f4m_141de1e50 {
void hkStringPtr_dtor(void* entry);

struct Entry_141de1e50 {
    char unk00[0x18];
};

struct Table_141de1e50 {
    Entry_141de1e50 entries[1];
};

void hkArrayUtil_destruct(Table_141de1e50* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        hkStringPtr_dtor(&table->entries[index]);
    }
}
}   // namespace f4m_141de1e50

// @f4 0x141de1ec0
// hkbExpressionData::hkbExpressionData   hkbevaluateexpressionmodifier.h:71
namespace f4m_141de1ed0 {
void hkStringPtr_ctor(void*);

void* hkbExpressionData_ctor(void* apArg1)
{
    hkStringPtr_ctor(apArg1);
    return apArg1;
}
}   // namespace f4m_141de1ed0

// @f4 0x141de1ef0
// hkArray<hkbExpressionData,hkContainerHeapAllocator>::~hkArray<hkbExpressionData,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141de1f00 {
// src: PC_PDB_2019 0x141de1f00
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

struct hkbExpressionData
{
public:
	hkStringPtr m_member;
	char m_tail[16];

	~hkbExpressionData() {}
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

// src: PC_PDB_2019 0x141de1f00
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

template hkArray<hkbExpressionData, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141de1f00

// @f4 0x141de1f90
// hkbExpressionDataArray::~hkbExpressionDataArray
namespace f4m_141de1fa0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        return *allocator;
    }
};

class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

template <class T, class Allocator>
class hkArray
{
public:
    void clearAndDeallocate()
    {
        for (int i = m_size - 1; i >= 0; --i)
        {
            m_data[i].~T();
        }
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkbExpressionData
{
    hkStringPtr m_expression;
    int m_assignmentVariableIndex;
    int m_assignmentEventIndex;
    int8_t m_eventMode;
    bool m_raisedEvent;
    bool m_wasTrueInPreviousFrame;
};

// hkBaseObject vtable.
extern const void* DAT_142c4a7c0[];

// hkbExpressionDataArray: hkReferencedObject header, then the expression array.
struct hkbExpressionDataArray
{
    const void* const* vtable;
    uint32_t m_memSizeAndRefCount;
    hkArray<hkbExpressionData, hkContainerHeapAllocator> m_expressionsData;

    void hkbExpressionDataArray_dtor();
};

// The destructor body: tear down the array, then fall back to the base vtable.
void hkbExpressionDataArray::hkbExpressionDataArray_dtor()
{
    hkbExpressionData* data = m_expressionsData.m_data;
    for (int i = m_expressionsData.m_size - 1; i >= 0; --i)
    {
        data[i].~hkbExpressionData();
    }
    m_expressionsData.m_size = 0;
    if (m_expressionsData.m_capacityAndFlags >= 0)
    {
        hkContainerHeapAllocator::get().bufFree(m_expressionsData.m_data,
                                                (m_expressionsData.m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hkbExpressionData)));
    }
    m_expressionsData.m_data = 0;
    m_expressionsData.m_capacityAndFlags = 0x80000000;
    const void* const** slot = &vtable;
    *slot = DAT_142c4a7c0;
}
}   // namespace f4m_141de1fa0

// @f4 0x141de2060
// hkbExpressionData::operator delete   hkbevaluateexpressionmodifier.h:27
namespace f4m_141de2070 {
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

void hkbExpressionData_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141de2070

// @f4 0x141de20a0
// hkbExpressionDataArray::operator delete   hkbevaluateexpressionmodifier.h:80
namespace f4m_141de20b0 {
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

void hkbExpressionDataArray_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de20b0

// @f4 0x141de20f0
// hkbExpressionData::`scalar deleting destructor'
namespace f4m_141de2100 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkStringPtr_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141de2100(void* self, uint32_t flags) {
    hkStringPtr_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de2100

// @f4 0x141de2140
// hkbExpressionDataArray::`scalar deleting destructor'
namespace f4m_141de2150 {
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

extern void hkbExpressionDataArray_dtor(hkReferencedObject* self);

void* hkbExpressionDataArray_scalar_deleting_destructor(hkReferencedObject* self, unsigned int flags)
{
    hkbExpressionDataArray_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141de2150

// @f4 0x141de21a0
// hkArrayBase<hkbExpressionData>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141de21b0 {
// src: PC_PDB_2019 0x141de21b0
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

class hkbExpressionData
{
public:
	hkStringPtr m_name;
	char m_pad[16];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141de21b0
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

template class hkArrayBase<hkbExpressionData>;
}   // namespace f4m_141de21b0

// @f4 0x141de2230
// hkArrayBase<hkbExpressionData>::clear   hkarray.inl:90
namespace f4m_141de2240 {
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
    // src: PC_PDB_2019 0x141de2240
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkbExpressionData
{
    hkStringPtr m_name;
    uint64_t unk08;
    uint64_t unk10;
};


template void hkArrayBase<hkbExpressionData>::clear();
}   // namespace f4m_141de2240

// @f4 0x141de2280
// hkArray<hkbExpressionData,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141de2290 {
// src: PC_PDB_2019 0x141de2290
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

class Elem_141de2290
{
public:
	hkStringPtr m_member;
	char m_tail[16];

	~Elem_141de2290() {}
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

// src: PC_PDB_2019 0x141de2290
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

template hkArray<Elem_141de2290, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141de2290

// @f4 0x142afb680
// `dynamic initializer for 'hkbEvaluateExpressionModifierClass''   hkbevaluateexpressionmodifierreflection.cpp:130
namespace f4m_142afb690 {
extern unsigned char hkbEvaluateExpressionModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbEvaluateExpressionModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbEvaluateExpressionModifierClass()
{
    hkClass_ctor(hkbEvaluateExpressionModifierClass_f, "hkbEvaluateExpressionModifier", hkbModifierClass, 120, 0, 0, 0, 0, hkbEvaluateExpressionModifier_Members, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142afb690

// @f4 0x142afb6f0
// `dynamic initializer for 'hkbEvaluateExpressionModifierInternalExpressionDataClass''   hkbevaluateexpressionmodifierreflection.cpp:61
namespace f4m_142afb700 {
extern unsigned char hkbEvaluateExpressionModifier_InternalExpressionDataClass_Members[];
extern unsigned char hkbEvaluateExpressionModifierInternalExpressionDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEvaluateExpressionModifierInternalExpressionDataClass()
{
    hkClass_ctor(hkbEvaluateExpressionModifierInternalExpressionDataClass_f, "hkbEvaluateExpressionModifierInternalExpressionData", 0, 2, 0, 0, 0, 0, hkbEvaluateExpressionModifier_InternalExpressionDataClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142afb700

// @f4 0x142afb750
// `dynamic initializer for 'hkbEvaluateExpressionModifierTypeInfo''   hkbevaluateexpressionmodifierreflection.cpp:172
namespace f4m_142afb760 {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finish)(void* object, int finishing);
    void (*cleanup)(void* object);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo hkbEvaluateExpressionModifierTypeInfo_f;
void finishLoadedObjecthkbEvaluateExpressionModifier(void* object, int finishing);
void cleanupLoadedObjecthkbEvaluateExpressionModifier_f(void* object);
const void* getVtablehkbEvaluateExpressionModifier_f();

void init_hkbEvaluateExpressionModifierTypeInfo()
{
    const void* modifierVtable = getVtablehkbEvaluateExpressionModifier_f();
    hkbEvaluateExpressionModifierTypeInfo_f.name = "hkbEvaluateExpressionModifier";
    hkbEvaluateExpressionModifierTypeInfo_f.scopedName = "!hkbEvaluateExpressionModifier";
    hkbEvaluateExpressionModifierTypeInfo_f.finish = finishLoadedObjecthkbEvaluateExpressionModifier;
    hkbEvaluateExpressionModifierTypeInfo_f.cleanup = cleanupLoadedObjecthkbEvaluateExpressionModifier_f;
    hkbEvaluateExpressionModifierTypeInfo_f.vtable = modifierVtable;
    hkbEvaluateExpressionModifierTypeInfo_f.objectSize = 0x78;
}
}   // namespace f4m_142afb760

// @f4 0x142afb7b0
// `dynamic initializer for 'hkbExpressionDataArrayClass''   hkbevaluateexpressionmodifierreflection.cpp:337
namespace f4m_142afb7c0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkbExpressionDataArrayClass_f;
extern const hkClass hkReferencedObjectClass_f;
extern const hkClassMember hkbExpressionDataArrayClass_Members;

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent,
    int objectSize, const hkClassInterface* interfaces, int interfaceCount,
    const hkClassEnum* enums, int enumCount, const hkClassMember* members,
    int memberCount, const void* defaults, const hkCustomAttributes* attributes,
    uint32_t flags, int version);

void init_hkbExpressionDataArrayClass()
{
    hkClass_ctor(&hkbExpressionDataArrayClass_f, "hkbExpressionDataArray",
        &hkReferencedObjectClass_f, 0x20, 0, 0, 0, 0, &hkbExpressionDataArrayClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afb7c0

// @f4 0x142afb820
// `dynamic initializer for 'hkbExpressionDataArrayTypeInfo''   hkbevaluateexpressionmodifierreflection.cpp:379
namespace f4m_142afb830 {
extern const char* hkbExpressionDataArrayTypeInfo_f;
extern const char* DAT_146566cc8;
extern void* DAT_146566cd0;
extern void* DAT_146566cd8;
extern void* DAT_146566ce0;
extern unsigned __int64 DAT_146566ce8;
void* getVtablehkbExpressionDataArray_f();
void finishLoadedObjecthkbExpressionDataArray_f(void* apObject);
void cleanupLoadedObjecthkbExpressionDataArray_f(void* apObject);

void init_hkbExpressionDataArrayTypeInfo()
{
	void* pType = getVtablehkbExpressionDataArray_f();
	hkbExpressionDataArrayTypeInfo_f = "hkbExpressionDataArray";
	DAT_146566cc8 = "!hkbExpressionDataArray";
	DAT_146566cd0 = finishLoadedObjecthkbExpressionDataArray_f;
	DAT_146566cd8 = cleanupLoadedObjecthkbExpressionDataArray_f;
	DAT_146566ce0 = pType;
	DAT_146566ce8 = 0x20;
}
}   // namespace f4m_142afb830

// @f4 0x142afb880
// `dynamic initializer for 'hkbExpressionDataClass''   hkbevaluateexpressionmodifierreflection.cpp:273
namespace f4m_142afb890 {
extern const char hkbExpressionDataEnums[];
extern unsigned char hkbExpressionData_Default[];
extern unsigned char hkbExpressionDataClass_Members_f[];
extern unsigned char hkbExpressionDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, const char*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbExpressionDataClass()
{
    hkClass_ctor(hkbExpressionDataClass_f, "hkbExpressionData", 0, 24, 0, 0, hkbExpressionDataEnums, 1, hkbExpressionDataClass_Members_f, 6, hkbExpressionData_Default, 0, 0, 0);
}
}   // namespace f4m_142afb890

// @f4 0x142afb8f0
// `dynamic initializer for 'hkbExpressionDataClass_Members''   hkbevaluateexpressionmodifierreflection.cpp:234
namespace f4m_142afb900 {
extern uint64_t hkbExpressionDataExpressionEventModeEnum;
extern uint64_t DAT_1438572e8;

void init_hkbExpressionDataClass_Members()
{
    DAT_1438572e8 = hkbExpressionDataExpressionEventModeEnum;
}
}   // namespace f4m_142afb900
