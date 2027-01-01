#include "f4_common.h"


// @f4 0x141e04540
// cleanupLoadedObjecthclUpdateSomeVertexFramesOperatorTriangle   hclupdatesomevertexframesoperatorreflection.cpp:67
namespace f4m_141e04550 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclUpdateSomeVertexFramesOperatorTriangle_f()
{
}
}   // namespace f4m_141e04550

// @f4 0x141e04590
// cleanupLoadedObjecthclUpdateSomeVertexFramesOperator   hclupdatesomevertexframesoperatorreflection.cpp:134
namespace f4m_141e045a0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclUpdateSomeVertexFramesOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e045a0

// @f4 0x141e04600
// hclUpdateSomeVertexFramesOperator::hclUpdateSomeVertexFramesOperator   hclupdatesomevertexframesoperator.h:153
namespace f4m_141e04610 {
// The default constructor of hclUpdateSomeVertexFramesOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (13).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e04610 {
    NameString_141e04610() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141e04610   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclUpdateSomeVertexFramesOperator : public hclOperator {
public:
    hclUpdateSomeVertexFramesOperator();
    virtual ~hclUpdateSomeVertexFramesOperator();
};

hclUpdateSomeVertexFramesOperator::hclUpdateSomeVertexFramesOperator()
{
    type = 13;
}
}   // namespace f4m_141e04610

// @f4 0x141e04640
// hkArray<hclUpdateSomeVertexFramesOperator::Triangle,hkContainerHeapAllocator>::~hkArray<hclUpdateSomeVertexFramesOperator::Triangle,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e04650 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 6);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141e04650

// @f4 0x141e046b0
// hclUpdateSomeVertexFramesOperator::~hclUpdateSomeVertexFramesOperator   hclupdatesomevertexframesoperator.h:36
namespace f4m_141e046c0 {
// src: RTTI hclUpdateSomeVertexFramesOperator -> hclOperator -> hkBaseObject; FNV owned-array teardown reference.
extern const unsigned char DAT_142e8f6c8[];
extern const unsigned char DAT_142e858f8[];
extern const unsigned char DAT_142c4a7c0[];
struct Allocator{virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void Free(void*,unsigned);};extern Allocator hkContainerHeapAllocator_s_alloc;
struct Triple{unsigned short a,b,c;};template<class T>struct Array{T* data;int count;unsigned capacity;void Clear(Allocator& allocator){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)allocator.Free(data,(cap&0x3fffffffu)*sizeof(T));data=0;capacity=0x80000000u;}};
struct Member{void* value;void hkStringPtr_dtor();};struct OperatorView{const void* vptr;void* field8;Member member;void* field18;Array<Triple> array20;Array<unsigned short> array30,array40,array50;Array<unsigned char> array60;Array<unsigned short> array70;Array<unsigned> array80,array90,arraya0;void hclUpdateSomeVertexFramesOperator_dtor();};
void OperatorView::hclUpdateSomeVertexFramesOperator_dtor(){vptr=DAT_142e8f6c8;arraya0.Clear(hkContainerHeapAllocator_s_alloc);array90.Clear(hkContainerHeapAllocator_s_alloc);array80.Clear(hkContainerHeapAllocator_s_alloc);array70.Clear(hkContainerHeapAllocator_s_alloc);array60.Clear(hkContainerHeapAllocator_s_alloc);array50.Clear(hkContainerHeapAllocator_s_alloc);array40.Clear(hkContainerHeapAllocator_s_alloc);array30.Clear(hkContainerHeapAllocator_s_alloc);array20.Clear(hkContainerHeapAllocator_s_alloc);vptr=DAT_142e858f8;member.hkStringPtr_dtor();vptr=DAT_142c4a7c0;}
}   // namespace f4m_141e046c0

// @f4 0x141e04920
// hclUpdateSomeVertexFramesOperator::operator delete   hclupdatesomevertexframesoperator.h:29
namespace f4m_141e04930 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclUpdateSomeVertexFramesOperator_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e04930

// @f4 0x141e04970
// hclUpdateSomeVertexFramesOperator::`scalar deleting destructor'
namespace f4m_141e04980 {
// Deleting destructor (slot 0) of hclUpdateSomeVertexFramesOperator: runs the destructor, then returns the object to
// the thread's Havok heap, using its stored allocation size unless that is 0xFFFF (then sizeof, 0xC0).  The derived
// class is a stand-in so that the deleting destructor is emitted here.  src: RTTI (owner class)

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

class __declspec(novtable) hclUpdateSomeVertexFramesOperator  // src: RTTI
{
public:
	// The class destructor, by placeholder.
	virtual ~hclUpdateSomeVertexFramesOperator() { hclUpdateSomeVertexFramesOperator_dtor(); }

	void hclUpdateSomeVertexFramesOperator_dtor() throw();

	uint16_t unk08;           // 08
	uint16_t memSizeAndFlags; // 0A
	uint32_t unk0C;           // 0C
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	uint64_t unk90;  // 90
	uint64_t unk98;  // 98
	uint64_t unkA0;  // A0
	uint64_t unkA8;  // A8
	uint64_t unkB0;  // B0
	uint64_t unkB8;  // B8
};

template <int SIZE>
class hclOperatorInstance : public hclUpdateSomeVertexFramesOperator
{
public:
	hclOperatorInstance() {}

	static void operator delete(void* a_memory, size_t a_size)
	{
		uint16_t stored = static_cast<hclUpdateSomeVertexFramesOperator*>(a_memory)->memSizeAndFlags;
		int32_t size = stored == 0xFFFF ? (int32_t)a_size : stored;
		static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->blockFree(a_memory, size);
	}
};

// Instantiating the constructor emits the vtable and with it the deleting destructor.
template hclOperatorInstance<0xC0>::hclOperatorInstance();
}   // namespace f4m_141e04980

// @f4 0x141e049d0
// hkArrayBase<hclUpdateSomeVertexFramesOperator::Triangle>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e049e0 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// src: RTTI (class key)
class hclUpdateSomeVertexFramesOperator {
public:
    // class key unknown (no RTTI)
    struct Triangle {
        uint8_t data[0x6];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hclUpdateSomeVertexFramesOperator::Triangle>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclUpdateSomeVertexFramesOperator::Triangle)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141e049e0

// @f4 0x141e04a30
// hkArray<hclUpdateSomeVertexFramesOperator::Triangle,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e04a40 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 6);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141e04a40

// @f4 0x142b0fd70
// `dynamic initializer for 'hclUpdateSomeVertexFramesOperatorClass''   hclupdatesomevertexframesoperatorreflection.cpp:118
namespace f4m_142b0fd80 {
extern unsigned char hclUpdateSomeVertexFramesOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclUpdateSomeVertexFramesOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclUpdateSomeVertexFramesOperatorClass()
{
    hkClass_ctor(hclUpdateSomeVertexFramesOperatorClass_f, "hclUpdateSomeVertexFramesOperator", hclOperatorClass, 192, 0, 0, 0, 0, hclUpdateSomeVertexFramesOperatorClass_Members, 14, 0, 0, 0, 3);
}
}   // namespace f4m_142b0fd80

// @f4 0x142b0fde0
// `dynamic initializer for 'hclUpdateSomeVertexFramesOperatorTriangleClass''   hclupdatesomevertexframesoperatorreflection.cpp:57
namespace f4m_142b0fdf0 {
extern unsigned char hclUpdateSomeVertexFramesOperator_TriangleClass_Members[];
extern unsigned char hclUpdateSomeVertexFramesOperatorTriangleClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclUpdateSomeVertexFramesOperatorTriangleClass()
{
    hkClass_ctor(hclUpdateSomeVertexFramesOperatorTriangleClass_f, "hclUpdateSomeVertexFramesOperatorTriangle", 0, 6, 0, 0, 0, 0, hclUpdateSomeVertexFramesOperator_TriangleClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0fdf0

// @f4 0x142b0fe40
// `dynamic initializer for 'hclUpdateSomeVertexFramesOperatorTypeInfo''   hclupdatesomevertexframesoperatorreflection.cpp:160
namespace f4m_142b0fe50 {
extern const void* hclUpdateSomeVertexFramesOperatorTypeInfo_f;
extern const void* DAT_146574128;
extern void (*DAT_146574130)();
extern void (*DAT_146574138)();
extern void* DAT_146574140;
extern unsigned __int64 DAT_146574148;
extern char DAT_142e8f790[];
extern char DAT_142e8f7b8[];
void* getVtablehclUpdateSomeVertexFramesOperator();
void finishLoadedObjecthclUpdateSomeVertexFramesOperator();
void cleanupLoadedObjecthclUpdateSomeVertexFramesOperator_f();

void init_hclUpdateSomeVertexFramesOperatorTypeInfo()
{
	void* pResult = getVtablehclUpdateSomeVertexFramesOperator();
	hclUpdateSomeVertexFramesOperatorTypeInfo_f = DAT_142e8f790;
	DAT_146574128 = DAT_142e8f7b8;
	DAT_146574130 = finishLoadedObjecthclUpdateSomeVertexFramesOperator;
	DAT_146574138 = cleanupLoadedObjecthclUpdateSomeVertexFramesOperator_f;
	DAT_146574140 = pResult;
	DAT_146574148 = 0xc0;
}
}   // namespace f4m_142b0fe50
