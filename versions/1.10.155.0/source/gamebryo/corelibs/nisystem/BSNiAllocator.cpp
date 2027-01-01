#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x141b3f420
// BSNiAllocator::BSNiAllocator   bsniallocator.cpp:21
namespace f4m_141b3f430 {
struct DispatchObject141b3f430 { const void* dispatch; };
extern const char DAT_142e0f1b8[];

DispatchObject141b3f430* BSNiAllocator_ctor(DispatchObject141b3f430* self)
{
    self->dispatch = DAT_142e0f1b8;
    return self;
}
}   // namespace f4m_141b3f430

// @f4 0x141b3f440
// BSNiAllocator::~BSNiAllocator   bsniallocator.cpp:26
namespace f4m_141b3f450 {
// src: RTTI
class NiAllocator
{
public:
    NiAllocator() {}
    virtual ~NiAllocator();

    void BSNiAllocator_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void NiAllocator::BSNiAllocator_dtor()
{
    this->NiAllocator::NiAllocator();
}
}   // namespace f4m_141b3f450

// @f4 0x141b3f460
// BSNiAllocator::Allocate   bsniallocator.cpp:33
namespace f4m_141b3f470 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// The CRT memset linked into the game.
void memset_f(void* destination, int value, size_t size);

inline void EnsureHeap141b3f470()
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
}

// Stand-in for BSNiAllocator.
struct NiAllocator141b3f470 {
    void* BSNiAllocator_Allocate(size_t& size, uint32_t& alignment, uint32_t eventType);
};

// src: RTTI - BSNiAllocator, virtual function slot 1 (Allocate): zeroed memory from the game heap, aligned for
// aligned-allocation events (7).
void* NiAllocator141b3f470::BSNiAllocator_Allocate(size_t& size, uint32_t& alignment, uint32_t eventType)
{
    void* memory;
    if (eventType == 7)
    {
        EnsureHeap141b3f470();
        memory = MemoryManager_Allocate(DAT_1438cc980, size, alignment, true);
    }
    else
    {
        EnsureHeap141b3f470();
        memory = MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
    }
    memset_f(memory, 0, size);
    return memory;
}
}   // namespace f4m_141b3f470

// @f4 0x141b3f4f0
// BSNiAllocator::Deallocate   bsniallocator.cpp:60
namespace f4m_141b3f500 {
extern char DAT_1438cc980[];      // cbuffer
extern uint32_t DAT_1438cce00;    // uiinitFence

class MemoryManager {
public:
    void Deallocate(void*, bool) throw();
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }
protected:
    static void UpdateInitState(char*, uint32_t*) throw();
};

enum NiMemEventType { NI_UNKNOWN = 0, NI_ALIGNED_DEALLOC = 10 };

class NiAllocator
{
public:
    virtual ~NiAllocator();
    virtual void* Allocate(unsigned __int64 stSizeInBytes, NiMemEventType eEventType);
    virtual void Deallocate(void* pvMemory, NiMemEventType eEventType, unsigned __int64 stSizeInBytes);
};

class BSNiAllocator : public NiAllocator
{
public:
    virtual void Deallocate(void* pvMemory, NiMemEventType eEventType, unsigned __int64 stSizeInBytes);
};

// src: PC_PDB_2019 0x141b3f500
void BSNiAllocator::Deallocate(void* pvMemory, NiMemEventType eEventType, unsigned __int64 stSizeInBytes)
{
    if (eEventType == 10)
        MemoryManager::GetSingleton().Deallocate(pvMemory, true);
    else
        MemoryManager::GetSingleton().Deallocate(pvMemory, false);
}
}   // namespace f4m_141b3f500

// @f4 0x141b3f560
// BSNiAllocator::Reallocate   bsniallocator.cpp:78
namespace f4m_141b3f570 {
// src: PC_PDB_2019 0x141b3f570 (function name, parameter names)
// src: PDB 1.10.155 (class, method, parameter and enumerator names, slots)

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PDB 1.10.155 (Instance, Reallocate, UpdateInitState and their parameters); the main heap's instance buffer and
// init fence are the placeholders of Instance's statics. Reallocate is protected (its decorated name in the shared map
// says so), so the Gamebryo allocator that calls it is a friend.
class MemoryManager
{
    friend class BSNiAllocator;

public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    void* Reallocate(void* apOldMem, unsigned __int64 auiNewSize, unsigned int auiAlignment, bool abAlignmentRequired);
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};

// src: PDB 1.10.155 (the enumerators)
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
    NI_ALIGNEDFREE = 10,
    NI_EXTERNAL_MALLOC = 11,
    NI_EXTERNAL_REALLOC = 12,
    NI_EXTERNAL_ALIGNEDMALLOC = 13,
    NI_EXTERNAL_ALGINEDREALLOC = 14,
    NI_EXTERNAL_FREE = 15,
    NI_EXTERNAL_ALIGNEDFREE = 0x10
};

// src: PDB 1.10.155 (slots 0-3)
class NiAllocator
{
public:
    virtual ~NiAllocator();
    virtual void* Allocate(unsigned __int64&, unsigned __int64&, NiMemEventType, bool, const char*, int,
                           const char*) = 0;
    virtual void Deallocate(void*, NiMemEventType, unsigned __int64) = 0;
    virtual void* Reallocate(void*, unsigned __int64&, unsigned __int64&, NiMemEventType, bool, unsigned __int64,
                             const char*, int, const char*) = 0;
};

class BSNiAllocator : public NiAllocator
{
public:
    virtual void* Reallocate(void* pvMemory, unsigned __int64& stSizeInBytes, unsigned __int64& stAlignment,
                             NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate,
                             unsigned __int64 stSizeCurrent, const char* pcFile, int iLine, const char* pcFunction);
};

// Reallocates through the game's memory manager: aligned when Gamebryo asks for an aligned reallocation, otherwise
// with the default alignment.
void* BSNiAllocator::Reallocate(void* pvMemory, unsigned __int64& stSizeInBytes, unsigned __int64& stAlignment,
                                NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate,
                                unsigned __int64 stSizeCurrent, const char* pcFile, int iLine, const char* pcFunction)
{
    if (eEventType == NI_ALIGNEDREALLOC)
        return MemoryManager::Instance().Reallocate(pvMemory, stSizeInBytes, static_cast<unsigned int>(stAlignment), true);
    return MemoryManager::Instance().Reallocate(pvMemory, stSizeInBytes, 0, false);
}
}   // namespace f4m_141b3f570

// @f4 0x141b3f600
// BSNiAllocator::AllocateExternal   bsniallocator.cpp:102
namespace f4m_141b3f610 {
// The engine memory manager and its one-time-init state.  src: reasoned name
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

// Brings the memory manager up the first time it is used.  src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);

// Allocates a block from the memory manager.  src: reasoned name
extern "C" void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name — allocates a zeroed block for the caller, aligned for the
// aligned-allocation request type.
void* BSNiAllocator_AllocateExternal(void* unused, size_t* pSize, uint32_t* pAlignment, uint32_t type)
{
    void* memory;

    if (type == 0xd)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        memory = MemoryManager_Allocate(DAT_1438cc980, *pSize, *pAlignment, true);
    }
    else
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        memory = MemoryManager_Allocate(DAT_1438cc980, *pSize, 0, false);
    }

    memset(memory, 0, *pSize);
    return memory;
}
}   // namespace f4m_141b3f610

// @f4 0x141b3f690
// BSNiAllocator::DeallocateExternal   bsniallocator.cpp:129
namespace f4m_141b3f6a0 {
class MemoryManager;
MemoryManager& GetMemoryManager();
class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
    friend MemoryManager& GetMemoryManager();
public:
    void Deallocate(void* apMemory, bool abAligned);
};
extern char DAT_1438cc980[];       // MemoryManager singleton buffer
extern uint32_t DAT_1438cce00;     // MemoryManager init fence
inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}
enum NiMemEventType { NI_UNKNOWN, NI_OPER_NEW, NI_OPER_NEW_ARRAY, NI_OPER_DELETE, NI_OPER_DELETE_ARRAY, NI_MALLOC, NI_REALLOC, NI_FREE, NI_CALLOC, NI_ALIGNEDMALLOC, NI_ALIGNEDREALLOC, NI_ALIGNEDFREE, NI_EXTERNALALLOC, NI_EXTERNALFREE, NI_EXT14, NI_EXT15, NI_ALIGNEDEXTERNALFREE };
class BSNiAllocator {
public:
    virtual void DeallocateExternal(void* pvMemory, NiMemEventType eEventType, size_t stSizeInBytes);
};

// src: PC_PDB_2019 0x141b3f6a0
void BSNiAllocator::DeallocateExternal(void* pvMemory, NiMemEventType eEventType, size_t) {
    if (eEventType == NI_ALIGNEDEXTERNALFREE)
        GetMemoryManager().Deallocate(pvMemory, true);
    else
        GetMemoryManager().Deallocate(pvMemory, false);
}
}   // namespace f4m_141b3f6a0

// @f4 0x141b3f700
// BSNiAllocator::ReallocateExternal   bsniallocator.cpp:147
namespace f4m_141b3f710 {
enum NiMemEventType
{
    NI_UNKNOWN = 0,
    NI_EXTERNAL_ALIGNEDREALLOC = 14
};

struct MemoryManager
{
    static void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initState);
    void* MemoryManager_Reallocate(void* memory, uint64_t size, uint32_t alignment, bool alignmentRequired);
};

extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class BSNiAllocator
{
public:
    virtual void* ReallocateExternal(void* pvMemory, unsigned __int64& stSizeInBytes, unsigned __int64& stAlignment, NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate, unsigned __int64 stSizeCurrent, char const* pcFile, int iLine, char const* pcFunction);
};

// src: PC_PDB_2019 0x141b3f710
void* BSNiAllocator::ReallocateExternal(void* pvMemory, unsigned __int64& stSizeInBytes, unsigned __int64& stAlignment, NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate, unsigned __int64 stSizeCurrent, char const* pcFile, int iLine, char const* pcFunction)
{
    if (eEventType == NI_EXTERNAL_ALIGNEDREALLOC)
        return GetMemoryManager().MemoryManager_Reallocate(pvMemory, stSizeInBytes, (uint32_t)stAlignment, true);
    return GetMemoryManager().MemoryManager_Reallocate(pvMemory, stSizeInBytes, 0, false);
}
}   // namespace f4m_141b3f710

// @f4 0x141b3f7a0
// BSNiAllocator::Initialize   bsniallocator.cpp:170
namespace f4m_141b3f7b0 {
class BSNiAllocator;

void BSNiAllocator_Initialize(BSNiAllocator*)
{
}
}   // namespace f4m_141b3f7b0

// @f4 0x141b3f7b0
// BSNiAllocator::Shutdown   bsniallocator.cpp:176
namespace f4m_141b3f7c0 {
class BSNiAllocator;

void BSNiAllocator_Shutdown(BSNiAllocator*)
{
}
}   // namespace f4m_141b3f7c0

// @f4 0x141b3f7c0
// BSNiAllocator::VerifyAddress   bsniallocator.cpp:182
namespace f4m_141b3f7d0 {
class BSNiAllocator;

bool BSNiAllocator_VerifyAddress(const BSNiAllocator*)
{
    return true;
}
}   // namespace f4m_141b3f7d0

// @f4 0x141b3f7d0
// NiAllocator::NiAllocator
namespace f4m_141b3f7e0 {
struct DispatchObject141b3f7e0 { const void* dispatch; };
extern const char DAT_142e0f158[];

DispatchObject141b3f7e0* NiAllocator_ctor(DispatchObject141b3f7e0* self)
{
    self->dispatch = DAT_142e0f158;
    return self;
}
}   // namespace f4m_141b3f7e0

// @f4 0x141b3f7e0
// NiAllocator::~NiAllocator   niallocator.h:29
namespace f4m_141b3f7f0 {
// src: RTTI
class NiAllocator
{
public:
    NiAllocator() {}
    virtual ~NiAllocator();

    void NiAllocator_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void NiAllocator::NiAllocator_dtor()
{
    this->NiAllocator::NiAllocator();
}
}   // namespace f4m_141b3f7f0

// @f4 0x141b3f7f0
// BSNiAllocator::`scalar deleting destructor'
namespace f4m_141b3f800 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVNiAllocator@@)
class NiAllocator {
public:
    virtual ~NiAllocator() {}
};

// src: RTTI (.?AVBSNiAllocator@@)
class BSNiAllocator : public NiAllocator {
public:
    virtual ~BSNiAllocator() {}
};

// src: RTTI (slot 0 of BSNiAllocator's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSNiAllocator* object, unsigned int flags)
{
    object->BSNiAllocator::~BSNiAllocator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b3f800

// @f4 0x141b3f840
// NiAllocator::`scalar deleting destructor'
namespace f4m_141b3f850 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVNiAllocator@@)
class NiAllocator {
public:
    virtual ~NiAllocator() {}
};

// src: RTTI (slot 0 of NiAllocator's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiAllocator* object, unsigned int flags)
{
    object->NiAllocator::~NiAllocator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b3f850

// @f4 0x141b3f890
// MemoryManager::ReallocateAligned   memorymanager.h:172
namespace f4m_141b3f8a0 {
void MemoryManager_Reallocate(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void MemoryManager_ReallocateAligned(void* first, void* second, void* third, void* fourth)
{
    MemoryManager_Reallocate(first, second, third, fourth, 1);
}
}   // namespace f4m_141b3f8a0
