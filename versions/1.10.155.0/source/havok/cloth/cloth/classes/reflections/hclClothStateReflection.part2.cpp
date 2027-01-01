#include "f4_common.h"
#include <stdint.h>
#include <limits.h>
#include <xmmintrin.h>

// @f4 0x141df97f0
// cleanupLoadedObjecthclClothStateBufferAccess   hclclothstatereflection.cpp:72
namespace f4m_141df9800 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclClothStateBufferAccess_f()
{
}
}   // namespace f4m_141df9800

// @f4 0x141df9800
// finishLoadedObjecthclClothStateTransformSetAccess   hclclothstatereflection.cpp:118
namespace f4m_141df9810 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthclClothStateTransformSetAccess_f()
{
}
}   // namespace f4m_141df9810

// @f4 0x141df9810
// cleanupLoadedObjecthclClothStateTransformSetAccess   hclclothstatereflection.cpp:124
namespace f4m_141df9820 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hclTransformSetUsage_dtor(void*);

void cleanupLoadedObjecthclClothStateTransformSetAccess_f(Object* apArg1)
{
    hclTransformSetUsage_dtor(&apArg1->m8);
}
}   // namespace f4m_141df9820

// @f4 0x141df9820
// finishLoadedObjecthclClothState   hclclothstatereflection.cpp:176
namespace f4m_141df9830 {
uint64_t hkStringPtr_ctor(uint64_t);

extern unsigned char DAT_142e871d8[];

void finishLoadedObjecthclClothState_f(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e871d8);
        hkStringPtr_ctor((arg1 + 16));
    }
}
}   // namespace f4m_141df9830

// @f4 0x141df9850
// cleanupLoadedObjecthclClothState   hclclothstatereflection.cpp:182
namespace f4m_141df9860 {
struct Object_141df9860
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthclClothState_f();
};

// Calls virtual function 0 with 0.
void Object_141df9860::cleanupLoadedObjecthclClothState_f()
{
    Call(0);
}
}   // namespace f4m_141df9860

// @f4 0x141df9860
// getVtablehclClothState   hclclothstatereflection.cpp:186
namespace f4m_141df9870 {
void hkStringPtr_ctor(void* object, int value);

class hclClothState
{
public:
    virtual void unknown000();
    uint8_t unknown008[0x08];
    uint8_t unknown010[0x50];
};

const void* getVtablehclClothState_f()
{
    hclClothState state;
    hkStringPtr_ctor(state.unknown010, 0);
    return *(const void**)&state;
}
}   // namespace f4m_141df9870

// @f4 0x141df98a0
// hkArrayUtil::destruct<hclClothState::TransformSetAccess>   hkarrayutil.inl:66
namespace f4m_141df98b0 {
// src: modding community (hkMemoryAllocator: blockFree in slot 4)
class hkMemoryAllocator_141df98b0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void BlockFree(void* block, int32_t bytes); // slot 4
};

extern hkMemoryAllocator_141df98b0 hkContainerHeapAllocator_s_alloc; // the heap allocator

// The heap allocator (through a reference, so calls stay virtual).
inline hkMemoryAllocator_141df98b0& GetHeapAllocator_141df98b0() { return hkContainerHeapAllocator_s_alloc; }

// src: reasoned (a 72-byte element)
struct Element_141df98b0
{
    uint8_t data[0x48];
};

void hclTransformSetUsage_TransformTracker_dtor(Element_141df98b0* element); // destroys an element

// src: modding community (hkArray: data, size, capacity and flags)
struct hkArray_141df98b0
{
    Element_141df98b0* data;             // 0x00
    int32_t            size;             // 0x08
    int32_t            capacityAndFlags; // 0x0C
    uint64_t           unk10[2];
};

// src: reasoned
struct Owner_141df98b0
{
    void hkArrayUtil_destruct(int32_t count);

    uint8_t           unk00[0x10];
    hkArray_141df98b0 arrays[1]; // 0x10
};

// Destroys the first count arrays, last first: their elements (last first), then their storage.
void Owner_141df98b0::hkArrayUtil_destruct(int32_t count)
{
    int32_t last = count - 1;
    int64_t i = last;
    if (last >= 0)
    {
        hkArray_141df98b0* a = &arrays[i];
        do
        {
            Element_141df98b0* data = a->data;
            for (int32_t j = a->size - 1; j >= 0; --j)
            {
                hclTransformSetUsage_TransformTracker_dtor(&data[j]);
            }
            a->size = 0;
            if (a->capacityAndFlags >= 0)
            {
                GetHeapAllocator_141df98b0().BlockFree(a->data, (a->capacityAndFlags & 0x3FFFFFFF) * sizeof(Element_141df98b0));
            }
            a->data = NULL;
            a->capacityAndFlags = 0x80000000;
            --a;
        } while (--i >= 0);
    }
}
}   // namespace f4m_141df98b0

// @f4 0x141df9a70
// hkArray<hclClothState::TransformSetAccess,hkContainerHeapAllocator>::~hkArray<hclClothState::TransformSetAccess,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df9a80 {
// The heap allocator of Havok containers.
struct ContainerAllocator_141df9a80
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void Free(void* block, int32_t size); // slot 4
};

extern ContainerAllocator_141df9a80 hkContainerHeapAllocator_s_alloc;

inline ContainerAllocator_141df9a80& GetAllocator_141df9a80()
{
    return hkContainerHeapAllocator_s_alloc;
}

// A 0x48-byte item with a destructor.
struct Item_141df9a80
{
    ~Item_141df9a80() { hclTransformSetUsage_TransformTracker_dtor(); }
    void hclTransformSetUsage_TransformTracker_dtor(); // destructor

    uint8_t unk00[0x48];
};

// A Havok-style array: capacityAndFlags is negative when the storage is not owned.
template <class T>
struct Array_141df9a80
{
    void ClearAndDeallocate()
    {
        T* items = data;
        for (int32_t i = size - 1; i >= 0; --i)
        {
            items[i].~T();
        }
        size = 0;
        if (capacityAndFlags >= 0)
        {
            GetAllocator_141df9a80().Free(data, (capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
        }
        data = NULL;
        capacityAndFlags = 0x80000000;
    }

    T*      data;             // 0x00
    int32_t size;             // 0x08
    int32_t capacityAndFlags; // 0x0C
};

struct Entry_141df9a80
{
    ~Entry_141df9a80() { items.ClearAndDeallocate(); }

    uint64_t                        unk00;
    uint64_t                        unk08;
    Array_141df9a80<Item_141df9a80> items; // 0x10
};

struct Table_141df9a80
{
    void hkArray_dtor_2();

    Array_141df9a80<Entry_141df9a80> entries; // 0x00
};

// Destroys every entry and frees the storage.
void Table_141df9a80::hkArray_dtor_2()
{
    Entry_141df9a80* items = entries.data;
    for (int32_t i = entries.size - 1; i >= 0; --i)
    {
        items[i].~Entry_141df9a80();
    }
    entries.size = 0;
    if (entries.capacityAndFlags >= 0)
    {
        GetAllocator_141df9a80().Free(entries.data, (entries.capacityAndFlags & 0x3FFFFFFF) * sizeof(Entry_141df9a80));
    }
    entries.data = NULL;
    entries.capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df9a80

// @f4 0x141df9ba0
// hclClothState::~hclClothState   hclclothstate.inl:15
namespace f4m_141df9bb0 {
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap hkContainerHeapAllocator_s_alloc;extern void* DAT_142e871d8[];extern void* DAT_142c4a7c0[];
struct Element72{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void hclTransformSetUsage_TransformTracker_dtor();~Element72(){hclTransformSetUsage_TransformTracker_dtor();}};
template<class T>struct Array{T* data;int count,capacity;void Clear(){T* start=data;for(int i=count-1;i>=0;--i)start[i].~T();count=0;if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000u;}};
struct Element32{void* p0;void* p8;Array<Element72> nested;~Element32(){nested.Clear();}};
struct Element16{void* p0;void* p8;};struct Part{void* p;void hkStringPtr_dtor();};struct Object{void* vtable;void* p8;Part part;Array<int> a;Array<Element16> b;Array<Element32> c;Array<int> d;void hclClothState_dtor();};
void Object::hclClothState_dtor(){vtable=DAT_142e871d8;d.Clear();Element32* start=c.data;for(int i=c.count-1;i>=0;--i)start[i].~Element32();c.count=0;if(c.capacity>=0)hkContainerHeapAllocator_s_alloc.Free(c.data,(c.capacity&0x3fffffff)*sizeof(Element32));c.data=0;c.capacity=0x80000000u;b.Clear();a.Clear();part.hkStringPtr_dtor();vtable=DAT_142c4a7c0;}
}   // namespace f4m_141df9bb0

// @f4 0x141df9e20
// hclClothState::TransformSetAccess::`scalar deleting destructor'
namespace f4m_141df9e30 {
// Deleting destructor of a 32-byte Havok object: destroys its member at +8 and, when asked to, returns the block
// to the thread's Havok heap.  The class name is a stand-in (the real one is unknown).

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void blockFree(void* a_memory, int32_t a_numBytes);
};

struct hkMemoryRouter
{
	uint64_t unk00;              // 00
	uint64_t unk08;              // 08
	uint64_t unk10;              // 10
	uint64_t unk18;              // 18
	uint64_t unk20;              // 20
	uint64_t unk28;              // 28
	uint64_t unk30;              // 30
	uint64_t unk38;              // 38
	uint64_t unk40;              // 40
	uint64_t unk48;              // 48
	uint64_t unk50;              // 50
	hkMemoryAllocator* heap;     // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router

struct HavokMember
{
	~HavokMember() { hclTransformSetUsage_dtor(); }

	void hclTransformSetUsage_dtor() throw();

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
};

class __declspec(novtable) HavokObjectBase
{
public:
	virtual ~HavokObjectBase() {}

	HavokMember member;  // 08
};

// A template only so that instantiating its constructor emits the vtable and the deleting destructor here.
template <int SIZE>
class HavokObject : public HavokObjectBase
{
public:
	HavokObject() {}

	static void operator delete(void* a_memory, size_t a_size)
	{
		if (a_memory)
			static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->blockFree(a_memory, (int32_t)a_size);
	}
};

template HavokObject<0x20>::HavokObject();
}   // namespace f4m_141df9e30

// @f4 0x141df9f30
// hkArrayBase<hclClothState::TransformSetAccess>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df9f40 {
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap hkContainerHeapAllocator_s_alloc;extern void* DAT_142e871d8[];extern void* DAT_142c4a7c0[];
struct Element72{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void hclTransformSetUsage_TransformTracker_dtor();~Element72(){hclTransformSetUsage_TransformTracker_dtor();}};
template<class T>struct Array{T* data;int count,capacity;void Clear(){T* start=data;for(int i=count-1;i>=0;--i)start[i].~T();count=0;if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000u;}};
struct Element32{void* p0;void* p8;Array<Element72> nested;~Element32(){nested.Clear();}};
struct Object{Element32* data;int count,capacity;void hkArrayBase_clearAndDeallocate_2(Heap*);};
void Object::hkArrayBase_clearAndDeallocate_2(Heap*heap){Element32*start=data;for(int i=count-1;i>=0;--i)start[i].~Element32();count=0;if(capacity>=0)heap->Free(data,(capacity&0x3fffffff)*sizeof(Element32));data=0;capacity=0x80000000u;}
}   // namespace f4m_141df9f40

// @f4 0x141dfa050
// hkArrayBase<hclClothState::TransformSetAccess>::clear   hkarray.inl:90
namespace f4m_141dfa060 {
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap hkContainerHeapAllocator_s_alloc;extern void* DAT_142e871d8[];extern void* DAT_142c4a7c0[];
struct Element72{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void hclTransformSetUsage_TransformTracker_dtor();~Element72(){hclTransformSetUsage_TransformTracker_dtor();}};
template<class T>struct Array{T* data;int count,capacity;void Clear(){T* start=data;for(int i=count-1;i>=0;--i)start[i].~T();count=0;if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000u;}};
struct Element32{void* p0;void* p8;Array<Element72> nested;~Element32(){nested.Clear();}};
struct Object{Element32* data;int count,capacity;void hkArrayBase_clear();};
void Object::hkArrayBase_clear(){Element32*start=data;for(int i=count-1;i>=0;--i)start[i].~Element32();count=0;}
}   // namespace f4m_141dfa060

// @f4 0x141dfa190
// hkArray<hclClothState::TransformSetAccess,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dfa1a0 {
// The heap allocator of Havok containers.
struct ContainerAllocator_141dfa1a0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void Free(void* block, int32_t size); // slot 4
};

extern ContainerAllocator_141dfa1a0 hkContainerHeapAllocator_s_alloc;

inline ContainerAllocator_141dfa1a0& GetAllocator_141dfa1a0()
{
    return hkContainerHeapAllocator_s_alloc;
}

// A 0x48-byte item with a destructor.
struct Item_141dfa1a0
{
    ~Item_141dfa1a0() { hclTransformSetUsage_TransformTracker_dtor(); }
    void hclTransformSetUsage_TransformTracker_dtor(); // destructor

    uint8_t unk00[0x48];
};

// A Havok-style array: capacityAndFlags is negative when the storage is not owned.
template <class T>
struct Array_141dfa1a0
{
    void ClearAndDeallocate()
    {
        T* items = data;
        for (int32_t i = size - 1; i >= 0; --i)
        {
            items[i].~T();
        }
        size = 0;
        if (capacityAndFlags >= 0)
        {
            GetAllocator_141dfa1a0().Free(data, (capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
        }
        data = NULL;
        capacityAndFlags = 0x80000000;
    }

    T*      data;             // 0x00
    int32_t size;             // 0x08
    int32_t capacityAndFlags; // 0x0C
};

struct Entry_141dfa1a0
{
    ~Entry_141dfa1a0() { items.ClearAndDeallocate(); }

    uint64_t                        unk00;
    uint64_t                        unk08;
    Array_141dfa1a0<Item_141dfa1a0> items; // 0x10
};

struct Table_141dfa1a0
{
    void hkArray_clearAndDeallocate_2();

    Array_141dfa1a0<Entry_141dfa1a0> entries; // 0x00
};

// Destroys every entry and frees the storage.
void Table_141dfa1a0::hkArray_clearAndDeallocate_2()
{
    Entry_141dfa1a0* items = entries.data;
    for (int32_t i = entries.size - 1; i >= 0; --i)
    {
        items[i].~Entry_141dfa1a0();
    }
    entries.size = 0;
    if (entries.capacityAndFlags >= 0)
    {
        GetAllocator_141dfa1a0().Free(entries.data, (entries.capacityAndFlags & 0x3FFFFFFF) * sizeof(Entry_141dfa1a0));
    }
    entries.data = NULL;
    entries.capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfa1a0

// @f4 0x142b0bdb0
// `dynamic initializer for 'hclClothStateBufferAccessClass''   hclclothstatereflection.cpp:62
namespace f4m_142b0bdc0 {
extern unsigned char hclClothState_BufferAccessClass_Members[];
extern unsigned char hclClothStateBufferAccessClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclClothStateBufferAccessClass()
{
    hkClass_ctor(hclClothStateBufferAccessClass_f, "hclClothStateBufferAccess", 0, 16, 0, 0, 0, 0, hclClothState_BufferAccessClass_Members, 3, 0, 0, 0, 2);
}
}   // namespace f4m_142b0bdc0

// @f4 0x142b0be20
// `dynamic initializer for 'hclClothStateClass''   hclclothstatereflection.cpp:166
namespace f4m_142b0be30 {
extern unsigned char hclClothStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hclClothStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclClothStateClass()
{
    hkClass_ctor(hclClothStateClass_f, "hclClothState", hkReferencedObjectClass_f, 88, 0, 0, 0, 0, hclClothStateClass_Members, 5, 0, 0, 0, 1);
}
}   // namespace f4m_142b0be30

// @f4 0x142b0be90
// `dynamic initializer for 'hclClothStateTransformSetAccessClass''   hclclothstatereflection.cpp:108
namespace f4m_142b0bea0 {
extern unsigned char hclClothState_TransformSetAccessClass_Members[];
extern unsigned char hclClothStateTransformSetAccessClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclClothStateTransformSetAccessClass()
{
    hkClass_ctor(hclClothStateTransformSetAccessClass_f, "hclClothStateTransformSetAccess", 0, 32, 0, 0, 0, 0, hclClothState_TransformSetAccessClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0bea0

// @f4 0x142b0bef0
// `dynamic initializer for 'hclClothStateTypeInfo''   hclclothstatereflection.cpp:208
namespace f4m_142b0bf00 {
extern const void* hclClothStateTypeInfo_f;
extern const void* DAT_146571728;
extern void (*DAT_146571730)();
extern void (*DAT_146571738)();
extern void* DAT_146571740;
extern unsigned __int64 DAT_146571748;
extern char DAT_142de0030[];
extern char DAT_142e87260[];
void* getVtablehclClothState_f();
void finishLoadedObjecthclClothState_f();
void cleanupLoadedObjecthclClothState_f();

void init_hclClothStateTypeInfo()
{
	void* pResult = getVtablehclClothState_f();
	hclClothStateTypeInfo_f = DAT_142de0030;
	DAT_146571728 = DAT_142e87260;
	DAT_146571730 = finishLoadedObjecthclClothState_f;
	DAT_146571738 = cleanupLoadedObjecthclClothState_f;
	DAT_146571740 = pResult;
	DAT_146571748 = 0x58;
}
}   // namespace f4m_142b0bf00
