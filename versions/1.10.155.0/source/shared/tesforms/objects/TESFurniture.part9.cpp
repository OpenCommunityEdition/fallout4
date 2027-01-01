#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "Setting.h"

// @f4 0x1403143a0
// TESFurniture::~TESFurniture   tesfurniture.cpp:188
namespace f4m_1403143b0 {
extern void* DAT_142c76678[];
extern void* DAT_142c769b8[];
extern void* DAT_142c76a08[];
extern void* DAT_142c76a68[];
extern void* DAT_142c76aa8[];
extern void* DAT_142c76ad8[];
extern void* DAT_142c76b20[];
extern void* DAT_142c76b48[];
extern void* DAT_142c76b88[];
extern void* DAT_142c76bc8[];

void TESObjectACTI_ClearData(void* object);
void TESFurniture_ClearContainer(void* object);
void BSTArrayHeapAllocator_Deallocate(void* array);
void BSTArrayBase_dtor(void* arraySize);
void BSTArrayHeapAllocator_dtor(void* array);
void BGSAttachParentArray_dtor(void* object);
void TESObjectACTI_dtor(void* object);

struct BSTArray_1403143b0 {
    void* data;
    uint8_t pad08[8];
    uint32_t size;
};
struct Furniture_1403143b0 {
    void* vtable00;
    uint8_t pad08[0x60];
    void* vtable68;
    uint8_t pad70[8];
    void* vtable78;
    uint8_t pad80[0x38];
    void* vtableB8;
    uint8_t padC0[8];
    void* vtableC8;
    void* vtableD0;
    void* vtableD8;
    uint8_t padE0[0x10];
    void* vtableF0;
    uint8_t padF8[8];
    void* vtable100;
    uint8_t pad108[8];
    void* vtable110;
    uint8_t pad118[0x30];
    BSTArray_1403143b0 array148;
    uint8_t unk160[0x28];
    BSTArray_1403143b0 array188;
};

void TESFurniture_dtor(Furniture_1403143b0* object)  // src: PC_PDB_2019 0x1403143b0
{
    object->vtable00 = DAT_142c76678;
    object->vtable68 = DAT_142c769b8;
    object->vtable78 = DAT_142c76a08;
    object->vtableB8 = DAT_142c76a68;
    object->vtableC8 = DAT_142c76aa8;
    object->vtableD0 = DAT_142c76ad8;
    object->vtableD8 = DAT_142c76b20;
    object->vtableF0 = DAT_142c76b48;
    object->vtable100 = DAT_142c76b88;
    object->vtable110 = DAT_142c76bc8;

    TESObjectACTI_ClearData(object);
    BSTArray_1403143b0* first = &object->array148;
    BSTArray_1403143b0* second = &object->array188;
    if (first->data != 0) { BSTArrayHeapAllocator_Deallocate(first); first->size = 0; }
    TESFurniture_ClearContainer(object);
    if (second->data != 0) { BSTArrayHeapAllocator_Deallocate(second); second->size = 0; }
    BSTArrayBase_dtor(&object->array188.size);
    BSTArrayHeapAllocator_dtor(&object->array188);
    BGSAttachParentArray_dtor(&object->unk160);
    if (first->data != 0) { BSTArrayHeapAllocator_Deallocate(first); first->size = 0; }
    BSTArrayBase_dtor(&first->size);
    BSTArrayHeapAllocator_dtor(first);
    TESObjectACTI_dtor(object);
}
}   // namespace f4m_1403143b0

// @f4 0x1403144f0
// TESFurniture::InitializeData   tesfurniture.cpp:194
namespace f4m_140314500 {
// addr: 0x140314500
// src: RTTI (TESFurniture, virtual slot 7)

void TESObjectACTI_InitializeData(void* object);

struct EntryPointDataArray_140314500 : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory = true) {
        if (data) {
            if (freeMemory) {
                Deallocate();
            }
            size = 0;
        }
    }
};

struct TESFurniture_140314500 {
    void TESFurniture_InitializeData();

    uint8_t pad000[0x17c];
    uint32_t unk17c;
    uint64_t unk180;
    EntryPointDataArray_140314500 entryPointDataArray;
};

void TESFurniture_140314500::TESFurniture_InitializeData() {
    unk17c = 0;
    unk180 = 0;
    entryPointDataArray.Clear();
    TESObjectACTI_InitializeData(this);
}
}   // namespace f4m_140314500

// @f4 0x140314550
// TESFurniture::ClearData   tesfurniture.cpp:210
namespace f4m_140314560 {
// A furniture marker entry.
struct MarkerEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// An array of marker entries, laid out as the engine's dynamic array.
struct MarkerArray : BSTArrayHeapAllocator, BSTArrayBase {
    // Destroys the elements and frees the storage.
    void clear()
    {
        if (data) {
            MarkerEntry* entries = static_cast<MarkerEntry*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                entries[i].~MarkerEntry();
            }
            Deallocate();
            size = 0;
        }
    }
};

// A piece of furniture.  src: RTTI (the class owning this virtual function)
class TESFurniture {
public:
    void ClearData();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    MarkerArray markers;
};

void TESObjectACTI_ClearData(TESFurniture* furniture);
void TESFurniture_ClearContainer(TESFurniture* furniture);

// Releases what the form loaded: the base class's data, the marker array, then the remaining component data.
// src: modding community (TESForm virtual function 8, ClearData)
void TESFurniture::ClearData()
{
    TESObjectACTI_ClearData(this);
    markers.clear();
    TESFurniture_ClearContainer(this);
}
}   // namespace f4m_140314560

// @f4 0x1403145a0
// TESFurniture::Load   tesfurniture.cpp:322
namespace f4m_1403145b0 {
class TESFile;

uint32_t TESFile_GetTESChunk(TESFile* file);   // current chunk type, 0 at the end
bool TESFile_NextChunk(TESFile* file);       // advance to the next chunk
void BGSNavmeshableObject_LoadEmbeddedNavmesh(void* component, TESFile* file);

// src: RTTI (class TESFurniture; this is its vtable slot 9, the form's record loader)
class TESFurniture {
public:
    bool Load(TESFile* file);
};

void TESForm_LoadForm(TESFurniture* form);
void TESForm_SetInitialized(TESFurniture* form, bool flag);
void TESFurniture_LoadFurnitureData(TESFurniture* form, TESFile* file);

// src: reasoned name (reads every subrecord of the furniture record)
bool TESFurniture::Load(TESFile* file)
{
    TESForm_LoadForm(this);
    TESForm_SetInitialized(this, false);
    while (TESFile_GetTESChunk(file)) {
        TESFurniture_LoadFurnitureData(this, file);
        BGSNavmeshableObject_LoadEmbeddedNavmesh(reinterpret_cast<char*>(this) + 0x120, file);
        if (!TESFile_NextChunk(file))
            break;
    }
    return true;
}
}   // namespace f4m_1403145b0

// @f4 0x140314fd0
// TESFurniture::InitItemImpl   tesfurniture.cpp:266
namespace f4m_140314fe0 {
// src: PC_PDB_2019 0x140314fe0

class BGSKeyword;
class TESFile;
class TESFurniture;
class BSFurnitureMarker;

extern "C" BGSKeyword* PowerArmor_GetFurnitureKeyword();
extern "C" void BSTArray_ForEach(unsigned int* markers, void* visitor);

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class BGSDefaultObjectManager
{
public:
    unsigned char mManager[0x708];   // 0x000
    BGSKeyword*   pDefaultKeyword;   // 0x708
};

class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();                                            // 0x00
    virtual bool HasKeyword(BGSKeyword* keyword, bool checkParents);      // 0x08
};

class TESForm
{
public:
    virtual void Initialize();       // 0x00
    TESFile* GetFile(int changeFlags);
    static void AddCompileIndex(unsigned int& formID, TESFile* file);
    static TESForm* GetFormByNumericID(unsigned int formID);
    void SetInitialized(bool initialized);

    unsigned char  mForm[0x8];       // 0x008
    unsigned int   formFlags;        // 0x010, bit 3: initialized
    unsigned char  mForm2[0xc4];     // 0x014
    BGSKeywordForm keywordForm;      // 0x0d8
};

class TESObjectACTI : public TESForm
{
public:
    void InitActivatorData();

    unsigned char mActivator[0x68];  // 0x0e0
};

class TESFurniture : public TESObjectACTI
{
public:
    virtual void InitItemImpl();

    unsigned int mEntryPointData[6]; // 0x148 EntryPointDataArray
    unsigned int mAttachParents[6];  // 0x160 AttachParents
    unsigned int workbenchData;      // 0x178 WBData
    unsigned int iFurnFlags;         // 0x17c
    union
    {
        TESForm*     pAssociatedForm;    // 0x180
        unsigned int uiAssociatedFormID; // 0x180
    };
    unsigned int mMarkers[6];        // 0x188 MarkersArray
};

struct MarkerInit
{
    TESFurniture* furniture;
    unsigned int* formID;

    void operator()(BSFurnitureMarker& marker);
};

void TESFurniture::InitItemImpl()
{
    bool bInitialized = (formFlags >> 3) & 1;
    if (bInitialized)
        return;

    InitActivatorData();

    unsigned int uitempint = uiAssociatedFormID;
    if (uitempint)
    {
        TESFile* file = GetFile(-1);
        AddCompileIndex(uitempint, file);
        pAssociatedForm = GetFormByNumericID(uitempint);
    }

    MarkerInit visitor = { this, &uitempint };
    BSTArray_ForEach(&mMarkers[0], &visitor);

    BGSKeyword* keyword = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pDefaultKeyword;
    if (keywordForm.HasKeyword(keyword, false))
        iFurnFlags |= 0x20000000;
    else
        iFurnFlags &= 0xdfffffff;

    SetInitialized(true);

    bool bWantsPipboyLight = (iFurnFlags >> 28) & 1;
    if (bWantsPipboyLight)
        return;

    if (keywordForm.HasKeyword(PowerArmor_GetFurnitureKeyword(), false))
        iFurnFlags |= 0x10000000;
}
}   // namespace f4m_140314fe0

// @f4 0x1403151e0
// TESFurniture::IsWorkbench   tesfurniture.cpp:825
namespace f4m_1403151f0 {
class BGSKeyword;

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const void* apInstanceData) const;
};

class RefBase
{
public:
    virtual ~RefBase();
    char pad8[0x48];
};

class TESObjectREFR : public RefBase, public IKeywordFormBase
{
};

class FurnitureBase
{
public:
    virtual ~FurnitureBase();
    char pad8[0xd0];
};

class BGSKeywordForm : public IKeywordFormBase
{
public:
    char pad8[0xa0 - 8];
};

extern BGSKeyword* DAT_1458e3678;

class TESFurniture : public FurnitureBase, public BGSKeywordForm
{
public:
    bool IsWorkbench(TESObjectREFR* apRef) const;

    bool bWorkbench;
};

// src: PC_PDB_2019 0x1403151f0
bool TESFurniture::IsWorkbench(TESObjectREFR* apRef) const
{
    return bWorkbench && ((apRef && !static_cast<const IKeywordFormBase*>(apRef)->HasKeyword(DAT_1458e3678, 0))
        || !static_cast<const IKeywordFormBase*>(this)->HasKeyword(DAT_1458e3678, 0));
}
}   // namespace f4m_1403151f0

// @f4 0x140315250
// TESFurniture::GetContainer   tesfurniture.cpp:232
namespace f4m_140315260 {
// src: RTTI (class key)
class TESObjectCONT;

// src: RTTI (class key)
class TESFurniture;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the furniture to its container hash table.  src: reasoned (key, value, next: 24 bytes)
struct FurnitureContainerEntry {
    const TESFurniture* key;
    TESObjectCONT* value;
    FurnitureContainerEntry* next;
};

// A hash table from furniture to its container.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct FurnitureContainerMap {
    FurnitureContainerEntry* Find(const TESFurniture* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        FurnitureContainerEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    FurnitureContainerEntry* sentinel;
    uint64_t pad20;
    FurnitureContainerEntry* entries;
};

// The furniture to its container table.  src: reasoned (read by the getter below)
extern FurnitureContainerMap DAT_1436e33b8;

// src: RTTI
class TESFurniture {
public:
    TESObjectCONT* GetContainer() const;
};

// The container of this furniture, or none.  src: modding community (Buffout 4 PDB)
TESObjectCONT* TESFurniture::GetContainer() const
{
    TESObjectCONT* result = 0;
    FurnitureContainerEntry* entry = DAT_1436e33b8.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_140315260

// @f4 0x1403152d0
// TESFurniture::IsFirstOnly   tesfurniture.cpp:877
namespace f4m_1403152e0 {
extern void *BSTSingletonImplicit_QInstance();
// src: reasoned — dispatches the embedded interface to a registry-selected
// observer.
bool DispatchToRegistryObserver(void *object) {
  void *registry = BSTSingletonImplicit_QInstance();
  void *observer =
      *reinterpret_cast<void **>(static_cast<uint8_t *>(registry) + 0x710);
  void *component = static_cast<uint8_t *>(object) + 0x50;
  typedef bool (*Dispatch)(void *, void *, uint32_t);
  Dispatch *methods = *static_cast<Dispatch **>(component);
  return methods[1](component, observer, 0);
}
}   // namespace f4m_1403152e0

// @f4 0x140315300
// TESFurniture::IsThirdOnly   tesfurniture.cpp:885
namespace f4m_140315310 {
struct GlobalData
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

struct SubObject
{
    virtual void unknown000();
    virtual bool unknown008(GlobalData* value, int flags);
};

struct Object
{
    uint8_t unknown000[0x50];
    SubObject unknown050;
};

extern GlobalData* DAT_1458e3640;

bool TESFurniture_IsThirdOnly(Object* object)
{
    GlobalData* value = DAT_1458e3640;
    if (value == NULL || value->unknown01a != 4)
        value = NULL;
    return object->unknown050.unknown008(value, 0);
}
}   // namespace f4m_140315310

// @f4 0x140315330
// TESFurniture::ShouldPlayerPathTo   tesfurniture.cpp:893
namespace f4m_140315340 {
struct GlobalData
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

struct SubObject
{
    virtual void unknown000();
    virtual bool unknown008(GlobalData* value, int flags);
};

struct Object
{
    uint8_t unknown000[0x50];
    SubObject unknown050;
};

extern GlobalData* DAT_1458e35d0;

bool TESFurniture_ShouldPlayerPathTo(Object* object)
{
    GlobalData* value = DAT_1458e35d0;
    if (value == NULL || value->unknown01a != 4)
        value = NULL;
    return object->unknown050.unknown008(value, 0);
}
}   // namespace f4m_140315340

// @f4 0x140315360
// TESFurniture::CanUseForCombat   tesfurniture.cpp:901
namespace f4m_140315370 {
struct GlobalData
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

struct SubObject
{
    virtual void unknown000();
    virtual bool unknown008(GlobalData* value, int flags);
};

struct Object
{
    uint8_t unknown000[0x50];
    SubObject unknown050;
};

extern GlobalData* DAT_1458e3608;

bool TESFurniture_CanUseForCombat(Object* object)
{
    GlobalData* value = DAT_1458e3608;
    if (value == NULL || value->unknown01a != 4)
        value = NULL;
    return object->unknown050.unknown008(value, 0);
}
}   // namespace f4m_140315370

// @f4 0x1403153a0
// TESFurniture::GetMarker   tesfurniture.cpp:916
namespace f4m_1403153b0 {
struct TargetStruct
{
    uint8_t unk00[0x188];
    uintptr_t arrayBase;
    uint8_t unk190[0x8];
    uint32_t size;
};

extern "C" uintptr_t TESFurniture_GetMarker(TargetStruct* self, uint32_t index)
{
    if (index < self->size)
    {
        return self->arrayBase + ((uintptr_t)index << 5);
    }

    return 0;
}
}   // namespace f4m_1403153b0

// @f4 0x1403153d0
// TESFurniture::Clone3D   tesfurniture.cpp:576
namespace f4m_1403153e0 {
void TESBoundObject_Clone3D();

void TESFurniture_Clone3D(void)
{
    TESBoundObject_Clone3D();
    return;
}
}   // namespace f4m_1403153e0

// @f4 0x1403153e0
// TESFurniture::GetMarkerActorMustHaveKeyword   tesfurniture.cpp:1217
namespace f4m_1403153f0 {
// A 32-byte entry whose third word is a pointer.
struct Entry1403153f0 {
    void* unk00;
    void* unk08;
    void* value;
    void* unk18;
};

struct Owner1403153f0 {
    uint8_t unk000[0x188];
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
};

// The value of the entry at the index, or nothing past the end.
void* TESFurniture_GetMarkerActorMustHaveKeyword(Owner1403153f0* owner, uint32_t index)
{
    if (index < owner->entryCount.size)
        return static_cast<Entry1403153f0*>(owner->entries.data)[index].value;
    return nullptr;
}
}   // namespace f4m_1403153f0

// @f4 0x140315410
// TESFurniture::SetMarkerActorMustHaveKeyword   tesfurniture.cpp:1227
namespace f4m_140315420 {
struct FUN_140315420_Entry
{
    uint8_t unk00[0x10];
    void*   object; // 0x10
    uint64_t unk18;
};

// Reasoned: sets the object of entry i (32-byte entries at 0x188).
struct FUN_140315420_Table
{
    void TESFurniture_SetMarkerActorMustHaveKeyword(uint32_t index, void* object);

    uint8_t              unk000[0x188];
    FUN_140315420_Entry* entries; // 0x188
};

void FUN_140315420_Table::TESFurniture_SetMarkerActorMustHaveKeyword(uint32_t index, void* object)
{
    entries[index].object = object;
}
}   // namespace f4m_140315420

// @f4 0x140315430
// TESFurniture::GetEntryPointFlags   tesfurniture.cpp:1233
namespace f4m_140315440 {
uint32_t TESFurniture_GetEntryPointFlags(int64_t argument1,int argument2)



{

  bool value1;

  uint32_t value2;

  int64_t value3;

  uint32_t value4;

  

  value4 = 0;

  value1 = false;

  value2 = 0;

  if (*(uint32_t *)(argument1 + 0x158) != 0) {

    value3 = 0;

    do {

      if (value1) {

        return value4;

      }

      if (*(int *)(*(int64_t *)(argument1 + 0x148) + value3) == argument2) {

        value4 = *(uint32_t *)(*(int64_t *)(argument1 + 0x148) + 4 + value3);

        value1 = true;

      }

      value2 = value2 + 1;

      value3 = value3 + 8;

    } while (value2 < *(uint32_t *)(argument1 + 0x158));

  }

  return value4;

}
}   // namespace f4m_140315440

// @f4 0x140315490
// TESFurniture::SetEntryPointFlags   tesfurniture.cpp:1251
namespace f4m_1403154a0 {
// One furniture entry point and the flags set on it.  src: reasoned name
struct FurnitureEntryPointData {
    uint32_t entryPoint;
    uint32_t flags;
};

// The entry points of a furniture form.  src: reasoned name
struct FurnitureEntryPointArray {
    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            if (allocator.data) {
                base.size = 0;
            }
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(FurnitureEntryPointData));
            --base.size;
        }
    }

    uint32_t Add(const FurnitureEntryPointData& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(FurnitureEntryPointData));
        if (index != 0xFFFFFFFF) {
            new (static_cast<FurnitureEntryPointData*>(allocator.data) + index) FurnitureEntryPointData(item);
        }
        return index;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: RTTI (class key)
class TESFurniture {
public:
    void SetEntryPointFlags(uint32_t entryPoint, uint32_t flags);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    FurnitureEntryPointArray entryPoints;  // src: reasoned name
};

// src: PC_PDB_2019 0x1403154a0
void TESFurniture::SetEntryPointFlags(uint32_t entryPoint, uint32_t flags)
{
    bool found = false;
    for (uint32_t i = 0; i < entryPoints.base.size && !found; ++i) {
        FurnitureEntryPointData& entry = static_cast<FurnitureEntryPointData*>(entryPoints.allocator.data)[i];
        if (entry.entryPoint == entryPoint) {
            found = true;
            if (!flags) {
                entryPoints.RemoveAt(i);
            } else {
                entry.flags = flags;
            }
        }
    }
    if (!found && flags) {
        FurnitureEntryPointData item = { entryPoint, flags };
        entryPoints.Add(item);
    }
}
}   // namespace f4m_1403154a0

// @f4 0x1403155c0
// TESFurniture::LoopingActivate   tesfurniture.cpp:999
namespace f4m_1403155d0 {
// src: RTTI for BGSTerminal, reasoned forwarding to its optional linked
// terminal.
bool ForwardLinkedTerminalOperation(const void *terminal, void *reference,
                                    void *text) {
  void *linked = *reinterpret_cast<void *const *>(
      static_cast<const uint8_t *>(terminal) + 0x138);
  if (linked) {
    typedef bool (*Operation)(void *, void *, void *, bool, uint32_t);
    Operation *methods = *static_cast<Operation **>(linked);
    methods[64](linked, reference, text, false, true);
  }
  return true;
}
}   // namespace f4m_1403155d0

// @f4 0x1403160c0
// TESFurniture::ShouldPrioritizeForMultiActorUse   tesfurniture.cpp:1284
namespace f4m_1403160d0 {
struct Condition;
struct Reference;
struct ReferenceSource;

struct ConditionEvaluator
{
    virtual void Reset();
    virtual bool Evaluate(Condition* condition, Reference* target);
};

struct ReferenceCount
{
    virtual void Retain();
    virtual void DeleteThis();

    long countAndFlags;

    void Release()
    {
        if ((_InterlockedDecrement(&countAndFlags) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

struct Reference
{
    void* operations;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadFlags;
    uint8_t formType;
    uint8_t formState;
    uint32_t changeFlags;
    ReferenceCount lifetime;
    uint64_t attachedState[4];
    ConditionEvaluator evaluator;
};

struct ReferencePtr
{
    Reference* pointer;
};

struct Candidate
{
    void* definition;
    void* data;
    Condition* condition;
    uint64_t flags;
};

struct Candidates
{
    Candidate* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct ConditionGroup
{
    uint64_t groupState[49];
    Candidates candidates;
};

struct ReferenceHandle
{
    uint32_t value;
};

ReferenceHandle* TESObjectREFR_GetMarkerUser(ReferenceSource* source, ReferenceHandle* handle, uint32_t index, bool includeDisabled);
bool BSPointerHandleManagerInterface_GetSmartPointer(const ReferenceHandle* handle, ReferencePtr* reference);

inline Reference* ResolveCandidate(ReferenceHandle candidateHandle)
{
    ReferencePtr candidate = { 0 };
    BSPointerHandleManagerInterface_GetSmartPointer(&candidateHandle, &candidate);
    return candidate.pointer;
}

bool TESFurniture_ShouldPrioritizeForMultiActorUse(const ConditionGroup* group, Reference* subject, ReferenceSource* source)
{
    bool matched = false;
    const Candidates& candidates = group->candidates;
    if (candidates.count > 1)
    {
        bool hasOtherCondition = false;
        bool hasMatchingCandidate = false;
        for (uint32_t index = 0; index < candidates.count; ++index)
        {
            if (matched)
            {
                break;
            }

            Condition* condition = candidates.entries[index].condition;
            ReferenceHandle handle;
            Reference* candidateReference = ResolveCandidate(*TESObjectREFR_GetMarkerUser(source, &handle, index, false));
            if (candidateReference && candidateReference != subject)
            {
                if (condition)
                {
                    hasOtherCondition = true;
                    matched = hasMatchingCandidate;
                }
            }
            else if (condition)
            {
                hasMatchingCandidate = subject->evaluator.Evaluate(condition, 0);
                matched = hasMatchingCandidate;
            }
            else
            {
                hasMatchingCandidate = true;
                matched = hasOtherCondition;
            }
            if (candidateReference)
            {
                candidateReference->lifetime.Release();
            }
        }
    }
    return matched;
}
}   // namespace f4m_1403160d0

// @f4 0x140316900
// TESFurniture::ShouldIgnoreNavmeshObstacleCutting   tesfurniture.cpp:1434
namespace f4m_140316910 {
struct ConditionTarget;

// Condition interface; slot 1 evaluates it against a target.
class ConditionCheck
{
public:
    virtual ~ConditionCheck();
    virtual bool Evaluate(ConditionTarget* target, ConditionTarget* other);
};

// Object with an embedded condition and a flag (bit 28) that bypasses it.
struct ConditionalObject
{
    uint8_t headerData[0xd8];
    ConditionCheck condition;   // 0xd8
    uint8_t pade0[0x17c - 0xe0];
    uint32_t flags;             // 0x17c

    bool IsAlwaysTrue() const { return (flags >> 28) & 1; }
};

ConditionTarget* PowerArmor_GetFurnitureKeyword(ConditionalObject* object);

// True when the bypass flag is set or the condition passes for the object's target.
bool TESFurniture_ShouldIgnoreNavmeshObstacleCutting(ConditionalObject* object)
{
    return object->IsAlwaysTrue() || object->condition.Evaluate(PowerArmor_GetFurnitureKeyword(object), 0);
}
}   // namespace f4m_140316910

// @f4 0x140316960
// TESFurniture::GetObstacle   tesfurniture.cpp:1444
namespace f4m_140316970 {
// src: reasoned (an embedded condition list with a check in slot 1)
class Conditions_140316970
{
public:
    virtual void Unk00();
    virtual bool Evaluate(void* subject, void* target); // slot 1
};

void* PowerArmor_GetFurnitureKeyword(); // the player

// src: RTTI
class BGSTerminal
{
public:
    bool TESFurniture_GetObstacle();
    bool IsDeleted() const { return (flags10 >> 25) & 1; }
    bool IsLocked() const { return (flags17C >> 28) & 1; }

    uint8_t              unk000[0x10];
    uint32_t             flags10;    // 0x10
    uint8_t              unk014[0xC4];
    Conditions_140316970 conditions; // 0xD8
    uint8_t              unk0E0[0x9C];
    uint32_t             flags17C;   // 0x17C
};

// Virtual slot 34: true when the terminal is not locked, its conditions fail for the player, and flag 25 is set.
bool BGSTerminal::TESFurniture_GetObstacle()
{
    if (!IsLocked() && !conditions.Evaluate(PowerArmor_GetFurnitureKeyword(), NULL) && IsDeleted())
        return true;
    return false;
}
}   // namespace f4m_140316970

// @f4 0x1403169d0
// TESFurniture::ClearContainer   tesfurniture.cpp:254
namespace f4m_1403169e0 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

struct BSTDefaultScatterTable;

// Entry names are the real ones; the table fields named uiUnknown are guesses. Offsets are the real ones.
template <class K, class V>
struct BSTScatterTableEntry
{
    K Key;
    V Value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    // GetAt, GetAtImpl, RemoveAt and RemoveImpl follow the symbol map; their bodies and parameters are reasoned.
    const Entry* GetAt(const Entry* apTable, unsigned int auiHash, const Key& arKey) const
    {
        const Entry* pFound = 0;
        if (apTable)
        {
            const Entry* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    bool GetAtImpl(const Key& arKey, Value& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
        const Entry* pEntry = GetAt(pTable, uiHash, arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    void RemoveAt(Entry* apTable, unsigned int auiHash, const Key& arKey)
    {
        if (!apTable)
            return;
        Entry* pEntry = &apTable[auiHash & (uiSize - 1)];
        if (!pEntry->pNext)
            return;
        Entry* pPrevious = 0;
        do
        {
            if (pEntry->Key == arKey)
            {
                Entry* pNext = pEntry->pNext;
                if (pNext == pTerminator)
                {
                    if (pPrevious)
                        pPrevious->pNext = pTerminator;
                    pEntry->pNext = 0;
                }
                else
                {
                    pEntry->pNext = 0;
                    memcpy_s(pEntry, sizeof(*pEntry), pNext, sizeof(*pNext));
                    pNext->pNext = 0;
                }
                ++uiFree;
                return;
            }
            pPrevious = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pTerminator);
    }

    void RemoveImpl(const Key& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
        RemoveAt(pTable, uiHash, arKey);
    }

    uint64_t uiUnknown00;     // meaning unknown
    unsigned int uiUnknown08; // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    uint64_t uiAllocator;     // meaning unknown (allocator state)
    Entry* pTable;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019 (class TESContainer, 24 bytes)
class TESContainer : public BaseFormComponent
{
public:
    struct ContainerObject;

    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

class TESFurniture;

// The furniture-to-container map of TESFurniture.cpp (its real symbol name is unknown).
extern BSTHashMap<TESFurniture*, TESContainer*, BSTDefaultScatterTable> DAT_1436e33b8;

class TESFurniture
{
protected:
    void ClearContainer();
};

// src: PC_PDB_2019 0x1403169e0
void TESFurniture::ClearContainer()
{
    TESContainer* pcont = 0;
    DAT_1436e33b8.GetAtImpl(this, pcont);
    if (pcont)
    {
        DAT_1436e33b8.RemoveImpl(this);
        delete pcont;
    }
}
}   // namespace f4m_1403169e0

// @f4 0x140316cf0
// TESFurniture::SetupSpecial   tesfurniture.cpp:800
namespace f4m_140316d00 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t BSTSingletonImplicit_QInstance();

void TESFurniture_SetupSpecial(int64_t argument1)

{
  int64_t value1;
  char value2;
  
  value1 = BSTSingletonImplicit_QInstance();
  value2 = (char)((*reinterpret_cast<const StoredCallback1*>((*(int64_t *)(argument1 + 0xd8) + 8)))((uint64_t)((int64_t *)(argument1 + 0xd8)), (uint64_t)(*(uint64_t *)(value1 + 0x708)), (uint64_t)(0)));
  if (value2 != '\0') {
    *(uint32_t *)(argument1 + 0x17c) = *(uint32_t *)(argument1 + 0x17c) | 0x20000000;
    return;
  }
  *(uint32_t *)(argument1 + 0x17c) = *(uint32_t *)(argument1 + 0x17c) & 0xdfffffff;
  return;
}
}   // namespace f4m_140316d00

// @f4 0x140316dc0
// `anonymous namespace'::LookupKeyword   tesfurniture.cpp:111
namespace f4m_140316dd0 {
// The engine's fixed string.  src: RTTI (BSFixedString)
class BSFixedString
{
public:
    BSFixedString(const char* aStr);
    ~BSFixedString();

    void* m_pData;
};

// The looked-up record.  src: reasoned name
struct Record
{
    char pad000[0x1a];
    unsigned char m_type;   // 0x1a
};

// Looks the record up by name.  src: reasoned name
extern "C" Record* TESForm_GetFormByEditorID(BSFixedString& aName);

// Looks up the named record and keeps it only when it has the wanted type.
// src: reasoned name
Record* LookupKeyword_f(const char* a1)
{
    Record* result = NULL;
    Record* r = TESForm_GetFormByEditorID(BSFixedString(a1));
    if (r != NULL && r->m_type == 4)
        result = r;
    return result;
}
}   // namespace f4m_140316dd0

// @f4 0x140316e10
// `anonymous namespace'::GetComponentsFURN   tesfurniture.cpp:124
namespace f4m_140316e20 {
// Form whose sub-records can be looked up by their four-character type.
class RecordedForm
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void* GetObjectTemplateData();

    void* GetComponentsFURN_f(uint32_t type);

    uint8_t pad008[0x158];
    uint8_t appearanceData[8];  // 0x160
};

void* TESFurniture_GetContainer(RecordedForm* form);
void* TESForm_GetFormComponentFromForm(RecordedForm* form, uint32_t componentKind, uint32_t type);

// Returns the data for the given record type ('OBJT', 'APPA', 'CCNT'), falling back to the generic component lookup.
void* RecordedForm::GetComponentsFURN_f(uint32_t type)
{
    void* data = 0;
    if (type == 0x544a424f)  // 'OBJT'
        data = GetObjectTemplateData();
    else if (type == 0x41505041)  // 'APPA'
        data = appearanceData;
    else if (type == 0x544e4343)  // 'CCNT'
        data = TESFurniture_GetContainer(this);
    if (!data)
        data = TESForm_GetFormComponentFromForm(this, 0x1b, type);
    return data;
}
}   // namespace f4m_140316e20

// @f4 0x140316ea0
// <lambda_cfdfa0f96d6d04816e5cb4b60af92c60>::operator()   tesfurniture.cpp:283
namespace f4m_140316eb0 {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436cdf48[];
extern unsigned char DAT_1436cb140[];

uint32_t lambda_cfdfa0f9_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint32_t*>(value2) = static_cast<uint32_t>(value1);
    if (!(static_cast<uint32_t>(value1) == 0)) {
        if (!(value3 == 0)) {
            const uint64_t callResult1 = TESForm_GetFile(value3, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            TESForm_AddCompileIndex(value2, callResult1);
            const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value2);
            const uint64_t callResult3 = TESForm_GetFormByNumericID(value7);
            const uint64_t callResult4 = RTDynamicCast(callResult3, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cdf48), 0);
            *reinterpret_cast<uint64_t*>(arg2 + 0x10) = callResult4;
            return 1;
        }
        *reinterpret_cast<uint64_t*>(arg2 + 0x10) = value1;
        return 1;
    }
    *reinterpret_cast<uint64_t*>(arg2 + 0x10) = value1;
    return 1;
}
}   // namespace f4m_140316eb0

// @f4 0x140317040
// <lambda_21a38b9e5420c49e271e00398e946a4f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140317050 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_21a38b9e_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140317050

// @f4 0x1403170d0
// <lambda_dbb9135880d3ad24adab39f63d533b81>::operator()   bgsmod_bridge.h:107
namespace f4m_1403170e0 {
// Table of callbacks indexed by the dispatch code stored in the event argument.
extern "C" {
extern void* Property_Bridge_PropertyA[];
}

// The reference carries its kind byte at +0xc2; only kind 42 (and 0 / absent)
// are allowed through to the dispatch logic.
struct RefData {
    char pad[0xc2];
    uint8_t kind;
};

// Holds the dispatch code at +8.
struct DispatchArgs {
    char pad[8];
    uint32_t code;
};

// A pair of indirect pointers used as the callback's first and third arguments.
struct CallbackTargets {
    void** first;
    void** second;
};

typedef void (*Callback)(void* first, void* middle, void* third, void* extra);

// Routes an event to the registered callback for its dispatch code.
// Returns 1 after dispatch (or when the event is filtered out).
extern "C" int lambda_dbb91358_op_call(CallbackTargets* targets, RefData* ref, DispatchArgs* args, void* extra)
{
    if (ref) {
        uint8_t kind = ref->kind;
        if (kind && kind != 0x2a)
            return 1;
    }

    uint32_t code = args->code & 0x7ff;
    if (code < 1) {
        Callback callback = (Callback)Property_Bridge_PropertyA[(uintptr_t)code * 6];
        if (callback) {
            void* third = *targets->second;
            void* first = *targets->first;
            callback(first, args, third, extra);
        }
    }
    return 1;
}
}   // namespace f4m_1403170e0

// @f4 0x1403172a0
// <lambda_3cbd6713084461e70e34eb5665ede6af>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403172b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3cbd6713_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1403172b0

// @f4 0x140317440
// <lambda_467e152c799bd6f0687fb6d8e278a0b9>::operator()   bgsobjectinstanceextra.h:212
namespace f4m_140317450 {
// addr: 0x140317450
// src: public symbol TESFurniture lambda operator(), PC_PDB_2019 0x140317450

struct ConditionTarget_140317450;
struct ConditionSubject_140317450;

struct ConditionItem_140317450
{
    void* pData;
    uint32_t uiFunctionIndex : 11;
    uint32_t uiKind : 2;
};

struct ConditionForm_140317450
{
    uint8_t aucHeader[0xc2];
    uint8_t ucType;
};

typedef void (*ConditionCallback_140317450)(ConditionTarget_140317450* apTarget, ConditionItem_140317450* apItem, ConditionSubject_140317450* apSubject, bool abFlag);

struct ConditionFunctionEntry_140317450
{
    ConditionCallback_140317450 pCallback;
    const char* pName;
    uint64_t auiUnused[4];
};

extern ConditionFunctionEntry_140317450 Property_Bridge_PropertyA[1];

struct ConditionContext_140317450
{
    ConditionTarget_140317450** ppTarget;
    ConditionSubject_140317450** ppSubject;
};

struct ConditionVisitor_140317450
{
    uint32_t* puiMode;
    bool* pbSawKindOne;
    bool* pbSawKindTwo;
    ConditionContext_140317450* pContext;
    ConditionForm_140317450** ppForm;
    bool* pbFlag;

    int32_t lambda_467e152c_op_call(ConditionItem_140317450* apItem);
};

int32_t ConditionVisitor_140317450::lambda_467e152c_op_call(ConditionItem_140317450* apItem)
{
    if (*puiMode != 3)
    {
        uint32_t kind = apItem->uiKind;
        if (kind == 1)
            *pbSawKindOne = true;
        else if (kind == 2)
            *pbSawKindTwo = true;
    }
    uint32_t mode = *puiMode;
    if (mode == 3 || apItem->uiKind == mode)
    {
        bool flag = *pbFlag;
        ConditionForm_140317450* form = *ppForm;
        ConditionContext_140317450* context = pContext;
        if (!form || !form->ucType || form->ucType == 0x2a)
        {
            uint32_t index = apItem->uiFunctionIndex;
            if (index < 1)
            {
                ConditionCallback_140317450 callback = Property_Bridge_PropertyA[index].pCallback;
                if (callback)
                    callback(*context->ppTarget, apItem, *context->ppSubject, flag);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140317450

// @f4 0x1403177d0
// <lambda_218a9c1c2785ce6cecbcc4e7e0eeeedc>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_1403177e0 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t lambda_5ceb06b2_op_call(Target_1403546d0* target, LookupForm_1403546d0* form, bool option);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = lambda_5ceb06b2_op_call(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t lambda_218a9c1c_op_call(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::lambda_218a9c1c_op_call(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_1403177e0

// @f4 0x140317a10
// BSTArray<BSFurnitureMarker,BSTArrayHeapAllocator>::ForEach<<lambda_cfdfa0f96d6d04816e5cb4b60af92c60> >   bstarray.h:700
namespace f4m_140317a20 {
namespace BSContainer
{
	enum ForEachResult
	{
		kAbort = 0,
		kContinue = 1
	};
}

class TESFile;

class TESForm
{
public:
	virtual ~TESForm();
	TESFile* GetFile(int aiIndex);
	static void AddCompileIndex(unsigned int& aruiFormID, TESFile* apFile);
	static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class BGSKeyword : public TESForm
{
};

struct BSFurnitureMarker
{
	float fPosX;
	float fPosY;
	float fPosZ;
	float fHeading;
	BGSKeyword* pKeyword;
	uint32_t uiEntryTypes;
	uint32_t uiPad1C;
};

struct FurnitureMarkerKeywordFixup
{
	TESForm* pForm;
	unsigned int& ruiFormID;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	BSContainer::ForEachResult BSTArray_ForEach(const FurnitureMarkerKeywordFixup& functor);
};

// src: PC_PDB_2019 0x140317a20
BSContainer::ForEachResult BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::BSTArray_ForEach(const FurnitureMarkerKeywordFixup& functor)
{
	BSFurnitureMarker* pIt = 0;
	if (size)
	{
		pIt = static_cast<BSFurnitureMarker*>(data);
	}
	BSFurnitureMarker* pEnd = !size ? 0 : pIt + size;
	for (; pIt != pEnd; ++pIt)
	{
		BGSKeyword* pKeyword = pIt->pKeyword;
		unsigned int& ruiFormID = functor.ruiFormID;
		TESForm* pForm = functor.pForm;
		unsigned int uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pKeyword));
		ruiFormID = uiID;
		if (uiID && pForm)
		{
			TESFile* pFile = pForm->GetFile(-1);
			TESForm::AddCompileIndex(ruiFormID, pFile);
			pKeyword = dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(ruiFormID));
		}
		pIt->pKeyword = pKeyword;
	}
	return BSContainer::kContinue;
}
}   // namespace f4m_140317a20

// @f4 0x140317b80
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_218a9c1c2785ce6cecbcc4e7e0eeeedc> >   bgsobjectinstanceextra.h:144
namespace f4m_140317b90 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Owner {
    uint8_t pad[0x18];
    Source* source;
};

extern Object* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int lambda_5ceb06b2_op_call(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void BGSObjectInstanceExtra_ForEachModIndexData(Owner* self, Context** context)
{
    Source* source = self->source;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = BGSObjectInstanceExtra_GetModFromID(item->id);
        if (object) {
            Context* current = *context;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!lambda_5ceb06b2_op_call(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace f4m_140317b90

// @f4 0x140317c70
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_32edab63947171687a440f2de18378c9> >   bgsobjectinstanceextra.h:144
namespace f4m_140317c80 {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t formId);

struct RecordTable_140317c80 {
    uint8_t* payload;   
    uint32_t length;    
    uint32_t unk0c;     
};

struct TableEntry_140317c80 {
    uint32_t formId;    
    uint32_t unk04;     
};

struct TableOwner_140317c80 {
    void* unk00;          
    void* unk08;          
    void* unk10;          
    RecordTable_140317c80* table;   
};

int lambda_6df4dd12_op_call(void* context, void* record, TableEntry_140317c80* entry);

void BGSObjectInstanceExtra_ForEachModIndexData_2(void* object, void* contextPtr)
{
    TableOwner_140317c80* owner = (TableOwner_140317c80*)object;
    void** context = (void**)contextPtr;
    RecordTable_140317c80* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_140317c80* entries = 0;
    uint32_t index;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_140317c80*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    for (index = 0; index < count; ++index)
    {
        TableEntry_140317c80* entry = &entries[index];
        void* record = BGSObjectInstanceExtra_GetModFromID(entry->formId);
        if (record != 0)
        {
            if (lambda_6df4dd12_op_call(*context, record, entry) == 0)
                break;
        }
    }
}
}   // namespace f4m_140317c80

// @f4 0x1403181f0
// BGSMod::Container::ForEachPropertyMod<<lambda_467e152c799bd6f0687fb6d8e278a0b9> >   bgsmod_container.h:312
namespace f4m_140318200 {
struct RecordTable_140318200 {
    uint8_t* payload;   
    uint32_t length;    
    uint32_t unk0c;     
};

struct TableEntry_140318200 {
    uint64_t unk00;     
    uint64_t unk08;     
};

int lambda_467e152c_op_call(void* context, TableEntry_140318200* entry);

int BGSMod_Container_ForEachPropertyMod(RecordTable_140318200* table, void* context)
{
    uint32_t count = 0;
    TableEntry_140318200* entries = 0;
    uint32_t index = 0;
    int result;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 2; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 1)
                {
                    count = *(uint32_t*)trailer >> 4;
                    entries = (TableEntry_140318200*)(payload + offset);
                    count &= 0xfffff;
                    goto scanLoop;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }

    entries = 0;
    count = 0;

scanLoop:
    result = 1;
    do
    {
        if (index >= count)
            break;
        result = lambda_467e152c_op_call(context, &entries[index]);
        ++index;
    } while (result == 1);

    return result;
}
}   // namespace f4m_140318200

// @f4 0x140318bd0
// BSScrapArray<BSFurnitureMarkerSaveStruct>::~BSScrapArray<BSFurnitureMarkerSaveStruct>
namespace f4m_140318be0 {
struct BSFurnitureMarkerSaveStruct;  // BSFurnitureMarkerSaveStruct
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSFurnitureMarkerSaveStruct, BSScrapArrayAllocator>
struct BSFurnitureMarkerSaveStructArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_2();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSFurnitureMarkerSaveStructArrayScrap::BSScrapArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140318be0

// @f4 0x140318c00
// BSScrapArray<`anonymous namespace'::BSFurnitureMarkerSaveStruct_BeforeVersion125>::~BSScrapArray<`anonymous namespace'::BSFurnitureMarkerSaveStruct_BeforeVersion125>
namespace f4m_140318c10 {
struct Anonymous_namespace_BSFurnitureMarkerSaveStruct_BeforeVersion125;  // `anonymous_namespace'::BSFurnitureMarkerSaveStruct_BeforeVersion125
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<`anonymous_namespace'::BSFurnitureMarkerSaveStruct_BeforeVersion125, BSScrapArrayAllocator>
struct Anonymous_namespace_BSFurnitureMarkerSaveStruct_BeforeVersion125ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_3();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void Anonymous_namespace_BSFurnitureMarkerSaveStruct_BeforeVersion125ArrayScrap::BSScrapArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140318c10

// @f4 0x140318f50
// BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager> >::operator=
namespace f4m_140318f60 {
struct Counted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct RefObject
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct RefPtr
{
    RefObject* object;
};

RefPtr& BSPointerHandleSmartPointer_op_assign(RefPtr* self, RefPtr* source)
{
    RefObject* next = source->object;
    RefObject* previous = self->object;
    if (previous != next)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->counted.refCount);
        self->object = next;
        if (previous != NULL)
        {
            Counted* oldCounted = &previous->counted;
            long newCount = _InterlockedDecrement(&oldCounted->refCount);
            if ((newCount & 0x3ff) == 0)
                oldCounted->unknown008();
        }
    }
    return *self;
}
}   // namespace f4m_140318f60

// @f4 0x140319150
// `anonymous namespace'::ServeJailTimeCallback::operator()   tesfurniture.cpp:975
namespace f4m_140319160 {
extern "C" {
    extern void* pPlayer;
}

extern "C" void ServeJailTimeCallback_op_call(void* rcx, uint8_t flag);

extern "C" void ServeJailTimeCallback_op_call(void* rcx, uint8_t flag)
{
    if (flag == 0)
    {
        void** vtable = *reinterpret_cast<void***>(pPlayer);
        typedef void (*Func)(void*);
        Func f = reinterpret_cast<Func>(vtable[0x6D8 / 8]);
        f(pPlayer);
    }
}
}   // namespace f4m_140319160

// @f4 0x1403193d0
// `anonymous namespace'::ServeJailTimeCallback::`scalar deleting destructor'
namespace f4m_1403193e0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c632f8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ServeJailTimeCallback_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c632f8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1403193e0

// @f4 0x140319420
// TESFurniture::`scalar deleting destructor'
namespace f4m_140319430 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESFurniture_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESFurniture_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESFurniture_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140319430

// @f4 0x140319610
// TESContainer::AllocateNewContainerArray   tescontainer.h:255
namespace f4m_140319620 {
// src: PC_PDB_2019 0x140319620
// Shared/TESForms/Objects/TESFurniture.cpp

class ContainerObject;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESContainer : public BaseFormComponent
{
public:
    void AllocateNewContainerArray(unsigned int auiCount);

    ContainerObject** pContainerObjectsA;  // 0x08
    unsigned int uiNumContainerObjects;    // 0x10
};

extern "C"
{
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    void* MemoryManager_Allocate(char* cbuffer, unsigned long long size, unsigned int align, bool unk);
    extern unsigned int DAT_1438cce00;
    extern char DAT_1438cc980[];
}

inline void* operator new[](size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
}

void TESContainer::AllocateNewContainerArray(unsigned int auiCount)
{
    if (pContainerObjectsA || auiCount == 0)
        return;

    pContainerObjectsA = new ContainerObject*[auiCount];
    memset(pContainerObjectsA, 0, auiCount * sizeof(ContainerObject*));
    uiNumContainerObjects = auiCount;
}
}   // namespace f4m_140319620

// @f4 0x140319710
// BGSMod::Property::Bridge<TESFurniture::InstanceData>::ApplyMods   bgsmod_bridge.h:127
namespace f4m_140319720 {
struct Object_140319720
{
    uint64_t unk00;                       
    uint32_t type;                        
    uint32_t unk0c;                       
};

class Target_140319720
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90(void* context);
};

typedef void (*Callback_140319720)(Target_140319720* target, Object_140319720* entry, void* context, bool flag);

extern Callback_140319720 Property_Bridge_PropertyA[];

void Property_Bridge_ApplyMods_2(void* unused, Target_140319720* target, Object_140319720* entries, void* context, uint32_t count)
{
    Object_140319720* entry = entries;
    for (uint32_t i = 0; i < count; ++i)
    {
        uint32_t index = entry->type & 0x7ff;
        if (index < 1)
        {
            size_t slot = (size_t)index * 6;
            Callback_140319720 callback = Property_Bridge_PropertyA[slot];
            if (callback != 0)
                callback(target, entry, context, true);
        }
        ++entry;
    }

    if (target != 0)
        target->unk90(context);
}
}   // namespace f4m_140319720

// @f4 0x140319c30
// BGSMod::Property::Bridge<TESFurniture::InstanceData>::GetPropertyCount   bgsmod_bridge.h:139
namespace f4m_140319c40 {
// Reports whether this form takes part in the action being queried.
int Property_Bridge_GetPropertyCount()
{
    return 1;
}
}   // namespace f4m_140319c40

// @f4 0x140319cf0
// BGSMod::Property::Bridge<TESFurniture::InstanceData>::GetPropertyIndex   bgsmod_bridge.h:148
namespace f4m_140319d00 {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);

struct Entry_140319d00 {
    const char* name;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" Entry_140319d00 DAT_1436e33f8[1];

extern "C" int32_t Property_Bridge_GetPropertyIndex(void* self, const char* name)
{
    uint32_t index = 0;
    Entry_140319d00* entry = DAT_1436e33f8;
    do {
        const char* entryName = entry->name;
        if (entryName != nullptr && name != nullptr) {
            if (_stricmp(entryName, name) == 0) {
                return (int32_t)index;
            }
        }
        ++index;
        ++entry;
    } while (index < 1);
    return -1;
}
}   // namespace f4m_140319d00

// @f4 0x1429c3680
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_1429c3690 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429c3690()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_1429c3690

// @f4 0x1429c3710
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429c3720 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429c3720

// @f4 0x1429c3720
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429c3730 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429c3730

// @f4 0x1429c3730
// `anonymous namespace'::`dynamic initializer for 'AllFurnitureContainersMap''   tesfurniture.cpp:144
namespace f4m_1429c3740 {
extern uint8_t destroy_AllFurnitureContainersMap;
void* atexit_f(void*);

void* init_AllFurnitureContainersMap(void) {
    return atexit_f(&destroy_AllFurnitureContainersMap);
}
}   // namespace f4m_1429c3740

// @f4 0x1429c3740
// `dynamic initializer for 'CantWaitKeyword_DO''   tesfurniture.cpp:88
namespace f4m_1429c3750 {
extern unsigned char CantWaitKeyword_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_CantWaitKeyword_DO();

void init_CantWaitKeyword_DO()
{
    BGSDefaultObject_ctor(CantWaitKeyword_DO_f, "FurnitureCantWaitKeyword_DO", 4, "Keyword to indicate furniture in which an actor can't pass time.");
    atexit_f(destroy_CantWaitKeyword_DO);
}
}   // namespace f4m_1429c3750

// @f4 0x1429c37c0
// `dynamic initializer for 'DetectWhileSleepingKeywordDO_SC''   tesfurniture.cpp:87
namespace f4m_1429c37d0 {
extern unsigned char DetectWhileSleepingKeywordDO_SC_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_DetectWhileSleepingKeywordDO_SC();

void init_DetectWhileSleepingKeywordDO_SC()
{
    BGSDefaultObject_ctor(DetectWhileSleepingKeywordDO_SC_f, "DetectWhileSleepingKeyword_DO", 4, "Keyword to indicate sleep furniture in which an actor should still do detection.");
    atexit_f(destroy_DetectWhileSleepingKeywordDO_SC);
}
}   // namespace f4m_1429c37d0

// @f4 0x1429c3810
// `anonymous namespace'::`dynamic initializer for 'FURNregister''   tesfurniture.cpp:142
namespace f4m_1429c3820 {
extern unsigned char DAT_1458e33b4[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsFURN_f();

void init_FURNregister()
{
    RegisterComponentAccessFunction_ctor(DAT_1458e33b4, 0x2a, GetComponentsFURN_f);
}
}   // namespace f4m_1429c3820

// @f4 0x1429c3830
// `dynamic initializer for 'FurnitureAllowPerspectiveSwitchAfterSitting_DO''   tesfurniture.cpp:93
namespace f4m_1429c3840 {
extern unsigned char FurnitureAllowPerspectiveSwitchAfterSitting_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_FurnitureAllowPerspectiveSwitchAfterSitting_DO();

void init_FurnitureAllowPerspectiveSwitchAfterSitting_DO()
{
    BGSDefaultObject_ctor(FurnitureAllowPerspectiveSwitchAfterSitting_DO_f, "FurnitureAllowPerspectiveSwitchAfterSitting_DO", 4, "Furnitures with this keyword will allow perspective switching, even if the furniture is marked as 1st/3rd Only");
    atexit_f(destroy_FurnitureAllowPerspectiveSwitchAfterSitting_DO);
}
}   // namespace f4m_1429c3840

// @f4 0x1429c3870
// `anonymous namespace'::`dynamic initializer for 'FurnitureFullAction''   tesfurniture.cpp:98
namespace f4m_1429c3880 {
extern unsigned char DAT_1458e3508[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_FurnitureFullAction();

void init_FurnitureFullAction()
{
    BGSDefaultObject_ctor(DAT_1458e3508, "FurnitureFullAction_DO", 6, "Action sent when a piece of furniture is full and has the play anim when full flag set.");
    atexit_f(destroy_FurnitureFullAction);
}
}   // namespace f4m_1429c3880

// @f4 0x1429c38b0
// `anonymous namespace'::`dynamic initializer for 'FurnitureNoLongerFullAction''   tesfurniture.cpp:99
namespace f4m_1429c38c0 {
extern unsigned char DAT_1458e3540[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_FurnitureNoLongerFullAction();

void init_FurnitureNoLongerFullAction()
{
    BGSDefaultObject_ctor(DAT_1458e3540, "FurnitureNoLongerFullAction_DO", 6, "Action sent when a piece of furniture, with the play anim when full flag set, was full but one actor is exiting.");
    atexit_f(destroy_FurnitureNoLongerFullAction);
}
}   // namespace f4m_1429c38c0

// @f4 0x1429c38f0
// `anonymous namespace'::`dynamic initializer for 'IgnoreWorkbenchData_DO''   tesfurniture.cpp:106
namespace f4m_1429c3900 {
extern unsigned char DAT_1458e3658[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IgnoreWorkbenchData_DO();

void init_IgnoreWorkbenchData_DO()
{
    BGSDefaultObject_ctor(DAT_1458e3658, "IgnoreWorkbenchDataKeyword_DO", 4, "Keyword to make the game ignore the workbench data on a furniture.");
    atexit_f(destroy_IgnoreWorkbenchData_DO);
}
}   // namespace f4m_1429c3900

// @f4 0x1429c3930
// `anonymous namespace'::`dynamic initializer for 'IsSleepFurnitureKeyword_S''   tesfurniture.cpp:100
namespace f4m_1429c3940 {
extern unsigned char DAT_1458e3578[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IsSleepFurnitureKeyword_S();

void init_IsSleepFurnitureKeyword_S()
{
    BGSDefaultObject_ctor(DAT_1458e3578, "IsSleepFurniture_DO", 4, "Keyword applied to furniture to determine it's a sleep furniture.");
    atexit_f(destroy_IsSleepFurnitureKeyword_S);
}
}   // namespace f4m_1429c3940

// @f4 0x1429c3970
// `anonymous namespace'::`dynamic initializer for 'KeywordCanUseThisFurnitureForCombatDO_SC''   tesfurniture.cpp:102
namespace f4m_1429c3980 {
extern unsigned char DAT_1458e35e8[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordCanUseThisFurnitureForCombatDO_SC();

void init_KeywordCanUseThisFurnitureForCombatDO_SC()
{
    BGSDefaultObject_ctor(DAT_1458e35e8, "CanUseThisFurnitureForCombat_DO", 4, "The keyword to add to furniture to allow people to use it while in combat.");
    atexit_f(destroy_KeywordCanUseThisFurnitureForCombatDO_SC);
}
}   // namespace f4m_1429c3980

// @f4 0x1429c39b0
// `anonymous namespace'::`dynamic initializer for 'KeywordFurnitureThirdPersonOnlyDO_SC''   tesfurniture.cpp:104
namespace f4m_1429c39c0 {
extern unsigned char DAT_1458e3620[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordFurnitureThirdPersonOnlyDO_SC();

void init_KeywordFurnitureThirdPersonOnlyDO_SC()
{
    BGSDefaultObject_ctor(DAT_1458e3620, "FurnitureThirdPersonOnly_DO", 4, "The keyword to add to furniture to force it to be 3rd person only.");
    atexit_f(destroy_KeywordFurnitureThirdPersonOnlyDO_SC);
}
}   // namespace f4m_1429c39c0

// @f4 0x1429c39f0
// `anonymous namespace'::`dynamic initializer for 'KeywordPlayerShouldPathToFurnitureDO_SC''   tesfurniture.cpp:101
namespace f4m_1429c3a00 {
extern unsigned char DAT_1458e35b0[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordPlayerShouldPathToFurnitureDO_SC();

void init_KeywordPlayerShouldPathToFurnitureDO_SC()
{
    BGSDefaultObject_ctor(DAT_1458e35b0, "PlayerShouldPathToFurniture_DO", 4, "The keyword to add to furniture to have the player path to it rather than pop instantly.");
    atexit_f(destroy_KeywordPlayerShouldPathToFurnitureDO_SC);
}
}   // namespace f4m_1429c3a00

// @f4 0x1429c3a30
// `dynamic initializer for 'LinkedWorkbenchContainer_DO''   tesfurniture.cpp:91
namespace f4m_1429c3a40 {
extern unsigned char LinkedWorkbenchContainer_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_LinkedWorkbenchContainer_DO();

void init_LinkedWorkbenchContainer_DO()
{
    BGSDefaultObject_ctor(LinkedWorkbenchContainer_DO_f, "LinkedWorkbenchContainer_DO", 4, "The container we should use in addition to this workbench's container as an item source.");
    atexit_f(destroy_LinkedWorkbenchContainer_DO);
}
}   // namespace f4m_1429c3a40

// @f4 0x1429c3a70
// `dynamic initializer for 'WorkbenchChemlabKeyword_DO''   tesfurniture.cpp:90
namespace f4m_1429c3a80 {
struct DefaultObject1429c3a80;
// The global BGSDefaultObject and its at-exit destructor.
extern DefaultObject1429c3a80 WorkbenchChemlabKeyword_DO_f;
void destroy_WorkbenchChemlabKeyword_DO();
// BGSDefaultObject constructor (name, form type, description).
void BGSDefaultObject_ctor(DefaultObject1429c3a80* object, const char* name, uint8_t formType, const char* description);
int atexit_f(void (*function)());

// src: string "WorkbenchChemlabKeyword_DO" - static initializer of that default object.
void init_WorkbenchChemlabKeyword_DO()
{
    BGSDefaultObject_ctor(&WorkbenchChemlabKeyword_DO_f, "WorkbenchChemlabKeyword_DO", 4, "Keyword indicating a workbench used for making chems.");
    atexit_f(destroy_WorkbenchChemlabKeyword_DO);
}
}   // namespace f4m_1429c3a80

// @f4 0x1429c3ab0
// `dynamic initializer for 'WorkbenchCookingKeyword_DO''   tesfurniture.cpp:89
namespace f4m_1429c3ac0 {
extern unsigned char WorkbenchCookingKeyword_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkbenchCookingKeyword_DO();

void init_WorkbenchCookingKeyword_DO()
{
    BGSDefaultObject_ctor(WorkbenchCookingKeyword_DO_f, "WorkbenchCookingKeyword_DO", 4, "Keyword indicating a workbench used for cooking food.");
    atexit_f(destroy_WorkbenchCookingKeyword_DO);
}
}   // namespace f4m_1429c3ac0

// @f4 0x1429c3cb0
// `anonymous namespace'::`dynamic initializer for 'sFurnitureFactory''   tesfurniture.cpp:97
namespace f4m_1429c3cc0 {
extern unsigned char DAT_142c770a8[];
extern unsigned char FurnitureBridgeInstance[];
extern void* sFurnitureFactory_f;
extern void* DAT_1436e33b0;
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_f(void (*)());
void destroy_sFurnitureFactory();

void init_sFurnitureFactory()
{
    IFormFactory_RegisterFormFactory(0x2a, &sFurnitureFactory_f);
    sFurnitureFactory_f = DAT_142c770a8;
    DAT_1436e33b0 = FurnitureBridgeInstance;
    atexit_f(destroy_sFurnitureFactory);
}
}   // namespace f4m_1429c3cc0

// @f4 0x142b63e70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b63e80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142b63e80

// @f4 0x142b63e80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b63e90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142b63e90

// @f4 0x142b63e90
// `anonymous namespace'::`dynamic atexit destructor for 'AllFurnitureContainersMap''
namespace f4m_142b63ea0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e33c0;
void BSTScatterTableBase_dtor(void *object);

void destroy_AllFurnitureContainersMap_2() { BSTScatterTableBase_dtor(&DAT_1436e33c0); }
}   // namespace f4m_142b63ea0

// @f4 0x142b63ea0
// `dynamic atexit destructor for 'CantWaitKeyword_DO''
namespace f4m_142b63eb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CantWaitKeyword_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_CantWaitKeyword_DO() { BGSDefaultObject_dtor(&CantWaitKeyword_DO_f); }
}   // namespace f4m_142b63eb0

// @f4 0x142b63eb0
// `dynamic atexit destructor for 'DetectWhileSleepingKeywordDO_SC''
namespace f4m_142b63ec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DetectWhileSleepingKeywordDO_SC_f;
void BGSDefaultObject_dtor(void *object);

void destroy_DetectWhileSleepingKeywordDO_SC() { BGSDefaultObject_dtor(&DetectWhileSleepingKeywordDO_SC_f); }
}   // namespace f4m_142b63ec0

// @f4 0x142b63ec0
// `dynamic atexit destructor for 'FurnitureAllowPerspectiveSwitchAfterSitting_DO''
namespace f4m_142b63ed0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FurnitureAllowPerspectiveSwitchAfterSitting_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_FurnitureAllowPerspectiveSwitchAfterSitting_DO() { BGSDefaultObject_dtor(&FurnitureAllowPerspectiveSwitchAfterSitting_DO_f); }
}   // namespace f4m_142b63ed0

// @f4 0x142b63ed0
// `anonymous namespace'::`dynamic atexit destructor for 'FurnitureFullAction''
namespace f4m_142b63ee0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3508;
void BGSDefaultObject_dtor(void *object);

void destroy_FurnitureFullAction() { BGSDefaultObject_dtor(&DAT_1458e3508); }
}   // namespace f4m_142b63ee0

// @f4 0x142b63ee0
// `anonymous namespace'::`dynamic atexit destructor for 'FurnitureNoLongerFullAction''
namespace f4m_142b63ef0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3540;
void BGSDefaultObject_dtor(void *object);

void destroy_FurnitureNoLongerFullAction() { BGSDefaultObject_dtor(&DAT_1458e3540); }
}   // namespace f4m_142b63ef0

// @f4 0x142b63ef0
// `anonymous namespace'::`dynamic atexit destructor for 'IgnoreWorkbenchData_DO''
namespace f4m_142b63f00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3658;
void BGSDefaultObject_dtor(void *object);

void destroy_IgnoreWorkbenchData_DO() { BGSDefaultObject_dtor(&DAT_1458e3658); }
}   // namespace f4m_142b63f00

// @f4 0x142b63f00
// `anonymous namespace'::`dynamic atexit destructor for 'IsSleepFurnitureKeyword_S''
namespace f4m_142b63f10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3578;
void BGSDefaultObject_dtor(void *object);

void destroy_IsSleepFurnitureKeyword_S() { BGSDefaultObject_dtor(&DAT_1458e3578); }
}   // namespace f4m_142b63f10

// @f4 0x142b63f10
// `anonymous namespace'::`dynamic atexit destructor for 'KeywordCanUseThisFurnitureForCombatDO_SC''
namespace f4m_142b63f20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e35e8;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordCanUseThisFurnitureForCombatDO_SC() { BGSDefaultObject_dtor(&DAT_1458e35e8); }
}   // namespace f4m_142b63f20

// @f4 0x142b63f20
// `anonymous namespace'::`dynamic atexit destructor for 'KeywordFurnitureThirdPersonOnlyDO_SC''
namespace f4m_142b63f30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3620;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordFurnitureThirdPersonOnlyDO_SC() { BGSDefaultObject_dtor(&DAT_1458e3620); }
}   // namespace f4m_142b63f30

// @f4 0x142b63f30
// `anonymous namespace'::`dynamic atexit destructor for 'KeywordPlayerShouldPathToFurnitureDO_SC''
namespace f4m_142b63f40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e35b0;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordPlayerShouldPathToFurnitureDO_SC() { BGSDefaultObject_dtor(&DAT_1458e35b0); }
}   // namespace f4m_142b63f40

// @f4 0x142b63f40
// `dynamic atexit destructor for 'LinkedWorkbenchContainer_DO''
namespace f4m_142b63f50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LinkedWorkbenchContainer_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_LinkedWorkbenchContainer_DO() { BGSDefaultObject_dtor(&LinkedWorkbenchContainer_DO_f); }
}   // namespace f4m_142b63f50

// @f4 0x142b63f50
// `dynamic atexit destructor for 'WorkbenchChemlabKeyword_DO''
namespace f4m_142b63f60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkbenchChemlabKeyword_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkbenchChemlabKeyword_DO_2() { BGSDefaultObject_dtor(&WorkbenchChemlabKeyword_DO_f); }
}   // namespace f4m_142b63f60

// @f4 0x142b63f60
// `dynamic atexit destructor for 'WorkbenchCookingKeyword_DO''
namespace f4m_142b63f70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkbenchCookingKeyword_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkbenchCookingKeyword_DO() { BGSDefaultObject_dtor(&WorkbenchCookingKeyword_DO_f); }
}   // namespace f4m_142b63f70
