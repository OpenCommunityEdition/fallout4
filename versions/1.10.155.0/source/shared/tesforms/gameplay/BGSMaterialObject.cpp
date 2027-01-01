#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1404b1690
// BGSMaterialObject::BGSMaterialObject   bgsmaterialobject.cpp:33
namespace f4m_1404b16a0 {
struct FormVTable;
struct ModelVTable;
struct MaterialVTable;

extern FormVTable DAT_142c8fe98;
extern ModelVTable DAT_142c900f8;
extern MaterialVTable DAT_142c90150;

struct TESForm
{
    FormVTable* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t type;
    uint32_t changeFlags;
};

struct TESModel
{
    ModelVTable* vtable;
    const char* path;
    void* textureSwaps;
    void* materialSwaps;
    void* modelData;
    uint32_t flags;
};

struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

void BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
void BSTArrayBase_ctor(uint32_t* size);

struct MaterialArray
{
    ArrayStorage storage;
    uint32_t size;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&size);
    }
};

struct BSMaterialObject
{
    MaterialVTable* vtable;
    float materialParameters[12];
    MaterialArray materials;
};

void TESForm_ctor(TESForm* form);
void TESModel_ctor(TESModel* model);
void BSMaterialObject_ctor(BSMaterialObject* material);

struct BGSMaterialObject
{
    TESForm form;
    TESModel model;
    BSMaterialObject material;
    MaterialArray overrides;

    BGSMaterialObject* BGSMaterialObject_ctor();
};

BGSMaterialObject* BGSMaterialObject::BGSMaterialObject_ctor()
{
    TESForm_ctor(&form);
    TESModel_ctor(&model);
    BSMaterialObject_ctor(&material);
    form.vtable = &DAT_142c8fe98;
    model.vtable = &DAT_142c900f8;
    material.vtable = &DAT_142c90150;
    overrides.Initialize();
    form.type = 0x82;
    return this;
}
}   // namespace f4m_1404b16a0

// @f4 0x1404b1710
// BGSMaterialObject::~BGSMaterialObject   bgsmaterialobject.cpp:43
namespace f4m_1404b1720 {
struct Membera0
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	void** pVtable20;
	char pad28[0x28];
	void** pVtable50;
	char pad58[0x48];
	Membera0 ka0;
};
extern void* DAT_142c8fe98[];
extern void* DAT_142c900f8[];
extern void* DAT_142c90150[];
void BGSMaterialObject_ClearData(Object* apThis);
void BSTArray_dtor(void* apThis);
void BSMaterialObject_dtor(void* apThis);
void TESModel_dtor(void* apThis);
void TESForm_dtor(Object* apThis);

void BGSMaterialObject_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c8fe98;
	apThis->pVtable20 = DAT_142c900f8;
	apThis->pVtable50 = DAT_142c90150;
	BGSMaterialObject_ClearData(apThis);
	BSTArray_dtor(&apThis->ka0);
	BSMaterialObject_dtor(&apThis->pVtable50);
	TESModel_dtor(&apThis->pVtable20);
	TESForm_dtor(apThis);
}
}   // namespace f4m_1404b1720

// @f4 0x1404b1790
// BGSMaterialObject::ClearData   bgsmaterialobject.cpp:49
namespace f4m_1404b17a0 {
// addr: 0x1404b17a0
// src: public symbol name, PC_PDB_2019 0x1404b17a0
// BGSMaterialObject::ClearData -- release the file blocks and the shader references.

extern __declspec(thread) unsigned int etMemContextS;

class MemoryManager_1404b17a0
{
public:
    void Deallocate(void* pMemory, bool aligned);
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

extern MemoryManager_1404b17a0 DAT_1438cc980;
extern unsigned int DAT_1438cce00;

extern "C" void MemoryManager_UpdateInitState(char* pBuffer, unsigned int* pFence);
extern "C" void BSTArrayHeapAllocator_Deallocate(void* pAllocator);
extern "C" void MemoryManager_Deallocate(void* pManager, void* pMemory, bool aligned);

struct StateGuard_1404b17a0
{
    unsigned int saved;
    StateGuard_1404b17a0(unsigned int value) throw() : saved(etMemContextS) { etMemContextS = value; }
    ~StateGuard_1404b17a0() throw() { etMemContextS = saved; }
};

struct FileData_1404b17a0
{
    void* pFile;
    uint64_t rest;
};

struct Shader_1404b17a0
{
    virtual void Unused() throw();
    virtual void Release() throw();

    long refCount;
};

struct Array_1404b17a0 : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct BGSMaterialObject_1404b17a0
{
    virtual void Unused();

    char pad[0x80];
    Array_1404b17a0 shaders;
    Array_1404b17a0 files;

    void BGSMaterialObject_ClearData() throw();
};

void BGSMaterialObject_1404b17a0::BGSMaterialObject_ClearData() throw()
{
    StateGuard_1404b17a0 guard(0x62);

    Array_1404b17a0* fileArray = &files;
    FileData_1404b17a0* fileData = static_cast<FileData_1404b17a0*>(fileArray->data);
    if (fileData)
    {
        if (fileArray->size)
        {
            auto release = [](FileData_1404b17a0* pFiles, uint32_t aCount) throw()
            {
                size_t left = aCount;
                do
                {
                    void* block = pFiles->pFile;
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
                    ++pFiles;
                } while (--left);
            };
            release(fileData, fileArray->size);
        }
        BSTArrayHeapAllocator_Deallocate(fileArray);
        fileArray->size = 0;
    }

    Array_1404b17a0* shaderArray = &shaders;
    Shader_1404b17a0** shaderList = static_cast<Shader_1404b17a0**>(shaderArray->data);
    if (shaderList)
    {
        if (shaderArray->size)
        {
            auto release = [](Shader_1404b17a0** pShaders, uint32_t aCount) throw()
            {
                size_t left = aCount;
                do
                {
                    Shader_1404b17a0* shader = *pShaders;
                    if (shader)
                    {
                        uint32_t count = _InterlockedDecrement(&shader->refCount);
                        if (count == 0)
                            shader->Release();
                    }
                    ++pShaders;
                } while (--left);
            };
            release(shaderList, shaderArray->size);
        }
        BSTArrayHeapAllocator_Deallocate(shaderArray);
        shaderArray->size = 0;
    }
}
}   // namespace f4m_1404b17a0

// @f4 0x1404b1d20
// BGSMaterialObject::EnsureLoaded   bgsmaterialobject.cpp:124
namespace f4m_1404b1d30 {
struct MaterialOwner_1404b1d30;

// The part of the object this virtual function belongs to; it sits 0x50 bytes into the whole object.
struct MaterialPart_1404b1d30
{
    void BGSMaterialObject_EnsureLoaded();

    uint8_t  unk00[0x48];
    uint32_t state;   // 0x48
    uint8_t  unk4C[0x14];
    uint32_t pending; // 0x60
};

struct MaterialFront_1404b1d30
{
    uint8_t unk00[0x50];
};

struct MaterialOwner_1404b1d30 : MaterialFront_1404b1d30, MaterialPart_1404b1d30
{
    void BGSMaterialObject_LoadPropertiesFromFileData();
};

// Refreshes the whole object when nothing is in progress and something is pending.
void MaterialPart_1404b1d30::BGSMaterialObject_EnsureLoaded()
{
    if (state == 0 && pending != 0)
    {
        static_cast<MaterialOwner_1404b1d30&>(*this).BGSMaterialObject_LoadPropertiesFromFileData();
    }
}
}   // namespace f4m_1404b1d30

// @f4 0x1404b2030
// <lambda_4c2219acbf8cc6af49cc233a4d28c7cb>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404b2040 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_4c2219ac_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404b2040

// @f4 0x1404b20c0
// <lambda_eb6729d19f9a9d1bc7674688ca09ff9a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1404b20d0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_eb6729d1_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1404b20d0

// @f4 0x1404b20e0
// <lambda_eb6729d19f9a9d1bc7674688ca09ff9a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1404b20f0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_eb6729d1(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1404b20f0

// @f4 0x1404b2110
// BSTArray<NiPointer<NiProperty>,BSTArrayHeapAllocator>::Add<NiAlphaProperty *>   bstarray.inl:629
namespace f4m_1404b2120 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1404b2120

// @f4 0x1404b2180
// BSTArray<NiPointer<NiProperty>,BSTArrayHeapAllocator>::Add<NiShadeProperty *>   bstarray.inl:629
namespace f4m_1404b2190 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_2(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1404b2190

// @f4 0x1404b22c0
// TESDataHandler::ForEachFormOfType<BGSMaterialObject::PropertyFreeFunc>   tesdatahandler.h:384
namespace f4m_1404b22d0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int BGSMaterialObject_PropertyFreeFunc_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && BGSMaterialObject_PropertyFreeFunc_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_1404b22d0

// @f4 0x1404b2340
// BSTArray<BGSMaterialObject::FILE_DATA,BSTArrayHeapAllocator>::BSTArray<BGSMaterialObject::FILE_DATA,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1404b2350 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1404b2350

// @f4 0x1404b2360
// BSTArray<NiPointer<NiProperty>,BSTArrayHeapAllocator>::BSTArray<NiPointer<NiProperty>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1404b2370 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1404b2370

// @f4 0x1404b2380
// ConcreteFormFactory<BGSMaterialObject,130>::ConcreteFormFactory<BGSMaterialObject,130>   tesform.h:206
namespace f4m_1404b2390 {
class TESForm_FUN_140151e30;
class BGSMaterialObject;

void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);

template <class T, int TypeID>
class ConcreteFormFactory
{
public:
    ConcreteFormFactory(void* owner);
    virtual TESForm_FUN_140151e30* Create();

    void* owner;   // 0x08
};

template <>
ConcreteFormFactory<BGSMaterialObject, 0x82>::ConcreteFormFactory(void* owner)
{
    this->owner = owner;
    IFormFactory_RegisterFormFactory(0x82, this);
}
}   // namespace f4m_1404b2390

// @f4 0x1404b2430
// BSMaterialObject::BSMaterialObject   bsmaterialobject.h:28
namespace f4m_1404b2440 {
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
class BSTArray_1404b2440 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1404b2440() throw() {}
};

struct Params_1404b2440
{
    Params_1404b2440() : f08(0.4f), f0c(0.4f), f10(512.0f), f14(512.0f), f18(0.0f), f1c(0), f20(-1.0f), f24(1.0f), f28(0.0f) {}
    float f08, f0c, f10, f14, f18;
    uint32_t f1c;
    float f20, f24, f28;
};

struct Tail_1404b2440
{
    Tail_1404b2440() : f2c(0), f30(0), f34(0) {}
    uint32_t f2c, f30, f34;
};

class BSMaterialObject
{
public:
    BSMaterialObject();
    virtual ~BSMaterialObject();

    Params_1404b2440 params;            // 0x08
    Tail_1404b2440 tail;                // 0x2c
    BSTArray_1404b2440<void*> array;    // 0x38
};

BSMaterialObject::BSMaterialObject()
{
}
}   // namespace f4m_1404b2440

// @f4 0x1404b24f0
// BSTArray<BGSMaterialObject::FILE_DATA,BSTArrayHeapAllocator>::~BSTArray<BGSMaterialObject::FILE_DATA,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1404b2500 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct BufferEntry
{
    void* data;
    uint32_t length;
    uint32_t capacity;

    void Release()
    {
        void* memory = data;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }
};

struct BufferArrayStorage
{
    BufferEntry* entries;
    uint32_t capacity;
};

struct BufferArray
{
    BufferArrayStorage storage;
    uint32_t count;
};

void BSTArrayHeapAllocator_Deallocate(BufferArrayStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(BufferArrayStorage* storage);

void BSTArray_dtor(BufferArray* array)
{
    BufferEntry* entry = array->storage.entries;
    if (entry)
    {
        if (array->count)
        {
            size_t remaining = array->count;
            do
            {
                entry->Release();
                ++entry;
            } while (--remaining);
        }
        BSTArrayHeapAllocator_Deallocate(&array->storage);
        array->count = 0;
    }
    BSTArrayBase_dtor(&array->count);
    return BSTArrayHeapAllocator_dtor(&array->storage);
}
}   // namespace f4m_1404b2500

// @f4 0x1404b2590
// BSTArray<NiPointer<NiProperty>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<NiProperty>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1404b25a0 {
struct RefBase_1404b25a0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1404b25a0 { RefBase_1404b25a0* obj; };

struct ScrapArr_1404b25a0 {
    Elem_1404b25a0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_2();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1404b25a0::BSTArray_dtor_2() {
    Elem_1404b25a0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_1404b25a0

// @f4 0x1404b2600
// ConcreteFormFactory<BGSMaterialObject,130>::~ConcreteFormFactory<BGSMaterialObject,130>   tesform.h:207
namespace f4m_1404b2610 {
class TESForm;
class BGSMaterialObject;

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
ConcreteFormFactory<BGSMaterialObject, 130>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(130);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1404b2610

// @f4 0x1404b2680
// BGSMaterialObject::FILE_DATA::~FILE_DATA   bgsmaterialobject.h:71
namespace f4m_1404b2690 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BGSMaterialObject_FILE_DATA_dtor(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1404b2690

// @f4 0x1404b26d0
// BGSMaterialObject::PropertyFreeFunc::operator()   bgsmaterialobject.h:83
namespace f4m_1404b26e0 {
// addr: 0x1404b26e0
// src: PC_PDB_2019 0x1404b26e0
// src: public symbol name BGSMaterialObject::PropertyFreeFunc::operator()

// The reference-counted base of every engine object. The second vtable slot
// frees the object once its last reference is gone.
class NiRefObject_1404b26e0
{
public:
    virtual void Unused();     // vtable slot 0
    virtual void DeleteThis(); // vtable slot 1

    long refCount;             // 0x08

    void DecRefCount()
    {
        long newCount = _InterlockedDecrement(&refCount);
        if (newCount == 0)
            DeleteThis();
    }
};

// A pointer that keeps its target alive and releases it when the pointer dies.
class NiPointer_1404b26e0
{
public:
    ~NiPointer_1404b26e0()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiRefObject_1404b26e0* m_pObject; // 0x00
};

// The engine's dynamic array of property pointers: the heap block first, then the element count.
class PropertyArray_1404b26e0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    __forceinline void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        NiPointer_1404b26e0* item = static_cast<NiPointer_1404b26e0*>(this->data) + aiStartIndex;
        if (aiCount == 0)
            return;
        size_t remaining = aiCount;
        do
        {
            item->~NiPointer_1404b26e0();
            ++item;
        } while (--remaining);
    }

    __forceinline void clear()
    {
        if (this->data)
        {
            DestructItems(0, this->size);
            this->Deallocate();
            this->size = 0;
        }
    }
};

class TESForm_1404b26e0
{
public:
    void* m_vtable;               // +0x00
    uint64_t m_sourceFiles;       // +0x08
    uint32_t m_iFormFlags;        // +0x10
    uint32_t m_iFormID;           // +0x14
    uint16_t m_sInGameFormFlags;  // +0x18
    uint8_t m_cFormType;          // +0x1A
    uint8_t m_unk1B;              // +0x1B
    uint32_t m_unk1C;             // +0x1C
};

class BGSMaterialObject_1404b26e0 : public TESForm_1404b26e0
{
public:
    uint64_t m_unk20, m_unk28, m_unk30, m_unk38;
    uint64_t m_unk40, m_unk48, m_unk50, m_unk58;
    uint64_t m_unk60, m_unk68, m_unk70, m_unk78;
    uint64_t m_unk80;
    PropertyArray_1404b26e0 m_properties;  // +0x88
};

// Frees the material properties of every material object form; always continues.
struct PropertyFreeFunc_1404b26e0
{
    int BGSMaterialObject_PropertyFreeFunc_op_call(TESForm_1404b26e0* apForm);
};

int PropertyFreeFunc_1404b26e0::BGSMaterialObject_PropertyFreeFunc_op_call(TESForm_1404b26e0* apForm)
{
    if (apForm && apForm->m_cFormType == 0x82)
    {
        BGSMaterialObject_1404b26e0* pObject = static_cast<BGSMaterialObject_1404b26e0*>(apForm);
        pObject->m_properties.clear();
    }

    return 1;
}
}   // namespace f4m_1404b26e0

// @f4 0x1404b2770
// ConcreteFormFactory<BGSMaterialObject,130>::`scalar deleting destructor'
namespace f4m_1404b2780 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSMaterialObject (form type 0x82).
struct BGSMaterialObjectFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c90168; // ConcreteFormFactory<BGSMaterialObject, 130> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSMaterialObjectFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSMaterialObject,130> (scalar deleting destructor)
BGSMaterialObjectFormFactory* BGSMaterialObjectFormFactory_DeletingDestructor(BGSMaterialObjectFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c90168;
    IFormFactory_UnregisterFormFactory(0x82);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_1404b2780

// @f4 0x1404b27e0
// ConcreteObjectFormFactory<BGSMaterialObject,130,85,4>::`scalar deleting destructor'
namespace f4m_1404b27f0 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142c90168[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSMaterialObject; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSMaterialObject(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c90168;
    IFormFactory_UnregisterFormFactory(130);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404b27f0

// @f4 0x1404b2850
// NiPointer<NiProperty>::`scalar deleting destructor'
namespace f4m_1404b2860 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiPointer_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1404b2860

// @f4 0x1404b28c0
// BGSMaterialObject::`scalar deleting destructor'
namespace f4m_1404b28d0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSMaterialObject_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSMaterialObject_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSMaterialObject_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404b28d0

// @f4 0x1404b2920
// BSMaterialObject::`scalar deleting destructor'
namespace f4m_1404b2930 {
// BSMaterialObject::`scalar deleting destructor'  // src: PDB 1.10.155
// Tears the object down and, when asked to, frees it through the memory manager.

class BSMaterialObject;

extern unsigned char DAT_1438cc980[];  // memory manager initialization buffer
extern unsigned DAT_1438cce00;         // memory manager initialization fence

void BSMaterialObject_dtor(BSMaterialObject* obj);  // ~BSMaterialObject
void MemoryManager_Deallocate(void* buffer, const void* memory, bool aligned);  // MemoryManager::Deallocate
void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);                   // MemoryManager::UpdateInitState

BSMaterialObject* BSMaterialObject_scalar_deleting_destructor(BSMaterialObject* self, int flags)
{
    BSMaterialObject_dtor(self);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1404b2930

// @f4 0x1404b2980
// BGSMaterialObject::FILE_DATA::`scalar deleting destructor'
namespace f4m_1404b2990 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

struct ReleasedObject_1404b2990
{
    void* unk00;                     
};

ReleasedObject_1404b2990* BGSMaterialObject_FILE_DATA_scalar_deleting_destructor(ReleasedObject_1404b2990* object, int flags)
{
    void* block = object->unk00;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }

    return object;
}
}   // namespace f4m_1404b2990

// @f4 0x1404b2a10
// BSTArray<BGSMaterialObject::FILE_DATA,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1404b2a20 {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add_3(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace f4m_1404b2a20

// @f4 0x1404b2a80
// BSTArray<NiPointer<NiProperty>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1404b2a90 {
// NiProperty base class  // src: PDB 1.10.155
struct NiProperty {
    char pad_0[8];
    volatile long m_uiRefCount;
};

// NiPointer<NiProperty>  // src: PDB 1.10.155
struct NiPointer_NiProperty {
    NiProperty* m_pObject;
};

// BSTArray<NiPointer<NiProperty>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct PropArray
{
    NiPointer_NiProperty* pBuffer; // +0x00
    uint32_t iAllocSize;           // +0x08
    uint32_t pad;                  // +0x0c
    BSTArrayBase base;             // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct HeapAllocatorFunctor
{
    const void* vftable;
    PropArray* owner;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, HeapAllocatorFunctor* functor, uint32_t allocSize, uint32_t itemSize);

// BSTArray<NiPointer<NiProperty>,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t __fastcall BSTArray_Add_4(PropArray* array, const NiPointer_NiProperty* value)
{
    HeapAllocatorFunctor functor;
    functor.vftable = (const void*)DAT_142c4a948;
    functor.owner = array;
    uint32_t index = BSTArrayBase_AddUninitialized(&array->base, &functor, array->iAllocSize, 8u);
    if (index != 0xFFFFFFFFu)
    {
        NiPointer_NiProperty* element = &array->pBuffer[index];
        if (element != nullptr)
        {
            element->m_pObject = value->m_pObject;
            NiProperty* obj = value->m_pObject;
            if (obj != nullptr)
            {
                _InterlockedIncrement(&obj->m_uiRefCount);
            }
            element->m_pObject = obj;
        }
    }
    return index;
}
}   // namespace f4m_1404b2a90

// @f4 0x1404b2af0
// BSTArray<BGSMaterialObject::FILE_DATA,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1404b2b00 {
struct BGSMaterialObject_FILE_DATA;  // BGSMaterialObject::FILE_DATA

// BSTArray<BGSMaterialObject::FILE_DATA, BSTArrayHeapAllocator>
struct BGSMaterialObject_FILE_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSMaterialObject_FILE_DATAArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSMaterialObject::FILE_DATA) */);
}
}   // namespace f4m_1404b2b00

// @f4 0x1404b2b30
// BSTArray<NiPointer<NiProperty>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1404b2b40 {
struct NiPointerNiProperty;  // NiPointer<NiProperty>

// BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator>
struct NiPointerNiPropertyArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNiPropertyArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NiProperty>) */);
}
}   // namespace f4m_1404b2b40

// @f4 0x1404b2b70
// BSTArray<BGSMaterialObject::FILE_DATA,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1404b2b80 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_Clear(int64_t *argument1,char argument2)

{
  uint64_t value1;
  uint64_t *value2;
  uint64_t value3;
  
  value2 = (uint64_t *)*argument1;
  if (value2 != (uint64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value3 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        value1 = *value2;
        if (DAT_1438cce00 != 2) {
          MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
        }
        MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
        value2 = value2 + 2;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    if (argument2 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_1404b2b80

// @f4 0x1404b2c10
// BSTArray<NiPointer<NiProperty>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1404b2c20 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class NiProperty : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator>
struct NiPointerNiPropertyArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array: releases every item; frees the block too when freeMemory is set.
void NiPointerNiPropertyArray::Clear(bool freeMemory)
{
    if (data) {
        NiPointer<NiProperty>* items = (NiPointer<NiProperty>*)data;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<NiProperty>();
        }
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1404b2c20

// @f4 0x1404b2c90
// ConcreteFormFactory<BGSMaterialObject,130>::Create   tesform.h:210
namespace f4m_1404b2ca0 {
struct MemoryManager;
struct BGSMaterialObject;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BGSMaterialObject* BGSMaterialObject_ctor(void* memory);

BGSMaterialObject* ConcreteFormFactory_Create()
{
    const size_t materialObjectSize = 0xb8;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, materialObjectSize, 0, false);
    return memory ? BGSMaterialObject_ctor(memory) : 0;
}
}   // namespace f4m_1404b2ca0

// @f4 0x1404b2ce0
// BSTArray<BGSMaterialObject::FILE_DATA,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1404b2cf0 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);

struct Slot16_1404b2cf0
{
    void* unk00;
    void* unk08;
};

struct SlotArrayOwner_1404b2cf0
{
    Slot16_1404b2cf0* slots;
};

void BSTArray_DestructItems(SlotArrayOwner_1404b2cf0* owner, uint32_t index, uint32_t count)
{
    Slot16_1404b2cf0* slot = &owner->slots[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        void* block = slot->unk00;

        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        ((MemoryManager*)&DAT_1438cc980)->Deallocate(block, false);
        ++slot;
    }
}
}   // namespace f4m_1404b2cf0

// @f4 0x1404b2d50
// BSTArray<NiPointer<NiProperty>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1404b2d60 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems_2(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1404b2d60

// @f4 0x1404b2db0
// ConcreteFormFactory<BGSMaterialObject,130>::GetFormID   tesform.h:219
namespace f4m_1404b2dc0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSMaterialObject factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSMaterialObjectFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x82);
}
}   // namespace f4m_1404b2dc0

// @f4 0x1404b2dc0
// ConcreteFormFactory<BGSMaterialObject,130>::GetFormName   tesform.h:215
namespace f4m_1404b2dd0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404b2dd0

// @f4 0x1404b2dd0
// NiStream::GetObjectAt   nistream.inl:83
namespace f4m_1404b2de0 {
// NiStream_GetObjectAt: returns entry a_index of the pointer array whose data is at +0x360.
// src: reasoned (name unknown)
struct Object_1404b2de0 {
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
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    void**   data;  // 360

    void* NiStream_GetObjectAt(uint32_t a_index);
};

void* Object_1404b2de0::NiStream_GetObjectAt(uint32_t a_index)
{
    return data[a_index];
}
}   // namespace f4m_1404b2de0

// @f4 0x1404b2de0
// ConcreteObjectFormFactory<BGSMaterialObject,130,85,4>::GetObjectCategory   tesform.h:235
namespace f4m_1404b2df0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSMaterialObject factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSMaterialObjectFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1404b2df0

// @f4 0x1404b2df0
// ConcreteObjectFormFactory<BGSMaterialObject,130,85,4>::GetObjectName   tesform.h:233
namespace f4m_1404b2e00 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404b2e00

// @f4 0x1404b2e00
// ConcreteObjectFormFactory<BGSMaterialObject,130,85,4>::GetObjectType   tesform.h:234
namespace f4m_1404b2e10 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSMaterialObject factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSMaterialObjectFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x55);
}
}   // namespace f4m_1404b2e10

// @f4 0x1404b2e10
// BSGeometry::QNiShadeProperty   bsgeometry.h:116
namespace f4m_1404b2e20 {
uintptr_t BSGeometry_QNiShadeProperty(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const uintptr_t*>(data + 0x138);
}
}   // namespace f4m_1404b2e20

// @f4 0x1429cfe40
// `anonymous namespace'::`dynamic initializer for 'sMaterialObjectFactory''   bgsmaterialobject.cpp:28
namespace f4m_1429cfe50 {
extern void* sMaterialObjectFactory_f;
extern void* DAT_142c901b8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sMaterialObjectFactory();
int atexit_f(void (*apFunc)());

void init_sMaterialObjectFactory()
{
	IFormFactory_RegisterFormFactory(0x82, &sMaterialObjectFactory_f);
	sMaterialObjectFactory_f = DAT_142c901b8;
	atexit_f(destroy_sMaterialObjectFactory);
}
}   // namespace f4m_1429cfe50
