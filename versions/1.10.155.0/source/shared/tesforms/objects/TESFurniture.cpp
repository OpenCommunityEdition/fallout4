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

// @f4 0x140314130
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140314140 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140314140

// @f4 0x140314150
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140314160 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140314160

// @f4 0x140314190
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1403141a0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1403141a0

// @f4 0x1403141a0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403141b0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403141b0

// @f4 0x1403141f0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140314200 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140314200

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

// @f4 0x1403150e0
// TESFurniture::CanSitOn   tesfurniture.cpp:761
namespace f4m_1403150f0 {
// src: RTTI
class TESFurniture {
public:
    bool CanSitOn();

    uint8_t pad00[0x17C];
    uint32_t flags;
};

// Whether flag 0x40000000 is set.  src: modding community (Buffout 4 PDB)
bool TESFurniture::CanSitOn()
{
    return (flags & 0x40000000) > 0;
}
}   // namespace f4m_1403150f0

// @f4 0x140315100
// TESFurniture::CanSleepOn   tesfurniture.cpp:777
namespace f4m_140315110 {
// src: RTTI
class TESFurniture {
public:
    bool CanSleepOn();

    uint8_t pad00[0x17C];
    uint32_t flags;
};

// Whether flag 0x80000000 is set.  src: modding community (Buffout 4 PDB)
bool TESFurniture::CanSleepOn()
{
    return (flags & 0x80000000) > 0;
}
}   // namespace f4m_140315110

// @f4 0x140315120
// TESFurniture::QMustExitToTalk   tesfurniture.cpp:816
namespace f4m_140315130 {
// src: RTTI
class TESFurniture {
public:
    bool QMustExitToTalk();

    uint8_t pad00[0x17C];
    uint32_t flags;
};

// Whether flag 0x8000000 is set.  src: modding community (Buffout 4 PDB)
bool TESFurniture::QMustExitToTalk()
{
    return (flags & 0x8000000) > 0;
}
}   // namespace f4m_140315130

// @f4 0x140315140
// TESFurniture::IsSpecial   tesfurniture.cpp:794
namespace f4m_140315150 {
// src: RTTI
class TESFurniture {
public:
    bool IsSpecial();

    uint8_t pad00[0x17C];
    uint32_t flags;
};

// Whether flag 0x20000000 is set.  src: modding community (Buffout 4 PDB)
bool TESFurniture::IsSpecial()
{
    return (flags & 0x20000000) > 0;
}
}   // namespace f4m_140315150

// @f4 0x140315160
// TESFurniture::GetMarkerEnabled   tesfurniture.cpp:844
namespace f4m_140315170 {
struct Object140315170 {
    uint8_t unk000[0x17c];
    uint32_t mask;
};

// True when bit 'index' (0..21) of the mask is set.
bool TESFurniture_GetMarkerEnabled(Object140315170* object, uint32_t index)
{
    bool result = false;
    if (index < 22) {
        if (object->mask & (1 << index))
            result = true;
    }
    return result;
}
}   // namespace f4m_140315170

// @f4 0x140315190
// TESFurniture::SetMarkerEnabled   tesfurniture.cpp:862
namespace f4m_1403151a0 {
// src: reasoned — updates one of the object's 22 category bits.
void SetObjectCategoryBit(void *object, uint32_t category, bool enabled) {
  if (category < 22) {
    uint32_t mask = 1u << category;
    uint32_t *flags =
        reinterpret_cast<uint32_t *>(static_cast<uint8_t *>(object) + 0x17C);
    if (enabled)
      *flags |= mask;
    else
      *flags &= ~mask;
  }
}
}   // namespace f4m_1403151a0

// @f4 0x1403151c0
// TESFurniture::SetDropStaticAvoidNode   tesfurniture.cpp:1424
namespace f4m_1403151d0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt17CMask10000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[95] |= 0x10000000;
    } else {
        fields[95] &= ~0x10000000;
    }
}
}   // namespace f4m_1403151d0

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

// @f4 0x140315390
// TESFurniture::GetIgnoreWorkbenchDataKeyword   tesfurniture.cpp:909
namespace f4m_1403153a0 {
extern void* DAT_1458e3678;

void* TESFurniture_GetIgnoreWorkbenchDataKeyword()
{
    return DAT_1458e3678;
}
}   // namespace f4m_1403153a0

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

// @f4 0x1403153c0
// TESFurniture::VerifyMarkers   tesfurniture.cpp:531
namespace f4m_1403153d0 {
// Does nothing (an empty override or callback).
void TESFurniture_VerifyMarkers()
{
}
}   // namespace f4m_1403153d0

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

// @f4 0x140316cb0
// TESFurniture::SetCanSitOn   tesfurniture.cpp:767
namespace f4m_140316cc0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt17CMask40000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[95] |= 0x40000000;
    } else {
        fields[95] &= ~0x40000000;
    }
}
}   // namespace f4m_140316cc0

// @f4 0x140316cd0
// TESFurniture::SetCanSleepOn   tesfurniture.cpp:783
namespace f4m_140316ce0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt17CMask80000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[95] |= 0x80000000;
    } else {
        fields[95] &= ~0x80000000;
    }
}
}   // namespace f4m_140316ce0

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

// @f4 0x140316d70
// <lambda_fab083d48d51c53164b630bc4d9228cb>::operator()   aiprocess.h:1380
namespace f4m_140316d80 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_fab083d4_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140316d80

// @f4 0x140316da0
// <lambda_9d7be34e8ccbc81d78ec5bb957c27bf8>::operator()   aiprocess.h:1395
namespace f4m_140316db0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_9d7be34e_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140316db0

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

// @f4 0x140316f40
// <lambda_d1febc328276ac1d9f99df6c9ec163db>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140316f50 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_d1febc32_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140316f50

// @f4 0x140316fc0
// <lambda_4081d6609ac83a0eb03ceb79c50722e8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140316fd0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_4081d660_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140316fd0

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

// @f4 0x140317180
// <lambda_52a3d4e4a7b2628da364c859540aa019>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140317190 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_52a3d4e4_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140317190

// @f4 0x1403171d0
// <lambda_52a3d4e4a7b2628da364c859540aa019>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1403171e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_52a3d4e4(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1403171e0

// @f4 0x140317250
// <lambda_12bcd1d2e7662c26161e47afb9be38b7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140317260 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_12bcd1d2_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140317260

// @f4 0x140317270
// <lambda_12bcd1d2e7662c26161e47afb9be38b7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140317280 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_12bcd1d2(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140317280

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

// @f4 0x1403172f0
// <lambda_3cbd6713084461e70e34eb5665ede6af>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140317300 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3cbd6713(ManagedObject* const& object)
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
}   // namespace f4m_140317300

// @f4 0x1403173b0
// <lambda_27be115b8305b6b4295187c825f24e9e>::operator()   aiprocess.h:1441
namespace f4m_1403173c0 {
class TESForm;
class FormEntryArray;

struct FormEntry1403173c0 {
    TESForm* form;
};

struct FormTypeCollector1403173c0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry1403173c0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1403173c0(FormTypeCollector1403173c0* collector, const FormEntry1403173c0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1403173c0

// @f4 0x1403173f0
// <lambda_6c7d75ecf9c2d63d446e23d0b2c71bb7>::operator()   aiprocess.h:1453
namespace f4m_140317400 {
void BSTArray_Add_2(void* apArg1);

int lambda_6c7d75ec_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140317400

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

// @f4 0x1403175e0
// <lambda_9317639b821f8c717527b49e96413ee4>::operator()   bgsobjectinstanceextra.h:289
namespace f4m_1403175f0 {
struct CategorizedEntry {
    uint8_t unknown00[0x88];
    uint8_t children[0x3d];
    uint8_t category;
};

struct CategorizedEntryVisitor {
    const bool* filterByCategory;
    const uint8_t* category;
    CategorizedEntry** currentEntry;
    bool* currentFlag;
    void* context;

    uint32_t Visit(CategorizedEntry* entry, void* unused, bool flag);
};

void BGSMod_Container_ForEachPropertyMod(void* children, void* context);

// src: reasoned name (visits each entry, optionally only those of one category, with the current entry published)
uint32_t CategorizedEntryVisitor::Visit(CategorizedEntry* entry, void* unused, bool flag)
{
    if (!*filterByCategory || entry->category == *category) {
        *currentEntry = entry;
        *currentFlag = flag;
        BGSMod_Container_ForEachPropertyMod(entry->children, context);
        *currentEntry = 0;
        *currentFlag = true;
    }
    return 1;
}
}   // namespace f4m_1403175f0

// @f4 0x140317670
// <lambda_7f507289ea910a061a04856684811722>::operator()   aiprocess.h:1441
namespace f4m_140317680 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_7f507289_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140317680

// @f4 0x140317730
// <lambda_6df4dd12f0ed43e481cbb6df16e1c34a>::operator()   bgsobjectinstanceextra.h:190
namespace f4m_140317740 {
struct WorkItem;

// Pointers to the fields a worker writes its progress into.
struct WorkState
{
    bool* inUse;            // 0x00
    uint8_t* ownerId;       // 0x08
    WorkItem** current;     // 0x10
    uint8_t* state;         // 0x18
    void* context;          // 0x20
};

// The caller's view of the worker that owns the state.
struct WorkerContext
{
    bool* active;           // 0x00
    WorkState* state;       // 0x08
};

// The part of a work item that is handed to the worker.
struct WorkSection
{
    uint8_t unknown[0x3D];
};

struct WorkItem
{
    uint8_t unknown00[0x10];
    uint32_t flags;         // 0x10
    uint8_t unknown14[0x74];
    WorkSection section;    // 0x88
    uint8_t ownerId;        // 0xC5
};

// The request that describes the work to perform.
struct WorkRequest
{
    uint8_t unknown0[5];
    uint8_t priority;       // 0x05
    bool skip;              // 0x06
};

extern void BGSMod_Container_ForEachPropertyMod(WorkSection* section, void* context);

int lambda_6df4dd12_op_call(WorkerContext* context, WorkItem* item, WorkRequest* request)
{
    if (request->skip)
        return 1;

    if (*context->active)
    {
        const bool selected = ((item->flags >> 7) & 1) != 0;
        if (selected)
            return 1;
    }

    uint8_t priority = request->priority;
    WorkState* state = context->state;
    if (*state->inUse && item->ownerId != *state->ownerId)
        return 1;

    *state->current = item;
    *state->state = priority;
    BGSMod_Container_ForEachPropertyMod(&item->section, state->context);
    *state->current = 0;
    *state->state = 1;
    return 1;
}
}   // namespace f4m_140317740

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

// @f4 0x140317850
// <lambda_32edab63947171687a440f2de18378c9>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_140317860 {
struct Form;
struct VisitorContext;

struct FormRecord
{
    uint32_t formId;
    uint8_t flags;
    uint8_t type;
    bool excluded;
};

enum VisitResult { Continue = 1 };

struct FormVisitor
{
    VisitorContext* context;

    VisitResult lambda_32edab63_op_call(const FormRecord& record) const;
};

Form* BGSObjectInstanceExtra_GetModFromID(uint32_t formId);
VisitResult lambda_6df4dd12_op_call(VisitorContext* context, Form* form, const FormRecord& record);

VisitResult FormVisitor::lambda_32edab63_op_call(const FormRecord& record) const
{
    Form* form = BGSObjectInstanceExtra_GetModFromID(record.formId);
    if (form)
        return lambda_6df4dd12_op_call(context, form, record);
    return Continue;
}
}   // namespace f4m_140317860

// @f4 0x1403178a0
// BSCRC32::CRC<TESFurniture *>   bscrc32.h:107
namespace f4m_1403178b0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1403178b0

// @f4 0x1403178c0
// BSCRC32::CRC<TESFurniture *>   bscrc32.h:96
namespace f4m_1403178d0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_2(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_1403178d0

// @f4 0x1403178e0
// BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:606
namespace f4m_1403178f0 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_1403178f0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1403178f0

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

// @f4 0x140317ae0
// BGSObjectInstanceExtra::ForEachAttachmentAndIndex<<lambda_5ceb06b2184948b7e03c18de1916d287> >   bgsobjectinstanceextra.h:175
namespace f4m_140317af0 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData(object, &holderPtr);
}
}   // namespace f4m_140317af0

// @f4 0x140317b10
// BGSObjectInstanceExtra::ForEachAttachmentIndexAndRank<<lambda_9317639b821f8c717527b49e96413ee4> >   bgsobjectinstanceextra.h:188
namespace f4m_140317b20 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_2(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_2(object, &holderPtr);
}
}   // namespace f4m_140317b20

// @f4 0x140317b40
// BGSObjectInstanceExtra::ForEachMod<<lambda_6ab927c887b54e5f102a091da8cbdf9d> >   bgsobjectinstanceextra.h:162
namespace f4m_140317b50 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData(owner, &saved);
}
}   // namespace f4m_140317b50

// @f4 0x140317b60
// BGSObjectInstanceExtra::ForEachMod<<lambda_6df4dd12f0ed43e481cbb6df16e1c34a> >   bgsobjectinstanceextra.h:162
namespace f4m_140317b70 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_2(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_2(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_2(owner, &saved);
}
}   // namespace f4m_140317b70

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

// @f4 0x1403182a0
// BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:342
namespace f4m_1403182b0 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1403182b0

// @f4 0x140318350
// BSTScatterTableBase<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140318360 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_140318360
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140318410
// BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:438
namespace f4m_140318420 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140318420

// @f4 0x140318580
// BSTScatterTableBase<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1058
namespace f4m_140318590 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_140318590

// @f4 0x140318620
// BSScrapArray<char>::BSScrapArray<char>   bsscraparray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_140318630 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 1);
    return storage;
}
}   // namespace f4m_140318630
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140318690
// BSScrapArray<BSFurnitureMarkerSaveStruct>::BSScrapArray<BSFurnitureMarkerSaveStruct>   bsscraparray.inl:48
namespace f4m_1403186a0 {
void BSTArray_ctor(void* apThis);

void* BSScrapArray_ctor_2(void* apThis)
{
	BSTArray_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1403186a0

// @f4 0x1403186b0
// BSScrapArray<`anonymous namespace'::BSFurnitureMarkerSaveStruct_BeforeVersion125>::BSScrapArray<`anonymous namespace'::BSFurnitureMarkerSaveStruct_BeforeVersion125>   bsscraparray.inl:48
namespace f4m_1403186c0 {
void BSTArray_ctor_2(void* apThis);

void* BSScrapArray_ctor_3(void* apThis)
{
	BSTArray_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_1403186c0

// @f4 0x1403186d0
// BSTArray<char,BSScrapArrayAllocator>::BSTArray<char,BSScrapArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1403186e0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor_3(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 1);
    return storage;
}
}   // namespace f4m_1403186e0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140318740
// BSTArray<BSFurnitureMarkerSaveStruct,BSScrapArrayAllocator>::BSTArray<BSFurnitureMarkerSaveStruct,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_140318750 {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" bool BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142c49db8;

struct BSScrapArrayAllocator_140318750 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;
};

struct Functor_140318750 {
    void* vtable;
    void* allocator;
};

extern "C" BSScrapArrayAllocator_140318750* BSTArray_ctor(BSScrapArrayAllocator_140318750* self, uint32_t capacity, uint32_t size)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    BSTArrayBase_ctor(&self->size);
    Functor_140318750 functor;
    functor.vtable = &DAT_142c49db8;
    uint32_t allocCount = capacity > size ? capacity : size;
    self->size = 0;
    functor.allocator = self;
    bool ok = BSTArrayBase_InitialReserve(&self->size, &functor, allocCount, 0x18);
    if (ok && size != 0) {
        self->size = size;
    }
    return self;
}
}   // namespace f4m_140318750

// @f4 0x1403187d0
// BSTArray<`anonymous namespace'::BSFurnitureMarkerSaveStruct_BeforeVersion125,BSScrapArrayAllocator>::BSTArray<`anonymous namespace'::BSFurnitureMarkerSaveStruct_BeforeVersion125,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_1403187e0 {
extern "C" {
    extern void* DAT_142c49db8[];
    void __fastcall BSTArrayBase_ctor(void* scrap);
    bool __fastcall BSTArrayBase_InitialReserve(void* scrap, void* functor, uint32_t count, uint32_t elemSz);
}

struct _1403187e0_Functor {
    void* vtbl;
    void* target;
};

struct _1403187e0_Arr {
    void* data;
    uint64_t f08;
    uint32_t f10;
    uint8_t pad14[4];
    uint32_t size;

    // src: reasoned name
    _1403187e0_Arr* __fastcall InitCap(uint32_t a, uint32_t b);
};

// Initializes scrap array fields and reserves capacity up to max(a, b).
_1403187e0_Arr* __fastcall _1403187e0_Arr::InitCap(uint32_t a, uint32_t b) {
    data = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&size);
    _1403187e0_Functor fn;
    fn.vtbl = DAT_142c49db8;
    size = 0;
    fn.target = this;
    if (BSTArrayBase_InitialReserve(&size, &fn, (a > b) ? a : b, 20)) {
        if (b != 0) {
            size = b;
        }
    }
    return this;
}
}   // namespace f4m_1403187e0

// @f4 0x140318860
// BSTArray<TESFurniture::EntryPointData,BSTArrayHeapAllocator>::BSTArray<TESFurniture::EntryPointData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140318870 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140318870

// @f4 0x140318880
// BSTArray<BSFurnitureMarker,BSTArrayHeapAllocator>::BSTArray<BSFurnitureMarker,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140318890 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_5(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140318890

// @f4 0x1403189f0
// ConcreteBoundObjectFormFactory<TESFurniture,42,22,3>::ConcreteBoundObjectFormFactory<TESFurniture,42,22,3>   tesobject.h:147
namespace f4m_140318a00 {
struct FUN_140318a00_Factory {
    void** vtable;
    void* name;
    void* extra;
};

void IFormFactory_RegisterFormFactory(uint8_t type, FUN_140318a00_Factory* factory);

extern void* DAT_142c77008[];
extern void* DAT_142c770a8[];

// Constructor: registers the furniture factory under form type 0x2a and installs the bound-object factory vtable.
FUN_140318a00_Factory* ConcreteBoundObjectFormFactory_ctor(FUN_140318a00_Factory* factory, void* name, void* extra)
{
    factory->name = name;
    factory->vtable = DAT_142c77008;
    IFormFactory_RegisterFormFactory(0x2a, factory);
    factory->vtable = DAT_142c770a8;
    factory->extra = extra;
    return factory;
}
}   // namespace f4m_140318a00

// @f4 0x140318a40
// ConcreteFormFactory<TESFurniture,42>::ConcreteFormFactory<TESFurniture,42>   tesform.h:206
namespace f4m_140318a50 {
class TESForm;
class TESFurniture;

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
ConcreteFormFactory<TESFurniture, 42>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(42, this);
}
}   // namespace f4m_140318a50

// @f4 0x140318ba0
// BSScrapArray<char>::~BSScrapArray<char>
namespace f4m_140318bb0 {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<char, BSScrapArrayAllocator>
struct CharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void CharArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140318bb0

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

// @f4 0x140318c30
// BSTArray<char,BSScrapArrayAllocator>::~BSTArray<char,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140318c40 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140318c40

// @f4 0x140318c60
// BSTArray<BSFurnitureMarkerSaveStruct,BSScrapArrayAllocator>::~BSTArray<BSFurnitureMarkerSaveStruct,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140318c70 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140318c70

// @f4 0x140318c90
// BSTArray<`anonymous namespace'::BSFurnitureMarkerSaveStruct_BeforeVersion125,BSScrapArrayAllocator>::~BSTArray<`anonymous namespace'::BSFurnitureMarkerSaveStruct_BeforeVersion125,BSScrapArrayAllocator   bstarray.inl:155
namespace f4m_140318ca0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140318ca0

// @f4 0x140318cc0
// BSTArray<TESFurniture::EntryPointData,BSTArrayHeapAllocator>::~BSTArray<TESFurniture::EntryPointData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140318cd0 {
struct TESFurniture_EntryPointData;  // TESFurniture::EntryPointData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator>
struct TESFurniture_EntryPointDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESFurniture_EntryPointDataArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140318cd0

// @f4 0x140318d00
// BSTArray<BSFurnitureMarker,BSTArrayHeapAllocator>::~BSTArray<BSFurnitureMarker,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140318d10 {
struct BSFurnitureMarker;  // BSFurnitureMarker
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>
struct BSFurnitureMarkerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSFurnitureMarkerArray::BSTArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140318d10

// @f4 0x140318da0
// BSTScatterTableBase<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1024
namespace f4m_140318db0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140318db0

// @f4 0x140318ed0
// ConcreteFormFactory<TESFurniture,42>::~ConcreteFormFactory<TESFurniture,42>   tesform.h:207
namespace f4m_140318ee0 {
class TESForm;
class TESFurniture;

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
ConcreteFormFactory<TESFurniture, 42>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(42);
    IFormFactory_dtor(this);
}
}   // namespace f4m_140318ee0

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

// @f4 0x140318fa0
// NiPointer<Actor>::operator=   nismartpointer.h:143
namespace f4m_140318fb0 {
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

RefPtr& NiPointer_op_assign(RefPtr* self, RefPtr* source)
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
}   // namespace f4m_140318fb0

// @f4 0x140319010
// BGSMod::Property::Bridge<TESFurniture::InstanceData>::Entry::operator==   bgsmod_bridge.h:326
namespace f4m_140319020 {
// addr: 0x140319020
// src: reasoned name — compares a stored name with an optional name, ignoring case.

bool Bridge_Entry_op_equals(const void *object, const char *name) {
  const char *stored = *reinterpret_cast<const char *const *>(
      static_cast<const uint8_t *>(object) + 0x10);
  return (stored && name) ? (_stricmp(stored, name) == 0) : false;
}
}   // namespace f4m_140319020

// @f4 0x1403190f0
// BGSMod::Property::Bridge<TESFurniture::InstanceData>::Entry::operator()   bgsmod_bridge.h:298
namespace f4m_140319100 {
extern "C" void Bridge_Entry_op_call(void* self, void* a2, void* a3, void* a4, uint8_t a5)
{
    typedef void (*TargetFn)(void*, void*, void*, uint8_t);
    TargetFn fn = *reinterpret_cast<TargetFn*>(self);
    if (fn != nullptr) {
        fn(a2, a3, a4, a5);
    }
}
}   // namespace f4m_140319100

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

// @f4 0x1403191e0
// BSTScatterTableEntry<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1403191f0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<TESFurniture*, TESContainer*>: one slot of the hash table.
struct TESFurnitureTESContainerEntry {
    void* key;
    void* value;
    TESFurnitureTESContainerEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    TESFurnitureTESContainerEntry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
TESFurnitureTESContainerEntry* TESFurnitureTESContainerEntry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_1403191f0

// @f4 0x140319230
// ConcreteBoundObjectFormFactory<TESFurniture,42,22,3>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140319240 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESFurniture;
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

ConcreteFormFactory<TESFurniture, 42>* ConcreteBoundObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESFurniture, 42>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESFurniture, 42>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140319240
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403192a0
// ConcreteFormFactory<TESFurniture,42>::`scalar deleting destructor'
namespace f4m_1403192b0 {
struct FurnitureFormFactory
{
    const void* const* vtable;
};

struct FormMemoryManager;
extern const void* const DAT_142c77008[];
extern FormMemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(FurnitureFormFactory* factory);
extern void MemoryManager_UpdateInitState(FormMemoryManager* manager, unsigned int* state);
extern void MemoryManager_Deallocate(FormMemoryManager* manager, void* object, bool aligned);

FurnitureFormFactory* ConcreteFormFactory_scalar_deleting_destructor(FurnitureFormFactory* factory, unsigned int flags)
{
    factory->vtable = DAT_142c77008;
    IFormFactory_UnregisterFormFactory(42);
    IFormFactory_dtor(factory);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_1403192b0

// @f4 0x140319310
// ConcreteObjectFormFactory<TESFurniture,42,22,3>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140319320 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESFurniture;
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

ConcreteFormFactory<TESFurniture, 42>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESFurniture, 42>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESFurniture, 42>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140319320
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140319380
// BSFurnitureMarker::`scalar deleting destructor'
namespace f4m_140319390 {
struct MemoryManager;
struct ManagedObject;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

ManagedObject* BSFurnitureMarker_scalar_deleting_destructor(ManagedObject* object, uint32_t deletionFlags)
{
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140319390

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

// @f4 0x140319480
// BSTArray<char,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_140319490 {
class ScrapHeap;

// BSTArray<char, BSScrapArrayAllocator>
struct CharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(char&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t CharArrayScrap::Add(char&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(char));
    new (&static_cast<char*>(data)[index]) char(static_cast<char&&>(item));
    return index;
}
}   // namespace f4m_140319490

// @f4 0x1403194e0
// BSTArray<TESFurniture::EntryPointData,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1403194f0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1403194f0

// @f4 0x140319540
// BSTArray<char,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140319550 {
class ScrapHeap;

// BSTArray<char, BSScrapArrayAllocator>
struct CharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CharArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 1  /* sizeof(char) */);
}
}   // namespace f4m_140319550

// @f4 0x140319580
// BSTArray<TESFurniture::EntryPointData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140319590 {
struct TESFurniture_EntryPointData;  // TESFurniture::EntryPointData

// BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator>
struct TESFurniture_EntryPointDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESFurniture_EntryPointDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(TESFurniture::EntryPointData) */);
}
}   // namespace f4m_140319590

// @f4 0x1403195c0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1403195d0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<TESFurniture*, TESContainer*>: one slot of the hash table.
struct TESFurnitureTESContainerEntry {
    void* key;
    void* value;
    TESFurnitureTESContainerEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture*, TESContainer*>>
struct TESFurnitureTESContainerEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESFurnitureTESContainerEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(TESFurnitureTESContainerEntry), 0, false);
}
}   // namespace f4m_1403195d0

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

// @f4 0x1403196b0
// BGSMod::Property::Bridge<TESFurniture::InstanceData>::ApplyMods   bgsmod_bridge.h:105
namespace f4m_1403196c0 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090(void* value);
};

struct ArgList
{
    void* unknown000;
    void* unknown008;
};

extern "C" void BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank(void* context, ArgList* args, void* value, bool flag);

void Property_Bridge_ApplyMods(void* owner, Object* object, void* context, void* value)
{
    ArgList args;
    args.unknown000 = &object;
    args.unknown008 = &value;
    BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank(context, &args, value, true);
    if (object != 0)
        object->unknown090(value);
}
}   // namespace f4m_1403196c0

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

// @f4 0x1403197b0
// BSTArray<char,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1403197c0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1403197c0

// @f4 0x1403197e0
// BSTArray<BSFurnitureMarkerSaveStruct,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1403197f0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1403197f0

// @f4 0x140319810
// BSTArray<`anonymous namespace'::BSFurnitureMarkerSaveStruct_BeforeVersion125,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140319820 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_3(bool enable);
};

void NiCamera::BSTArray_Clear_3(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140319820

// @f4 0x140319840
// BSTArray<TESFurniture::EntryPointData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140319850 {
struct TESFurniture_EntryPointData;  // TESFurniture::EntryPointData

// BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator>
struct TESFurniture_EntryPointDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESFurniture_EntryPointDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140319850

// @f4 0x140319870
// BSTArray<BSFurnitureMarker,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140319880 {
struct BSFurnitureMarker;  // BSFurnitureMarker

// BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>
struct BSFurnitureMarkerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSFurnitureMarkerArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140319880

// @f4 0x1403198c0
// BSTArray<BSFurnitureMarker,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1403198d0 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

extern NiPoint3 NiPoint3_ZERO;
class BGSKeyword;

class BSFurnitureMarker {
public:
    BSFurnitureMarker() : offset(NiPoint3_ZERO), keyword(nullptr), flags(0), markerIndex(-1) {}

    NiPoint3 offset;
    BGSKeyword* keyword;
    unsigned flags;
    int markerIndex;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

// src: PC_PDB_2019 0x1403198d0
template <>
void BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    BSFurnitureMarker* next = static_cast<BSFurnitureMarker*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSFurnitureMarker;
}
}   // namespace f4m_1403198d0

// @f4 0x140319920
// BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:209
namespace f4m_140319930 {
void BSTScatterTableKernel_ConstructEntry(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        void* ptr = *(void**)apArg3;
        *(void**)apArg1 = ptr;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_140319930

// @f4 0x140319940
// ConcreteFormFactory<TESFurniture,42>::Create   tesform.h:210
namespace f4m_140319950 {
class MemoryManager;
class TESFurniture;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESFurniture* TESFurniture_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESFurniture, static_cast<ENUM_FORM_ID>(42)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESFurniture* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESFurniture* ConcreteFormFactory<TESFurniture, static_cast<ENUM_FORM_ID>(42)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x1a0;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return TESFurniture_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140319950

// @f4 0x140319990
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1403199a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1403199a0

// @f4 0x140319a70
// BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:301
namespace f4m_140319a80 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140319a80

// @f4 0x140319ad0
// BSTScatterTableBase<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1133
namespace f4m_140319ae0 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_140319ae0

// @f4 0x140319b70
// ConcreteFormFactory<TESFurniture,42>::GetFormID   tesform.h:219
namespace f4m_140319b80 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESFurniture factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESFurnitureFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x2a);
}
}   // namespace f4m_140319b80

// @f4 0x140319b80
// ConcreteFormFactory<TESFurniture,42>::GetFormName   tesform.h:215
namespace f4m_140319b90 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140319b90

// @f4 0x140319b90
// BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:236
namespace f4m_140319ba0 {
// BSTScatterTableEntry<TESFurniture*, TESContainer*>: one slot of the hash table.
struct TESFurnitureTESContainerEntry {
    void* key;
    void* value;
    TESFurnitureTESContainerEntry* next;
};

// BSTScatterTableKernel for keys TESFurniture* and values TESContainer*: the counts of a hash table.
struct TESFurnitureTESContainerEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESFurnitureTESContainerEntry* BSTScatterTableKernel_GetNewEntry(TESFurnitureTESContainerEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESFurnitureTESContainerEntry* TESFurnitureTESContainerEntryKernel::BSTScatterTableKernel_GetNewEntry(TESFurnitureTESContainerEntry* entries)
{
    TESFurnitureTESContainerEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140319ba0

// @f4 0x140319bf0
// ConcreteObjectFormFactory<TESFurniture,42,22,3>::GetObjectCategory   tesform.h:235
namespace f4m_140319c00 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESFurniture factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESFurnitureFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace f4m_140319c00

// @f4 0x140319c00
// ConcreteObjectFormFactory<TESFurniture,42,22,3>::GetObjectName   tesform.h:233
namespace f4m_140319c10 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140319c10

// @f4 0x140319c10
// ConcreteObjectFormFactory<TESFurniture,42,22,3>::GetObjectType   tesform.h:234
namespace f4m_140319c20 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESFurniture factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESFurnitureFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x16);
}
}   // namespace f4m_140319c20

// @f4 0x140319c20
// ConcreteBoundObjectFormFactory<TESFurniture,42,22,3>::GetPropertyBridge   tesobject.h:149
namespace f4m_140319c30 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* ConcreteBoundObjectFormFactory_GetPropertyBridge(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140319c30

// @f4 0x140319c30
// BGSMod::Property::Bridge<TESFurniture::InstanceData>::GetPropertyCount   bgsmod_bridge.h:139
namespace f4m_140319c40 {
// Reports whether this form takes part in the action being queried.
int Property_Bridge_GetPropertyCount()
{
    return 1;
}
}   // namespace f4m_140319c40

// @f4 0x140319c40
// BGSMod::Property::Bridge<TESFurniture::InstanceData>::GetPropertyDisplayName   bgsmod_bridge.h:178
namespace f4m_140319c50 {
class TESBoundObject;
class TBO_InstanceData;
class TESFurniture {
public:
    class InstanceData;
};

namespace BGSMod {
namespace Filter {
class Value;
}
namespace Property {
class Mod;

struct PropertyEntry {
    void (*apply)(TBO_InstanceData*, const Mod*, TESBoundObject*, unsigned char);
    bool (*get)(const TBO_InstanceData&, Filter::Value&);
    const char* name;
    const Setting* displayName;
    const Setting* displayScale;
    bool propertyFlag;
};

extern "C" const PropertyEntry Property_Bridge_PropertyA[];

template <class T>
class Bridge {
public:
    virtual const char* GetPropertyDisplayName(unsigned int auiIndex) const;
    virtual bool GetPropertyValue(unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const;
};

// src: PC_PDB_2019 0x140319c50
template <>
const char* Bridge<TESFurniture::InstanceData>::GetPropertyDisplayName(unsigned int auiIndex) const
{
    const PropertyEntry& property = Property_Bridge_PropertyA[auiIndex];
    const char* text = property.displayName ? property.displayName->uValue.str : nullptr;
    const char* result = text;
    if (text) {
        if (!text[0])
            result = nullptr;
    }
    return result;
}
}
}
}   // namespace f4m_140319c50

// @f4 0x140319c80
// BGSMod::Property::Bridge<TESFurniture::InstanceData>::GetPropertyDisplayNameGS   bgsmod_bridge.h:194
namespace f4m_140319c90 {
extern "C" {
    extern const void* DAT_1436e3400[];
}

void* Property_Bridge_GetPropertyDisplayNameGS(void* unused_rcx, uint32_t index) {
    uint64_t offset = (uint64_t)index * 3;
    offset <<= 1;
    return (void*)DAT_1436e3400[offset];
}
}   // namespace f4m_140319c90

// @f4 0x140319ca0
// BGSMod::Property::Bridge<TESFurniture::InstanceData>::GetPropertyDisplayScale   bgsmod_bridge.h:206
namespace f4m_140319cb0 {
// What a table entry points to at +0x20: a value with a float at +8.
struct FloatValue_140319cb0
{
	void* unk00;    // 00
	float m_value;  // 08
};

// One entry of the global table (0x30 bytes); GetFloat reads the float value, 1.0 when there is none.
struct TableEntry_140319cb0
{
	void*                 unk00;     // 00
	void*                 unk08;     // 08
	void*                 unk10;     // 10
	void*                 unk18;     // 18
	FloatValue_140319cb0* m_float;   // 20
	void*                 unk28;     // 28

	float GetFloat() const { return m_float ? m_float->m_value : 1.0f; }
};

extern TableEntry_140319cb0 Property_Bridge_PropertyA[];

// The owner of the lookup (its members are not used here).
struct TableReader_140319cb0
{
	float Property_Bridge_GetPropertyDisplayScale(uint32_t a_index) const;
};

// The float of the given table entry, or 1.0 when the entry has none.
float TableReader_140319cb0::Property_Bridge_GetPropertyDisplayScale(uint32_t a_index) const
{
	return Property_Bridge_PropertyA[a_index].GetFloat();
}
}   // namespace f4m_140319cb0

// @f4 0x140319cd0
// BGSMod::Property::Bridge<TESFurniture::InstanceData>::GetPropertyHigherIsBad   bgsmod_bridge.h:218
namespace f4m_140319ce0 {
struct Entry
{
    uint8_t unknown000;
    uint8_t unknown001[0x2F];
};

extern Entry DAT_1436e3410[];

uint8_t Property_Bridge_GetPropertyHigherIsBad(void* object, uint32_t index)
{
    return DAT_1436e3410[index].unknown000;
}
}   // namespace f4m_140319ce0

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

// @f4 0x140319d60
// BGSMod::Property::Bridge<TESFurniture::InstanceData>::GetPropertyName   bgsmod_bridge.h:167
namespace f4m_140319d70 {
extern "C" {
    extern const void* DAT_1436e33f8[];
}

void* Property_Bridge_GetPropertyName(void* unused_rcx, uint32_t index) {
    uint64_t offset = (uint64_t)index * 3;
    offset <<= 1;
    return (void*)DAT_1436e33f8[offset];
}
}   // namespace f4m_140319d70

// @f4 0x140319d80
// BGSMod::Property::Bridge<TESFurniture::InstanceData>::GetPropertyValue   bgsmod_bridge.h:259
namespace f4m_140319d90 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class TESBoundObject;
class TBO_InstanceData;
class TESObjectARMO {
public:
    struct InstanceData;
};

namespace BGSMod {
namespace Filter {
class Value;
}
namespace Property {
class Mod;

struct PropertyEntry {
    void (*apply)(TBO_InstanceData&, const Mod&, const TESBoundObject*, unsigned char);
    typedef bool (*Getter)(const TBO_InstanceData&, Filter::Value&);
    Getter get;
    const char* name;
    const Setting* displayName;
    const Setting* displayScale;
    bool propertyFlag;
};

extern "C" PropertyEntry Property_Bridge_PropertyA[];

template <PropertyEntry::Getter PropertyEntry::*member>
bool ReadProperty(const PropertyEntry& property, const TBO_InstanceData& instance, Filter::Value& value)
{
    bool success = property.*member != nullptr;
    if (success)
        success = (property.*member)(instance, value);
    return success;
}

template <class T>
class Bridge {
public:
    virtual const char* GetPropertyDisplayName(unsigned int auiIndex) const;
    virtual bool GetPropertyValue_140319d90(unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const;
};

// src: PC_PDB_2019 0x140319d90
template <>
bool Bridge<TESObjectARMO::InstanceData>::GetPropertyValue_140319d90(
    unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const
{
    return ReadProperty<&PropertyEntry::get>(Property_Bridge_PropertyA[auiIndex], instance, value);
}
}
}
}   // namespace f4m_140319d90

// @f4 0x140319db0
// BGSMod::Property::Bridge<TESFurniture::InstanceData>::GetViewablePropertyName   bgsmod_bridge.h:229
namespace f4m_140319dc0 {
struct FUN_140319dc0_Result
{
    uint8_t unknown000;
};

class FUN_140319dc0_Object
{
public:
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual FUN_140319dc0_Result* unknown010() = 0;
};

FUN_140319dc0_Result* Property_Bridge_GetViewablePropertyName(FUN_140319dc0_Object* object)
{
    FUN_140319dc0_Result* result = object->unknown010();
    uint8_t code = result->unknown000;
    if (code == 0x65 || code == 0x70 || code == 0x76)
        return result + 2;
    return result + 1;
}
}   // namespace f4m_140319dc0

// @f4 0x140319de0
// BSTScatterTableDefaultHashPolicy<TESFurniture *>::Hash   bstscattertable.h:1634
namespace f4m_140319df0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_140319df0

// @f4 0x140319e50
// BSTArray<char,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140319e60 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 1);
}
}   // namespace f4m_140319e60

// @f4 0x140319e90
// BSTArray<BSFurnitureMarkerSaveStruct,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140319ea0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 24);
}
}   // namespace f4m_140319ea0

// @f4 0x140319ed0
// BSTArray<`anonymous namespace'::BSFurnitureMarkerSaveStruct_BeforeVersion125,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140319ee0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_3(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_3(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 20);
}
}   // namespace f4m_140319ee0

// @f4 0x140319f10
// BSTArray<BSFurnitureMarkerSaveStruct,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_140319f20 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable, addressed directly
// (the checker compares resolved addresses).
extern char DAT_142c49db8;

// Stand-ins (Q5 flagged until include/ has the classes).
struct Base140319f20 {
    uint32_t size;          // +0x00
};

class Cls140319f20 {
public:
    void* unk00;            // +0x00
    void* unk08;            // +0x08
    void* unk10;            // +0x10
    Base140319f20 f18;      // +0x18

    void BSTArray_InitialSetup(uint32_t a2, uint32_t a3);
};

struct FunctorF_140319f20 {
    void* vtbl;
    void* owner;
};

extern bool BSTArrayBase_InitialReserve(Base140319f20*, FunctorF_140319f20*, uint32_t, uint32_t);

void Cls140319f20::BSTArray_InitialSetup(uint32_t a2, uint32_t a3)
{
    FunctorF_140319f20 functor;
    functor.owner = this;
    f18.size = 0;
    functor.vtbl = &DAT_142c49db8;
    uint32_t m = a2 > a3 ? a2 : a3;
    bool ok = BSTArrayBase_InitialReserve(&f18, &functor, m, 0x18);
    if (ok && a3 != 0) {
        f18.size = a3;
    }
}
}   // namespace f4m_140319f20

// @f4 0x140319f70
// BSTArray<`anonymous namespace'::BSFurnitureMarkerSaveStruct_BeforeVersion125,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_140319f80 {
extern const void* const DAT_142c49db8[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor14ByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {DAT_142c49db8, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x14) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_140319f80

// @f4 0x140319ff0
// BSTArray<char,BSScrapArrayAllocator>::Insert   bstarray.inl:745
namespace f4m_14031a000 {
class BSScrapArrayAllocator {
public:
    void* scrapHeap;
    void* items;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

class ByteArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void** items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool BSTArray_Insert(ByteArray* array, uint32_t position, const uint8_t* value)
{
    ScrapArrayAllocatorFunctor allocator(array);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, allocator, static_cast<void**>(array->items),
                                  array->capacity, position, 1);
    if (inserted)
    {
        uint8_t* slot = static_cast<uint8_t*>(array->items) + position;
        if (slot)
            *slot = *value;
    }
    return inserted;
}
}   // namespace f4m_14031a000

// @f4 0x14031a060
// BSTArray<char,BSScrapArrayAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_14031a070 {
uint64_t BSTArrayBase_InsertUninitialized(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c49db8[];

uint64_t BSTArray_InsertUninitialized(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c49db8);
    const uint64_t callResult1 = BSTArrayBase_InsertUninitialized((arg1 + 0x18), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(arg2), 1);
    return callResult1;
}
}   // namespace f4m_14031a070

// @f4 0x14031a0a0
// BSTArray<TESFurniture::EntryPointData,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14031a0b0 {
struct TESFurniture_EntryPointData;  // TESFurniture::EntryPointData

// BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator>
struct TESFurniture_EntryPointDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESFurniture_EntryPointDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(TESFurniture::EntryPointData) */);
}
}   // namespace f4m_14031a0b0

// @f4 0x14031a0d0
// BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:148
namespace f4m_14031a0e0 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14031a0e0

// @f4 0x14031a0e0
// BSFurnitureMarker::QActorMustHaveKeyword   bsfurnituremarker.h:107
namespace f4m_14031a0f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* BSFurnitureMarker_QActorMustHaveKeyword(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_14031a0f0

// @f4 0x14031a0f0
// TESFurniture::QAttachParents   tesfurniture.h:128
namespace f4m_14031a100 {
void* TESFurniture_QAttachParents(void* object)
{
    return static_cast<char*>(object) + 0x160;
}
}   // namespace f4m_14031a100

// @f4 0x14031a100
// PlayerCharacter::QDaysInJail   playercharacter.h:1156
namespace f4m_14031a110 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    long long unk190;
    long long unk198;
    long long unk1a0;
    long long unk1a8;
    long long unk1b0;
    long long unk1b8;
    long long unk1c0;
    long long unk1c8;
    long long unk1d0;
    long long unk1d8;
    long long unk1e0;
    long long unk1e8;
    long long unk1f0;
    long long unk1f8;
    long long unk200;
    long long unk208;
    long long unk210;
    long long unk218;
    long long unk220;
    long long unk228;
    long long unk230;
    long long unk238;
    long long unk240;
    long long unk248;
    long long unk250;
    long long unk258;
    long long unk260;
    long long unk268;
    long long unk270;
    long long unk278;
    long long unk280;
    long long unk288;
    long long unk290;
    long long unk298;
    long long unk2a0;
    long long unk2a8;
    long long unk2b0;
    long long unk2b8;
    long long unk2c0;
    long long unk2c8;
    long long unk2d0;
    long long unk2d8;
    long long unk2e0;
    long long unk2e8;
    long long unk2f0;
    long long unk2f8;
    long long unk300;
    long long unk308;
    long long unk310;
    long long unk318;
    long long unk320;
    long long unk328;
    long long unk330;
    long long unk338;
    long long unk340;
    long long unk348;
    long long unk350;
    long long unk358;
    long long unk360;
    long long unk368;
    long long unk370;
    long long unk378;
    long long unk380;
    long long unk388;
    long long unk390;
    long long unk398;
    long long unk3a0;
    long long unk3a8;
    long long unk3b0;
    long long unk3b8;
    long long unk3c0;
    long long unk3c8;
    long long unk3d0;
    long long unk3d8;
    long long unk3e0;
    long long unk3e8;
    long long unk3f0;
    long long unk3f8;
    long long unk400;
    long long unk408;
    long long unk410;
    long long unk418;
    long long unk420;
    long long unk428;
    long long unk430;
    long long unk438;
    long long unk440;
    long long unk448;
    long long unk450;
    long long unk458;
    long long unk460;
    long long unk468;
    long long unk470;
    long long unk478;
    long long unk480;
    long long unk488;
    long long unk490;
    long long unk498;
    long long unk4a0;
    long long unk4a8;
    long long unk4b0;
    long long unk4b8;
    long long unk4c0;
    long long unk4c8;
    long long unk4d0;
    long long unk4d8;
    long long unk4e0;
    long long unk4e8;
    long long unk4f0;
    long long unk4f8;
    long long unk500;
    long long unk508;
    long long unk510;
    long long unk518;
    long long unk520;
    long long unk528;
    long long unk530;
    long long unk538;
    long long unk540;
    long long unk548;
    long long unk550;
    long long unk558;
    long long unk560;
    long long unk568;
    long long unk570;
    long long unk578;
    long long unk580;
    long long unk588;
    long long unk590;
    long long unk598;
    long long unk5a0;
    long long unk5a8;
    long long unk5b0;
    long long unk5b8;
    long long unk5c0;
    long long unk5c8;
    long long unk5d0;
    long long unk5d8;
    long long unk5e0;
    long long unk5e8;
    long long unk5f0;
    long long unk5f8;
    long long unk600;
    long long unk608;
    long long unk610;
    long long unk618;
    long long unk620;
    long long unk628;
    long long unk630;
    long long unk638;
    long long unk640;
    long long unk648;
    long long unk650;
    long long unk658;
    long long unk660;
    long long unk668;
    long long unk670;
    long long unk678;
    long long unk680;
    long long unk688;
    long long unk690;
    long long unk698;
    long long unk6a0;
    long long unk6a8;
    long long unk6b0;
    long long unk6b8;
    long long unk6c0;
    long long unk6c8;
    long long unk6d0;
    long long unk6d8;
    long long unk6e0;
    long long unk6e8;
    long long unk6f0;
    long long unk6f8;
    long long unk700;
    long long unk708;
    long long unk710;
    long long unk718;
    long long unk720;
    long long unk728;
    long long unk730;
    long long unk738;
    long long unk740;
    long long unk748;
    long long unk750;
    long long unk758;
    long long unk760;
    long long unk768;
    long long unk770;
    long long unk778;
    long long unk780;
    long long unk788;
    long long unk790;
    long long unk798;
    long long unk7a0;
    long long unk7a8;
    long long unk7b0;
    long long unk7b8;
    long long unk7c0;
    long long unk7c8;
    long long unk7d0;
    long long unk7d8;
    long long unk7e0;
    long long unk7e8;
    long long unk7f0;
    long long unk7f8;
    long long unk800;
    long long unk808;
    long long unk810;
    long long unk818;
    long long unk820;
    long long unk828;
    long long unk830;
    long long unk838;
    long long unk840;
    long long unk848;
    long long unk850;
    long long unk858;
    long long unk860;
    long long unk868;
    long long unk870;
    long long unk878;
    long long unk880;
    long long unk888;
    long long unk890;
    long long unk898;
    long long unk8a0;
    long long unk8a8;
    long long unk8b0;
    long long unk8b8;
    long long unk8c0;
    long long unk8c8;
    long long unk8d0;
    long long unk8d8;
    long long unk8e0;
    long long unk8e8;
    long long unk8f0;
    long long unk8f8;
    long long unk900;
    long long unk908;
    long long unk910;
    long long unk918;
    long long unk920;
    long long unk928;
    long long unk930;
    long long unk938;
    long long unk940;
    long long unk948;
    long long unk950;
    long long unk958;
    long long unk960;
    long long unk968;
    long long unk970;
    long long unk978;
    long long unk980;
    long long unk988;
    long long unk990;
    long long unk998;
    long long unk9a0;
    long long unk9a8;
    long long unk9b0;
    long long unk9b8;
    long long unk9c0;
    long long unk9c8;
    long long unk9d0;
    long long unk9d8;
    long long unk9e0;
    long long unk9e8;
    long long unk9f0;
    long long unk9f8;
    long long unka00;
    long long unka08;
    long long unka10;
    long long unka18;
    long long unka20;
    long long unka28;
    unsigned int unka30;
};

unsigned int PlayerCharacter_QDaysInJail(C* self)
{
    return self->unka30;
}
}   // namespace f4m_14031a110

// @f4 0x14031a110
// BGSMod::Property::Bridge<TESFurniture::InstanceData>::Entry::QDisplayName   bgsmod_bridge.h:283
namespace f4m_14031a120 {
// The part's value at +0x8.  src: reasoned name
struct Part {
    char unknown000[0x8];
    void* value;
};

// An object with an optional part at +0x18.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    Part* part;

    void* Bridge_Entry_QDisplayName() const;
};

// The part's value, or null when there is no part.
void* Owner::Bridge_Entry_QDisplayName() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_14031a120

// @f4 0x14031a120
// BGSMod::Property::Bridge<TESFurniture::InstanceData>::Entry::QDisplayNameGS   bgsmod_bridge.h:285
namespace f4m_14031a130 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* Bridge_Entry_QDisplayNameGS(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_14031a130

// @f4 0x14031a130
// BGSMod::Property::Bridge<TESFurniture::InstanceData>::Entry::QDisplayScale   bgsmod_bridge.h:287
namespace f4m_14031a140 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x8.  src: reasoned name
struct Part {
    char unknown000[0x8];
    float value;
};

// An object with an optional part at +0x20.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Part* part;

    float Bridge_Entry_QDisplayScale() const;
};

// The part's value, or the default when there is no part.
float Owner::Bridge_Entry_QDisplayScale() const
{
    return part ? part->value : 1.0f;
}
}   // namespace f4m_14031a140

// @f4 0x14031a150
// TESFurniture::QDropStaticAvoidNode   tesfurniture.h:123
namespace f4m_14031a160 {
struct Obj {
    char m_pad_0x0[0x17c];
    unsigned m_value;
};

unsigned TESFurniture_QDropStaticAvoidNode(Obj* self) { return (self->m_value >> 28) & 1; }
}   // namespace f4m_14031a160

// @f4 0x14031a160
// PlayerCharacter::QEscaping   playercharacter.h:1154
namespace f4m_14031a170 {
// Reasoned: the top bit of the flag byte at 0xdfc.
struct FUN_14031a170_Object
{
    uint8_t PlayerCharacter_QEscaping() const;

    uint8_t unk000[0xdfc];
    uint8_t unkLow : 7; // 0xdfc
    uint8_t top : 1;    // bit 7
};

uint8_t FUN_14031a170_Object::PlayerCharacter_QEscaping() const
{
    return top;
}
}   // namespace f4m_14031a170

// @f4 0x14031a170
// BGSMod::Property::Bridge<TESFurniture::InstanceData>::Entry::QHigherIsBad   bgsmod_bridge.h:289
namespace f4m_14031a180 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

unsigned int Bridge_Entry_QHigherIsBad(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_14031a180

// @f4 0x14031a180
// BSTScatterTableDefaultKVStorage<TESFurniture *,TESContainer *>::QKey   bstscattertable.h:1615
namespace f4m_14031a190 {
// Returns the pointer it is given, unchanged.
void* BSTScatterTableDefaultKVStorage_QKey(void* object)
{
    return object;
}
}   // namespace f4m_14031a190

// @f4 0x14031a190
// BSTScatterTableEntry<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14031a1a0 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_14031a1a0

// @f4 0x14031a1a0
// BGSMod::Property::Bridge<TESFurniture::InstanceData>::Entry::QName   bgsmod_bridge.h:281
namespace f4m_14031a1b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* Bridge_Entry_QName(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_14031a1b0

// @f4 0x14031a1b0
// TESFurniture::QPlayAnimWhenFull   tesfurniture.h:120
namespace f4m_14031a1c0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskByteAt17FBy1(const uint8_t* fields) {
    return static_cast<uint32_t>(fields[383]) & 0x1;
}
}   // namespace f4m_14031a1c0

// @f4 0x14031a1c0
// BGSMod::Attachment::Mod::QPriority   bgsmod_object.h:276
namespace f4m_14031a1d0 {
// movzx eax, byte ptr [rcx + 0xc5]. // src: reasoned name

unsigned char Attachment_Mod_QPriority(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xc5);
}
}   // namespace f4m_14031a1d0

// @f4 0x14031a1d0
// BGSMod::Attachment::Mod::QTarget   bgsmod_object.h:270
namespace f4m_14031a1e0 {
// movzx eax, byte ptr [rcx + 0xc2]. // src: reasoned name

unsigned char Attachment_Mod_QTarget(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xc2);
}
}   // namespace f4m_14031a1e0

// @f4 0x14031a1e0
// BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:163
namespace f4m_14031a1f0 {
// src: reasoned name

extern unsigned char DAT_1436e3418[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436e3418;
}
}   // namespace f4m_14031a1f0

// @f4 0x14031a1f0
// BSTScatterTableDefaultKVStorage<TESFurniture *,TESContainer *>::QValue   bstscattertable.h:1616
namespace f4m_14031a200 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14031a200

// @f4 0x14031a200
// BSTScatterTableEntry<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14031a210 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14031a210

// @f4 0x14031a210
// TESFurniture::QWorkbenchType   tesfurniture.h:126
namespace f4m_14031a220 {
int32_t TESFurniture_QWorkbenchType(const void* self)
{
    return *reinterpret_cast<const int8_t*>(static_cast<const unsigned char*>(self) + 0x178);
}
}   // namespace f4m_14031a220

// @f4 0x14031a220
// BSTScatterTableBase<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14031a230 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_2(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14031a230
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14031a330
// BSTArray<TESFurniture::EntryPointData,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_14031a340 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14031a340

// @f4 0x14031a390
// BSTHashMapBase<BSTHashMapTraits<TESFurniture *,TESContainer *,BSTDefaultScatterTable<TESFurniture *,TESContainer *> > >::Remove   bsthashmap.h:238
namespace f4m_14031a3a0 {
struct UnkTable_14031a3a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14031a3a0
{
    uint64_t unk00;
    UnkTable_14031a3a0 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_14031a3a0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_14031a3a0* owner, uint64_t* key)
{
    UnkTable_14031a3a0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14031a3a0

// @f4 0x14031a3e0
// BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:691
namespace f4m_14031a3f0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_14031a3f0

// @f4 0x14031a400
// BSTScatterTableBase<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1159
namespace f4m_14031a410 {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void BSCRC32_GenerateCRC(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_14031a410(HashedNameTable* table, const char** name)
{
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, *name, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_14031a410

// @f4 0x14031a480
// BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:370
namespace f4m_14031a490 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_14031a490

// @f4 0x14031a5d0
// BSTScatterTableBase<BSTScatterTableTraits<TESFurniture *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFurniture *>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1077
namespace f4m_14031a5e0 {
struct HashMap_14031a5e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14031a5e0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14031a5e0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_14031a5e0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14031a5e0

// @f4 0x1429c3640
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429c3650 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429c3650

// @f4 0x1429c3670
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429c3680 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429c3680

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

// @f4 0x1429c36d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429c36e0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429c36e0

// @f4 0x1429c36e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429c36f0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429c36f0

// @f4 0x1429c36f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429c3700 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429c3700

// @f4 0x1429c3700
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429c3710 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429c3710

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

// @f4 0x1429c3780
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429c3790 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429c3790

// @f4 0x1429c37a0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429c37b0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429c37b0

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

// @f4 0x1429c3800
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c3810 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c3810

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

// @f4 0x1429c3c10
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429c3c20 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429c3c20

// @f4 0x1429c3c30
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429c3c40 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429c3c40

// @f4 0x1429c3c50
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429c3c60 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429c3c60

// @f4 0x1429c3c70
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429c3c80 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429c3c80

// @f4 0x1429c3c90
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429c3ca0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429c3ca0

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

// @f4 0x1429c3cf0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429c3d00 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e36a4;
extern "C" float DAT_1458e36a8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e36a4 = v;
    DAT_1458e36a8 = v;
}
}   // namespace f4m_1429c3d00

// @f4 0x1429c3d20
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429c3d30 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e3694;
extern "C" float DAT_1458e3698;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e3694 = v;
    DAT_1458e3698 = v;
}
}   // namespace f4m_1429c3d30

// @f4 0x142b63dd0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b63de0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b63de0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b63de0

// @f4 0x142b63e30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b63e40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b63e40

// @f4 0x142b63e40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b63e50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b63e50

// @f4 0x142b63e50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b63e60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b63e60

// @f4 0x142b63e60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b63e70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b63e70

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
