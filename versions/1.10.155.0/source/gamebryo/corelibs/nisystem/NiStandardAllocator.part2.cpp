#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <intrin.h>

// @f4 0x141b40940
// NiStandardAllocator::Allocate   nistandardallocator.cpp:61
namespace f4m_141b40950 {
enum NiMemEventType
{
    NI_UNKNOWN = 0,
    NI_OPER_NEW = 1,
    NI_OPER_NEW_ARRAY = 2,
    NI_OPER_DELETE = 3,
    NI_OPER_DELETE_ARRAY = 4,
    NI_MALLOC = 5,
    NI_REALLOC = 6,
    NI_ALIGNEDMALLOC = 7,
    NI_ALIGNEDREALLOC = 8,
    NI_FREE = 9,
    NI_ALIGNEDFREE = 10
};

class NiAllocator
{
public:
    virtual ~NiAllocator();
};

class NiStandardAllocator : public NiAllocator
{
public:
    virtual void* Allocate(
        size_t& stSizeInBytes,
        size_t& stAlignment,
        NiMemEventType eEventType,
        bool bProvideAccurateSizeOnDeallocate,
        const char* pcFile,
        int iLine,
        const char* pcFunction);
};

class NiSmallObjectAllocator
{
public:
    void* Allocate(size_t stNumBytes);
};

extern NiSmallObjectAllocator* NiStandardAllocator_ms_pkSmallAlloc;

void* _NiExternalAlignedMalloc(size_t stSizeInBytes, size_t stAlignment);

static inline void SetSizeToAddress(void* pvMemory, size_t stSize)
{
    char* pcMemory = static_cast<char*>(pvMemory);
    const char* pcSize = reinterpret_cast<const char*>(&stSize);
    pcMemory[0] = pcSize[0];
    pcMemory[1] = pcSize[1];
    pcMemory[2] = pcSize[2];
    pcMemory[3] = pcSize[3];
    pcMemory[4] = pcSize[4];
    pcMemory[5] = pcSize[5];
    pcMemory[6] = pcSize[6];
    pcMemory[7] = pcSize[7];
}

// src: PC_PDB_2019 0x141b40950
void* NiStandardAllocator::Allocate(
    size_t& stSizeInBytes,
    size_t& stAlignment,
    NiMemEventType eEventType,
    bool bProvideAccurateSizeOnDeallocate,
    const char* pcFile,
    int iLine,
    const char* pcFunction)
{
    bool bPrependSize = false;
    if (stAlignment == 8 && !bProvideAccurateSizeOnDeallocate &&
        eEventType != NI_ALIGNEDMALLOC && eEventType != NI_ALIGNEDREALLOC)
    {
        stSizeInBytes += sizeof(size_t);
        bPrependSize = true;
    }

    void* pvMemory = nullptr;
    if (eEventType != NI_ALIGNEDMALLOC && eEventType != NI_ALIGNEDREALLOC &&
        stSizeInBytes <= 256 && stAlignment == 8)
    {
        pvMemory = NiStandardAllocator_ms_pkSmallAlloc->Allocate(stSizeInBytes);
    }
    else
    {
        pvMemory = _NiExternalAlignedMalloc(stSizeInBytes, stAlignment);
    }

    if (pvMemory && bPrependSize)
    {
        SetSizeToAddress(pvMemory, stSizeInBytes);
        return static_cast<char*>(pvMemory) + sizeof(size_t);
    }

    return pvMemory;
}
}   // namespace f4m_141b40950

// @f4 0x141b40a20
// NiStandardAllocator::Deallocate   nistandardallocator.cpp:110
namespace f4m_141b40a30 {
extern void* NiStandardAllocator_ms_pkSmallAlloc;

void NiSmallObjectAllocator_Deallocate(void* table, uint8_t* data, uint64_t value);
void NiExternalAlignedFree(uint8_t* data);

struct Key_141b40a30 {
    uint8_t b0;  
    uint8_t b1;  
    uint8_t b2;  
    uint8_t b3;  
    uint8_t b4;  
    uint8_t b5;  
    uint8_t b6;  
    uint8_t b7;  
};

void NiStandardAllocator_Deallocate(void* context, uint8_t* data, uint32_t size, uint64_t value)
{
    if (data == 0)
        return;

    if (((size - 8) & 0xfffffffdU) != 0 && value == (uint64_t)-1) {
        Key_141b40a30 key;
        data -= 8;
        key.b0 = data[0];
        key.b1 = data[1];
        key.b2 = data[2];
        key.b3 = data[3];
        key.b4 = data[4];
        key.b5 = data[5];
        key.b6 = data[6];
        key.b7 = data[7];
        value = *(uint64_t*)&key;
    }

    if (value <= 0x100)
        NiSmallObjectAllocator_Deallocate(NiStandardAllocator_ms_pkSmallAlloc, data, value);
    else
        NiExternalAlignedFree(data);
}
}   // namespace f4m_141b40a30

// @f4 0x141b40ab0
// NiStandardAllocator::Reallocate   nistandardallocator.cpp:146
namespace f4m_141b40ac0 {
enum MemoryEventType {
    MEMORY_EVENT_ALIGNED_ALLOCATE = 7,
    MEMORY_EVENT_ALIGNED_REALLOCATE = 8,
    MEMORY_EVENT_ALIGNED_FREE = 10
};

struct NiStandardAllocator {
    virtual ~NiStandardAllocator();
    virtual void* Allocate(size_t& size, size_t& alignment, MemoryEventType eventType, bool provideAccurateSize,
                           const char* file, int line, const char* function);
    virtual void Deallocate(void* memory, MemoryEventType eventType, size_t size);
    virtual void* Reallocate(void* memory, size_t& size, size_t& alignment, MemoryEventType eventType,
                             bool provideAccurateSize, size_t currentSize, const char* file, int line,
                             const char* function);
};

void* NiExternalAlignedRealloc(void* memory, size_t size, size_t alignment);

inline void CopySizeBytes(void* destination, const void* source)
{
    char* target = static_cast<char*>(destination);
    const char* bytes = static_cast<const char*>(source);
    target[0] = bytes[0];
    target[1] = bytes[1];
    target[2] = bytes[2];
    target[3] = bytes[3];
    target[4] = bytes[4];
    target[5] = bytes[5];
    target[6] = bytes[6];
    target[7] = bytes[7];
}

// Grows or shrinks a block, keeping the size header that small allocations carry in front of the user pointer.
// src: RTTI (NiStandardAllocator, virtual slot 3) and the New Vegas twin of the same name
void* NiStandardAllocator::Reallocate(void* memory, size_t& size, size_t& alignment, MemoryEventType eventType,
                                      bool provideAccurateSize, size_t currentSize, const char* file, int line,
                                      const char* function)
{
    if (eventType != MEMORY_EVENT_ALIGNED_REALLOCATE && eventType != MEMORY_EVENT_ALIGNED_FREE &&
        currentSize == static_cast<size_t>(-1) && !provideAccurateSize) {
        memory = static_cast<char*>(memory) - sizeof(size_t);
        CopySizeBytes(&currentSize, memory);
    }

    bool hasHeader = false;
    if (alignment == 8 && !provideAccurateSize && eventType != MEMORY_EVENT_ALIGNED_ALLOCATE &&
        eventType != MEMORY_EVENT_ALIGNED_REALLOCATE) {
        size += sizeof(size_t);
        hasHeader = true;
    }

    if (currentSize != static_cast<size_t>(-1) && size <= currentSize && hasHeader) {
        size = currentSize;
        return static_cast<char*>(memory) + sizeof(size_t);
    }

    void* newMemory;
    if (eventType != MEMORY_EVENT_ALIGNED_ALLOCATE && eventType != MEMORY_EVENT_ALIGNED_REALLOCATE &&
        (currentSize <= 0x100 || size <= 0x100)) {
        size -= sizeof(size_t);
        newMemory = Allocate(size, alignment, eventType, provideAccurateSize, file, line, function);
        hasHeader = false;
        if (currentSize != static_cast<size_t>(-1)) {
            memcpy_s(newMemory, size, static_cast<char*>(memory) + sizeof(size_t), currentSize - sizeof(size_t));
            Deallocate(memory, eventType, currentSize);
        }
    } else {
        newMemory = NiExternalAlignedRealloc(memory, size, alignment);
    }

    if (newMemory && hasHeader) {
        size_t storedSize = size;
        CopySizeBytes(newMemory, &storedSize);
        newMemory = static_cast<char*>(newMemory) + sizeof(size_t);
    }
    return newMemory;
}
}   // namespace f4m_141b40ac0

// @f4 0x141b40ce0
// NiStandardAllocator::AllocateExternal   nistandardallocator.cpp:261
namespace f4m_141b40cf0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    unsigned char m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Allocate(void*, void*, int, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* memset_f(void*, int, void*);

void* NiStandardAllocator_AllocateExternal(void* apArg1, Object* apArg2, Object2* apArg3, int apArg4)
{
    void* value11;
    if (apArg4 != 0xd)
    {
        void* value3 = apArg2->m0;
        if (DAT_1438cce00 != 2)
        {
            void* value = apArg2->m0;
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            value3 = value;
        }
        void* result2 = MemoryManager_Allocate(DAT_1438cc980, value3, 0, 0);
        value11 = result2;
    }
    else
    {
        void* value8 = apArg2->m0;
        int value9 = apArg3->m0;
        if (DAT_1438cce00 != 2)
        {
            void* value5 = apArg2->m0;
            int value6 = apArg3->m0;
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            value8 = value5;
            value9 = value6;
        }
        void* result4 = MemoryManager_Allocate(DAT_1438cc980, value8, value9, 1);
        value11 = result4;
    }
    memset_f(value11, 0, apArg2->m0);
    return value11;
}
}   // namespace f4m_141b40cf0

// @f4 0x141b40d90
// NiStandardAllocator::DeallocateExternal   nistandardallocator.cpp:283
namespace f4m_141b40da0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: modding community (MemoryManager::GetSingleton: constructs the heap manager on first use)
inline MemoryManager& GetNiAllocatorHeap() throw()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

class NiStandardAllocator;

// src: RTTI (slot 5 of NiStandardAllocator's vtable); the function's name is not known (NiAllocator::Deallocate in
// Gamebryo). Frees a block to the engine heap (as aligned for event type 0x10).
void NiStandardAllocator_DeallocateExternal(NiStandardAllocator* allocator, void* block, uint32_t eventType)
{
    if (block) {
        if (eventType != 0x10) {
            GetNiAllocatorHeap().Deallocate(block, false);
        } else {
            GetNiAllocatorHeap().Deallocate(block, true);
        }
    }
}
}   // namespace f4m_141b40da0

// @f4 0x141b40e00
// NiStandardAllocator::ReallocateExternal   nistandardallocator.cpp:308
namespace f4m_141b40e10 {
struct Arg2;
struct Arg3;

struct Arg2
{
	unsigned __int64 u0;
};

struct Arg3
{
	unsigned char u0;
};

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 MemoryManager_Reallocate(void*, unsigned __int64, unsigned __int64, unsigned int, unsigned char);
unsigned __int64 ourMemalignRealloc_f(unsigned __int64, unsigned int, unsigned __int64);
extern "C" void* __cdecl memset(void*, int, size_t);

unsigned __int64 NiStandardAllocator_ReallocateExternal(void*, unsigned __int64 auiArg1, Arg2* apArg2, Arg3* apArg3, unsigned int auiArg4)
{
	unsigned __int64 v1;
	if ((unsigned int)auiArg4 != 0xe)
	{
	unsigned __int64 v0 = apArg2->u0;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = MemoryManager_Reallocate(DAT_1438cc980, auiArg1, v0, 0, 0);
	v1 = r1;
	}
	else
	{
	unsigned __int64 r2 = ourMemalignRealloc_f(auiArg1, apArg3->u0, apArg2->u0);
	v1 = r2;
	}
	memset((void*)v1, 0, apArg2->u0);
	return v1;
}
}   // namespace f4m_141b40e10

// @f4 0x141b40e90
// NiStandardAllocator::Initialize   nistandardallocator.cpp:330
namespace f4m_141b40ea0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* NiStandardAllocator_ms_pkSmallAlloc;

void* MemoryManager_Allocate(void*, uint32_t, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void* NiSmallObjectAllocator_ctor(void*, uint32_t);

void NiStandardAllocator_Initialize()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(DAT_1438cc980, 0x6800, 0, 0);
    if (result != 0) {
        NiStandardAllocator_ms_pkSmallAlloc = NiSmallObjectAllocator_ctor(result, 0x6400);
        return;
    }
    NiStandardAllocator_ms_pkSmallAlloc = 0;
}
}   // namespace f4m_141b40ea0

// @f4 0x141b40f00
// NiStandardAllocator::Shutdown   nistandardallocator.cpp:337
namespace f4m_141b40f10 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: modding community (MemoryManager::GetSingleton: constructs the heap manager on first use)
inline MemoryManager& GetNiAllocatorHeap() throw()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

class NiStandardAllocator;

// src: reasoned layout from this function: the allocator's 0x68-byte pools (256 of them)
struct NiAllocatorPool {
    uint8_t unk00[0x68];
};

extern NiAllocatorPool* NiStandardAllocator_ms_pkSmallAlloc;          // the pools
void NiFixedAllocator_dtor(NiAllocatorPool* pool) throw();  // a pool's destructor

// src: RTTI (slot 8 of NiStandardAllocator's vtable); the function's name is not known (NiAllocator::Shutdown in
// Gamebryo). Destroys the 256 pools from the last one down, frees them to the engine heap and clears the pointer.
void NiStandardAllocator_Shutdown(NiStandardAllocator* allocator)
{
    NiAllocatorPool* pools = NiStandardAllocator_ms_pkSmallAlloc;
    if (pools) {
        NiAllocatorPool* pool = pools + 256;
        for (int i = 255; i >= 0; --i) {
            --pool;
            NiFixedAllocator_dtor(pool);
        }
        GetNiAllocatorHeap().Deallocate(pools, false);
    }
    NiStandardAllocator_ms_pkSmallAlloc = 0;
}
}   // namespace f4m_141b40f10

// @f4 0x141b40f90
// NiStandardAllocator::VerifyAddress   nistandardallocator.cpp:345
namespace f4m_141b40fa0 {
class NiStandardAllocator;

bool NiStandardAllocator_VerifyAddress(const NiStandardAllocator*)
{
    return true;
}
}   // namespace f4m_141b40fa0

// @f4 0x141b40fa0
// NiStandardAllocator::GetSmallAllocator   nistandardallocator.cpp:351
namespace f4m_141b40fb0 {
extern void* NiStandardAllocator_ms_pkSmallAlloc;

void* NiStandardAllocator_GetSmallAllocator()
{
    return NiStandardAllocator_ms_pkSmallAlloc;
}
}   // namespace f4m_141b40fb0

// @f4 0x141b40fb0
// NiStandardAllocator::GetSizeFromAddress   nistandardallocator.cpp:357
namespace f4m_141b40fc0 {
extern "C" uint64_t NiStandardAllocator_GetSizeFromAddress(const uint8_t* self)
{
    uint64_t value;
    uint8_t* bytes = reinterpret_cast<uint8_t*>(&value);
    bytes[0] = self[0];
    bytes[1] = self[1];
    bytes[2] = self[2];
    bytes[3] = self[3];
    bytes[4] = self[4];
    bytes[5] = self[5];
    bytes[6] = self[6];
    bytes[7] = self[7];
    return value;
}
}   // namespace f4m_141b40fc0

// @f4 0x141b41000
// NiStandardAllocator::SetSizeToAddress   nistandardallocator.cpp:383
namespace f4m_141b41010 {
struct Byte8_141b41010
{
    uint8_t bytes[8];
};

void NiStandardAllocator_SetSizeToAddress(Byte8_141b41010* dest, uint64_t value)
{
    uint8_t* source = (uint8_t*)&value;
    dest->bytes[0] = source[0];
    dest->bytes[1] = source[1];
    dest->bytes[2] = source[2];
    dest->bytes[3] = source[3];
    dest->bytes[4] = source[4];
    dest->bytes[5] = source[5];
    dest->bytes[6] = source[6];
    dest->bytes[7] = source[7];
}
}   // namespace f4m_141b41010

// @f4 0x141b41040
// NiSmallObjectAllocator::~NiSmallObjectAllocator
namespace f4m_141b41050 {
typedef uint8_t SlotStorage68[0x68];
extern void NiFixedAllocator_dtor(SlotStorage68*);

// src: REASONED invokes the per-slot cleanup in reverse order over the fixed-stride storage.
void Destroy256SlotsInReverse(SlotStorage68* slots) {
    SlotStorage68* end = slots + 256;
    for (int remaining = 255; remaining >= 0; --remaining) {
        NiFixedAllocator_dtor(--end);
    }
}
}   // namespace f4m_141b41050

// @f4 0x141b41080
// NiSmallObjectAllocator::`scalar deleting destructor'
namespace f4m_141b41090 {
extern "C" void NiFixedAllocator_dtor(void* a_item);
extern "C" void MemoryManager_UpdateInitState(void* a_manager, void* a_state);
extern "C" void MemoryManager_Deallocate(void* a_manager, void* a_object, int a_flags);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

// Clears the 256 inline sub-objects and, when requested, drops the object's
// handle bookkeeping.  src: NiSmallObjectAllocator_scalar_deleting_destructor (name unresolved)
void* NiSmallObjectAllocator_scalar_deleting_destructor(void* a_object, int a_flags)
{
    char* item = (char*)a_object + 0x6800;
    for (int i = 255; i >= 0; --i) {
        item -= 0x68;
        NiFixedAllocator_dtor(item);
    }
    if (a_flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, a_object, 0);
    }
    return a_object;
}
}   // namespace f4m_141b41090

// @f4 0x141b41110
// ourMemalignRealloc   newoverloads.h:191
namespace f4m_141b41120 {
extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void*, void*);
unsigned int MemoryManager_Reallocate(void*, unsigned __int64, unsigned __int64, unsigned int, unsigned char);

unsigned int ourMemalignRealloc_f(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	if (auiArg0)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned int r1 = MemoryManager_Reallocate(DAT_1438cc980, auiArg0, auiArg2, (unsigned int)auiArg1, 1);
	return (unsigned int)r1;
	}
	return 0;
}
}   // namespace f4m_141b41120
