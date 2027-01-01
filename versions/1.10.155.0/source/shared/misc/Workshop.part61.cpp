#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"
#include "ActorValueOwner.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include <type_traits>

// @f4 0x140202040
// <lambda_f84b8c60e39bd2e01c8ba533b9b1d54f>::operator()   workshop.cpp:2286
namespace f4m_140202050 {
// One chained slot of the scatter table: a 32-bit key, a value pointer and the
// link to the next slot in the chain.
struct GridTableEntry {
    unsigned int key;            // +0x00
    unsigned int pad;            // +0x04
    void* value;                 // +0x08
    GridTableEntry* next;        // +0x10
};

// The kernel of the scatter table: the bucket count is a power of two, so the
// bucket index is the CRC masked with capacity-1.  src: modding community
struct GridTableKernel {
    unsigned int unk00;          // +0x00
    unsigned int capacity;       // +0x04
    unsigned int freeCount;      // +0x08
    unsigned int goodIndex;      // +0x0c
    void* sentinel;              // +0x10  end-of-chain marker
    unsigned long long unk18;    // +0x18
    GridTableEntry* buckets;     // +0x20

    bool Contains(unsigned int hash, unsigned int key) const
    {
        GridTableEntry* b = buckets;
        if (!b) return false;
        GridTableEntry* e = b + (hash & (capacity - 1));
        if (!e || !e->next) return false;
        do {
            if (e->key == key) return true;
            e = e->next;
        } while (e && e != sentinel);
        return false;
    }
};

// A holder with an eight byte prefix before the scatter table kernel.
struct GridTableHolder {
    void* unk00;                 // +0x00
    GridTableKernel table;       // +0x08
};

// A grid connection node as handed to the visitor.
struct GridConnectionNode {
    unsigned int id;             // +0x00
    unsigned int pad;            // +0x04
    void* gridSet;               // +0x08
};

struct GridVisitor {
    GridTableHolder* holder;     // +0x00
};

// The three shared functions, addressed by their bound placeholders.
void BSCRC32_GenerateCRC(unsigned int& crc, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt(GridTableKernel* kernel, GridTableEntry* slot, unsigned int hash,
                   const unsigned int& key, void* const& value, unsigned int& previous);
void BSTScatterTableBase_Rehash(GridTableKernel* kernel);

// src: PC_PDB_2019 0x140202050
int lambda_f84b8c60_op_call(GridVisitor* self, GridConnectionNode* arNode)
{
    unsigned int id = arNode->id;
    GridTableHolder* holder = self->holder;

    unsigned int crc;
    BSCRC32_GenerateCRC(crc, id, 0);

    if (holder->table.Contains(crc, id))
        return 1;

    void* value = arNode->gridSet;
    const unsigned int key = arNode->id;
    GridTableKernel* kernel = &self->holder->table;

    unsigned int hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    id = hash;

    GridTableEntry* freeSlot = kernel->buckets;

    if (!BSTScatterTableKernel_SetAt(kernel, freeSlot, id, key, value, crc)) {
        do {
            BSTScatterTableBase_Rehash(kernel);
            freeSlot = kernel->buckets;
        } while (!BSTScatterTableKernel_SetAt(kernel, freeSlot, id, key, value, crc));
    }
    return 1;
}
}   // namespace f4m_140202050

// @f4 0x1402021b0
// <lambda_e509066ef066526dcf38cf9270139435>::operator()   workshop.cpp:2436
namespace f4m_1402021c0 {
// src: reasoned
struct Item_1402021c0
{
    uint8_t  unk00[0x14];
    uint32_t id; // 0x14
};

void AddUnique_f(void* list, const uint32_t* id);

// src: reasoned
struct Target_1402021c0
{
    bool PowerUtils_PowerGrid_ContainsNode(Item_1402021c0* item);

    uint8_t unk00[0x50];
    uint8_t list[0x10]; // 0x50
};

// src: reasoned
struct Visitor_1402021c0
{
    int32_t lambda_e509066e_op_call(Item_1402021c0* item);

    Target_1402021c0* target; // 0x00
};

// Adds the item's id to the target's list when the target accepts it. Always continues.
int32_t Visitor_1402021c0::lambda_e509066e_op_call(Item_1402021c0* item)
{
    if (item && target->PowerUtils_PowerGrid_ContainsNode(item))
    {
        uint32_t id = item->id;
        AddUnique_f(target->list, &id);
    }
    return 1;
}
}   // namespace f4m_1402021c0

// @f4 0x1402022d0
// <lambda_b5d9fab4956a6965664580978c26c05e>::operator()   workshop.cpp:2514
namespace f4m_1402022e0 {
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    void** data;                // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_1402022e0 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

struct Holder_1402022e0
{
    ScrapArray_1402022e0* array;
};

int lambda_b5d9fab4_op_call(Holder_1402022e0* holder, void** value)
{
    ScrapArray_1402022e0* array = holder->array;
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff)
        new (array->data + index) void*(*value);
    return 1;
}
}   // namespace f4m_1402022e0

// @f4 0x1402024c0
// <lambda_26acf42a64e37b7a60df70318ae2ea4b>::operator()   workshop.cpp:2597
namespace f4m_1402024d0 {
struct FormProcessingContext {
  TESForm **cachedForm;
  bool *cachedResult;
  void *target;
};
extern bool PowerUtils_ItemInterruptsPower(TESForm *form);
extern void lambda_58352a7c_op_call(void *target, TESForm *form);
// src: reasoned — reuses the cached processing decision for the same form
// identifier.
void ProcessUncachedForm(FormProcessingContext *context, TESForm *form) {
  TESForm *cached = *context->cachedForm;
  bool processed;
  if (cached && cached->iFormID == form->iFormID)
    processed = *context->cachedResult;
  else
    processed = PowerUtils_ItemInterruptsPower(form);
  if (!processed)
    lambda_58352a7c_op_call(context->target, form);
}
}   // namespace f4m_1402024d0

// @f4 0x1402029b0
// <lambda_5067e6c8fd51c7001eb0ce0bf29ff504>::operator()   workshop.cpp:2956
namespace f4m_1402029c0 {
struct ActorValue;
struct BSScrapArrayRefr;
struct BSTScrapSetRefr;

// src: PDB 1.10.155 BSTSingletonImplicit<ActorValue>::QInstance
ActorValue* BSTSingletonImplicit_QInstance();
// src: PDB 1.10.155 TESForm::GetFormByNumericID
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);
// src: PDB 1.10.155 PowerUtils::ItemIsPowerReceiver
bool PowerUtils_ItemIsPowerReceiver(TESObjectREFR* apRefr);
// src: PDB 1.10.155 PowerUtils::IsConnectedToOutput
bool PowerUtils_IsConnectedToOutput(TESObjectREFR* apSource, TESObjectREFR* apTarget);
// src: PDB 1.10.155 AddUnique<TESObjectREFR *, BSScrapArrayAllocator>
void AddUnique_2(BSScrapArrayRefr* pArray, TESObjectREFR** ppItem);

// src: PDB 1.10.155
struct ActorValue
{
    unsigned char pad0[0x408];
    ActorValueInfo* pLOGIC_OPERATION;
};

// src: PDB 1.10.155 the B-tree of BSTScrapSet<TESObjectREFR *>
struct BSTScrapSetRefr
{
    struct Node
    {
        TESObjectREFR* pEntries[6];
        Node* pNodes[7];
        unsigned int uiUsedEntries;
    };

    void* pArena;
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

namespace PowerUtils
{
// src: PDB 1.10.155
struct GridConnection
{
    unsigned int uiConnection;
    unsigned int uiConnector;
};
}

// src: PDB 1.10.155 the lambda inside PowerUtils::PowerGrid::GatherPowered
struct lambda_5067e6c8fd51c7001eb0ce0bf29ff504
{
    __int64 operator()(const PowerUtils::GridConnection* apConnection);

    TESObjectREFR** prefr;
    BSTScrapSetRefr* processedNodeSet;
    BSScrapArrayRefr* nodeQueue;
};

// src: PC_PDB_2019 0x1402029c0
__int64 lambda_5067e6c8fd51c7001eb0ce0bf29ff504::operator()(const PowerUtils::GridConnection* apConnection)
{
    TESObjectREFR* pForm = (TESObjectREFR*)TESForm_GetFormByNumericID(apConnection->uiConnection);
    TESObjectREFR* pconnection = pForm;

    if (pconnection)
    {
        TESObjectREFR* prefr = *this->prefr;
        int iRefPower;
        if (prefr != nullptr)
        {
            ActorValue* pRefActorValues = BSTSingletonImplicit_QInstance();
            iRefPower = (int)prefr->GetActorValue(*pRefActorValues->pLOGIC_OPERATION);
        }
        else
        {
            iRefPower = 0;
        }

        bool bRefHasPower = iRefPower != 0;

        ActorValue* pActorValues = BSTSingletonImplicit_QInstance();
        int iPower = (int)pForm->GetActorValue(*pActorValues->pLOGIC_OPERATION);
        bool bHasPower = iPower != 0;

        bool bConnected;
        if (bRefHasPower)
            bConnected = PowerUtils_IsConnectedToOutput(*this->prefr, pForm);
        else if (bHasPower)
            bConnected = !PowerUtils_IsConnectedToOutput(pForm, *this->prefr);
        else
            bConnected = false;

        BSTScrapSetRefr::Node* pNode = this->processedNodeSet->pRoot;
        while (pNode != nullptr)
        {
            unsigned int uiUsed = pNode->uiUsedEntries;
            unsigned int uiLower = 0;
            unsigned int uiUpper = uiUsed;
            while (uiLower < uiUpper)
            {
                unsigned int uiMiddle = (uiLower + uiUpper) >> 1;
                if (pForm <= pNode->pEntries[uiMiddle])
                    uiUpper = uiMiddle;
                else
                    uiLower = uiMiddle + 1;
            }
            if (uiUpper < uiUsed && pNode->pEntries[uiUpper] == pForm)
                return 1;
            pNode = pNode->pNodes[uiUpper];
        }

        if ((bRefHasPower || bHasPower) && !bConnected)
            return 1;

        if (PowerUtils_ItemIsPowerReceiver(*this->prefr))
            return 1;

        AddUnique_2(this->nodeQueue, &pconnection);

        return 1;
    }
    return 1;
}
}   // namespace f4m_1402029c0

// @f4 0x140202d20
// <lambda_1e2e2f3207944ac8aaf62ff35af4ee45>::operator()   workshop.cpp:3119
namespace f4m_140202d30 {
// src: PC_PDB_2019 0x140202d30 (Shared/misc/Workshop.cpp)
// <lambda>::operator(): looks up the reference with the given form ID; if it is within radiator range of the
// captured reference and its form ID is in the captured ID list, it becomes the result. Keeps going until a
// result is found.

// src: PC_PDB_2019 (TESForm, the fields used here)
class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    void* pVtable;          // 00
    void* pSourceFiles;     // 08
    uint32_t iFormFlags;    // 10
    uint32_t iFormID;       // 14
};

class TESObjectREFR : public TESForm
{
};

namespace PowerUtils
{
    bool IsWithinRadiatorRange(TESObjectREFR& arRadiator, TESObjectREFR& arTarget);
}

// src: PC_PDB_2019 (BSTArray<uint32_t>, the parts used here)
struct RefIDArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t* GetData() const { return (uint32_t*)data; }
    uint32_t GetSize() const { return size; }

    uint32_t Find(uint32_t auiID) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < GetSize() && uiIndex == (uint32_t)-1; ++i)
        {
            if (GetData()[i] == auiID)
                uiIndex = i;
        }
        return uiIndex;
    }

};

// src: PC_PDB_2019 (the captured object: a list of reference form IDs at +0x50)
struct WorkshopRefIDList
{
    TESForm* pOwner;          // 00
    char cHeader[0x48];       // 08
    RefIDArray IDs;           // 50
};

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

// src: PC_PDB_2019 (the lambda's captures)
struct RadiatorTargetCaptures
{
    TESObjectREFR* pRadiator;        // 00 (captured by reference)
    WorkshopRefIDList* pIDList;      // 08 (captured by reference)
    TESObjectREFR** ppResult;        // 10 (captured by reference)
};

// src: PC_PDB_2019 0x140202d30
ForEachResult lambda_1e2e2f32_op_call(const RadiatorTargetCaptures* apCaptures, const uint32_t& auiFormID)
{
    TESObjectREFR* pRef = static_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(auiFormID));
    if (pRef && PowerUtils::IsWithinRadiatorRange(*pRef, *apCaptures->pRadiator))
    {
        uint32_t uiID = pRef->iFormID;
        const WorkshopRefIDList& rList = *apCaptures->pIDList;
        bool bInList = rList.IDs.GetSize() ? rList.IDs.Find(uiID) < (uint32_t)-1 : false;
        if (bInList)
            *apCaptures->ppResult = pRef;
    }
    return *apCaptures->ppResult == 0 ? kContinue : kStop;
}
}   // namespace f4m_140202d30

// @f4 0x140202dd0
// <lambda_6c7925db8600b0aa50275bec08451a92>::operator()   workshop.cpp:3144
namespace f4m_140202de0 {
uint64_t TESForm_GetFormByNumericID(uint32_t);

bool lambda_6c7925db_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t callResult1 = TESForm_GetFormByNumericID(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(value3) = callResult1;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
    return value6 == static_cast<uint64_t>(0);
}
}   // namespace f4m_140202de0

// @f4 0x140202e20
// <lambda_054c0f92026acdc3af737f9060c8d16c>::operator()   workshop.cpp:3176
namespace f4m_140202e30 {
class ActorValueInfo;

struct ActorValueBlock64
{
    uint64_t f00, f08, f10, f18, f20, f28, f30, f38;
};

class ActorValue
{
public:
    ActorValueBlock64 b000, b040, b080, b0C0;
    ActorValueBlock64 b100, b140, b180, b1C0;
    ActorValueBlock64 b200, b240, b280, b2C0;
    ActorValueBlock64 b300;
    ActorValueInfo* pPowerGenerated;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arAV);
    virtual float GetPermanentActorValue(const ActorValueInfo& arAV);
    virtual float GetBaseActorValue(const ActorValueInfo& arAV);
};

class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
    virtual ~TESForm();

    uint64_t unk08;
    uint32_t unk10;
    uint32_t iFormID;
    uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
};

class TESObjectREFR : public TESForm, public ActorValueOwner
{
public:
};

namespace PowerUtils
{
    bool ItemInterruptsPower(TESObjectREFR& arRef);
}

struct PowerNode
{
    uint32_t uiFormID;
};

struct PowerAccumLambda
{
    TESForm* pSourceForm;
    float* pfTotalPower;
};

// Accumulates base generated power from connected workshop references that do not interrupt power.
// src: PC_PDB_2019 0x140202e30
int lambda_054c0f92_op_call(PowerAccumLambda* apThis, const PowerNode& arNode)
{
    TESObjectREFR* pRef = static_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(arNode.uiFormID));
    if (pRef)
    {
        if (pRef->iFormID != apThis->pSourceForm->iFormID)
        {
            ActorValueInfo* pPowerAV = BSTSingletonImplicit<ActorValue>::QInstance().pPowerGenerated;
            if (!(pRef->GetBaseActorValue(*pPowerAV) > 0.0f))
                return 1;
            if (PowerUtils::ItemInterruptsPower(*pRef))
                return 1;
        }
        ActorValueInfo* pPowerAV = BSTSingletonImplicit<ActorValue>::QInstance().pPowerGenerated;
        *apThis->pfTotalPower += pRef->GetBaseActorValue(*pPowerAV);
    }
    return 1;
}
}   // namespace f4m_140202e30

// @f4 0x140202eb0
// <lambda_e0e0472162cfbe6e8d034c0e6eba28aa>::operator()   workshop.cpp:3193
namespace f4m_140202ec0 {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" float DAT_142c4b1f0;

extern "C" int32_t lambda_e0e04721_op_call(void* self, uint32_t* idPtr)
{
    void* obj = TESForm_GetFormByNumericID(*idPtr);
    if (obj != nullptr) {
        void* mgr = BSTSingletonImplicit_QInstance();
        uint64_t* vtable = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(obj) + 0x58);
        float result = reinterpret_cast<float(*)(void*, void*)>(vtable[1])(
            reinterpret_cast<uint8_t*>(obj) + 0x58,
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mgr) + 0x408));
        if (static_cast<int32_t>(result) != 0) {
            void* mgr2 = BSTSingletonImplicit_QInstance();
            uint64_t* vtable2 = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(obj) + 0x58);
            reinterpret_cast<void(*)(void*, void*, float)>(vtable2[9])(
                reinterpret_cast<uint8_t*>(obj) + 0x58,
                *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mgr2) + 0x410),
                DAT_142c4b1f0);
        }
    }
    return 1;
}
}   // namespace f4m_140202ec0

// @f4 0x140202f20
// <lambda_e0e0472162cfbe6e8d034c0e6eba28aa>::<helper_func_cdecl>   workshop.cpp:3193
namespace f4m_140202f30 {
// src: RTTI (class name)
class ActorValueOwner
{
public:
    virtual void Unknown00();
    virtual float GetValue(void* actorValue);                 // 0x08
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void ModValue(void* actorValue, float value);     // 0x48
};

struct Actor_140202f30
{
    char pad00[0x58];
    ActorValueOwner owner;      // 0x58
};

struct ActorValues_140202f30
{
    char pad00[0x408];
    void* first;                // 0x408
    void* second;               // 0x410
};

extern float DAT_142c4b1f0;

Actor_140202f30* TESForm_GetFormByNumericID(uint32_t handle);
ActorValues_140202f30* BSTSingletonImplicit_QInstance();

int lambda_e0e04721(uint32_t* handle)
{
    Actor_140202f30* actor = TESForm_GetFormByNumericID(*handle);
    if (actor)
    {
        void* first = BSTSingletonImplicit_QInstance()->first;
        if ((int)actor->owner.GetValue(first) != 0)
        {
            void* second = BSTSingletonImplicit_QInstance()->second;
            actor->owner.ModValue(second, DAT_142c4b1f0);
        }
    }
    return true;
}
}   // namespace f4m_140202f30

// @f4 0x140202fb0
// <lambda_8ecb0e8b234fd35dc5ae505953507ccb>::operator()   workshop.cpp:3211
namespace f4m_140202fc0 {
struct SettingKey;

struct SettingCatalog
{
    enum Index
    {
        PrimaryValue = 0x68,
        SecondaryValue = 0x6a
    };

    SettingKey* keys[0x6b];
};

struct SettingReader
{
    virtual ~SettingReader();
    virtual bool HasSetting(const SettingKey* key) const;
    virtual void ClearSetting(const SettingKey* key);
    virtual float ReadSetting(const SettingKey* key) const;
};

struct SettingProvider
{
    std::aligned_storage<0x58, 8>::type providerState;
    SettingReader reader;
};

struct Totals
{
    std::aligned_storage<0x68, 8>::type aggregateState;
    float primaryTotal;
    float secondaryTotal;
};

struct TotalsVisitor
{
    Totals* totals;
    uint32_t lambda_8ecb0e8b_op_call(const uint32_t& providerId);
};

SettingProvider* TESForm_GetFormByNumericID(uint32_t providerId);
bool PowerUtils_ItemInterruptsPower(SettingProvider* provider);
SettingCatalog* BSTSingletonImplicit_QInstance();
bool PowerUtils_ItemCanBePowered(SettingProvider* provider);

uint32_t TotalsVisitor::lambda_8ecb0e8b_op_call(const uint32_t& providerId)
{
    SettingProvider* provider = TESForm_GetFormByNumericID(providerId);
    if (provider && !PowerUtils_ItemInterruptsPower(provider))
    {
        const SettingKey* primary = BSTSingletonImplicit_QInstance()->keys[SettingCatalog::PrimaryValue];
        totals->primaryTotal += provider->reader.ReadSetting(primary);

        if (PowerUtils_ItemCanBePowered(provider))
        {
            const SettingKey* secondary = BSTSingletonImplicit_QInstance()->keys[SettingCatalog::SecondaryValue];
            totals->secondaryTotal += provider->reader.ReadSetting(secondary);
        }
    }
    return 1;
}
}   // namespace f4m_140202fc0
