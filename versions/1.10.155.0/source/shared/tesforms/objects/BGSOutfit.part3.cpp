#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x1402f83b0
// BGSOutfit::BGSOutfit   bgsoutfit.cpp:30
namespace f4m_1402f83c0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1402f83c0 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1402f83c0() throw() {}
};

class TESForm_FUN_140151e30
{
public:
    TESForm_FUN_140151e30() throw();
    virtual ~TESForm_FUN_140151e30();

    char pad08[0x1A - 0x8];
    uint8_t formType;           // 0x1A
    char pad1B[0x20 - 0x1B];
};

void TESForm_InitializeData(void* form) throw();

class BGSOutfit : public TESForm_FUN_140151e30
{
public:
    BGSOutfit();
    virtual ~BGSOutfit();

    BSTArray_1402f83c0<void*> items;    // 0x20
};

BGSOutfit::BGSOutfit()
{
    TESForm_InitializeData(this);
    formType = 0x80;
}
}   // namespace f4m_1402f83c0

// @f4 0x1402f89b0
// AllocateSufficient<TESForm *,BSTArrayHeapAllocator>   bstarrayalg.h:162
namespace f4m_1402f89c0 {
struct EightByteArrayStorage {
    uint64_t* data;
    uint32_t capacity;
};
struct EightByteArray : EightByteArrayStorage {
    uint32_t size;
};
struct HeapAllocatorView {
    const void* dispatch;
    EightByteArray* array;
};
extern "C" const void* const DAT_142c4a948[];
extern "C" bool BSTArrayBase_SetAllocSize(uint32_t* size, HeapAllocatorView* allocator,
                              uint32_t capacity, uint32_t requested, uint32_t elementSize);

extern "C" void AllocateSufficient_f(EightByteArray* array, uint32_t additional)
{
    const uint32_t requested = array->size + additional;
    if (requested > array->capacity) {
        HeapAllocatorView allocator = { DAT_142c4a948, array };
        BSTArrayBase_SetAllocSize(&array->size, &allocator, array->capacity, requested, sizeof(uint64_t));
    }
}
}   // namespace f4m_1402f89c0

// @f4 0x1402f8bb0
// BGSOutfit::`scalar deleting destructor'
namespace f4m_1402f8bc0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSOutfit_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSOutfit_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSOutfit_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402f8bc0

// @f4 0x1402f8c70
// ConcreteFormFactory<BGSOutfit,128>::Create   tesform.h:210
namespace f4m_1402f8c80 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1402f8c80 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1402f8c80() throw() {}
};

class TESForm_FUN_140151e30
{
public:
    TESForm_FUN_140151e30() throw();
    virtual ~TESForm_FUN_140151e30();

    char pad08[0x1A - 0x8];
    uint8_t formType;           // 0x1A
    char pad1B[0x20 - 0x1B];
};

void TESForm_InitializeData(void* form) throw();

class BGSOutfit : public TESForm_FUN_140151e30
{
public:
    BGSOutfit() throw()
    {
        TESForm_InitializeData(this);
        formType = 0x80;
    }
    virtual ~BGSOutfit();

    BSTArray_1402f8c80<void*> items;    // 0x20
};

BGSOutfit* ConcreteFormFactory_Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x38, 0, false);
    return memory ? new (memory) BGSOutfit() : 0;
}
}   // namespace f4m_1402f8c80

// @f4 0x1429c2160
// `anonymous namespace'::`dynamic initializer for 'sOutfitFactory''   bgsoutfit.cpp:24
namespace f4m_1429c2170 {
extern void* sOutfitFactory_f;
extern void* DAT_142c72218[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sOutfitFactory();
int atexit_f(void (*apFunc)());

void init_sOutfitFactory()
{
	IFormFactory_RegisterFormFactory(0x80, &sOutfitFactory_f);
	sOutfitFactory_f = DAT_142c72218;
	atexit_f(destroy_sOutfitFactory);
}
}   // namespace f4m_1429c2170
