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
