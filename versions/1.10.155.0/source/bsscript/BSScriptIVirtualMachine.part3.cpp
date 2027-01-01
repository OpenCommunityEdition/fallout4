#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <stdlib.h>
#include "MemoryManager.h"

// @f4 0x1426fceb0
// BSScript::ZeroFunctionArguments   bsscriptivirtualmachine.cpp:19
namespace f4m_1426fcec0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void DestructItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
    }

    void Clear(bool freeMemory)
    {
        if (this->data) {
            DestructItems(0, size);
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T();
        }
    }

    bool SetSize(uint32_t newSize)
    {
        bool result = true;
        if (newSize == 0) {
            Clear(false);
        } else if (newSize != size) {
            if (newSize > this->capacity) {
                if (this->capacity == 0) {
                    result = this->Allocate(newSize, sizeof(T));
                } else {
                    result = this->Reallocate(newSize, size, 0, 0, sizeof(T));
                }
                if (!result) {
                    return false;
                }
                ConstructDefaultItems(size, newSize - size);
            } else if (newSize < size) {
                DestructItems(newSize, size - newSize);
            } else {
                ConstructDefaultItems(size, newSize - size);
            }
        }
        size = newSize;
        return result;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

namespace BSScript
{
    class Variable
    {
    public:
        ~Variable() { Cleanup(); }

    private:
        void Cleanup();

        uint64_t varType;  // 00
        uint64_t value;    // 08
    };

    bool ZeroFunctionArguments(BSScrapArray<Variable>& args);
}

// src: PC_PDB_2019 0x1426fcec0
bool BSScript::ZeroFunctionArguments(BSScrapArray<Variable>& args)
{
    return args.SetSize(0);
}
}   // namespace f4m_1426fcec0

// @f4 0x1426fcf20
// BSScript::IClientVM::~IClientVM   bsscriptivirtualmachine.cpp:24
namespace f4m_1426fcf30 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142d92450[];
}

void BSScript_IClientVM_dtor(void* self)
{
    *(void**)self = DAT_142d92450;
}
}   // namespace f4m_1426fcf30

// @f4 0x1426fcf40
// BSScript::IStackCallbackSaveInterface::~IStackCallbackSaveInterface   bsscriptivirtualmachine.cpp:26
namespace f4m_1426fcf50 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142d92470[];
}

void BSScript_IStackCallbackSaveInterface_dtor(void* self)
{
    *(void**)self = DAT_142d92470;
}
}   // namespace f4m_1426fcf50

// @f4 0x1426fcf60
// BSScript::ISavePatcherInterface::~ISavePatcherInterface   bsscriptivirtualmachine.cpp:28
namespace f4m_1426fcf70 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142d92490[];
}

void BSScript_ISavePatcherInterface_dtor(void* self)
{
    *(void**)self = DAT_142d92490;
}
}   // namespace f4m_1426fcf70

// @f4 0x1426fcf80
// BSScript::ITypeLinkedCallback::~ITypeLinkedCallback   bsscriptivirtualmachine.cpp:30
namespace f4m_1426fcf90 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14307a8a0[];
}

void BSScript_ITypeLinkedCallback_dtor(void* self)
{
    *(void**)self = DAT_14307a8a0;
}
}   // namespace f4m_1426fcf90

// @f4 0x1426fcfa0
// BSScript::IVMSaveLoadInterface::~IVMSaveLoadInterface   bsscriptivirtualmachine.cpp:32
namespace f4m_1426fcfb0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14307a8b8[];
}

void BSScript_IVMSaveLoadInterface_dtor(void* self)
{
    *(void**)self = DAT_14307a8b8;
}
}   // namespace f4m_1426fcfb0

// @f4 0x1426fcfc0
// BSScript::IVMDebugInterface::~IVMDebugInterface   bsscriptivirtualmachine.cpp:34
namespace f4m_1426fcfd0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14307a990[];
}

void BSScript_IVMDebugInterface_dtor(void* self)
{
    *(void**)self = DAT_14307a990;
}
}   // namespace f4m_1426fcfd0

// @f4 0x1426fcfe0
// BSScript::IVirtualMachine::~IVirtualMachine   bsscriptivirtualmachine.cpp:36
namespace f4m_1426fcff0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14307a9c8[];
}

void BSScript_IVirtualMachine_dtor(void* self)
{
    *(void**)self = DAT_14307a9c8;
}
}   // namespace f4m_1426fcff0

// @f4 0x1426fd1a0
// BSScript::ITypeLinkedCallback::`scalar deleting destructor'
namespace f4m_1426fd1b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14307a8a0[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSScript_ITypeLinkedCallback_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_14307a8a0;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1426fd1b0

// @f4 0x1426fd1f0
// BSScript::IVMDebugInterface::`scalar deleting destructor'
namespace f4m_1426fd200 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_14307a990[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink1426fd200 {
    const void* const* vftable;

    EventSink1426fd200* BSScript_IVMDebugInterface_scalar_deleting_destructor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink1426fd200* EventSink1426fd200::BSScript_IVMDebugInterface_scalar_deleting_destructor(uint32_t flags)
{
    vftable = DAT_14307a990;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1426fd200

// @f4 0x1426fd240
// BSScript::IVMSaveLoadInterface::`scalar deleting destructor'
namespace f4m_1426fd250 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14307a8b8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSScript_IVMSaveLoadInterface_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_14307a8b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1426fd250

// @f4 0x1426fd290
// BSScript::IVirtualMachine::`scalar deleting destructor'
namespace f4m_1426fd2a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14307a9c8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSScript_IVirtualMachine_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_14307a9c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1426fd2a0

// @f4 0x142b479e0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142b479f0 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142b479f0

// @f4 0x142b47a10
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142b47a20 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142b47a20

// @f4 0x142b47a40
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142b47a50 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142b47a50

// @f4 0x142b47a70
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142b47a80 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142b47a80

// @f4 0x142b47aa0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142b47ab0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142b47ab0

// @f4 0x142c07430
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142c07440 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142c07440

// @f4 0x142c07440
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142c07450 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142c07450

// @f4 0x142c07450
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142c07460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142c07460

// @f4 0x142c07460
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142c07470 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142c07470

// @f4 0x142c07470
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142c07480 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142c07480
