#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <string.h>
#include <new>
#include <windows.h>

// @f4 0x1419c8d90
// hkObjectCopier::hkObjectCopier   hkobjectcopier.cpp:43
namespace f4m_1419c8da0 {
extern uint8_t DAT_142decc38[];

uint64_t * hkObjectCopier_ctor(uint64_t *argument1,uint32_t *argument2,uint32_t *argument3,uint32_t argument4)
{
  uint32_t value1;

  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142decc38);
  *(uint32_t *)(argument1 + 2) = *argument2;
  value1 = *argument3;
  *(uint32_t *)(argument1 + 3) = argument4;
  *(uint32_t *)((int64_t)argument1 + 0x14) = value1;
  *(bool *)((int64_t)argument1 + 0x1c) =
       *(char *)((int64_t)argument1 + 0x11) != *(char *)((int64_t)argument1 + 0x15);
  return argument1;
}
}   // namespace f4m_1419c8da0

// @f4 0x1419c8dd0
// hkObjectCopier::~hkObjectCopier   hkobjectcopier.cpp:49
namespace f4m_1419c8de0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkObjectCopier_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1419c8de0

// @f4 0x1419c91c0
// hkObjectCopier::areMembersCompatible   hkobjectcopier.cpp:290
namespace f4m_1419c91d0 {
uint64_t hkObjectCopier_areMembersCompatible(uint64_t argument1,int64_t argument2,int64_t argument3)
{
  if ((*(char *)(argument2 + 0x18) == *(char *)(argument3 + 0x18)) &&
     ((*(char *)(argument2 + 0x19) == *(char *)(argument3 + 0x19) ||
      (*(char *)(argument2 + 0x18) == '\x18')))) {
    return 1;
  }
  return 0;
}
}   // namespace f4m_1419c91d0

// @f4 0x1419cb080
// objectCopier_calcCArraySize   hkobjectcopier.cpp:86
namespace f4m_1419cb090 {
class hkClassMember
{
public:
    int getCstyleArraySize() const;
};

// src: PC_PDB_2019 0x1419cb090
int objectCopier_calcCArraySize(const hkClassMember* member)
{
    if (member->getCstyleArraySize())
        return member->getCstyleArraySize();
    return 1;
}
}   // namespace f4m_1419cb090

// @f4 0x1419cb0b0
// writeZeros   hkobjectcopier.cpp:91
namespace f4m_1419cb0c0 {
class hkOArchive {
public:
    int writeRaw(const void* buf, int nbytes);
};

int writeZeros_f(hkOArchive& ar, int size, hkArray<hkUint8>& buf) {
    buf.setSize(size, 0);
    return ar.writeRaw(buf.begin(), size);
}
}   // namespace f4m_1419cb0c0

// @f4 0x1419cb150
// writeUlongArray   hkobjectcopier.cpp:188
namespace f4m_1419cb160 {
class hkOArchive {
public:
    void writeArrayGeneric(const void* data, int elemSize, int count);
};

void writeUlongArray_f(hkOArchive& oa, int elemSize, int count, const hkUint64* ptrs) {
    if (elemSize == 8) {
        oa.writeArrayGeneric(ptrs, elemSize, count);
        return;
    }
    hkUint32* buf = hkAllocateStack<hkUint32>(count);
    for (int i = 0; i < count; ++i) {
        buf[i] = (hkUint32)ptrs[i];
    }
    oa.writeArrayGeneric(buf, elemSize, count);
    hkDeallocateStack<hkUint32>(buf, count);
}
}   // namespace f4m_1419cb160

// @f4 0x1419cb450
// saveCstring   hkobjectcopier.cpp:674
namespace f4m_1419cb460 {
class hkMemoryAllocator { public: virtual void Slot0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator singleton

struct hkResult
{
    hkResult() {}
    enum Enum { HK_SUCCESS = 0, HK_FAILURE = 1 };
    int m_enum;
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

namespace hkString
{
    int strLen(const char* s);
}

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    static void copy(T* dest, const T* src, int count) { while (count--) *dest++ = *src++; }
    void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        copy(m_data + m_size, &t, 1);
        ++m_size;
    }
};

class hkStreamWriter
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual int tell() const;       // 0x48
};

class hkOArchive
{
public:
    hkStreamWriter* getStreamWriter();
    int writeRaw(const void* buf, int nbytes);
};

struct hkObjectCopierFixup
{
    int m_fromOffset;
    int m_toOffset;
};

void objectCopierPadUp_f(hkStreamWriter* writer, int alignment);   // objectCopierPadUp

// src: PC_PDB_2019 0x1419cb460
hkResult saveCstring(const char* dataIn, int klassMemOffset, int extrasStart, hkOArchive& dataOut, hkArray<hkObjectCopierFixup>& fixups)
{
    objectCopierPadUp_f(dataOut.getStreamWriter(), 2);
    hkStreamWriter* writer = dataOut.getStreamWriter();
    hkObjectCopierFixup fixup;
    fixup.m_fromOffset = klassMemOffset;
    fixup.m_toOffset = extrasStart + writer->tell();
    fixups.pushBack(fixup);
    dataOut.writeRaw(dataIn, hkString::strLen(dataIn) + 1);
    hkResult result;
    result.m_enum = hkResult::HK_SUCCESS;
    return result;
}
}   // namespace f4m_1419cb460

// @f4 0x1419cb5f0
// `anonymous namespace'::min2<int>   hkobjectcopier.cpp:35
namespace f4m_1419cb600 {
int min2_f(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_1419cb600

// @f4 0x1419cb600
// hkArray<`anonymous namespace'::RelArrayFixup,hkContainerTempAllocator>::hkArray<`anonymous namespace'::RelArrayFixup,hkContainerTempAllocator>   hkarray.h:308
namespace f4m_1419cb610 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArray_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_1419cb610

// @f4 0x1419cb620
// hkArrayBase<`anonymous namespace'::RelArrayFixup>::hkArrayBase<`anonymous namespace'::RelArrayFixup>   hkarray.inl:114
namespace f4m_1419cb630 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArrayBase_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_1419cb630

// @f4 0x1419cb640
// hkLocalArray<char>::hkLocalArray<char>   hklocalarray.h:35
namespace f4m_1419cb650 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter TLS slot
class hkLifoAllocator {
public:
    virtual ~hkLifoAllocator();
    void fastBlockFree(void* p, int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (static_cast<char*>(p) + numBytes == m_cur) && (m_firstNonLifoEnd != p))
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        void* cur = m_cur;
        void* next = static_cast<char*>(cur) + numBytes;
        if (numBytes <= m_slabSize && next <= m_end) {
            m_cur = next;
            return cur;
        }
        return allocateFromNewSlab(numBytes);
    }
protected:
    void slowBlockFree(void* p, int numBytes);
    void* allocateFromNewSlab(int nbytes);
public:
    void* m_impl;              // 08
    int m_slabSize;            // 10
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;
};
template <typename T>
T* hkAllocateStack(int n, const char* what = 0) {
    (void)what;
    hkLifoAllocator& a = hkMemoryRouter::getInstance().stack();
    return static_cast<T*>(a.fastBlockAlloc((n * static_cast<int>(sizeof(T)) + 127) & ~127));
}
template <class T>
class hkArrayBase {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <class T>
class hkLocalArray : public hkArrayBase<T> {
public:
    hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
    T* m_localMemory;        // 10
    int m_initialCapacity;   // 18
};

// src: PC_PDB_2019 0x1419cb650
template hkLocalArray<char>::hkLocalArray(int capacity);
}   // namespace f4m_1419cb650

// @f4 0x1419cb6f0
// hkArray<`anonymous namespace'::RelArrayFixup,hkContainerTempAllocator>::~hkArray<`anonymous namespace'::RelArrayFixup,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_1419cb700 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
namespace {
struct RelArrayFixup { uint64_t a, b, c, d, e; };
}

// hkArray<(anonymous namespace)::RelArrayFixup, hkContainerTempAllocator>::~hkArray
void hkArray_dtor(hkArray<RelArrayFixup, hkContainerTempAllocator>* apArray) {
    apArray->~hkArray();
}
}   // namespace f4m_1419cb700

// @f4 0x1419cb8d0
// hkArrayBase<`anonymous namespace'::RelArrayFixup>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1419cb8e0 {
class Allocator_1419cb8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct Buffer_1419cb8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(Buffer_1419cb8e0* buffer, Allocator_1419cb8e0* allocator)
{
    buffer->field08 = 0;
    int32_t count = buffer->count;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 40;
        allocator->unk20(buffer->data, bytes);
    }
    int32_t* countSlot = &buffer->count;
    void** dataSlot = &buffer->data;
    *countSlot = static_cast<int32_t>(0x80000000u);
    *dataSlot = 0;
}
}   // namespace f4m_1419cb8e0

// @f4 0x1419cb9f0
// hkArrayBase<`anonymous namespace'::RelArrayFixup>::_pushBack   hkarray.inl:274
namespace f4m_1419cba00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArrayBase_pushBack(Object* apArg1, void* apArg2, Object2* apArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(apArg2, apArg1, 0x28);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
        sub->m0 = apArg3->m0;
        sub->m8 = apArg3->m8;
        sub->m10 = apArg3->m10;
        sub->m18 = apArg3->m18;
        sub->m20 = apArg3->m20;
    }
    ++apArg1->m8;
}
}   // namespace f4m_1419cba00

// @f4 0x1419cba70
// hkRelocationInfo::addFinish   hkrelocationinfo.h:120
namespace f4m_1419cba80 {
class Allocator;
struct ElementArray_1419c75b0;

union FirstValue_1419cba80
{
    uint32_t low;     
    uint64_t full;    
    uint8_t pad[16];  
};

struct PairEntry_1419cba80
{
    uint64_t first;   
    uint64_t second;  
};

struct PairArray_1419cba80
{
    PairEntry_1419cba80* data;  
    int32_t size;               
    uint32_t capacity;          
};

struct PairOwner_1419cba80
{
    uint32_t unk00;  
    uint32_t unk04;  
    uint32_t unk08;  
    uint32_t unk0c;  
    uint32_t unk10;  
    uint32_t unk14;  
    uint32_t unk18;  
    uint32_t unk1c;  
    uint32_t unk20;  
    uint32_t unk24;  
    uint32_t unk28;  
    uint32_t unk2c;  
};

extern Allocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,ElementArray_1419c75b0*,uint32_t);

void hkRelocationInfo_addFinish(PairOwner_1419cba80* owner, uint32_t first, uint64_t second)
{
    uint32_t capacity = owner->unk2c;
    PairArray_1419cba80* array = (PairArray_1419cba80*)&owner->unk20;

    FirstValue_1419cba80 key;
    key.low = first;

    if (array->size == (int32_t)(capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (ElementArray_1419c75b0*)array, 0x10);

    PairEntry_1419cba80* entry = array->data + array->size;
    entry->first = key.full;
    entry->second = second;
    ++array->size;
}
}   // namespace f4m_1419cba80

// @f4 0x1419cbad0
// hkRelocationInfo::addGlobal   hkrelocationinfo.h:114
namespace f4m_1419cbae0 {
// Havok 2014.1 hkRelocationInfo.h
template<typename T, typename A> class hkStorageStringMap;

class hkRelocationInfo
{
public:
	struct Local
	{
		int m_fromOffset;
		int m_toOffset;
	};

	struct Global
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		Global(int f, void* ta, const hkClass* k, hkBool32 related)
			: m_fromOffset(f),
			  m_toAddress(ta),
			  m_toClass(k),
			  m_related(related)
		{
		}
		int m_fromOffset;
		void* m_toAddress;
		const hkClass* m_toClass;
		hkBool32 m_related;
	};

	struct Finish
	{
		int m_fromOffset;
		const char* m_className;
	};

	struct Import
	{
		int m_fromOffset;
		const char* m_identifier;
	};

	void addGlobal(int fromOffset, void* toAddr, const hkClass* klass, hkBool32 related);

	hkArray<Local> m_local;
	hkArray<Global> m_global;
	hkArray<Finish> m_finish;
	hkArray<Import> m_imports;
	hkStorageStringMap<int, hkContainerHeapAllocator>* m_pool;
};

// src: PC_PDB_2019 0x1419cbae0
void hkRelocationInfo::addGlobal(int fromOffset, void* toAddr, const hkClass* klass, hkBool32 related)
{
	m_global.pushBack(Global(fromOffset, toAddr, klass, related));
}
}   // namespace f4m_1419cbae0

// @f4 0x1419cbb80
// hkArray<`anonymous namespace'::RelArrayFixup,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419cbb90 {
// src: PC_PDB_2019 0x1419cbb90
// Real name: hkArray<`anonymous namespace'::RelArrayFixup,hkContainerTempAllocator>::clearAndDeallocate
// Original source file: Havok/Common/Serialize/Copier/hkObjectCopier.cpp
//
// Empties the fixup array: the used count goes to zero, the block goes back to the
// container temp allocator, and the array is left pointing at nothing with the
// "do not deallocate" flag set.

// The element the copier's fixup array holds (40 bytes).
namespace
{
	struct RelArrayFixup
	{
		int m_fromPointer;
		int m_toPointer;
		int m_objectIndex;
		int m_typeIndex;
		int m_count;
		int m_flags;
		int m_objectSize;
		int m_elementSize;
		int m_alignment;
		int m_padding;
	};
}

// The allocator interface the array hands its block back to.
class hkMemoryAllocator
{
public:
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p);
	virtual void* bufAlloc(int& reqSizeInBytes, int alignment);
	virtual void* bufRealloc(void* p, int& reqSizeInBytes, int alignment);
	virtual void free(void* p, int numBytes);
};

// The container temp allocator singleton; its vtable is the first word.
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

// hkArrayBase: the block, the used count, and the capacity together with its flags.
struct hkArrayBase
{
	RelArrayFixup* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// Gives a block back, in bytes, to the allocator that supplied it.
static void deallocateArrayBlock(void* p, int numBytes, hkMemoryAllocator& alloc)
{
	alloc.free(p, numBytes);
}

void hkArray_clearAndDeallocate(hkArrayBase* self)
{
	int capacityAndFlags = self->m_capacityAndFlags;
	self->m_size = 0;
	if (capacityAndFlags >= 0)
	{
		deallocateArrayBlock(self->m_data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(RelArrayFixup),
			hkContainerTempAllocator_s_alloc);
	}
	self->m_data = 0;
	self->m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_1419cbb90

// @f4 0x1419cbc10
// hkObjectCopier::lookupClass   hkobjectcopier.h:79
namespace f4m_1419cbc20 {
// src: PC_PDB_2019 0x1419cbc20  virtual hkClass const* hkObjectCopier::lookupClass(hkClass const& klass)
void* hkObjectCopier_lookupClass(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1419cbc20

// @f4 0x1419cbcf0
// hkArray<`anonymous namespace'::RelArrayFixup,hkContainerTempAllocator>::pushBack   hkarray.h:345
namespace f4m_1419cbd00 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

extern unsigned char hkContainerTempAllocator_s_alloc[];
void* hkArrayUtil_reserveMore(void*, Object*, int);

// src: PC_PDB_2019 names this hkArray<RelArrayFixup, hkContainerTempAllocator>::pushBack with RelArrayFixup in an
// anonymous namespace, which does not bind, so the placeholder stays
void hkArray_pushBack(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerTempAllocator_s_alloc, apArg1, 0x28);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
        sub->m0 = apArg2->m0;
        sub->m8 = apArg2->m8;
        sub->m10 = apArg2->m10;
        sub->m18 = apArg2->m18;
        sub->m20 = apArg2->m20;
    }
    ++apArg1->m8;
}
}   // namespace f4m_1419cbd00
