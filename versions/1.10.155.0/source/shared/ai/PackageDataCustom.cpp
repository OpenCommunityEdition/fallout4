#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "BSTSingletonImplicit.h"
#include <new>
#include <string.h>

// @f4 0x14071fe10
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_14071fe20 {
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
}   // namespace f4m_14071fe20

// @f4 0x14071fe30
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_14071fe40 {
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
}   // namespace f4m_14071fe40

// @f4 0x14071fe70
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_14071fe80 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14071fe80

// @f4 0x14071fe80
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14071fe90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14071fe90

// @f4 0x14071fed0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14071fee0 {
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
}   // namespace f4m_14071fee0

// @f4 0x14071ff30
// <lambda_dc787cb0f29b0b06c5f34ad93bbeeb56>::operator()   aiprocess.h:1380
namespace f4m_14071ff40 {
void BSTArray_Add(void* target);

int32_t lambda_dc787cb0_op_call(void** owner)
{
    BSTArray_Add(*owner);
    return true;
}
}   // namespace f4m_14071ff40

// @f4 0x14071ff60
// <lambda_2228d06049f95efbb14e6e2c4f9ebbcb>::operator()   aiprocess.h:1395
namespace f4m_14071ff70 {
void BSTArray_Add_2(void* target);

int32_t lambda_2228d060_op_call(void** owner)
{
    BSTArray_Add_2(*owner);
    return true;
}
}   // namespace f4m_14071ff70

// @f4 0x14071ffe0
// TESCustomPackageData::TESCustomPackageData   packagedatacustom.cpp:373
namespace f4m_14071fff0 {
class TESFile;
class TESPackage;
class TESForm;
class IProcedureTreeItem;

void MemoryManager_UpdateInitState(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                                   // the memory manager singleton
extern uint32_t DAT_1438cce00;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// The form type being loaded, per thread.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's current form type and remembers the previous one.  src: reasoned name
struct FormTypeScope {
    FormTypeScope(uint32_t auiFormType) : uiSaved(etMemContextS) { etMemContextS = auiFormType; }
    void Restore() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);               // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(BSTArrayBase* apBase);                             // BSTArrayBase::BSTArrayBase

// src: modding community
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    // The inlined constructor.
    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019
class BGSPackageDataNameMap {
public:
    // src: PC_PDB_2019
    struct NameMapData {
        const char* pName;
        uint8_t uiUID;
    };

    // The inlined constructor, on allocated memory.
    BGSPackageDataNameMap* Construct()
    {
        uiRefCount = 0;
        NameMapDataArray.Initialize();
        return this;
    }
    void Load(TESFile* apFile);

    uint32_t uiRefCount;
    BSTArray<NameMapData> NameMapDataArray;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: modding community
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(T* apPointer);

    T* pPointer;
};

// src: PC_PDB_2019
class BGSPackageDataList {
public:
    BGSPackageDataList* BGSPackageDataList_ctor();                               // constructor
    void Load(TESFile* apFile, uint32_t auiCount);

    void* pData[3];
};

// src: PC_PDB_2019
struct PACK_CUSTOM_DATA {
    uint32_t iPackageDataCount;
    uint32_t iTemplateParentFormID;
    uint32_t iVersion;
};

IProcedureTreeItem* LoadProcedureTreeItem(TESFile* apFile);

// src: PC_PDB_2019
class TESPackageData {
public:
    virtual void InitItem(TESForm* apOwner);
};

// src: PC_PDB_2019
class TESCustomPackageData : public TESPackageData {
public:
    TESCustomPackageData(TESFile* apFile, PACK_CUSTOM_DATA aCustomData);
    virtual void InitItem(TESForm* apOwner);

    BGSPackageDataList Data;
    IProcedureTreeItem* pProcedureTree;
    BSTSmartPointer<BGSPackageDataNameMap> spNameMap;
    TESPackage* pTemplateParent;
    uint16_t iVersion;
    bool bAlwaysRecheckConditions;
};

// src: PC_PDB_2019 0x14071fff0
TESCustomPackageData::TESCustomPackageData(TESFile* apFile, PACK_CUSTOM_DATA aCustomData)
{
    Data.BGSPackageDataList_ctor();
    pProcedureTree = 0;
    spNameMap.pPointer = 0;
    pTemplateParent = 0;
    bAlwaysRecheckConditions = false;

    FormTypeScope scope(0x70);
    iVersion = (uint16_t)aCustomData.iVersion;
    Data.Load(apFile, aCustomData.iPackageDataCount);
    pTemplateParent = (TESPackage*)(uintptr_t)aCustomData.iTemplateParentFormID;
    if (!aCustomData.iTemplateParentFormID) {
        pProcedureTree = LoadProcedureTreeItem(apFile);
        void* pMemory = GetMemoryManager().Allocate(sizeof(BGSPackageDataNameMap), 0, false);
        spNameMap = pMemory ? ((BGSPackageDataNameMap*)pMemory)->Construct() : 0;
        spNameMap.pPointer->Load(apFile);
    }
    scope.Restore();
}
}   // namespace f4m_14071fff0

// @f4 0x140720120
// TESCustomPackageData::~TESCustomPackageData   packagedatacustom.cpp:406
namespace f4m_140720130 {
struct Object;
class Type1_20;
struct Type2_28;

struct Member8_Object
{
	char data[0x18];
};

struct Object
{
	void** pVtable;
	Member8_Object k8;
	Type1_20* p20;
	Type2_28* p28;
	unsigned __int64 u30;
};

class Type1_20
{

public:
	virtual void V0(unsigned int);
};

struct Type2_28
{
	volatile long u0;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142cfc1d8[];
extern void* DAT_142cfc048[];
void BGSPackageDataNameMap_dtor(Type2_28*);
void MemoryManager_UpdateInitState(void*, void*);
void BGSPackageDataList_dtor(void*);

void TESCustomPackageData_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142cfc1d8;
	if (!apThis->u30)
	{
	Type1_20* v0 = apThis->p20;
	if (v0)
	{
	v0->V0(1);
	}
	}
	Type2_28* v1 = apThis->p28;
	if (v1)
	{
	if (!_InterlockedDecrement(&v1->u0))
	{
	BGSPackageDataNameMap_dtor(v1);
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v1, false);
	}
	}
	BGSPackageDataList_dtor(&apThis->k8);
	apThis->pVtable = DAT_142cfc048;
}
}   // namespace f4m_140720130

// @f4 0x1407203b0
// TESCustomPackageData::InitItem   packagedatacustom.cpp:436
namespace f4m_1407203c0 {
class TESFile;
class TESCustomPackageData;
class IProcedureTreeVisitor;

// src: PC_PDB_2019 (layout); virtual functions: modding community
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019
class TESForm : public BaseFormComponent {
public:
    // src: modding community (form flag 3 = initialized)
    bool IsInitialized() const { return (iFormFlags >> 3) & 1; }

    void InitItem();
    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(uint32_t& arFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// src: PC_PDB_2019
struct PACKAGE_DATA {
    uint32_t iPackFlags;
    uint8_t cPackType;
};

// src: PC_PDB_2019
class TESPackage : public TESForm {
public:
    TESCustomPackageData* GetCustomPackageData() const;

    PACKAGE_DATA PackData;
};

// src: PC_PDB_2019
class IProcedureTreeItem {
public:
    virtual ~IProcedureTreeItem();
    virtual void vf01();
    virtual void InitItem(TESForm* apOwner);
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void Visit(IProcedureTreeVisitor& arVisitor) const;
};

// src: RTTI
class IProcedureTreeVisitor {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
};

namespace CustomUtils {
    // Finds a ForceGreet procedure in a tree.  src: RTTI
    class HasForceGreetVisitor : public IProcedureTreeVisitor {
    public:
        HasForceGreetVisitor() : bHasForceGreet(false) {}
        virtual void vf00();
        virtual void vf01();
        virtual void vf02();
        virtual void vf03();

        bool bHasForceGreet;
    };
}

// src: PC_PDB_2019
class BGSPackageDataList {
public:
    void InitItems(TESForm* apOwner);

    void* pData[3];
};

class BGSPackageDataNameMap;
struct BSTSmartPointerIntrusiveRefCount;

// src: modding community
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& arPointer);

    T* pPointer;
};

// src: PC_PDB_2019
class TESPackageData {
public:
    virtual ~TESPackageData();
    virtual void InitItem(TESForm* apOwner);
};

// src: PC_PDB_2019
class TESCustomPackageData : public TESPackageData {
public:
    virtual void InitItem(TESForm* apOwner);

    const IProcedureTreeItem* GetProcedureTree() const
    {
        const IProcedureTreeItem* pTree = pProcedureTree;
        if (pTemplateParent) pTree = pTemplateParent->GetCustomPackageData()->GetProcedureTree();
        return pTree;
    }

    BGSPackageDataList Data;
    IProcedureTreeItem* pProcedureTree;
    BSTSmartPointer<BGSPackageDataNameMap> spNameMap;
    TESPackage* pTemplateParent;
    uint16_t iVersion;
    bool bAlwaysRecheckConditions;
};

// src: PC_PDB_2019 0x1407203c0
void TESCustomPackageData::InitItem(TESForm* apOwner)
{
    Data.InitItems(apOwner);
    TESPackage* pParent = pTemplateParent;
    if (pParent) {
        pTemplateParent = 0;
        uint32_t uid = (uint32_t)(uintptr_t)pParent;
        TESForm::AddCompileIndex(uid, apOwner->GetFile(-1));
        TESForm* pForm = TESForm::GetFormByNumericID(uid);
        if (pForm && pForm->cFormType == 0x52 && ((TESPackage*)pForm)->PackData.cPackType == 0x13) {
            TESCustomPackageData* pParentData = ((TESPackage*)pForm)->GetCustomPackageData();
            if (pParentData) {
                pTemplateParent = (TESPackage*)pForm;
                if (!pForm->IsInitialized()) pForm->InitItem();
                if (iVersion < pParentData->iVersion) pProcedureTree = 0;
                else pProcedureTree = pParentData->pProcedureTree;
                spNameMap = pParentData->spNameMap;
            }
        }
    }
    if (pProcedureTree && !pTemplateParent) pProcedureTree->InitItem(apOwner);

    CustomUtils::HasForceGreetVisitor hasForceGreet;
    const IProcedureTreeItem* pTree = GetProcedureTree();
    if (pTree) {
        pTree->Visit(hasForceGreet);
        if (hasForceGreet.bHasForceGreet) bAlwaysRecheckConditions = true;
    }
    GetProcedureTree();
}
}   // namespace f4m_1407203c0

// @f4 0x140720510
// TESCustomPackageData::GetProcedureTree   packagedatacustom.cpp:686
namespace f4m_140720520 {
struct LinkedNode_140720520
{
    char reserved00[0x20];
    void* value;
    char reserved28[8];
    void* link;
};

LinkedNode_140720520* TESPackage_GetCustomPackageData(void* link);
void* TESCustomPackageData_GetProcedureTree(LinkedNode_140720520* node);

// src: reasoned name (follows the link at +0x30 through its resolver to the last node, returns that node's value at +0x20)
void* LinkedNode_GetFinalValue_140720520(LinkedNode_140720520* node)
{
    void* value = node->value;
    if (node->link)
        return TESCustomPackageData_GetProcedureTree(TESPackage_GetCustomPackageData(node->link));
    return value;
}
}   // namespace f4m_140720520

// @f4 0x140720540
// TESCustomPackageData::GetName   packagedatacustom.cpp:1060
namespace f4m_140720550 {
extern "C" uint8_t BGSPackageDataList_GetUIDForData(void* self);
extern "C" const char* BGSPackageDataNameMap_GetName(void* self, uint8_t index);
extern "C" const char DAT_142cee020[];

extern "C" const char* TESCustomPackageData_GetName(void* self)
{
    uint8_t index = BGSPackageDataList_GetUIDForData(reinterpret_cast<uint8_t*>(self) + 8);
    if (index != 0xFF) {
        void* table = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x28);
        if (table != nullptr) {
            return BGSPackageDataNameMap_GetName(table, index);
        }
    }
    return DAT_142cee020;
}
}   // namespace f4m_140720550

// @f4 0x140720580
// TESCustomPackageData::SetName   packagedatacustom.cpp:701
namespace f4m_140720590 {
// Looks up a value in the sub-object.  src: reasoned name
extern "C" unsigned char BGSPackageDataList_GetUIDForData(void* aSub, void* a2, void* a3);

// Applies the looked-up value.  src: reasoned name
extern "C" void BGSPackageDataNameMap_SetName(void* aTarget, unsigned char aValue, void* a3);

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x08];
    char m_sub08[0x20];  // 0x08
    void* m_p28;         // 0x28
};

// Looks up and applies the value.
// src: reasoned name
void TESCustomPackageData_SetName(Self* self, void* a2, void* a3)
{
    unsigned char value = BGSPackageDataList_GetUIDForData((char*)self + 8, a2, a3);
    if (value != 0xff)
    {
        void* target = self->m_p28;
        if (target != NULL)
            BGSPackageDataNameMap_SetName(target, value, a3);
    }
}
}   // namespace f4m_140720590

// @f4 0x1407205d0
// TESCustomPackageData::IsVersionCurrent   packagedatacustom.cpp:423
namespace f4m_1407205e0 {
extern "C" void* TESPackage_GetCustomPackageData(void* self);

struct Obj_1407205e0 {
    uint8_t unk00[0x30];
    void* unk30;
    uint16_t unk38;
};

extern "C" bool TESCustomPackageData_IsVersionCurrent(Obj_1407205e0* self, uint32_t value)
{
    uint32_t count = self->unk38;
    void* p = self->unk30;
    if (p != nullptr) {
        void* r = TESPackage_GetCustomPackageData(p);
        if (r != nullptr) {
            count = *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(r) + 0x38);
        }
    }
    return value >= count;
}
}   // namespace f4m_1407205e0

// @f4 0x140720610
// TESCustomPackageData::SaveGame   packagedatacustom.cpp:3613
namespace f4m_140720620 {
// src: RTTI .?AVTESCustomPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESCustomPackageData {
public:
    virtual void TESCustomPackageData_SaveGame();  // vtable slot 4
    virtual void TESCustomPackageData_LoadGame();  // vtable slot 5
};

// Does nothing in this class.
void TESCustomPackageData::TESCustomPackageData_SaveGame()
{
}
}   // namespace f4m_140720620

// @f4 0x140720620
// TESCustomPackageData::LoadGame   packagedatacustom.cpp:3619
namespace f4m_140720630 {
// src: RTTI .?AVTESCustomPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESCustomPackageData {
public:
    virtual void TESCustomPackageData_SaveGame();  // vtable slot 4
    virtual void TESCustomPackageData_LoadGame();  // vtable slot 5
};

// Does nothing in this class.
void TESCustomPackageData::TESCustomPackageData_LoadGame()
{
}
}   // namespace f4m_140720630

// @f4 0x140720630
// TESCustomPackageData::BuildKeepAnEyeOnProcedureTree   packagedatacustom.cpp:720
namespace f4m_140720640 {
// src: symbol map (BSFixedString)
class BSFixedString
{
public:
    // src: symbol map (BSFixedString::BSFixedString(const char*)); out of line
    BSFixedString* BSFixedString_ctor(const char* apString);
    // src: symbol map (BSFixedString::~BSFixedString); out of line
    void BSFixedString_dtor();

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, N, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    // src: symbol map (BSTFactoryManager::GetFactory)
    const Creator* GetFactory(const Key& key);

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 20 + N * 0x18
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class TESFile;

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    uint8_t pad00[0x18];
};

// src: symbol map (IProcedure)
class IProcedure
{
public:
    virtual ~IProcedure();
    virtual void vp01();
    virtual void vp02();
    virtual void vp03();
    virtual void vp04();
    virtual void vp05();
    virtual void vp06();
    virtual void vp07();
    virtual void vp08();
    virtual void vp09();
    virtual void vp0a();
    virtual void vp0b();
    virtual void vp0c();
    virtual void vp0d();
    virtual void vp0e();
    virtual void vp0f();
    virtual void vp10();
    virtual void vp11();
    virtual void vp12();
    virtual void vp13();
    virtual void vp14();
    virtual void vp15();
    virtual void vp16();
    virtual void vp17();
    virtual void vp18();
    virtual void vp19();
    virtual void vp1a();
    virtual void vp1b();
    virtual void vp1c();
    virtual void vp1d();
    virtual void vp1e();
    virtual void vp1f();
    virtual void vp20();
    virtual void vp21();
    // src: reasoned name (slot 34, sets or clears flag bit 0 at +0x28)
    virtual void SetFlag0(bool abSet);
};

// src: symbol map (BGSProcedureBase)
class BGSProcedureBase : public IProcedure
{
public:
    // src: symbol map (BGSProcedureBase::ParameterArray)
    class ParameterArray
    {
    public:
        void SetIndexMode(const BGSPackageDataList& arData);
        void SetParamByUID(uint32_t auiIndex, uint8_t auiUID);

        uint8_t pad00[0x18];
    };

    ParameterArray Parameters;          // 08
};

// src: symbol map (IProcedureTreeItem)
class IProcedureTreeItem
{
public:
    virtual ~IProcedureTreeItem();
};

// src: symbol map (BGSProcedureTreeProcedure)
class BGSProcedureTreeProcedure : public IProcedureTreeItem
{
public:
    void SetProcedure(IProcedure* apProcedure);
};

// src: symbol map (BGSProcedureTreeBranch)
class BGSProcedureTreeBranch : public IProcedureTreeItem
{
public:
    virtual void vb01();
    virtual void vb02();
    virtual void vb03();
    virtual void vb04();
    virtual void vb05();
    virtual void vb06();
    virtual void vb07();
    virtual void vb08();
    virtual void vb09();
    virtual void vb0a();
    virtual void vb0b();
    virtual void vb0c();
    virtual void vb0d();
    virtual void vb0e();
    virtual void vb0f();
    virtual void vb10();
    virtual void vb11();
    virtual void AddChild(IProcedureTreeItem* apChild);    // slot 18
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit> ProcedureFactory;
typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeItem>, 32, BSTSingletonImplicit> ProcedureTreeItemFactory;

// src: reasoned name (creates a procedure of a registered type)
inline IProcedure* CreateProcedure(const BSFixedString& arTypeName)
{
    IProcedure* pProcedure = 0;
    const IBSTCreator<IProcedure>* pCreator = BSTSingletonImplicit<ProcedureFactory>::QInstance().GetFactory(arTypeName);
    if (pCreator)
        pProcedure = pCreator->Create();
    return pProcedure;
}

// src: reasoned name (creates a procedure tree item of a registered type)
inline IProcedureTreeItem* CreateProcedureTreeItem(const BSFixedString& arTypeName)
{
    IProcedureTreeItem* pItem = 0;
    IBSTCreator<IProcedureTreeItem>* pCreator = BSTSingletonImplicit<ProcedureTreeItemFactory>::QInstance().GetCreator(arTypeName);
    if (pCreator)
        pItem = pCreator->Create();
    return pItem;
}

// the registered type names of the procedure tree items
extern const BSFixedString BGSTypedItem_TypeName;     // a procedure leaf

class TESPackage;

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: PC_PDB_2019 (TESCustomPackageData)
class TESCustomPackageData : public TESPackageData
{
public:
    void BuildKeepAnEyeOnProcedureTree();

    BGSPackageDataList Data;                // 08
    IProcedureTreeItem* pProcedureTree;     // 20
    void* spNameMap;                        // 28
    TESPackage* pTemplateParent;            // 30
    uint16_t iVersion;                      // 38
    bool bAlwaysRecheckConditions;          // 3a
};

// src: PC_PDB_2019 0x140720640
void TESCustomPackageData::BuildKeepAnEyeOnProcedureTree()
{
    BSFixedString strPursue;
    IProcedure* pPursue = CreateProcedure(*strPursue.BSFixedString_ctor("Pursue"));
    strPursue.BSFixedString_dtor();
    BGSProcedureTreeProcedure* pItem = static_cast<BGSProcedureTreeProcedure*>(CreateProcedureTreeItem(BGSTypedItem_TypeName));
    pTemplateParent = 0;
    iVersion = 0;
    pItem->SetProcedure(pPursue);
    pProcedureTree = pItem;
    pPursue->SetFlag0(true);
    BGSProcedureBase* pPursueBase = static_cast<BGSProcedureBase*>(pPursue);
    pPursueBase->Parameters.SetIndexMode(Data);
    pPursueBase->Parameters.SetParamByUID(0, 0);
    pPursueBase->Parameters.SetParamByUID(1, 1);
    pPursueBase->Parameters.SetParamByUID(2, 2);
    pPursueBase->Parameters.SetParamByUID(3, 3);
}
}   // namespace f4m_140720640

// @f4 0x1407209e0
// TESCustomPackageData::BuildWarnToLeaveProcedureTree   packagedatacustom.cpp:780
namespace f4m_1407209f0 {
// src: symbol map (BSFixedString)
class BSFixedString
{
public:
    // src: symbol map (BSFixedString::BSFixedString(const char*)); out of line
    BSFixedString* BSFixedString_ctor(const char* apString);
    // src: symbol map (BSFixedString::~BSFixedString); out of line
    void BSFixedString_dtor();

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, N, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    // src: symbol map (BSTFactoryManager::GetFactory)
    const Creator* GetFactory(const Key& key);

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 20 + N * 0x18
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class TESFile;

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    uint8_t pad00[0x18];
};

// src: symbol map (IProcedure)
class IProcedure
{
public:
    virtual ~IProcedure();
    virtual void vp01();
    virtual void vp02();
    virtual void vp03();
    virtual void vp04();
    virtual void vp05();
    virtual void vp06();
    virtual void vp07();
    virtual void vp08();
    virtual void vp09();
    virtual void vp0a();
    virtual void vp0b();
    virtual void vp0c();
    virtual void vp0d();
    virtual void vp0e();
    virtual void vp0f();
    virtual void vp10();
    virtual void vp11();
    virtual void vp12();
    virtual void vp13();
    virtual void vp14();
    virtual void vp15();
    virtual void vp16();
    virtual void vp17();
    virtual void vp18();
    virtual void vp19();
    virtual void vp1a();
    virtual void vp1b();
    virtual void vp1c();
    virtual void vp1d();
    virtual void vp1e();
    virtual void vp1f();
    virtual void vp20();
    virtual void vp21();
    // src: reasoned name (slot 34, sets or clears flag bit 0 at +0x28)
    virtual void SetFlag0(bool abSet);
};

// src: symbol map (BGSProcedureBase)
class BGSProcedureBase : public IProcedure
{
public:
    // src: symbol map (BGSProcedureBase::ParameterArray)
    class ParameterArray
    {
    public:
        void SetIndexMode(const BGSPackageDataList& arData);
        void SetParamByUID(uint32_t auiIndex, uint8_t auiUID);

        uint8_t pad00[0x18];
    };

    ParameterArray Parameters;          // 08
};

// src: symbol map (IProcedureTreeItem)
class IProcedureTreeItem
{
public:
    virtual ~IProcedureTreeItem();
};

// src: symbol map (BGSProcedureTreeProcedure)
class BGSProcedureTreeProcedure : public IProcedureTreeItem
{
public:
    void SetProcedure(IProcedure* apProcedure);
};

// src: symbol map (BGSProcedureTreeBranch)
class BGSProcedureTreeBranch : public IProcedureTreeItem
{
public:
    virtual void vb01();
    virtual void vb02();
    virtual void vb03();
    virtual void vb04();
    virtual void vb05();
    virtual void vb06();
    virtual void vb07();
    virtual void vb08();
    virtual void vb09();
    virtual void vb0a();
    virtual void vb0b();
    virtual void vb0c();
    virtual void vb0d();
    virtual void vb0e();
    virtual void vb0f();
    virtual void vb10();
    virtual void vb11();
    virtual void AddChild(IProcedureTreeItem* apChild);    // slot 18
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit> ProcedureFactory;
typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeItem>, 32, BSTSingletonImplicit> ProcedureTreeItemFactory;

// src: reasoned name (creates a procedure of a registered type)
inline IProcedure* CreateProcedure(const BSFixedString& arTypeName)
{
    IProcedure* pProcedure = 0;
    const IBSTCreator<IProcedure>* pCreator = BSTSingletonImplicit<ProcedureFactory>::QInstance().GetFactory(arTypeName);
    if (pCreator)
        pProcedure = pCreator->Create();
    return pProcedure;
}

// src: reasoned name (creates a procedure tree item of a registered type)
inline IProcedureTreeItem* CreateProcedureTreeItem(const BSFixedString& arTypeName)
{
    IProcedureTreeItem* pItem = 0;
    IBSTCreator<IProcedureTreeItem>* pCreator = BSTSingletonImplicit<ProcedureTreeItemFactory>::QInstance().GetCreator(arTypeName);
    if (pCreator)
        pItem = pCreator->Create();
    return pItem;
}

// the registered type names of the procedure tree items
extern const BSFixedString BGSTypedItem_TypeName;     // a procedure leaf

class TESPackage;

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: PC_PDB_2019 (TESCustomPackageData)
class TESCustomPackageData : public TESPackageData
{
public:
    void BuildWarnToLeaveProcedureTree();

    BGSPackageDataList Data;                // 08
    IProcedureTreeItem* pProcedureTree;     // 20
    void* spNameMap;                        // 28
    TESPackage* pTemplateParent;            // 30
    uint16_t iVersion;                      // 38
    bool bAlwaysRecheckConditions;          // 3a
};

// src: PC_PDB_2019 0x1407209f0
void TESCustomPackageData::BuildWarnToLeaveProcedureTree()
{
    BSFixedString strPursue;
    IProcedure* pPursue = CreateProcedure(*strPursue.BSFixedString_ctor("Pursue"));
    strPursue.BSFixedString_dtor();
    BGSProcedureTreeProcedure* pItem = static_cast<BGSProcedureTreeProcedure*>(CreateProcedureTreeItem(BGSTypedItem_TypeName));
    pTemplateParent = 0;
    iVersion = 0;
    pItem->SetProcedure(pPursue);
    pProcedureTree = pItem;
    pPursue->SetFlag0(true);
    BGSProcedureBase* pPursueBase = static_cast<BGSProcedureBase*>(pPursue);
    pPursueBase->Parameters.SetIndexMode(Data);
    pPursueBase->Parameters.SetParamByUID(0, 0);
    pPursueBase->Parameters.SetParamByUID(1, 1);
    pPursueBase->Parameters.SetParamByUID(3, 2);
}
}   // namespace f4m_1407209f0

// @f4 0x140720b40
// TESCustomPackageData::InitWarnToLeavePackageData   packagedatacustom.cpp:804
namespace f4m_140720b50 {
class TESFile;
class BGSSaveFormBuffer;

class BSFixedString
{
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    const char* pData;   // name is a guess
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiStart);

    // Fixed strings are pooled, so the key is the string pointer itself.
    inline void GenerateCRC(unsigned int& arCRC, const BSFixedString& arKey, unsigned int auiStart)
    {
        GenerateCRC(arCRC, (unsigned __int64)arKey.pData, auiStart);
    }
}

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR {};

class IPackageData
{
public:
    virtual ~IPackageData();
    virtual void UnknownVirtual08();   // unused here
    virtual void Load(TESFile* apFile);
    virtual void CopyFrom(IPackageData* apOther);
    virtual bool Compare(const IPackageData* apOther) const;
    virtual void UnknownVirtual28();   // unused here
    virtual void UnknownVirtual30();   // unused here
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void UnknownVirtual40();   // unused here
    virtual void UnknownVirtual48();   // unused here
    virtual void UnknownVirtual50();   // unused here
    virtual const BSFixedString& GetTypeName() const;
};

class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
};

class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData {};

class IAITarget : public IAIWorldLocationHandle, public IPackageData {};

enum PACK_TARG_TYPE
{
    PTT_REFERENCE = 0   // name is a guess
};

class PackageTarget
{
public:
    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(BSPointerHandle<TESObjectREFR> ahRef);
};

class BGSPackageDataRef : public IAITarget
{
public:
    uint64_t uiUnknown10;      // meaning unknown
    PackageTarget* pTarget;    // name is a guess
};

class BGSPackageDataBool : public IPackageData
{
public:
    uint64_t uiFlags;          // bit 1 holds the value; name is a guess
};

class BGSPackageDataList
{
public:
    void DeleteData();
    unsigned char Add(IPackageData* apData, unsigned char aucIndex);
};

template <class T> struct IBSTCreator
{
    typedef T Product;

    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

template <class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// Fixed-capacity hash map of creators keyed by type name.
template <class K, class V, unsigned int N>
class BSTStaticHashMapBase
{
public:
    struct Entry
    {
        K key;
        V value;
        Entry* pNext;
    };

    const Entry* Find(const K& akKey) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, akKey, 0);
        const Entry* found = 0;
        if (pTable) {
            const Entry* entry = &pTable[(uiSize - 1) & crc];
            if (entry && entry->pNext) {
                do {
                    if (entry->key == akKey) {
                        found = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }

    bool GetAt(const K& akKey, V& arValue) const
    {
        const Entry* entry = Find(akKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }

    uint32_t uiUnknown00;   // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    Entry entries[N];       // fixed-capacity table storage
    Entry* pTable;
};

template <class K, class C, int N, template <class> class S>
class BSTFactoryManager : public S<BSTFactoryManager<K, C, N, S> >
{
public:
    const C* GetFactory(const K& akKey);

    // Builds a new object with the creator registered under akKey (name is a guess).
    typename C::Product* Create(const K& akKey)
    {
        typename C::Product* pObject = 0;
        const C* creator;
        if (creators.GetAt(akKey, creator) && creator)
            pObject = creator->Create();
        return pObject;
    }

    uint64_t uiUnknown00;   // meaning unknown
    BSTStaticHashMapBase<K, const C*, N> creators;
};

class TESPackageData
{
public:
    uint64_t uiUnknown00;   // meaning unknown
};

class TESCustomPackageData : public TESPackageData
{
public:
    void InitWarnToLeavePackageData(Actor* apActorToPursue, const IPackageDataAIWorldLocationHandle* apWhileWithinLoc);

    BGSPackageDataList Data;
};

extern const BSFixedString kPackageDataRef2TypeName_f;   // type name of BGSPackageDataRef (kPackageDataRef2TypeName)
extern const BSFixedString kPackageDataBoolTypeName;   // type name of BGSPackageDataBool

// src: PC_PDB_2019 0x140720b50
void TESCustomPackageData::InitWarnToLeavePackageData(Actor* apActorToPursue, const IPackageDataAIWorldLocationHandle* apWhileWithinLoc)
{
    typedef IBSTCreator<IPackageData> Creator;
    typedef BSTFactoryManager<BSFixedString, Creator, 256, BSTSingletonImplicit> Factory;

    BGSPackageDataRef* pursueTarget = static_cast<BGSPackageDataRef*>(Factory::QInstance().Create(kPackageDataRef2TypeName_f));
    PackageTarget* target = pursueTarget->pTarget;
    target->SetTargType(PTT_REFERENCE);
    target->SetTargReference(apActorToPursue->GetHandle());

    const BSFixedString& locationType = apWhileWithinLoc->GetTypeName();
    IPackageData* location = 0;
    const Creator* locCreator = Factory::QInstance().GetFactory(locationType);
    if (locCreator)
        location = locCreator->Create();
    location->CopyFrom(const_cast<IPackageDataAIWorldLocationHandle*>(apWhileWithinLoc));

    BGSPackageDataBool* exitFlag = static_cast<BGSPackageDataBool*>(Factory::QInstance().Create(kPackageDataBoolTypeName));
    exitFlag->uiFlags |= 2;

    Data.DeleteData();
    Data.Add(pursueTarget, 0);
    Data.Add(location, 1);
    Data.Add(exitFlag, 2);
}
}   // namespace f4m_140720b50

// @f4 0x140720d30
// TESCustomPackageData::BuildWaitForDialogueProcedureTree   packagedatacustom.cpp:833
namespace f4m_140720d40 {
// src: symbol map (BSFixedString)
class BSFixedString
{
public:
    // src: symbol map (BSFixedString::BSFixedString(const char*)); out of line
    BSFixedString* BSFixedString_ctor(const char* apString);
    // src: symbol map (BSFixedString::~BSFixedString); out of line
    void BSFixedString_dtor();

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, N, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    // src: symbol map (BSTFactoryManager::GetFactory)
    const Creator* GetFactory(const Key& key);

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 20 + N * 0x18
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class TESFile;

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    uint8_t pad00[0x18];
};

// src: symbol map (IProcedure)
class IProcedure
{
public:
    virtual ~IProcedure();
    virtual void vp01();
    virtual void vp02();
    virtual void vp03();
    virtual void vp04();
    virtual void vp05();
    virtual void vp06();
    virtual void vp07();
    virtual void vp08();
    virtual void vp09();
    virtual void vp0a();
    virtual void vp0b();
    virtual void vp0c();
    virtual void vp0d();
    virtual void vp0e();
    virtual void vp0f();
    virtual void vp10();
    virtual void vp11();
    virtual void vp12();
    virtual void vp13();
    virtual void vp14();
    virtual void vp15();
    virtual void vp16();
    virtual void vp17();
    virtual void vp18();
    virtual void vp19();
    virtual void vp1a();
    virtual void vp1b();
    virtual void vp1c();
    virtual void vp1d();
    virtual void vp1e();
    virtual void vp1f();
    virtual void vp20();
    virtual void vp21();
    // src: reasoned name (slot 34, sets or clears flag bit 0 at +0x28)
    virtual void SetFlag0(bool abSet);
};

// src: symbol map (BGSProcedureBase)
class BGSProcedureBase : public IProcedure
{
public:
    // src: symbol map (BGSProcedureBase::ParameterArray)
    class ParameterArray
    {
    public:
        void SetIndexMode(const BGSPackageDataList& arData);
        void SetParamByUID(uint32_t auiIndex, uint8_t auiUID);

        uint8_t pad00[0x18];
    };

    ParameterArray Parameters;          // 08
};

// src: symbol map (IProcedureTreeItem)
class IProcedureTreeItem
{
public:
    virtual ~IProcedureTreeItem();
};

// src: symbol map (BGSProcedureTreeProcedure)
class BGSProcedureTreeProcedure : public IProcedureTreeItem
{
public:
    void SetProcedure(IProcedure* apProcedure);
};

// src: symbol map (BGSProcedureTreeBranch)
class BGSProcedureTreeBranch : public IProcedureTreeItem
{
public:
    virtual void vb01();
    virtual void vb02();
    virtual void vb03();
    virtual void vb04();
    virtual void vb05();
    virtual void vb06();
    virtual void vb07();
    virtual void vb08();
    virtual void vb09();
    virtual void vb0a();
    virtual void vb0b();
    virtual void vb0c();
    virtual void vb0d();
    virtual void vb0e();
    virtual void vb0f();
    virtual void vb10();
    virtual void vb11();
    virtual void AddChild(IProcedureTreeItem* apChild);    // slot 18
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit> ProcedureFactory;
typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeItem>, 32, BSTSingletonImplicit> ProcedureTreeItemFactory;

// src: reasoned name (creates a procedure of a registered type)
inline IProcedure* CreateProcedure(const BSFixedString& arTypeName)
{
    IProcedure* pProcedure = 0;
    const IBSTCreator<IProcedure>* pCreator = BSTSingletonImplicit<ProcedureFactory>::QInstance().GetFactory(arTypeName);
    if (pCreator)
        pProcedure = pCreator->Create();
    return pProcedure;
}

// src: reasoned name (creates a procedure tree item of a registered type)
inline IProcedureTreeItem* CreateProcedureTreeItem(const BSFixedString& arTypeName)
{
    IProcedureTreeItem* pItem = 0;
    IBSTCreator<IProcedureTreeItem>* pCreator = BSTSingletonImplicit<ProcedureTreeItemFactory>::QInstance().GetCreator(arTypeName);
    if (pCreator)
        pItem = pCreator->Create();
    return pItem;
}

// the registered type names of the procedure tree items
extern const BSFixedString BGSTypedItem_TypeName;     // a procedure leaf
extern const BSFixedString BGSTypedItem_TypeName_2;     // a branch

class TESPackage;

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: PC_PDB_2019 (TESCustomPackageData)
class TESCustomPackageData : public TESPackageData
{
public:
    void BuildWaitForDialogueProcedureTree();

    BGSPackageDataList Data;                // 08
    IProcedureTreeItem* pProcedureTree;     // 20
    void* spNameMap;                        // 28
    TESPackage* pTemplateParent;            // 30
    uint16_t iVersion;                      // 38
    bool bAlwaysRecheckConditions;          // 3a
};

// src: PC_PDB_2019 0x140720d40
void TESCustomPackageData::BuildWaitForDialogueProcedureTree()
{
    BSFixedString strWait;
    IProcedure* pWait = CreateProcedure(*strWait.BSFixedString_ctor("Wait"));
    strWait.BSFixedString_dtor();
    BSFixedString strTravel;
    IProcedure* pTravel = CreateProcedure(*strTravel.BSFixedString_ctor("Travel"));
    strTravel.BSFixedString_dtor();
    BGSProcedureTreeProcedure* pWaitItem = static_cast<BGSProcedureTreeProcedure*>(CreateProcedureTreeItem(BGSTypedItem_TypeName));
    BGSProcedureTreeProcedure* pTravelItem = static_cast<BGSProcedureTreeProcedure*>(CreateProcedureTreeItem(BGSTypedItem_TypeName));
    BGSProcedureTreeBranch* pRoot = static_cast<BGSProcedureTreeBranch*>(CreateProcedureTreeItem(BGSTypedItem_TypeName_2));
    pTemplateParent = 0;
    iVersion = 0;
    pTravelItem->SetProcedure(pTravel);
    pWaitItem->SetProcedure(pWait);
    pProcedureTree = pRoot;
    pTravel->SetFlag0(true);
    pRoot->AddChild(pWaitItem);
    pRoot->AddChild(pTravelItem);
    BGSProcedureBase* pWaitBase = static_cast<BGSProcedureBase*>(pWait);
    pWaitBase->Parameters.SetIndexMode(Data);
    pWaitBase->Parameters.SetParamByUID(0, 0);
    pWaitBase->Parameters.SetParamByUID(1, 1);
    BGSProcedureBase* pTravelBase = static_cast<BGSProcedureBase*>(pTravel);
    pTravelBase->Parameters.SetIndexMode(Data);
    pTravelBase->Parameters.SetParamByUID(0, 2);
}
}   // namespace f4m_140720d40

// @f4 0x140721010
// TESCustomPackageData::InitWaitForDialoguePackageData   packagedatacustom.cpp:865
namespace f4m_140721020 {
// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (MemoryManager::UpdateInitState)
void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

// src: reasoned name (the memory manager singleton, created on first use)
__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// stand-in: the first package data type of the template (a 32-bit value at +0x10)
class PackageDataValue : public IPackageData
{
public:
    uint8_t pad08[0x10 - 0x08];
    uint32_t uiValue;                   // 10
};

// stand-in: the second package data type of the template (flag bits at +0x08)
class PackageDataFlags : public IPackageData
{
public:
    uint64_t uiFlags;                   // 08
};

class PackageLocation;

// stand-in: the base ahead of the location data's IPackageData part
class BGSPackageDataLocationBase
{
public:
    virtual ~BGSPackageDataLocationBase();
};

// stand-in: the location package data (IPackageData part at +0x08, the location at +0x18)
class BGSPackageDataLocation : public BGSPackageDataLocationBase, public IPackageData
{
public:
    uint8_t pad10[0x18 - 0x10];
    PackageLocation* pLocation;         // 18
};

// src: PC_PDB_2019 (PACK_LOC_TYPE)
enum PACK_LOC_TYPE
{
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    // src: symbol map (PackageLocation::PackageLocation); out of line
    PackageLocation* PackageLocation_ctor();
    void SetLocType(PACK_LOC_TYPE aeType);

    uint8_t pad00[0x20];
};

// src: symbol map (IBSTCreator<IPackageData>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, 256, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.pData, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (creates an object of the type registered for a name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 1820
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, BSTSingletonImplicit> PackageDataFactory;

// src: reasoned name (creates a package data object of a registered type)
inline IPackageData* CreatePackageData(const BSFixedString& arTypeName)
{
    IPackageData* pData = 0;
    IBSTCreator<IPackageData>* pCreator = BSTSingletonImplicit<PackageDataFactory>::QInstance().GetCreator(arTypeName);
    if (pCreator)
        pData = pCreator->Create();
    return pData;
}

// the registered type names of the three package data objects
extern const BSFixedString kPackageDataFloatTypeName;
extern const BSFixedString kPackageDataBoolTypeName;
extern const BSFixedString kPackageDataLocationTypeName;

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    uint8_t Add(IPackageData* apData, uint8_t auiUID);
    void DeleteData();

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: PC_PDB_2019 (TESCustomPackageData)
class TESCustomPackageData : public TESPackageData
{
public:
    void InitWaitForDialoguePackageData();

    BGSPackageDataList Data;            // 08
    void* pProcedureTree;               // 20
    void* spNameMap;                    // 28
    void* pTemplateParent;              // 30
    uint16_t iVersion;                  // 38
    bool bAlwaysRecheckConditions;      // 3a
};

// src: PC_PDB_2019 0x140721020
void TESCustomPackageData::InitWaitForDialoguePackageData()
{
    PackageDataValue* pValue = static_cast<PackageDataValue*>(CreatePackageData(kPackageDataFloatTypeName));
    pValue->uiValue = 0;
    PackageDataFlags* pFlags = static_cast<PackageDataFlags*>(CreatePackageData(kPackageDataBoolTypeName));
    pFlags->uiFlags |= 2;
    BGSPackageDataLocation* pLocationData = static_cast<BGSPackageDataLocation*>(CreatePackageData(kPackageDataLocationTypeName));
    void* pMemory = GetMemoryManager().Allocate(sizeof(PackageLocation), 0, false);
    PackageLocation* pLocation = pMemory ? static_cast<PackageLocation*>(pMemory)->PackageLocation_ctor() : 0;
    pLocation->SetLocType((PACK_LOC_TYPE)2);
    pLocationData->pLocation = pLocation;
    Data.DeleteData();
    Data.Add(pValue, 0);
    Data.Add(pFlags, 1);
    Data.Add(pLocationData, 2);
}
}   // namespace f4m_140721020

// @f4 0x140721250
// TESCustomPackageData::CreateEscortFollowerPackage   packagedatacustom.cpp:900
namespace f4m_140721260 {
// src: symbol map (BSFixedString)
class BSFixedString
{
public:
    // src: symbol map (BSFixedString::BSFixedString(const char*)); out of line
    BSFixedString* BSFixedString_ctor(const char* apString);
    // src: symbol map (BSFixedString::~BSFixedString); out of line
    void BSFixedString_dtor();

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, N, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    // src: symbol map (BSTFactoryManager::GetFactory)
    const Creator* GetFactory(const Key& key);

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 20 + N * 0x18
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class IPackageData;

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    uint8_t Add(IPackageData* apData, uint8_t auiUID);

    uint8_t pad00[0x18];
};

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// stand-in: a package data holding a float at +0x10 (the radii)
class PackageDataFloat : public IPackageData
{
public:
    uint8_t pad08[0x10 - 0x08];
    float fValue;                       // 10
};

// stand-in: a package data holding flag bits at +0x08
class PackageDataFlags : public IPackageData
{
public:
    uint64_t uiFlags;                   // 08
};

class TESObjectREFR;
class Actor;
class TESQuest;
class IAIWorldLocation;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_handle(other.m_handle) {}
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}
    Handle m_handle;
};

// src: PC_PDB_2019 (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(BSPointerHandle<TESObjectREFR> ahRef);
};

// stand-in: the base ahead of the target package data's IPackageData part
class PackageDataTargetBase
{
public:
    virtual ~PackageDataTargetBase();
};

// stand-in: the target package data (IPackageData part at +0x08, the target at +0x18)
class PackageDataTarget : public PackageDataTargetBase, public IPackageData
{
public:
    uint8_t pad10[0x18 - 0x10];
    PackageTarget* pTarget;             // 18
};

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;                // 00
    char cPackType;                     // 04
    uint8_t pad05[0x10 - 0x05];
};

// src: PC_PDB_2019 (TESPackage)
class TESPackage
{
public:
    uint8_t pad00[0x20];
    PACKAGE_DATA PackData;              // 20
    uint8_t pad30[0x70 - 0x30];
    TESQuest* pOwnerQuest;              // 70
};

// stand-in: the running package instance data (its data list at +0x08)
class ActorPackageData
{
public:
    virtual ~ActorPackageData();
    BGSPackageDataList Data;            // 08
};

// src: symbol map (AIProcess)
class AIProcess
{
public:
    // src: symbol map (AIProcess::GetPackageThatIsRunning)
    TESPackage* AIProcess_GetPackageThatIsRunning();
    ActorPackageData* GetInstanceDataThatIsRunning();
};

// src: symbol map (TESObjectREFR)
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    uint8_t pad00[0x300];
    AIProcess* pCurrentProcess;         // 300
};

// src: symbol map (AIWorldLocationContext)
class AIWorldLocationContext
{
public:

    Actor* pActor;                      // 00
    const BGSPackageDataList* pData;    // 08
    TESQuest* pQuest;                   // 10
};

// src: symbol map (IAIWorldLocationHandle)
class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext& arContext) const;
};

// src: RTTI (IPackageDataAIWorldLocationHandle)
class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData
{
};

// src: symbol map (BGSPackageDataLocationWrapper)
class BGSPackageDataLocationWrapper : public IPackageDataAIWorldLocationHandle
{
public:
    // src: symbol map (BGSPackageDataLocationWrapper::BGSPackageDataLocationWrapper); out of line
    BGSPackageDataLocationWrapper* BGSPackageDataLocationWrapper_ctor(const IAIWorldLocation* apLocation);

    uint8_t pad10[0x18 - 0x10];
};

// src: symbol map (operator new)
void* op_new(size_t size);

// src: symbol map (IProcedure)
class IProcedure
{
public:
    virtual ~IProcedure();
    virtual void vp01();
    virtual void vp02();
    virtual void vp03();
    virtual void vp04();
    virtual void vp05();
    virtual void vp06();
    virtual void vp07();
    virtual void vp08();
    virtual void vp09();
    virtual void vp0a();
    virtual void vp0b();
    virtual void vp0c();
    virtual void vp0d();
    virtual void vp0e();
    virtual void vp0f();
    virtual void vp10();
    // src: reasoned name (slot 17, the number of parameters of the procedure)
    virtual uint32_t GetParameterCount() const;
    virtual void vp12();
    virtual void vp13();
    virtual void vp14();
    virtual void vp15();
    virtual void vp16();
    virtual void vp17();
    virtual void vp18();
    virtual void vp19();
    virtual void vp1a();
    virtual void vp1b();
    virtual void vp1c();
    virtual void vp1d();
    virtual void vp1e();
    virtual void vp1f();
    virtual void vp20();
    virtual void vp21();
    // src: reasoned name (slot 34, sets or clears flag bit 0 at +0x28)
    virtual void SetFlag0(bool abSet);
};

// src: symbol map (BGSProcedureBase)
class BGSProcedureBase : public IProcedure
{
public:
    // src: symbol map (BGSProcedureBase::ParameterArray)
    class ParameterArray
    {
    public:
        void SetPointerMode(const BGSPackageDataList& arData);
        void SetIndexMode(const BGSPackageDataList& arData);
        void PresizeAndNull(uint32_t auiSize);
        void SetParam(uint32_t auiIndex, IPackageData* apData);

        uint8_t pad00[0x18];
    };

    ParameterArray Parameters;          // 08
};

// src: symbol map (BGSProcedureFollowTo)
class BGSProcedureFollowTo : public BGSProcedureBase
{
public:
    uint8_t pad20[0x38 - 0x20];
    bool bProtectLeader;                // 38
};

// src: symbol map (IProcedureTreeItem)
class IProcedureTreeItem
{
public:
    virtual ~IProcedureTreeItem();
};

// src: symbol map (BGSProcedureTreeProcedure)
class BGSProcedureTreeProcedure : public IProcedureTreeItem
{
public:
    void SetProcedure(IProcedure* apProcedure);
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit> ProcedureFactory;
typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeItem>, 32, BSTSingletonImplicit> ProcedureTreeItemFactory;
typedef BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, BSTSingletonImplicit> PackageDataFactory;

// src: reasoned name (creates a procedure of a registered type)
inline IProcedure* CreateProcedure(const BSFixedString& arTypeName)
{
    IProcedure* pProcedure = 0;
    const IBSTCreator<IProcedure>* pCreator = BSTSingletonImplicit<ProcedureFactory>::QInstance().GetFactory(arTypeName);
    if (pCreator)
        pProcedure = pCreator->Create();
    return pProcedure;
}

// src: reasoned name (creates a procedure tree item of a registered type)
inline IProcedureTreeItem* CreateProcedureTreeItem(const BSFixedString& arTypeName)
{
    IProcedureTreeItem* pItem = 0;
    IBSTCreator<IProcedureTreeItem>* pCreator = BSTSingletonImplicit<ProcedureTreeItemFactory>::QInstance().GetCreator(arTypeName);
    if (pCreator)
        pItem = pCreator->Create();
    return pItem;
}

// src: reasoned name (creates a package data object of a registered type)
inline IPackageData* CreatePackageData(const BSFixedString& arTypeName)
{
    IPackageData* pData = 0;
    IBSTCreator<IPackageData>* pCreator = BSTSingletonImplicit<PackageDataFactory>::QInstance().GetCreator(arTypeName);
    if (pCreator)
        pData = pCreator->Create();
    return pData;
}

// the registered type names of the tree item and package data objects
extern const BSFixedString BGSTypedItem_TypeName;     // a procedure leaf
extern const BSFixedString kPackageDataRef2TypeName_f;     // target data
extern const BSFixedString kPackageDataFloatTypeName;     // float data
extern const BSFixedString kPackageDataBoolTypeName;     // flag data

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: PC_PDB_2019 (TESCustomPackageData)
class TESCustomPackageData : public TESPackageData
{
public:
    void CreateEscortFollowerPackage(Actor& arLeader, const IPackageDataAIWorldLocationHandle* apDestination, float afMinRadius, float afMaxRadius, bool abRideHorse, bool abProtectLeader);

    BGSPackageDataList Data;                // 08
    IProcedureTreeItem* pProcedureTree;     // 20
    void* spNameMap;                        // 28
    TESPackage* pTemplateParent;            // 30
    uint16_t iVersion;                      // 38
    bool bAlwaysRecheckConditions;          // 3a
};

// src: PC_PDB_2019 0x140721260
void TESCustomPackageData::CreateEscortFollowerPackage(Actor& arLeader, const IPackageDataAIWorldLocationHandle* apDestination, float afMinRadius, float afMaxRadius, bool abRideHorse, bool abProtectLeader)
{
    BSFixedString strFollowTo;
    IProcedure* pFollowTo = CreateProcedure(*strFollowTo.BSFixedString_ctor("FollowTo"));
    strFollowTo.BSFixedString_dtor();
    BGSProcedureTreeProcedure* pItem = static_cast<BGSProcedureTreeProcedure*>(CreateProcedureTreeItem(BGSTypedItem_TypeName));
    pTemplateParent = 0;
    iVersion = 0;
    pItem->SetProcedure(pFollowTo);
    pProcedureTree = pItem;
    pFollowTo->SetFlag0(true);

    PackageDataTarget* pTargetData = static_cast<PackageDataTarget*>(CreatePackageData(kPackageDataRef2TypeName_f));
    PackageTarget* pTarget = pTargetData->pTarget;
    pTarget->SetTargType((PACK_TARG_TYPE)0);
    pTarget->SetTargReference(arLeader.GetHandle());
    Data.Add(pTargetData, 0xFF);

    BGSPackageDataLocationWrapper* pDestination = 0;
    if (apDestination) {
        AIProcess* pProcess = arLeader.pCurrentProcess;
        if (pProcess) {
            TESPackage* pPackage = pProcess->AIProcess_GetPackageThatIsRunning();
            if (pPackage && pPackage->PackData.cPackType == 0x12) {
                ActorPackageData* pInstance = pProcess->GetInstanceDataThatIsRunning();
                AIWorldLocationContext locContext;
                locContext.pActor = &arLeader;
                locContext.pData = &pInstance->Data;
                locContext.pQuest = pPackage->pOwnerQuest;
                const IAIWorldLocation* pLocation = apDestination->AllocateLocation(locContext);
                void* pMemory = op_new(sizeof(BGSPackageDataLocationWrapper));
                if (pMemory)
                    pDestination = static_cast<BGSPackageDataLocationWrapper*>(pMemory)->BGSPackageDataLocationWrapper_ctor(pLocation);
                Data.Add(pDestination, 0xFF);
            }
        }
    }

    PackageDataFloat* pMinRadius = static_cast<PackageDataFloat*>(CreatePackageData(kPackageDataFloatTypeName));
    pMinRadius->fValue = afMinRadius;
    Data.Add(pMinRadius, 0xFF);
    PackageDataFloat* pMaxRadius = static_cast<PackageDataFloat*>(CreatePackageData(kPackageDataFloatTypeName));
    pMaxRadius->fValue = afMaxRadius;
    Data.Add(pMaxRadius, 0xFF);
    PackageDataFlags* pFlags1 = static_cast<PackageDataFlags*>(CreatePackageData(kPackageDataBoolTypeName));
    pFlags1->uiFlags &= ~2;
    Data.Add(pFlags1, 0xFF);
    PackageDataFlags* pRideHorse = static_cast<PackageDataFlags*>(CreatePackageData(kPackageDataBoolTypeName));
    pRideHorse->uiFlags = abRideHorse ? (pRideHorse->uiFlags | 2) : (pRideHorse->uiFlags & ~2);
    Data.Add(pRideHorse, 0xFF);
    PackageDataFlags* pFlags3 = static_cast<PackageDataFlags*>(CreatePackageData(kPackageDataBoolTypeName));
    pFlags3->uiFlags &= ~2;
    Data.Add(pFlags3, 0xFF);

    BGSProcedureFollowTo* pProcedure = static_cast<BGSProcedureFollowTo*>(pFollowTo);
    pProcedure->bProtectLeader = abProtectLeader;
    pProcedure->Parameters.SetPointerMode(Data);
    pProcedure->Parameters.PresizeAndNull(pFollowTo->GetParameterCount());
    pProcedure->Parameters.SetParam(0, pTargetData);
    pProcedure->Parameters.SetParam(1, pDestination);
    pProcedure->Parameters.SetParam(2, pMinRadius);
    pProcedure->Parameters.SetParam(3, pMaxRadius);
    pProcedure->Parameters.SetParam(4, pFlags1);
    pProcedure->Parameters.SetParam(5, pRideHorse);
    pProcedure->Parameters.SetParam(6, pFlags3);
    pProcedure->Parameters.SetIndexMode(Data);
}
}   // namespace f4m_140721260

// @f4 0x1407218d0
// TESCustomPackageData::BuildFleeProcedureTree   packagedatacustom.cpp:989
namespace f4m_1407218e0 {
// A package: slot 17 (vtable offset 0x88) gives its type value, slot 34 (vtable offset 0x110) initialises it.
class F18E0Package {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual uint32_t GetTypeValue();  // 17
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Initialize(bool unk);  // 34

    char data[0x08];   // 08 (the package data)
};

// A package factory: slot 1 makes a package.
class F18E0PackageFactory {
public:
    virtual void Unk00();
    virtual F18E0Package* Create();  // 1
};

// A procedure object made by a factory.
class F18E0Procedure;

// A procedure factory: slot 1 makes a procedure.
class F18E0ProcedureFactory {
public:
    virtual void Unk00();
    virtual F18E0Procedure* Create();  // 1
};

// One procedure registry entry (24 bytes): its key, factory and chain link.
struct F18E0Entry {
    const void* key;                   // 00
    F18E0ProcedureFactory* factory;    // 08
    F18E0Entry* next;                  // 10
};

// The procedure registry: a scatter table with inline storage.
struct F18E0Registry {
    char unk000[0x0C];          // 000
    uint32_t capacity;          // 00C
    char unk010[0x08];          // 010
    F18E0Entry* sentinel;       // 018
    char unk020[0x300];         // 020
    F18E0Entry* entries;        // 320
};

// A pooled name.
struct F18E0Name {
    const void* data;
};

// A pooled string handle (BSFixedString).
struct ConditionString {
    void* handle;   // 00
};

// The flee procedure holder.
struct F18E0Holder {
    char unk00[0x20];               // 00
    F18E0Procedure* procedure;      // 20
    char unk28[0x08];               // 28
    void* unk30;                    // 30
    uint16_t unk38;                 // 38
};

extern F18E0Name BGSTypedItem_TypeName;  // the flee procedure's registered name

ConditionString* BSFixedString_ctor(ConditionString* string, const char* text);  // BSFixedString's constructor from text
void BSFixedString_dtor(ConditionString* string);                             // BSFixedString's destructor
void* BSTSingletonImplicit_QInstance();                                                           // the package factory registry
F18E0PackageFactory* BSTFactoryManager_GetFactory(void* registry, const ConditionString& name);       // the package factory for a name
F18E0Registry* BSTSingletonImplicit_QInstance_2();                                                  // the procedure registry
void BSCRC32_GenerateCRC(uint32_t* result, const void* key, uint32_t seed);           // hashes a key
void BGSProcedureTreeProcedure_SetProcedure(F18E0Procedure* procedure, F18E0Package* package);            // sets the procedure's package
void BGSProcedureBase_ParameterArray_PresizeAndNull(void* data, uint32_t typeValue);                              // sets up the package data
void BGSProcedureBase_ParameterArray_SetParamByUID(void* data, uint32_t index, uint8_t slot);                    // maps a data entry to a slot

// Makes a package with the factory registered under a name, or returns NULL.
inline F18E0Package* F18E0MakePackage(const ConditionString& name)
{
    F18E0Package* package = NULL;
    F18E0PackageFactory* factory = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance(), name);
    if (factory) {
        package = factory->Create();
    }
    return package;
}

// The registry entry filed under a key, or NULL.
__forceinline F18E0Entry* F18E0Find(F18E0Registry* registry, const F18E0Name& key)
{
    F18E0Entry* found = NULL;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key.data, 0);
    F18E0Entry* entries = registry->entries;
    if (entries) {
        F18E0Entry* entry = &entries[hash & (registry->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key.data) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != registry->sentinel);
        }
    }
    return found;
}

// Makes a procedure through the factory registered under a name, or returns NULL.
__forceinline F18E0Procedure* F18E0MakeProcedure(const F18E0Name& name)
{
    F18E0Procedure* procedure = NULL;
    F18E0Entry* entry = F18E0Find(BSTSingletonImplicit_QInstance_2(), name);
    if (entry && entry->factory) {
        procedure = entry->factory->Create();
    }
    return procedure;
}

// src: reasoned name (sets up the flee procedure; the real name is not known yet).
// Makes a "Flee" package and the flee procedure, ties them together and maps the package's data entries 0, 3, 4, 5,
// 8 and 10 to slots 0 to 5.
void TESCustomPackageData_BuildFleeProcedureTree(F18E0Holder* holder)
{
    ConditionString name;
    F18E0Package* package = F18E0MakePackage(*BSFixedString_ctor(&name, "Flee"));
    BSFixedString_dtor(&name);
    F18E0Procedure* procedure = F18E0MakeProcedure(BGSTypedItem_TypeName);
    holder->unk30 = NULL;
    holder->unk38 = 0;
    BGSProcedureTreeProcedure_SetProcedure(procedure, package);
    holder->procedure = procedure;
    package->Initialize(true);
    BGSProcedureBase_ParameterArray_PresizeAndNull(package->data, package->GetTypeValue());
    BGSProcedureBase_ParameterArray_SetParamByUID(package->data, 0, 0);
    BGSProcedureBase_ParameterArray_SetParamByUID(package->data, 3, 1);
    BGSProcedureBase_ParameterArray_SetParamByUID(package->data, 4, 2);
    BGSProcedureBase_ParameterArray_SetParamByUID(package->data, 5, 3);
    BGSProcedureBase_ParameterArray_SetParamByUID(package->data, 8, 4);
    BGSProcedureBase_ParameterArray_SetParamByUID(package->data, 10, 5);
}
}   // namespace f4m_1407218e0

// @f4 0x140721a70
// TESCustomPackageData::InitFleePackageData   packagedatacustom.cpp:1012
namespace f4m_140721a80 {
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}

template <class T> struct IBSTCreator {
  virtual ~IBSTCreator();
  virtual T *Create() const;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

// GetHandle fills the caller's handle and returns its address for SetTargReference.
extern ReferenceHandle *TESObjectREFR_GetHandle(TESObjectREFR *, ReferenceHandle *);

enum PACK_TARG_TYPE { kReference = 0 };
class PackageTarget {
public:
  void SetTargType(PACK_TARG_TYPE aeType);
};

class IPackageData;
class BGSPackageDataList {
public:
  void DeleteData();
  unsigned char Add(IPackageData *apData, unsigned char aiUID);
  char data[24];
};

class IPackageData {
public:
  virtual ~IPackageData();
  unsigned __int64 flags;
};
class IAITarget {
public:
  virtual ~IAITarget();
};
class BGSPackageDataRef : public IAITarget, public IPackageData {
public:
  PackageTarget* Pointer;
};
class BGSPackageDataFloat : public IPackageData {
public:
  float Data;
};
class BGSPackageDataBool : public IPackageData {
public:
  void Set(bool value) {
    flags = value ? flags | 2ULL : flags & ~2ULL;
  }
};

// The handle argument arrives indirectly in the return slot of GetHandle.
extern void PackageTarget_SetTargReference(PackageTarget *self, const ReferenceHandle *ahRef);

template<class Key, class Creator, unsigned Count, template<class> class Singleton>
class BSTFactoryManager {
public:
  struct Entry {
    Key key;
    Creator *value;
    Entry *next;
  };
  void* allocator;
  unsigned reserved;
  unsigned capacity;
  unsigned freeCount, freeIndex;
  Entry *sentinel;
  Entry localBuckets[Count];
  Entry *entries;

  Entry *Find(const Key &name) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(name.pData), 0);
    Entry *const &table = entries;
    Entry *found = 0;
    if (table) {
      Entry *e = table + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key.pData == name.pData) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return found;
  }
};

extern const BSFixedString kPackageDataFloatTypeName;
extern const BSFixedString kPackageDataRef2TypeName_f;
extern const BSFixedString kPackageDataBoolTypeName;
typedef BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, BSTSingletonImplicit> DataFactory;

class TESCustomPackageData {
public:
  virtual ~TESCustomPackageData();
  BGSPackageDataList Data;
  void InitFleePackageData(TESObjectREFR* apFleeFromRef, float afFleeDist, float afGoalRadius,
                           float afAvoidNodeRadius, bool abQuiet, bool abFaceFleeTarget);
};

template<class T> __forceinline T* CreatePackageData(const BSFixedString &key) {
  IPackageData *result = 0;
  DataFactory &factory = BSTSingletonImplicit<DataFactory>::QInstance();
  DataFactory::Entry *entry = factory.Find(key);
  if (entry && entry->value)
    result = entry->value->Create();
  return static_cast<T*>(result);
}

// src: PC_PDB_2019 0x140721a80
void TESCustomPackageData::InitFleePackageData(TESObjectREFR* apFleeFromRef, float afFleeDist, float afGoalRadius,
                           float afAvoidNodeRadius, bool abQuiet, bool abFaceFleeTarget) {
  BGSPackageDataRef* target = CreatePackageData<BGSPackageDataRef>(kPackageDataRef2TypeName_f);
  BGSPackageDataFloat* distance = CreatePackageData<BGSPackageDataFloat>(kPackageDataFloatTypeName);
  BGSPackageDataFloat* goal = CreatePackageData<BGSPackageDataFloat>(kPackageDataFloatTypeName);
  BGSPackageDataFloat* avoid = CreatePackageData<BGSPackageDataFloat>(kPackageDataFloatTypeName);
  BGSPackageDataBool* quiet = CreatePackageData<BGSPackageDataBool>(kPackageDataBoolTypeName);
  BGSPackageDataBool* face = CreatePackageData<BGSPackageDataBool>(kPackageDataBoolTypeName);

  PackageTarget* pTarget = target->Pointer;
  pTarget->SetTargType(kReference);
  ReferenceHandle handle;
  PackageTarget_SetTargReference(pTarget, TESObjectREFR_GetHandle(apFleeFromRef, &handle));
  distance->Data = afFleeDist;
  goal->Data = afGoalRadius;
  avoid->Data = afAvoidNodeRadius;
  quiet->Set(abQuiet);
  face->Set(abFaceFleeTarget);

  Data.DeleteData();
  Data.Add(target, 0);
  Data.Add(goal, 1);
  Data.Add(avoid, 2);
  Data.Add(distance, 3);
  Data.Add(quiet, 4);
  Data.Add(face, 5);
}
}   // namespace f4m_140721a80

// @f4 0x140721ed0
// <lambda_5ee6b090ed228cf6f44c8f18e4420159>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140721ee0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_5ee6b090_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140721ee0

// @f4 0x140721f50
// <lambda_3bba2379f31ff16a6c32f4c977d88f0b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140721f60 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3bba2379_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140721f60

// @f4 0x140722040
// <lambda_742ddbc3ca03cbae0abbdf068133492e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140722050 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_742ddbc3_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140722050

// @f4 0x140722060
// <lambda_742ddbc3ca03cbae0abbdf068133492e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140722070 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_742ddbc3(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140722070

// @f4 0x1407220b0
// <lambda_1d025aa7a334eabe3e731c639cf88ec1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407220c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1d025aa7_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1407220c0

// @f4 0x140722100
// <lambda_1d025aa7a334eabe3e731c639cf88ec1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140722110 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1d025aa7(ManagedObject* const& object)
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
}   // namespace f4m_140722110

// @f4 0x140722180
// <lambda_6b253a03bea727f0c8bea513591bc587>::operator()   aiprocess.h:1441
namespace f4m_140722190 {
// Base of every game form; the form type is at 0x1a.
struct TESForm
{
    uint8_t pad00[0x1a];
    uint8_t formType;  // 0x1a
};

struct FormList;

void BSTArray_Add(FormList* list, TESForm* const* form);

// Visitor result: keep going.
enum VisitResult
{
    kStop = 0,
    kContinue = 1
};

// Visitor that collects the forms of one type into a list.
struct CollectFormsOfType
{
    const uint8_t* formType;
    FormList** list;  // 0x08

    VisitResult lambda_6b253a03_op_call(TESForm* const* form);
};

// Adds the form to the list when its type matches.
VisitResult CollectFormsOfType::lambda_6b253a03_op_call(TESForm* const* form)
{
    if ((*form)->formType == *formType)
        BSTArray_Add(*list, form);
    return kContinue;
}
}   // namespace f4m_140722190

// @f4 0x1407221c0
// <lambda_5b7eddbe278d72e94d30fcb5da494126>::operator()   aiprocess.h:1453
namespace f4m_1407221d0 {
void BSTArray_Add_2(void* apArg1);

int lambda_5b7eddbe_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1407221d0

// @f4 0x140722200
// <lambda_294508c2fc5d3309a7d1af6ef1e56017>::operator()   aiprocess.h:1441
namespace f4m_140722210 {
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
int lambda_294508c2_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140722210

// @f4 0x140722230
// BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140722240 {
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
}   // namespace f4m_140722240

// @f4 0x140722260
// BGSPackageDataNameMap::BGSPackageDataNameMap
namespace f4m_140722270 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The names of a package's data, by index.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSPackageDataNameMap {
public:
    BGSPackageDataNameMap();

    uint32_t count;
    BSTArray names;
};

// src: modding community (Buffout 4 PDB)
BGSPackageDataNameMap::BGSPackageDataNameMap() : count(0)
{
}
}   // namespace f4m_140722270

// @f4 0x1407222d0
// BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::~BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1407222e0 {
extern void BSFixedString_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedString_dtor(data);
                data += 0x10;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1407222e0

// @f4 0x140722340
// BSTSmartPointer<BGSPackageDataNameMap,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BGSPackageDataNameMap,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_140722350 {
struct OwnedObject;

// Allocator instance used for the block and the lock word that guards it.
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void BGSPackageDataNameMap_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BGSPackageDataNameMap_dtor(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState((uint64_t*)&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate((uint64_t*)&DAT_1438cc980, (OwnedObject*)object, false);
}
}   // namespace f4m_140722350

// @f4 0x1407223a0
// BGSPackageDataNameMap::~BGSPackageDataNameMap
namespace f4m_1407223b0 {
// src: symbol map (??1BSFixedString@@QEAA@XZ)
class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

struct NameMapData_1407223b0
{
    BSFixedString name;
    uint64_t value;
};

class NameMapArray_1407223b0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~NameMapArray_1407223b0() throw()
    {
        if (data)
        {
            uint32_t n = size;
            if (n != 0)
            {
                NameMapData_1407223b0* e = (NameMapData_1407223b0*)data;
                uint64_t i = n;
                do {
                    e->name.~BSFixedString();
                    ++e;
                    --i;
                } while (i != 0);
            }
            Deallocate();
            size = 0;
        }
    }
};

class BGSPackageDataNameMap
{
public:
    ~BGSPackageDataNameMap() throw();

    uint64_t refCount;                 // 0x00
    NameMapArray_1407223b0 NameMap;    // 0x08
};

// src: PC_PDB_2019 0x1407223b0
BGSPackageDataNameMap::~BGSPackageDataNameMap() throw()
{
}
}   // namespace f4m_1407223b0

// @f4 0x140722410
// BSTSmartPointer<BGSPackageDataNameMap,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_140722420 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void BGSPackageDataNameMap_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_op_assign(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BGSPackageDataNameMap_dtor(previous);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_140722420

// @f4 0x140722490
// BSTSmartPointer<BGSPackageDataNameMap,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1407224a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BGSPackageDataNameMap_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void** BSTSmartPointer_op_assign_2(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            BGSPackageDataNameMap_dtor(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_1407224a0

// @f4 0x140722550
// BGSPackageDataNameMap::`scalar deleting destructor'
namespace f4m_140722560 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSPackageDataNameMap_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSPackageDataNameMap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSPackageDataNameMap_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140722560

// @f4 0x1407225b0
// TESCustomPackageData::`scalar deleting destructor'
namespace f4m_1407225c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void TESCustomPackageData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TESCustomPackageData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    TESCustomPackageData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1407225c0

// @f4 0x140722620
// IProcedureTreeVisitor::EndVisitTreeNode   iproceduretreeitem.h:93
namespace f4m_140722630 {
// Does nothing (an empty override or callback).
void IProcedureTreeVisitor_EndVisitTreeNode()
{
}
}   // namespace f4m_140722630

// @f4 0x140722630
// TESCustomPackageData::GetNameMap   packagedatacustom.h:73
namespace f4m_140722640 {
struct Obj {
    char m_pad_0[0x28];
    char m_arr[1];
};

extern "C" void BSTSmartPointer_op_assign(unsigned __int64, void*);
void TESCustomPackageData_GetNameMap(Obj* self, unsigned __int64 a) { BSTSmartPointer_op_assign(a, self->m_arr); }
}   // namespace f4m_140722640

// @f4 0x140722640
// CustomUtils::HasForceGreetVisitor::IsDone   packagedatacustom.cpp:328
namespace f4m_140722650 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int CustomUtils_HasForceGreetVisitor_IsDone(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140722650

// @f4 0x140722650
// IProcedureTreeVisitor::IsDone   iproceduretreeitem.h:95
namespace f4m_140722660 {
class IProcedureTreeVisitor;

bool IProcedureTreeVisitor_IsDone(const IProcedureTreeVisitor*)
{
    return false;
}
}   // namespace f4m_140722660

// @f4 0x140722660
// TESCustomPackageData::QData   packagedatacustom.h:75
namespace f4m_140722670 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* TESCustomPackageData_QData(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140722670

// @f4 0x140722670
// BGSProcedureBase::QParameters   bgsprocedure.h:289
namespace f4m_140722680 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BGSProcedureBase_QParameters(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140722680

// @f4 0x140722680
// CustomUtils::HasForceGreetVisitor::QResult   packagedatacustom.cpp:326
namespace f4m_140722690 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int CustomUtils_HasForceGreetVisitor_QResult(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140722690

// @f4 0x140722690
// BSTSmartPointerIntrusiveRefCount<BGSPackageDataNameMap>::Release   bstsmartpointer.h:428
namespace f4m_1407226a0 {
struct SharedData
{
    volatile long referenceCount;
};

struct HeapManager;

extern HeapManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BGSPackageDataNameMap_dtor(SharedData* data);
void MemoryManager_UpdateInitState(HeapManager* heap, int32_t* state);
void MemoryManager_Deallocate(HeapManager* heap, void* allocation, bool aligned);

void BSTSmartPointerIntrusiveRefCount_Release(SharedData* data)
{
    if (data && _InterlockedDecrement(&data->referenceCount) == 0)
    {
        BGSPackageDataNameMap_dtor(data);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, data, false);
    }
}
}   // namespace f4m_1407226a0

// @f4 0x140722710
// CustomUtils::HasForceGreetVisitor::VisitProcedure   packagedatacustom.cpp:327
namespace f4m_140722720 {
class DispatchInterface140722720_f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t CustomUtils_HasForceGreetVisitor_VisitProcedure(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140722720_f*>(arg2)->Invoke();
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(callResult1);
    return callResult1;
}
}   // namespace f4m_140722720

// @f4 0x140722730
// IProcedureTreeVisitor::VisitProcedure   iproceduretreeitem.h:94
namespace f4m_140722740 {
// src: RTTI .?AVIProcedureTreeVisitor@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class IProcedureTreeVisitor {
public:
    virtual void IProcedureTreeVisitor_VisitProcedure();  // vtable slot 2
    virtual bool IProcedureTreeVisitor_IsDone();  // vtable slot 3
};

// Does nothing in this class.
void IProcedureTreeVisitor::IProcedureTreeVisitor_VisitProcedure()
{
}
}   // namespace f4m_140722740

// @f4 0x140722740
// IProcedureTreeVisitor::VisitTreeNode   iproceduretreeitem.h:92
namespace f4m_140722750 {
// Does nothing (an empty override or callback).
void IProcedureTreeVisitor_VisitTreeNode()
{
}
}   // namespace f4m_140722750

// @f4 0x142a62d30
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a62d40 {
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
}   // namespace f4m_142a62d40

// @f4 0x142a62d60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a62d70 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a62d70

// @f4 0x142a62d70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a62d80 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a62d80

// @f4 0x142a62d80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a62d90 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a62d90

// @f4 0x142a62d90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a62da0 {
extern char destroy_MaxKeyValue_3;
void atexit_f(void *object);

void init_MaxKeyValue_3() { atexit_f(&destroy_MaxKeyValue_3); }
}   // namespace f4m_142a62da0

// @f4 0x142a62da0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a62db0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a62db0

// @f4 0x142a62db0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a62dc0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a62dc0

// @f4 0x142a62dc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a62dd0 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a62dd0

// @f4 0x142a62dd0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a62de0 {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_ProcedureTypeName();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_ProcedureTypeName()
{
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName);
    return atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a62de0

// @f4 0x142a62df0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a62e00 {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_ProcedureTypeName_2();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_ProcedureTypeName_2()
{
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName_2);
    return atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a62e00

// @f4 0x142a62e10
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowToParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a62e20 {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName_3;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_ProcedureTypeName_3();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_ProcedureTypeName_3()
{
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName_3);
    return atexit_f(destroy_ProcedureTypeName_3);
}
}   // namespace f4m_142a62e20

// @f4 0x142a62e30
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a62e40 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_3;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_3);
    return atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a62e40

// @f4 0x142a62e50
// `dynamic initializer for 'BGSTypedItem<BGSProcedureFollowExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a62e60 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_4;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_2();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_2()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_4);
    return atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a62e60

// @f4 0x142a62e70
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a62e80 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_3();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_3()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName);
    return atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a62e80

// @f4 0x142a62e90
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a62ea0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_5;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_4();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_4()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_5);
    return atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a62ea0

// @f4 0x142a62eb0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a62ec0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_6;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_5();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_5()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_6);
    return atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a62ec0

// @f4 0x142a62ed0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a62ee0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_2;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_6();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_6()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_2);
    return atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a62ee0

// @f4 0x142a62ef0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a62f00 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_7;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_7();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_7()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_7);
    return atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a62f00

// @f4 0x142a62f10
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a62f20 {
struct InternedString
{
    const char* text;
};

extern InternedString BGSTypedItem_TypeName_8;
void destroy_TypeName_8();

InternedString* BSFixedString_ctor_2(InternedString* string);
int atexit_f(void (*cleanup)());

int init_TypeName_8()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_8);
    return atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a62f20

// @f4 0x142a62f30
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a62f40 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_9;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_9();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_9()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_9);
    return atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a62f40

// @f4 0x142a62f50
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a62f60 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_10;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_10();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_10()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_10);
    return atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a62f60

// @f4 0x142a62f70
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a62f80 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_11;
void BSFixedString_ctor_2(GlobalObject* object);
void destroy_TypeName_11();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_11()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_11);
    return atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a62f80

// @f4 0x142a62f90
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a62fa0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a62fa0

// @f4 0x142a62fb0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a62fc0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a62fc0

// @f4 0x142a62fd0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a62fe0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a62fe0

// @f4 0x142a62fe0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a62ff0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a62ff0

// @f4 0x142a63000
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a63010 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a63010

// @f4 0x142a63020
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a63030 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a63030

// @f4 0x142a63040
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a63050 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a63050

// @f4 0x142a63060
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a63070 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a63070

// @f4 0x142a63080
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a63090 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05c24;
extern float DAT_145a05c28;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a05c24 = fBS2HkScaleSC_f;
    DAT_145a05c28 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a63090

// @f4 0x142a630b0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a630c0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a05c14;
extern float DAT_145a05c18;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a05c14 = fHk2BSScaleSC;
    DAT_145a05c18 = fHk2BSScaleSC;
}
}   // namespace f4m_142a630c0

// @f4 0x142bbcb20
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbcb30 {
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
void DestroyNiPtrArray_142bbcb30() {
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
}   // namespace f4m_142bbcb30

// @f4 0x142bbcb80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbcb90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbcb90

// @f4 0x142bbcb90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bbcba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbcba0

// @f4 0x142bbcba0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbcbb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bbcbb0

// @f4 0x142bbcbb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbcbc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbcbc0

// @f4 0x142bbcbc0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbcbd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbcbd0

// @f4 0x142bbcbd0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbcbe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bbcbe0

// @f4 0x142bbcbe0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bbcbf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bbcbf0

// @f4 0x142bbcbf0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowParamTypes>::ProcedureTypeName''
namespace f4m_142bbcc00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bbcc00

// @f4 0x142bbcc00
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowToParamTypes>::ProcedureTypeName''
namespace f4m_142bbcc10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_3;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_3() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_3); }
}   // namespace f4m_142bbcc10

// @f4 0x142bbcc10
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbcc20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bbcc20

// @f4 0x142bbcc20
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureFollowExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbcc30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bbcc30

// @f4 0x142bbcc30
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bbcc40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bbcc40

// @f4 0x142bbcc40
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbcc50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bbcc50

// @f4 0x142bbcc50
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbcc60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bbcc60

// @f4 0x142bbcc60
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbcc70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bbcc70

// @f4 0x142bbcc70
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbcc80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bbcc80

// @f4 0x142bbcc80
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbcc90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_12() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bbcc90

// @f4 0x142bbcc90
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbcca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bbcca0

// @f4 0x142bbcca0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbccb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bbccb0

// @f4 0x142bbccb0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbccc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bbccc0
