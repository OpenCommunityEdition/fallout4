#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e02690
// hkArray<hclStandardLinkConstraintSetMx::Batch,hkContainerHeapAllocator>::~hkArray<hclStandardLinkConstraintSetMx::Batch,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e026a0 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141e026a0

// @f4 0x141e026f0
// hkArray<hclStandardLinkConstraintSetMx::Single,hkContainerHeapAllocator>::~hkArray<hclStandardLinkConstraintSetMx::Single,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e02700 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_2(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e02700

// @f4 0x141e02770
// hclStandardLinkConstraintSetMx::~hclStandardLinkConstraintSetMx
namespace f4m_141e02780 {
// Reference: saved FNV hkxattributeholder.cpp two-array cleanup; own task0848 allocator helper; target strides16/256 and global allocator.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void ReturnMemory(void*,unsigned);};extern Allocator hkContainerHeapAllocator_s_alloc;
template<class T>struct Array {T* data;int count;unsigned capacity;void Clear(Allocator* allocator){count=0;if((capacity&0x80000000)==0)allocator->ReturnMemory(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000;}};
struct SmallEntry {unsigned __int64 field0,field8;};
struct LargeEntry {unsigned __int64 field0;unsigned __int64 field8;unsigned __int64 field10;unsigned __int64 field18;unsigned __int64 field20;unsigned __int64 field28;unsigned __int64 field30;unsigned __int64 field38;unsigned __int64 field40;unsigned __int64 field48;unsigned __int64 field50;unsigned __int64 field58;unsigned __int64 field60;unsigned __int64 field68;unsigned __int64 field70;unsigned __int64 field78;unsigned __int64 field80;unsigned __int64 field88;unsigned __int64 field90;unsigned __int64 field98;unsigned __int64 fielda0;unsigned __int64 fielda8;unsigned __int64 fieldb0;unsigned __int64 fieldb8;unsigned __int64 fieldc0;unsigned __int64 fieldc8;unsigned __int64 fieldd0;unsigned __int64 fieldd8;unsigned __int64 fielde0;unsigned __int64 fielde8;unsigned __int64 fieldf0;unsigned __int64 fieldf8;};
struct Object {void* field0;void* field8;void* field10;void* field18;Array<LargeEntry> first;Array<SmallEntry> second;void hclConstraintSet_dtor();void hclStandardLinkConstraintSetMx_dtor();};
void Object::hclStandardLinkConstraintSetMx_dtor(){second.Clear(&hkContainerHeapAllocator_s_alloc);first.Clear(&hkContainerHeapAllocator_s_alloc);hclConstraintSet_dtor();}
}   // namespace f4m_141e02780

// @f4 0x141e02810
// hclStandardLinkConstraintSetMx::operator delete   hclstandardlinkconstraintsetmx.h:30
namespace f4m_141e02820 {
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
void hclStandardLinkConstraintSetMx_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e02820

// @f4 0x141e028c0
// hkArrayBase<hclStandardLinkConstraintSetMx::Batch>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e028d0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArrayBase_clearAndDeallocate(hkArray48* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141e028d0

// @f4 0x141e02920
// hkArrayBase<hclStandardLinkConstraintSetMx::Single>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e02930 {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_2(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_2(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141e02930

// @f4 0x141e029a0
// hkArray<hclStandardLinkConstraintSetMx::Batch,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e029b0 {
// Havok array clearAndDeallocate for 256-byte elements: empties the array, returns its buffer to the container heap
// allocator unless the array does not own it, and leaves it empty and non-owning.

class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int a_numBytes);
	virtual void blockFree(void* a_ptr, int a_numBytes);
	virtual void* bufAlloc(int& a_reqNumBytesInOut);
	virtual void bufFree(void* a_ptr, int a_numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayElement256
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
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
	uint64_t unkC0;  // C0
	uint64_t unkC8;  // C8
	uint64_t unkD0;  // D0
	uint64_t unkD8;  // D8
	uint64_t unkE0;  // E0
	uint64_t unkE8;  // E8
	uint64_t unkF0;  // F0
	uint64_t unkF8;  // F8
};

struct hkArrayOfElement256
{
	enum
	{
		CAPACITY_MASK = 0x3FFFFFFF,
		DONT_DEALLOCATE_FLAG = 0x80000000
	};

	void hkArray_clearAndDeallocate();

	hkArrayElement256* data;  // 00
	int32_t size;              // 08
	int32_t capacityAndFlags;  // 0C
};

void hkArrayOfElement256::hkArray_clearAndDeallocate()
{
	size = 0;
	if ((capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
		hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
		allocator.bufFree(data, (capacityAndFlags & CAPACITY_MASK) * (int)sizeof(hkArrayElement256));
	}
	data = 0;
	capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141e029b0

// @f4 0x141e02a00
// hkArray<hclStandardLinkConstraintSetMx::Single,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e02a10 {
struct MemoryManager;

struct MemoryManagerVtable {
    void* slots[4];
    void (*Free)(MemoryManager* manager, void* block, uint32_t size);
};

struct MemoryManager {
    const MemoryManagerVtable* vtable;
};

struct Array16 {
    void* data;
    uint32_t size;
    uint32_t capacity;
};

extern MemoryManager hkContainerHeapAllocator_s_alloc;

void hkArray_clearAndDeallocate_2(Array16* array)
{
    array->size = 0;
    if ((int)array->capacity >= 0) {
        hkContainerHeapAllocator_s_alloc.vtable->Free(&hkContainerHeapAllocator_s_alloc, array->data, (array->capacity & 0x3fffffff) * 16);
    }
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141e02a10
