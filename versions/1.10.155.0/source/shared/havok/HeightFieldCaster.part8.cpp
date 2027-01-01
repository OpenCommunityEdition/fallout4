#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <new>
#include "BSTArray.h"
#include <windows.h>
#include <xmmintrin.h>
#include <string.h>
#include <stdint.h>
#include "TESForm.h"

// @f4 0x140063470
// BSCRC32::CRC<int>   bscrc32.h:107
namespace f4m_140063470 {
namespace BSCRC32
{

void GenerateCRC(unsigned int& result, unsigned int data, unsigned int initialValue);

template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue);

// src: PC_PDB_2019 0x140063470
template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue)
{
    unsigned int result;
    GenerateCRC(result, aData, aInitialValue);
    return result;
}

template unsigned int CRC<int>(const int& aData, unsigned int aInitialValue);

}
}   // namespace f4m_140063470

// @f4 0x140063490
// BSCRC32::CRC<int>   bscrc32.h:88
namespace f4m_140063490 {
template <unsigned int N>
struct BSIntToType
{
    enum
    {
        value = N
    };
};

namespace BSCRC32
{

void GenerateCRC(unsigned int& result, unsigned int data, unsigned int initialValue);

template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<sizeof(T)>);

// src: PC_PDB_2019 0x140063490
template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<sizeof(T)>)
{
    unsigned int result;
    GenerateCRC(result, aData, aInitialValue);
    return result;
}

template unsigned int CRC<int>(const int& aData, unsigned int aInitialValue, BSIntToType<4>);

}
}   // namespace f4m_140063490

// @f4 0x140064450
// hkAllocateStack<hkcdVertex>   hkmemoryrouter.h:372
namespace f4m_140064450 {
// src: PC_PDB_2019 0x140064450

class hkMemoryAllocator
{
public:
	virtual void* blockAlloc(int numBytes) = 0;
	virtual void blockFree(void* p, int numBytes) = 0;
};

class hkcdVertex;

template <typename T>
T* hkAllocateStack(int n, const char* what);

class hkLifoAllocator : public hkMemoryAllocator
{
public:
	hkMemoryAllocator* m_allocator;  // 0x08
	int m_slabSize;                  // 0x10
	int m_unknown14;                 // 0x14
	char* m_cur;                     // 0x18
	char* m_end;                     // 0x20

protected:
	void* allocateFromNewSlab(int numBytes);

	friend hkcdVertex* hkAllocateStack<hkcdVertex>(int n, const char* what);
};

class hkVector4f
{
public:
	float m_quad[4];
};

class hkcdVertex : public hkVector4f
{
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" int hkMemoryRouter_s_memoryRouter;

template <typename T>
T* hkAllocateStack(int n, const char* what)
{
	hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	int size = (n * sizeof(T) + 127) & ~127;
	char* p = allocator->m_cur;
	char* end = p + size;
	if (size <= allocator->m_slabSize && end <= allocator->m_end)
	{
		allocator->m_cur = end;
		return (T*)p;
	}
	return (T*)allocator->allocateFromNewSlab(size);
}

template hkcdVertex* hkAllocateStack<hkcdVertex>(int n, const char* what);
}   // namespace f4m_140064450

// @f4 0x1400644a0
// hkDeallocateStack<hkcdVertex>   hkmemoryrouter.h:385
namespace f4m_1400644a0 {
// src: PC_PDB_2019 0x1400644a0

class hkMemoryAllocator
{
public:
	virtual void* blockAlloc(int numBytes) = 0;
	virtual void blockFree(void* p, int numBytes) = 0;
};

class hkcdVertex;

template <typename T>
void hkDeallocateStack(T* ptr, int n);

class hkLifoAllocator : public hkMemoryAllocator
{
public:
	hkMemoryAllocator* m_allocator;  // 0x08
	int m_slabSize;                  // 0x10
	int m_unknown14;                 // 0x14
	char* m_top;                     // 0x18
	char* m_end;                     // 0x20
	char* m_first;                   // 0x28

protected:
	void slowBlockFree(void* p, int numBytes);

	friend void hkDeallocateStack<hkcdVertex>(hkcdVertex* ptr, int n);
};

class hkVector4f
{
public:
	float m_quad[4];
};

class hkcdVertex : public hkVector4f
{
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" int hkMemoryRouter_s_memoryRouter;

template <typename T>
void hkDeallocateStack(T* ptr, int n)
{
	int size = (n * sizeof(T) + 127) & ~127;
	hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	int alignedSize = (size + 15) & ~15;
	if (size <= allocator->m_slabSize)
	{
		if ((char*)ptr + alignedSize == allocator->m_top && allocator->m_first != (char*)ptr)
		{
			allocator->m_top = (char*)ptr;
			return;
		}
	}
	allocator->slowBlockFree(ptr, alignedSize);
}

template void hkDeallocateStack<hkcdVertex>(hkcdVertex* ptr, int n);
}   // namespace f4m_1400644a0

// @f4 0x140065470
// hkRefPtr<hknpSphereShape>::~hkRefPtr<hknpSphereShape>   hkrefptr.inl:61
namespace f4m_140065470 {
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

struct hkRefPtr_140065470 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_140065470();
};

hkRefPtr_140065470::~hkRefPtr_140065470() {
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
}   // namespace f4m_140065470

// @f4 0x140065630
// hknpBSCustomCollisionFilter::operator delete   bhkcollisionfilter.h:323
namespace f4m_140065630 {
// The heap a thread frees its objects to.
class Heap_140065630 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* block, int32_t bytes);
};

// The per-thread set of heaps; only the general heap is used here.
struct MemoryRouter_140065630 {
    uint8_t unk00[0x58];
    Heap_140065630* heap;
};

// The start of every object that records its own allocation size.
struct SizedObject_140065630 {
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
};

// The thread-local slot that holds the current thread's memory router.
extern DWORD hkMemoryRouter_s_memoryRouter;

// Returns an object's block to the current thread's heap, using the size the object
// recorded when it has one and the caller's size otherwise.
void hknpBSCustomCollisionFilter_op_delete(void* block, uint64_t bytes)
{
    SizedObject_140065630* object = static_cast<SizedObject_140065630*>(block);
    int32_t size = static_cast<int32_t>((object->memSize == 0xffff) ? bytes : object->memSize);
    MemoryRouter_140065630* router = static_cast<MemoryRouter_140065630*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    router->heap->unk10(block, size);
}
}   // namespace f4m_140065630

// @f4 0x140065680
// hknpCollisionFilter::operator delete   hknpcollisionfilter.h:60
namespace f4m_140065680 {
// The heap a thread frees its objects to.
class Heap_140065680 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* block, int32_t bytes);
};

// The per-thread set of heaps; only the general heap is used here.
struct MemoryRouter_140065680 {
    uint8_t unk00[0x58];
    Heap_140065680* heap;
};

// The start of every object that records its own allocation size.
struct SizedObject_140065680 {
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
};

// The thread-local slot that holds the current thread's memory router.
extern DWORD hkMemoryRouter_s_memoryRouter;

// Returns an object's block to the current thread's heap, using the size the object
// recorded when it has one and the caller's size otherwise.
void hknpCollisionFilter_op_delete(void* block, uint64_t bytes)
{
    SizedObject_140065680* object = static_cast<SizedObject_140065680*>(block);
    int32_t size = static_cast<int32_t>((object->memSize == 0xffff) ? bytes : object->memSize);
    MemoryRouter_140065680* router = static_cast<MemoryRouter_140065680*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    router->heap->unk10(block, size);
}
}   // namespace f4m_140065680

// @f4 0x1400656d0
// hknpFlippedGetClosestPointsQueryCollector::operator delete   hknpflippedgetclosestpointsquerycollector.h:22
namespace f4m_1400656d0 {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData_1400656d0
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Allocator_1400656d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void hknpFlippedGetClosestPointsQueryCollector_op_delete(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData_1400656d0* threadData = (ThreadData_1400656d0*)tls;
        Allocator_1400656d0* allocator = (Allocator_1400656d0*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace f4m_1400656d0

// @f4 0x140066b90
// NiAVObject::GetParent   niavobject.inl:18
namespace f4m_140066b90 {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t NiAVObject_GetParent(Word28Holder* object)
{
    return object->unk28;
}
}   // namespace f4m_140066b90

// @f4 0x140066ba0
// BSTScatterTableDefaultHashPolicy<int>::Hash   bstscattertable.h:1634
namespace f4m_140066ba0 {
// src: PC_PDB_2019 0x140066ba0

// The CRC helper the hash policies use is not part of the shared headers.
namespace BSCRC32
{

// Folds one value into a running CRC.
void GenerateCRC(unsigned int& auiResult, unsigned int auiData, unsigned int auiSeed);

}  // namespace BSCRC32

// The default hash policy of the scatter table: it hashes a key with the game's CRC.
template <class T>
class BSTScatterTableDefaultHashPolicy
{
public:
    unsigned int Hash(const T& aKey) const;
};

template <class T>
unsigned int BSTScatterTableDefaultHashPolicy<T>::Hash(const T& aKey) const
{
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, aKey, 0);
    return uiHash;
}

template class BSTScatterTableDefaultHashPolicy<int>;
}   // namespace f4m_140066ba0

// @f4 0x140068fa0
// hknpShape::getNumShapeKeyBits   hknpshape.inl:190
namespace f4m_140068fa0 {
// src: PC_PDB_2019 0x140068fa0
class hknpShape {
public:
    unsigned char getNumShapeKeyBits() const;
};

unsigned char hknpShape::getNumShapeKeyBits() const
{
    return *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 0x12);
}
}   // namespace f4m_140068fa0

// @f4 0x140068fd0
// hknpShapeInstance::getScale   hknpshapeinstance.inl:94
namespace f4m_140068fd0 {
// src: PC_PDB_2019 0x140068fd0
class hkVector4f;
class hknpShapeInstance {
public:
    class hkVector4f const & getScale() const;
};

class hkVector4f const & hknpShapeInstance::getScale() const
{
    return *reinterpret_cast<class hkVector4f const*>(reinterpret_cast<const char*>(this) + 0x40);
}
}   // namespace f4m_140068fd0

// @f4 0x140069050
// hknpShapeInstance::getShapeTag   hknpshapeinstance.inl:104
namespace f4m_140069050 {
// NiMultiTargetTransformController is named by the game's RTTI. The shared
// headers do not define it yet, so only the layout this function reads is
// declared here, with the fields named by their offsets.
class NiMultiTargetTransformController {
public:
    void* vtable;          // 0x00
    unsigned int unk08;    // 0x08
    unsigned int unk0C;    // 0x0C
    void* unk10;           // 0x10
    void* unk18;           // 0x18
    void* unk20;           // 0x20
    void* unk28;           // 0x28
    void* unk30;           // 0x30
    void* unk38;           // 0x38
    void* unk40;           // 0x40
    void* unk48;           // 0x48
    void* unk50;           // 0x50
    unsigned short unk58;  // 0x58

    unsigned short hknpShapeInstance_getShapeTag();
};

static_assert(offsetof(NiMultiTargetTransformController, unk58) == 0x58, "");

// Returns the 16-bit field at 0x58 (virtual slot 50).
unsigned short NiMultiTargetTransformController::hknpShapeInstance_getShapeTag()
{
    return unk58;
}
}   // namespace f4m_140069050

// @f4 0x140069060
// hkArrayBase<hkFreeListArrayElement<hknpShapeInstance> >::getSize   hkarray.inl:41
namespace f4m_140069060 {
// src: PC_PDB_2019 0x140069060  hkArrayBase::getSize
struct hkArrayBase
{
    int size;                 // 0x00
    virtual int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace f4m_140069060

// @f4 0x140069080
// hkRelArray<hkcdVertex>::getSize   hkrelarray.inl:42
namespace f4m_140069080 {
// src: PC_PDB_2019 0x140069080  hkRelArray::getSize
struct hkRelArray
{
    unsigned short size;      // 0x00
    unsigned short getSize() const;
};

unsigned short hkRelArray::getSize() const
{
    return size;
}
}   // namespace f4m_140069080

// @f4 0x140069090
// hknpShapeInstance::getTransform   hknpshapeinstance.inl:89
namespace f4m_140069090 {
// src: PC_PDB_2019 0x140069090  hknpShapeInstance::getTransform
struct hkTransformf;

struct hknpShapeInstance
{
    virtual const hkTransformf& getTransform() const;
};

const hkTransformf& hknpShapeInstance::getTransform() const
{
    return *(const hkTransformf*)this;
}
}   // namespace f4m_140069090

// @f4 0x140069650
// hknpShapeKeyPath::reset   hknptypes.inl:13
namespace f4m_140069650 {
struct IndexedResult {
    int32_t index;
    uint32_t value;
};

// src: reasoned name; restores an invalid index and an empty associated value.
void ResetIndexedResult(IndexedResult* result)
{
    result->index = -1;
    result->value = 0;
}
}   // namespace f4m_140069650

// @f4 0x140069700
// hkRefPtr<hknpSphereShape>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_140069700 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_140069700
