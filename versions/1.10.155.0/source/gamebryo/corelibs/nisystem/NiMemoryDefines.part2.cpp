#include "f4_common.h"
#include <stdint.h>
#include <string.h>

// @f4 0x141b3d6b0
// _NiMalloc   nimemorydefines.cpp:27
namespace f4m_141b3d6c0 {
// What an allocation or release is for (Gamebryo).  src: Gamebryo NiMemManager
enum NiMemEventType {
    NI_UNKNOWN,
    NI_OPER_NEW,
    NI_OPER_NEW_ALIGNED,
    NI_OPER_DELETE,
    NI_OPER_DELETE_ALIGNED,
    NI_MALLOC
};

// Gamebryo's allocator interface: slot 1 allocates.  src: Gamebryo NiAllocator
class NiAllocator {
public:
    virtual ~NiAllocator();
    virtual void* Allocate(size_t& sizeInBytes, size_t& alignment, NiMemEventType eventType, bool provideAccurateSizeOnDeallocate,
                           const char* file, int line, const char* function);
};

// Gamebryo's memory manager: its allocator first.  src: Gamebryo NiMemManager
class NiMemManager {
public:
    NiAllocator* m_pkAllocator;
};

extern NiMemManager* __restrict NiMemManager_ms_pkMemManager;

// Allocates memory through the Gamebryo allocator (at least one byte, 8-byte aligned).  src: modding community (CommonLibF4 + Address Library)
void* NiMalloc(size_t size)
{
    size_t alignment = 8;
    if (!size) {
        size = 1;
    }
    size_t bytes;
    bytes = size;
    return NiMemManager_ms_pkMemManager->m_pkAllocator->Allocate(bytes, alignment, NI_MALLOC, false, 0, -1, 0);
}
}   // namespace f4m_141b3d6c0

// @f4 0x141b3d710
// _NiAlignedMalloc   nimemorydefines.cpp:61
namespace f4m_141b3d720 {
class DispatchInterface141b3d720_4d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint32_t, uint8_t, uint64_t, uint32_t, uint64_t) = 0;
};

extern uint64_t NiMemManager_ms_pkMemManager;

uint64_t NiAlignedMalloc(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    uint64_t outputValue2;
    outputValue1 = arg2;
    const uint64_t value2 = NiMemManager_ms_pkMemManager;
    outputValue2 = (arg1 == 0) ? static_cast<uint64_t>(1) : arg1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141b3d720_4d*>(value4)->Invoke(reinterpret_cast<uintptr_t>(&outputValue2), reinterpret_cast<uintptr_t>(&outputValue1), static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x7), static_cast<uint8_t>(0), static_cast<uint64_t>(0), 0xffffffffu, static_cast<uint64_t>(0));
    return callResult1;
}
}   // namespace f4m_141b3d720

// @f4 0x141b3d770
// _NiRealloc   nimemorydefines.cpp:89
namespace f4m_141b3d780 {
enum NiMemEventType
{
	kNiMemEvent_Reallocate = 6,
	kNiMemEvent_Free = 9
};

class NiAllocator  // src: RTTI
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Deallocate(void* a_memory, NiMemEventType a_event, size_t a_size);  // 10
	virtual void* Reallocate(void* a_memory, size_t& a_size, size_t& a_alignment, NiMemEventType a_event, bool a_provideAccurateSizeOnDeallocate, size_t a_currentSize, const char* a_file, int32_t a_line, const char* a_function);  // 18
};

struct NiMemManager
{
	NiAllocator* allocator;  // 00
};

extern NiMemManager* NiMemManager_ms_pkMemManager;

void* NiMalloc(size_t a_size);

void* _NiRealloc(void* a_memory, size_t a_size)
{
	if (a_size == 0 && a_memory) {
		NiMemManager_ms_pkMemManager->allocator->Deallocate(a_memory, kNiMemEvent_Free, static_cast<size_t>(-1));
		return 0;
	}
	if (!a_memory)
		return NiMalloc(a_size);
	{
		size_t size = a_size;
		NiAllocator* allocator = NiMemManager_ms_pkMemManager->allocator;
		size_t alignment = 8;
		return allocator->Reallocate(a_memory, size, alignment, kNiMemEvent_Reallocate, false, static_cast<size_t>(-1), 0, -1, 0);
	}
}
}   // namespace f4m_141b3d780

// @f4 0x141b3d820
// _NiAlignedRealloc   nimemorydefines.cpp:138
namespace f4m_141b3d830 {
struct NiAllocator
{
    virtual ~NiAllocator() {}
    virtual void* Allocate(uint64_t& stSizeInBytes, uint64_t& stAlignment, int32_t eEventType, bool bProvideAccurateSizeOnDeallocate, const char* pcFile, int32_t iLine, const char* pcFunction) = 0;
    virtual void Deallocate(void* pvMemory, int32_t eEventType, uint64_t stSizeInBytes) = 0;
    virtual void* Reallocate(void* pvMemory, uint64_t& stSizeInBytes, uint64_t& stAlignment, int32_t eEventType, bool bProvideAccurateSizeOnDeallocate, uint64_t stSizeCurrent, const char* pcFile, int32_t iLine, const int8_t* pcFunction) = 0;
};

extern NiAllocator** __restrict NiMemManager_ms_pkMemManager;

void* NiAlignedRealloc(void* pvMem, uint64_t stSizeInBytes, uint64_t stAlignment)
{
    uint64_t alignmentValue;
    uint64_t sizeValue;

    if (stSizeInBytes == 0 && pvMem != 0)
    {
        (*NiMemManager_ms_pkMemManager)->Deallocate(pvMem, 10, (int64_t)-1);
        return 0;
    }

    if (pvMem == 0)
    {
        sizeValue = stSizeInBytes == 0 ? 1 : stSizeInBytes;
        alignmentValue = stAlignment;
        return (*NiMemManager_ms_pkMemManager)->Allocate(sizeValue, alignmentValue, 7, false, 0, -1, 0);
    }

    sizeValue = stSizeInBytes;
    alignmentValue = stAlignment;
    return (*NiMemManager_ms_pkMemManager)->Reallocate(pvMem, sizeValue, alignmentValue, 8, false, (uint64_t)-1, 0, -1, 0);
}
}   // namespace f4m_141b3d830

// @f4 0x141b3d910
// _NiFree   nimemorydefines.cpp:192
namespace f4m_141b3d920 {
// What an allocation or release is for (Gamebryo).  src: Gamebryo NiMemManager
enum NiMemEventType {
    NI_UNKNOWN,
    NI_OPER_NEW,
    NI_OPER_NEW_ALIGNED,
    NI_OPER_DELETE,
    NI_OPER_DELETE_ALIGNED,
    NI_MALLOC,
    NI_REALLOC,
    NI_ALIGNEDMALLOC,
    NI_ALIGNEDREALLOC,
    NI_FREE,
    NI_ALIGNEDFREE
};

// Gamebryo's allocator interface: slot 2 releases memory.  src: Gamebryo NiAllocator
class NiAllocator {
public:
    virtual ~NiAllocator();
    virtual void* Allocate(size_t& sizeInBytes, size_t& alignment, NiMemEventType eventType, bool provideAccurateSizeOnDeallocate,
                           const char* file, int line, const char* function);
    virtual void Deallocate(void* memory, NiMemEventType eventType, size_t sizeInBytes);
};

// Gamebryo's memory manager: its allocator first.  src: Gamebryo NiMemManager
class NiMemManager {
public:
    NiAllocator* m_pkAllocator;
};

extern NiMemManager* NiMemManager_ms_pkMemManager;

// Releases memory from NiMalloc through the Gamebryo allocator (size unknown).  src: modding community (CommonLibF4 + Address Library)
void NiFree(void* memory)
{
    if (memory) {
        NiMemManager_ms_pkMemManager->m_pkAllocator->Deallocate(memory, NI_FREE, static_cast<size_t>(-1));
    }
}
}   // namespace f4m_141b3d920

// @f4 0x141b3d940
// _NiAlignedFree   nimemorydefines.cpp:205
namespace f4m_141b3d950 {
// src: reasoned; the global allocator interface (slots 2 and 5 free memory with a tag)
class Allocator_145b67290 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02(void* memory, unsigned int tag, long long size);
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05(void* memory, unsigned int tag, long long size);
};

extern Allocator_145b67290** NiMemManager_ms_pkMemManager;

// src: reasoned; frees the memory through slot 2 of the global allocator (tag 10, unknown size). Name unknown.
void _NiAlignedFree(void* memory)
{
    if (memory) {
        (*NiMemManager_ms_pkMemManager)->Slot02(memory, 10, -1);
    }
}
}   // namespace f4m_141b3d950

// @f4 0x141b3d970
// _NiExternalMalloc   nimemorydefines.cpp:220
namespace f4m_141b3d980 {
struct NiAllocator {
    virtual ~NiAllocator();
    virtual void* Allocate(uint64_t& stSizeInBytes, uint64_t& stAlignment, int32_t eEventType, bool bProvideAccurateSizeOnDeallocate, const char* pcFile, int32_t iLine, const char* pcFunction);
    virtual void Deallocate(void* pvMemory, int32_t eEventType, uint64_t stSizeInBytes);
    virtual void* Reallocate(void* pvMemory, uint64_t& stSizeInBytes, uint64_t& stAlignment, int32_t eEventType, bool bProvideAccurateSizeOnDeallocate, uint64_t stSizeCurrent, const char* pcFile, int32_t iLine, const int8_t* pcFunction);
    virtual void* ExternalAllocate(uint64_t& stSizeInBytes, uint64_t& stAlignment, int32_t eEventType, bool bProvideAccurateSizeOnDeallocate, const char* pcFile, int32_t iLine, const char* pcFunction);
};

struct NiMemManager {
    NiAllocator* m_pkAllocator;
};

extern NiMemManager* __restrict NiMemManager_ms_pkMemManager;

void* NiExternalMalloc(uint64_t stSizeInBytes)
{
    uint64_t sizeValue;
    uint64_t alignmentValue;
    uint64_t allocatorManager;
    uint64_t allocator;
    uint64_t vtable;

    sizeValue = stSizeInBytes == 0 ? 1 : stSizeInBytes;
    (&alignmentValue)[0] = 8;
    allocatorManager = (uint64_t)NiMemManager_ms_pkMemManager;
    allocator = *(uint64_t*)allocatorManager;
    vtable = *(uint64_t*)allocator;
    return ((NiAllocator*)allocator)->ExternalAllocate(sizeValue, alignmentValue, 11, false, 0, -1, 0);
}
}   // namespace f4m_141b3d980

// @f4 0x141b3d9d0
// _NiExternalAlignedMalloc   nimemorydefines.cpp:241
namespace f4m_141b3d9e0 {
class DispatchInterface141b3d9e0_4d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint32_t, uint8_t, uint64_t, uint32_t, uint64_t) = 0;
};

extern uint64_t NiMemManager_ms_pkMemManager;

uint64_t NiExternalAlignedMalloc(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    uint64_t outputValue2;
    outputValue1 = arg2;
    const uint64_t value2 = NiMemManager_ms_pkMemManager;
    outputValue2 = (arg1 == 0) ? static_cast<uint64_t>(1) : arg1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141b3d9e0_4d*>(value4)->Invoke(reinterpret_cast<uintptr_t>(&outputValue2), reinterpret_cast<uintptr_t>(&outputValue1), static_cast<uint32_t>(static_cast<uint64_t>(0) + 0xd), static_cast<uint8_t>(0), static_cast<uint64_t>(0), 0xffffffffu, static_cast<uint64_t>(0));
    return callResult1;
}
}   // namespace f4m_141b3d9e0

// @f4 0x141b3da30
// _NiExternalRealloc   nimemorydefines.cpp:256
#pragma push_macro("NI_MEM_ALIGNMENT_DEFAULT")
#pragma push_macro("NI_MEM_DEALLOC_SIZE_DEFAULT")
#pragma push_macro("NI_MEM_FILE_DEFAULT")
#pragma push_macro("NI_MEM_FUNCTION_DEFAULT")
#pragma push_macro("NI_MEM_LINE_DEFAULT")
namespace f4m_141b3da40 {
enum NiMemEventType {
    NI_UNKNOWN = 0,
    NI_EXTERNAL_MALLOC = 11,
    NI_EXTERNAL_REALLOC = 12,
    NI_EXTERNAL_FREE = 15,
};

#define NI_MEM_ALIGNMENT_DEFAULT 8
#define NI_MEM_DEALLOC_SIZE_DEFAULT static_cast<size_t>(-1)
#define NI_MEM_FILE_DEFAULT 0
#define NI_MEM_LINE_DEFAULT -1
#define NI_MEM_FUNCTION_DEFAULT 0

class NiAllocator {
public:
    virtual ~NiAllocator();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void* Allocate(size_t& stSizeInBytes, size_t& stAlignment, NiMemEventType eEventType,
                           bool bProvideAccurateSizeOnDeallocate, const char* pcFile, int iLine,
                           const char* pcFunction) = 0;
    virtual void Deallocate(void* pvMemory, NiMemEventType eEventType, size_t stSizeInBytes) = 0;
    virtual void* Reallocate(void* pvMemory, size_t& stSizeInBytes, size_t& stAlignment, NiMemEventType eEventType,
                             bool bProvideAccurateSizeOnDeallocate, size_t stSizeCurrent, const char* pcFile,
                             int iLine, const char* pcFunction) = 0;
};

class NiMemManager {
public:
    static NiMemManager* GetMemManager();

    void Deallocate(void* pvMem, NiMemEventType eEventType, size_t stSizeInBytes = NI_MEM_DEALLOC_SIZE_DEFAULT) {
        m_pkAllocator->Deallocate(pvMem, eEventType, stSizeInBytes);
    }

    void* Reallocate(void* pvMem, size_t stSizeInBytes, size_t stAlignment, NiMemEventType eEventType,
                     bool bProvideAccurateSizeOnDeallocate, size_t stSizeCurrent,
                     const char* pcFile = NI_MEM_FILE_DEFAULT, int iLine = NI_MEM_LINE_DEFAULT,
                     const char* pcFunction = NI_MEM_FUNCTION_DEFAULT) {
        return m_pkAllocator->Reallocate(pvMem, stSizeInBytes, stAlignment, eEventType,
                                         bProvideAccurateSizeOnDeallocate, stSizeCurrent, pcFile, iLine, pcFunction);
    }

    NiAllocator* m_pkAllocator;
};

// The memory manager instance (uninitialized data, set at runtime).
extern NiMemManager* NiMemManager_ms_pkMemManager;

inline NiMemManager* NiMemManager::GetMemManager() { return NiMemManager_ms_pkMemManager; }

void* _NiExternalMalloc(size_t stSizeInBytes);

inline void _NiExternalFree(void* pvMem) {
    if (pvMem == 0) {
        return;
    }
    NiMemManager::GetMemManager()->Deallocate(pvMem, NI_EXTERNAL_FREE);
}

// src: PC_PDB_2019 0x141b3da40
void* _NiExternalRealloc(void* pvMem, size_t stSizeInBytes) {
    if (stSizeInBytes == 0 && pvMem != 0) {
        _NiExternalFree(pvMem);
        return 0;
    } else if (pvMem == 0) {
        return _NiExternalMalloc(stSizeInBytes);
    }

    size_t stAlignment = NI_MEM_ALIGNMENT_DEFAULT;
    return NiMemManager::GetMemManager()->Reallocate(pvMem, stSizeInBytes, stAlignment, NI_EXTERNAL_REALLOC, false,
                                                     NI_MEM_DEALLOC_SIZE_DEFAULT);
}
}   // namespace f4m_141b3da40
#pragma pop_macro("NI_MEM_ALIGNMENT_DEFAULT")
#pragma pop_macro("NI_MEM_DEALLOC_SIZE_DEFAULT")
#pragma pop_macro("NI_MEM_FILE_DEFAULT")
#pragma pop_macro("NI_MEM_FUNCTION_DEFAULT")
#pragma pop_macro("NI_MEM_LINE_DEFAULT")

// @f4 0x141b3dae0
// _NiExternalAlignedRealloc   nimemorydefines.cpp:287
namespace f4m_141b3daf0 {
// src: PC_PDB_2019 0x141b3daf0
// Gamebryo realloc for aligned memory owned outside the engine: a zero size frees, a null block allocates,
// anything else reallocates through the memory manager's allocator.

enum NiMemEventType
{
    NI_EXTERNALALIGNEDMALLOC = 13,
    NI_EXTERNALALIGNEDREALLOC = 14,
    NI_EXTERNALALIGNEDFREE = 16
};

class NiAllocator
{
public:
    virtual ~NiAllocator();
    virtual void* Allocate(size_t& stSizeInBytes, size_t& stAlignment, NiMemEventType eEventType,
        bool bProvideAccurateSizeOnDeallocate, const char* pcFile, int iLine, const char* pcFunction);
    virtual void Deallocate(void* pvMemory, NiMemEventType eEventType, size_t stSizeInBytes);
    virtual void* Reallocate(void* pvMemory, size_t& stSizeInBytes, size_t& stAlignment,
        NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate, size_t stSizeCurrent,
        const char* pcFile, int iLine, const char* pcFunction);
    virtual void* ExternalAllocate(size_t& stSizeInBytes, size_t& stAlignment, NiMemEventType eEventType,
        bool bProvideAccurateSizeOnDeallocate, const char* pcFile, int iLine, const char* pcFunction);
    virtual void ExternalDeallocate(void* pvMemory, NiMemEventType eEventType, size_t stSizeInBytes);
    virtual void* ExternalReallocate(void* pvMemory, size_t& stSizeInBytes, size_t& stAlignment,
        NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate, size_t stSizeCurrent,
        const char* pcFile, int iLine, const char* pcFunction);
};

class NiMemManager
{
public:
    static NiMemManager& GetMemManager();

    void* ExternalAllocate(size_t stSizeInBytes, size_t stAlignment, NiMemEventType eEventType,
        bool bProvideAccurateSizeOnDeallocate, const char* pcFile, int iLine, const char* pcFunction)
    {
        if (stSizeInBytes == 0)
            stSizeInBytes = 1;
        return m_pkAllocator->ExternalAllocate(stSizeInBytes, stAlignment, eEventType,
            bProvideAccurateSizeOnDeallocate, pcFile, iLine, pcFunction);
    }

    void* ExternalReallocate(void* pvMemory, size_t stSizeInBytes, size_t stAlignment, NiMemEventType eEventType,
        bool bProvideAccurateSizeOnDeallocate, size_t stSizeCurrent, const char* pcFile, int iLine,
        const char* pcFunction)
    {
        return m_pkAllocator->ExternalReallocate(pvMemory, stSizeInBytes, stAlignment, eEventType,
            bProvideAccurateSizeOnDeallocate, stSizeCurrent, pcFile, iLine, pcFunction);
    }

    NiAllocator* m_pkAllocator;
};

extern NiMemManager* NiMemManager_ms_pkMemManager;   // NiMemManager::ms_pkMemManager

inline NiMemManager& NiMemManager::GetMemManager()
{
    return *NiMemManager_ms_pkMemManager;
}

inline void* _NiExternalAlignedMalloc141b3daf0(size_t stSizeInBytes, size_t stAlignment)
{
    return NiMemManager::GetMemManager().ExternalAllocate(stSizeInBytes, stAlignment,
        NI_EXTERNALALIGNEDMALLOC, false, 0, -1, 0);
}

inline void _NiExternalAlignedFree141b3daf0(void* pvMemory)
{
    NiMemManager::GetMemManager().m_pkAllocator->ExternalDeallocate(pvMemory, NI_EXTERNALALIGNEDFREE,
        (size_t)-1);
}

void* _NiExternalAlignedRealloc(void* pvMem, size_t stSizeInBytes, size_t stAlignment)
{
    if (stSizeInBytes == 0 && pvMem != 0)
    {
        _NiExternalAlignedFree141b3daf0(pvMem);
        return 0;
    }
    else if (pvMem == 0)
    {
        return _NiExternalAlignedMalloc141b3daf0(stSizeInBytes, stAlignment);
    }

    return NiMemManager::GetMemManager().ExternalReallocate(pvMem, stSizeInBytes, stAlignment,
        NI_EXTERNALALIGNEDREALLOC, false, (size_t)-1, 0, -1, 0);
}
}   // namespace f4m_141b3daf0

// @f4 0x141b3dbd0
// _NiExternalFree   nimemorydefines.cpp:312
namespace f4m_141b3dbe0 {
// src: reasoned; the global allocator interface (slots 2 and 5 free memory with a tag)
class Allocator_145b67290 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02(void* memory, unsigned int tag, long long size);
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05(void* memory, unsigned int tag, long long size);
};

extern Allocator_145b67290** NiMemManager_ms_pkMemManager;

// src: reasoned; frees the memory through slot 5 of the global allocator (tag 15, unknown size). Name unknown.
void _NiExternalAlignedFree(void* memory)
{
    if (memory) {
        (*NiMemManager_ms_pkMemManager)->Slot05(memory, 15, -1);
    }
}
}   // namespace f4m_141b3dbe0

// @f4 0x141b3dc00
// _NiExternalAlignedFree   nimemorydefines.cpp:324
namespace f4m_141b3dc10 {
// src: reasoned; the global allocator interface (slots 2 and 5 free memory with a tag)
class Allocator_145b67290 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02(void* memory, unsigned int tag, long long size);
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05(void* memory, unsigned int tag, long long size);
};

extern Allocator_145b67290** NiMemManager_ms_pkMemManager;

// src: reasoned; frees the memory through slot 5 of the global allocator (tag 16, unknown size). Name unknown.
void _NiExternalAlignedFree(void* memory)
{
    if (memory) {
        (*NiMemManager_ms_pkMemManager)->Slot05(memory, 16, -1);
    }
}
}   // namespace f4m_141b3dc10

// @f4 0x141b3dc30
// NiMemManager::Allocate   nimemmanager.inl:31
namespace f4m_141b3dc40 {
struct Object;
class Type1_0;

struct Object
{
	Type1_0* p0;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1(void*, void*, unsigned __int64, unsigned char, unsigned __int64, unsigned int, unsigned __int64);
};



void NiMemManager_Allocate(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned char auiArg4, unsigned __int64 auiArg5, unsigned int auiArg6, unsigned __int64 auiArg7)
{
	apThis->p0->V1(&auiArg1, &auiArg2, auiArg3, (unsigned char)((unsigned char)auiArg4), auiArg5, (unsigned int)auiArg6, auiArg7);
}
}   // namespace f4m_141b3dc40

// @f4 0x141b3dc90
// NiMemManager::AllocateExternal   nimemmanager.inl:78
namespace f4m_141b3dca0 {
class ForwardedInterface141b3dca0
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Forward(void* const& first, void* const& second, void* third, bool flag, void* fifth, uint32_t sixth,
                         void* seventh);
};

struct ForwardingWrapper141b3dca0 {
    ForwardedInterface141b3dca0* target;
};

// Forwards the call to the wrapped interface, passing the first two arguments by reference.
void NiMemManager_AllocateExternal(ForwardingWrapper141b3dca0* wrapper, void* first, void* second, void* third, bool flag, void* fifth,
                   uint32_t sixth, void* seventh)
{
    wrapper->target->Forward(first, second, third, flag, fifth, sixth, seventh);
}
}   // namespace f4m_141b3dca0

// @f4 0x141b3dd20
// NiMemManager::Reallocate   nimemmanager.inl:51
namespace f4m_141b3dd30 {
struct Object;
class Type1_0;

struct Object
{
	Type1_0* p0;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3(unsigned __int64, void*, void*, unsigned int, unsigned char, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);
};



void NiMemManager_Reallocate(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned char auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7, unsigned int auiArg8, unsigned __int64 auiArg9)
{
	apThis->p0->V3(auiArg1, &auiArg2, &auiArg3, (unsigned int)auiArg4, (unsigned char)((unsigned char)auiArg5), auiArg6, auiArg7, (unsigned int)auiArg8, auiArg9);
}
}   // namespace f4m_141b3dd30

// @f4 0x141b3dd90
// NiMemManager::ReallocateExternal   nimemmanager.inl:98
namespace f4m_141b3dda0 {
struct Object;
class Type1_0;

struct Object
{
	Type1_0* p0;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6(unsigned __int64, void*, void*, unsigned int, unsigned char, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);
};



void NiMemManager_ReallocateExternal(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned char auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7, unsigned int auiArg8, unsigned __int64 auiArg9)
{
	apThis->p0->V6(auiArg1, &auiArg2, &auiArg3, (unsigned int)auiArg4, (unsigned char)((unsigned char)auiArg5), auiArg6, auiArg7, (unsigned int)auiArg8, auiArg9);
}
}   // namespace f4m_141b3dda0
