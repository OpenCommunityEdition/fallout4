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

// @f4 0x1402f8a00
// ConcreteFormFactory<BGSOutfit,128>::ConcreteFormFactory<BGSOutfit,128>   tesform.h:206
namespace f4m_1402f8a10 {
class TESForm;
class BGSOutfit;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSOutfit, 128>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(128, this);
}
}   // namespace f4m_1402f8a10

// @f4 0x1402f8a70
// ConcreteFormFactory<BGSOutfit,128>::~ConcreteFormFactory<BGSOutfit,128>   tesform.h:207
namespace f4m_1402f8a80 {
class TESForm;
class BGSOutfit;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSOutfit, 128>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(128);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1402f8a80

// @f4 0x1402f8ad0
// ConcreteFormFactory<BGSOutfit,128>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402f8ae0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSOutfit;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSOutfit, 128>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSOutfit, 128>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSOutfit, 128>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402f8ae0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402f8b40
// ConcreteObjectFormFactory<BGSOutfit,128,83,1>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402f8b50 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSOutfit;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSOutfit, 128>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSOutfit, 128>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSOutfit, 128>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402f8b50
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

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

// @f4 0x1402f8c10
// BSTArray<TESForm *,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_1402f8c20 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_1402f8c20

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

// @f4 0x1402f8d00
// ConcreteFormFactory<BGSOutfit,128>::GetFormID   tesform.h:219
namespace f4m_1402f8d10 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSOutfit factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSOutfitFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x80);
}
}   // namespace f4m_1402f8d10

// @f4 0x1402f8d10
// ConcreteFormFactory<BGSOutfit,128>::GetFormName   tesform.h:215
namespace f4m_1402f8d20 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402f8d20

// @f4 0x1402f8d20
// ConcreteObjectFormFactory<BGSOutfit,128,83,1>::GetObjectCategory   tesform.h:235
namespace f4m_1402f8d30 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSOutfit factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSOutfitFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace f4m_1402f8d30

// @f4 0x1402f8d30
// ConcreteObjectFormFactory<BGSOutfit,128,83,1>::GetObjectName   tesform.h:233
namespace f4m_1402f8d40 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402f8d40

// @f4 0x1402f8d40
// ConcreteObjectFormFactory<BGSOutfit,128,83,1>::GetObjectType   tesform.h:234
namespace f4m_1402f8d50 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSOutfit factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSOutfitFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x53);
}
}   // namespace f4m_1402f8d50

// @f4 0x1402f8d50
// BSTArray<TESForm *,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_1402f8d60 {
struct UnknownRecord
{
    __int64 unk00;
    int unk08;
};
int BSTArray_QAllocSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1402f8d60

// @f4 0x1402f8d60
// BSTArray<TESForm *,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1402f8d70 {
struct TESForm;  // TESForm
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void TESFormPtrArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, sizeof(TESForm*));
}
}   // namespace f4m_1402f8d70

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
