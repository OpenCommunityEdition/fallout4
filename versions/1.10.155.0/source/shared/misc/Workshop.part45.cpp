#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "TESForm.h"
#include "BSTArray_inst.h"
#include <string.h>

// @f4 0x1401f8010
// Workshop::ExtraData::LoadGame   workshop.cpp:17349
namespace f4m_1401f8020 {
// The engine heap.  src: f4decomp_symbols.json (MemoryManager members)
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void* GlobalAllocate(size_t auiSize);
};

// The engine heap and its initialization state.
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline void* MemoryManager::GlobalAllocate(size_t auiSize)
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(auiSize, 0, false);
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1401f8020Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator and BSTArrayBase constructors, and BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const Unknown1401f8020Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A save game being read.  src: f4decomp_symbols.json (BGSLoadGameBuffer members)
class BGSLoadGameBuffer {
public:
    virtual void Unk_00();
    virtual uint8_t GetVersion();

    bool LoadFormID(uint32_t& arFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// The save game buffer of one form.  src: PC_PDB_2019 0x1401f8020 (parameter type)
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

// The end marker of an empty scatter table.
extern uint8_t DAT_1436dc3a4;

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    T* Data() { return static_cast<T*>(allocator.data); }

    bool SetAllocSize(uint32_t auiCount)
    {
        Unknown1401f8020Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        return BSTArrayBase_SetAllocSize(&base, functor, allocator.capacity, auiCount, sizeof(T));
    }

    // src: f4decomp_symbols.json (Workshop_DeletedItemInfoPtrArray::AddUninitialized)
    uint32_t AddUninitialized()
    {
        Unknown1401f8020Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        return index;
    }

    uint32_t Add(const T& aValue)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xffffffff) {
            new (Data() + index) T(aValue);
        }
        return index;
    }

    void Clear()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    Allocator allocator;
    BSTArrayBase base;
};


// A hash map: BSTHashMap<unsigned int, BSTSet<PowerUtils::GridConnection>*>.  src: PC_PDB_2019 (layout)
struct Unknown1401f8020HashMap {
    Unknown1401f8020HashMap()
    {
        uiSize = 0;
        uiFree = 0;
        uiGood = 0;
        pSentinel = &DAT_1436dc3a4;
        pEntries = nullptr;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    uint64_t unk20;
    void* pEntries;
};

namespace PowerUtils {

// One element of a power grid's load data.  src: PC_PDB_2019 PowerUtils::GridSaveLoadData
struct GridSaveLoadData;

// A power grid of a workshop.  src: PC_PDB_2019 PowerUtils::PowerGrid (layout)
class PowerGrid {
public:
    static void* operator new(size_t auiSize) throw() { return MemoryManager::GlobalAllocate(auiSize); }

    PowerGrid() : fCapacity(0.0f), fLoad(0.0f) {}

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    Unknown1401f8020HashMap AdjacencyMap;
    BSTArray<GridSaveLoadData, BSTArrayHeapAllocator> LoadGameDataA;
    uint32_t LoadElement;
    BSTArray<uint32_t, BSTArrayHeapAllocator> CurrentlyPoweredA;
    float fCapacity;
    float fLoad;
};

}  // namespace PowerUtils

namespace Workshop {

// An item deleted from a workshop.  src: PC_PDB_2019 Workshop::DeletedItemInfo
struct DeletedItemInfo {
    static void* operator new(size_t auiSize) throw() { return MemoryManager::GlobalAllocate(auiSize); }

    DeletedItemInfo(uint32_t auiFormID, uint32_t auiCount) : uiFormID(auiFormID), uiCount(auiCount) {}

    uint32_t uiFormID;
    uint32_t uiCount;
};

// The workshop data of a workshop reference.  src: PC_PDB_2019 Workshop::ExtraData (layout)
class ExtraData : public BSExtraData {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    PowerUtils::PowerGrid* pCurrentPowerGrid;
    BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator> PowerGridA;
    BSTArray<DeletedItemInfo*, BSTArrayHeapAllocator> DeletedItemA;
    int32_t PowerRating;
    bool OffGridItems;
};

// Reads the power grids and the deleted items from a save game.  src: PC_PDB_2019 0x1401f8020
void ExtraData::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    uint32_t uinumGrids = 0;
    apLoadGameBuffer->LoadDataEndian(&uinumGrids, 4, 4);
    PowerGridA.Clear();
    if (uinumGrids) {
        PowerGridA.SetAllocSize(uinumGrids);
    }
    for (uint32_t i = 0; i < uinumGrids; ++i) {
        PowerUtils::PowerGrid* pgrid = new PowerUtils::PowerGrid;
        pgrid->LoadGame(apLoadGameBuffer);
        PowerGridA.Add(pgrid);
    }
    uint32_t uinumDeletedItems = 0;
    apLoadGameBuffer->LoadDataEndian(&uinumDeletedItems, 4, 4);
    if (uinumDeletedItems) {
        DeletedItemA.SetAllocSize(uinumDeletedItems);
    }
    for (uint32_t i = 0; i < uinumDeletedItems; ++i) {
        uint32_t uiformID = 0;
        uint32_t uicount = 0;
        if (apLoadGameBuffer->GetVersion() >= 66) {
            apLoadGameBuffer->LoadFormID(uiformID);
        } else {
            apLoadGameBuffer->LoadDataEndian(&uiformID, 4, 4);
        }
        apLoadGameBuffer->LoadDataEndian(&uicount, 4, 4);
        DeletedItemInfo* pitem = new DeletedItemInfo(uiformID, uicount);
        uint32_t index = DeletedItemA.AddUninitialized();
        new (DeletedItemA.Data() + index) DeletedItemInfo*(pitem);
    }
}

}  // namespace Workshop
}   // namespace f4m_1401f8020

// @f4 0x1401f82f0
// Workshop::ExtraData::FinishLoadGame   workshop.cpp:17381
namespace f4m_1401f8300 {
// addr: 0x1401f8300
// src: reasoned

void PowerUtils_PowerGrid_InitLoadGameData(void* item);

struct Array_1401f8300
{
    void**   data;     // 0x20
    uint32_t capacity; // 0x28
    uint32_t pad2C;
    uint32_t size;     // 0x30

    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct Object_1401f8300
{
    uint8_t unk00[0x20];
    Array_1401f8300 items; // 0x20

    void Workshop_ExtraData_FinishLoadGame();
};

void Object_1401f8300::Workshop_ExtraData_FinishLoadGame()
{
    for (void* item : items)
    {
        PowerUtils_PowerGrid_InitLoadGameData(item);
    }
}
}   // namespace f4m_1401f8300

// @f4 0x1401f8340
// Workshop::ExtraData::Revert   workshop.cpp:17392
namespace f4m_1401f8350 {
uint64_t ClearArray(uint64_t, uint8_t);
uint64_t ClearArray_2(uint64_t, uint8_t);

extern uint32_t BSUntypedPointerHandle_hNull;
extern uint32_t Workshop_hLastWorkshop;

uint64_t Workshop_ExtraData_Revert(uint64_t arg1)
{
    const uint32_t value1 = BSUntypedPointerHandle_hNull;
    Workshop_hLastWorkshop = value1;
    ClearArray((arg1 + 0x20), 1);
    return ClearArray_2(arg1 + 0x38, 1);
}
}   // namespace f4m_1401f8350

// @f4 0x1401f8380
// Workshop::ExtraData::Load   workshop.cpp:17470
namespace f4m_1401f8390 {
// src: PC_PDB_2019 0x1401f8390
// Shared/misc/Workshop.cpp

enum CHUNK_ID
{
    CHUNK_ID_XWPG = 0x47505758,
    CHUNK_ID_XWPN = 0x4e505758
};

extern "C"
{
    void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);
    void* MemoryManager_Allocate(char* apBuffer, unsigned long long auiSize, unsigned int auiAlignment, bool abUnknown);
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}

template <class T, class Allocator>
class BSTArray
{
public:
    T* GetData() { return static_cast<T*>(allocator.data); }

    T& operator[](unsigned int auiIndex) { return GetData()[auiIndex]; }

    bool SetSize(unsigned int auiCount);

    __forceinline T* Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        unsigned int uiIndex = base.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (uiIndex == 0xFFFFFFFF)
            return nullptr;
        T* pElement = GetData() + uiIndex;
        if (pElement)
            *pElement = arItem;
        return pElement;
    }

    void Release()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    Allocator allocator;   // 0x00
    BSTArrayBase base;     // 0x10
};

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apData, unsigned int auiSize);
};

namespace PowerUtils
{
    struct GridSaveLoadData
    {
        unsigned int uiData0;  // 0x00
        unsigned int uiData1;  // 0x04
        unsigned int uiData2;  // 0x08
    };

    class PowerGrid
    {
    public:
        PowerGrid();

        void* pUnk00;  // 0x00
        void* pUnk08;  // 0x08
        void* pUnk10;  // 0x10
        void* pUnk18;  // 0x18
        void* pUnk20;  // 0x20
        void* pUnk28;  // 0x28
        BSTArray<GridSaveLoadData, BSTArrayHeapAllocator> GridNodes;  // 0x30
        int iNodeIndex;  // 0x48
        int iUnk4C;      // 0x4c
        void* pUnk50;    // 0x50
        void* pUnk58;    // 0x58
        void* pUnk60;    // 0x60
        void* pUnk68;    // 0x68
    };
}

extern "C" PowerUtils::PowerGrid* PowerUtils_PowerGrid_ctor(PowerUtils::PowerGrid* apGrid);

namespace Workshop
{
    class DeletedItemInfo;

    class ExtraData
    {
    public:
        void Load(TESFile* apFile);

        void* pUnk00;  // 0x00
        void* pUnk08;  // 0x08
        void* pUnk10;  // 0x10
        PowerUtils::PowerGrid* pCurrentPowerGrid;                              // 0x18
        BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator> PowerGridA;    // 0x20
        BSTArray<DeletedItemInfo*, BSTArrayHeapAllocator> DeletedItemA;        // 0x38
        int PowerRating;    // 0x50
        bool OffGridItems;  // 0x54
    };
}

void Workshop::ExtraData::Load(TESFile* apFile)
{
    switch (apFile->GetTESChunk())
    {
    case CHUNK_ID_XWPN:
        {
            PowerUtils::PowerGrid* pGrid = pCurrentPowerGrid;
            if (pGrid)
            {
                apFile->GetChunkData(&pGrid->GridNodes[pGrid->iNodeIndex],
                                     sizeof(PowerUtils::GridSaveLoadData));
                ++pGrid->iNodeIndex;
            }
        }
        break;
    case CHUNK_ID_XWPG:
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            PowerUtils::PowerGrid* pGrid = static_cast<PowerUtils::PowerGrid*>(
                MemoryManager_Allocate(DAT_1438cc980, sizeof(PowerUtils::PowerGrid), 0, false));
            if (pGrid)
                pGrid = PowerUtils_PowerGrid_ctor(pGrid);
            pCurrentPowerGrid = pGrid;
            PowerGridA.Add(pCurrentPowerGrid);

            PowerUtils::PowerGrid* pLoadedGrid = pCurrentPowerGrid;
            unsigned int uiCount = 0;
            apFile->GetChunkData(&uiCount, 4);
            pLoadedGrid->GridNodes.Release();
            if (uiCount)
                pLoadedGrid->GridNodes.SetSize(uiCount);
            pLoadedGrid->iNodeIndex = 0;
        }
        break;
    }
}
}   // namespace f4m_1401f8390

// @f4 0x1401f84e0
// Workshop::ExtraData::InitItem   workshop.cpp:17495
namespace f4m_1401f84f0 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A form.  src: RTTI
class TESForm;

namespace PowerUtils {
// The power network of one workshop.  src: modding community (Buffout 4 PDB)
class PowerGrid {
public:
    // PowerUtils::PowerGrid::InitItem  // src: modding community (Buffout 4 PDB)
    void PowerUtils_PowerGrid_InitItem(TESForm* item);
};
}

namespace Workshop {
// The workshop data of a reference.  src: modding community (Buffout 4 PDB)
class ExtraData {
public:
    // Workshop::ExtraData::InitItem  // src: modding community (Buffout 4 PDB)
    void InitItem(TESForm* item);

    uint8_t pad000[0x20];  // src: reasoned (the power grids start at +0x20)
    PointerArray<PowerUtils::PowerGrid> powerGrids;
};

// Gives an item to every power grid.
void ExtraData::InitItem(TESForm* item)
{
    for (PowerUtils::PowerGrid* grid : powerGrids) {
        grid->PowerUtils_PowerGrid_InitItem(item);
    }
}
}
}   // namespace f4m_1401f84f0

// @f4 0x1401f8820
// Workshop::ContextData::ContextData   workshop.cpp:15256
namespace f4m_1401f8830 {
struct SpatialQuery;
struct SpatialSource;
struct Cell;
struct WorldSpace;

struct Point3
{
    float x;
    float y;
    float z;
};

struct SpatialDispatch
{
    const void* inheritedMethods[0x738 / sizeof(void*)];
    void (*getBounds)(SpatialSource*, Point3*, Point3*, bool);
};

struct SpatialSource
{
    const SpatialDispatch* dispatch;
    unsigned char referenceState[0xb0];
    Cell* cell;
    void* extraData;
    uint32_t referenceFlags;
};

extern const float NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8;
extern const float NiPoint3_UNIT_Y, DAT_1438487b4, DAT_1438487b8;
WorldSpace* TESObjectREFR_GetWorldSpace(SpatialSource* source);

struct SpatialQuery
{
    Point3 minimum;
    Point3 maximum;
    uint32_t referenceFlags;
    Cell* cell;
    WorldSpace* world;

    SpatialQuery* Workshop_ContextData_ctor(SpatialSource* source);
};

SpatialQuery* SpatialQuery::Workshop_ContextData_ctor(SpatialSource* source)
{
    minimum.x = NiPoint3_ZERO;
    minimum.y = DAT_145c08da4;
    minimum.z = DAT_145c08da8;
    maximum.x = NiPoint3_UNIT_Y;
    maximum.y = DAT_1438487b4;
    maximum.z = DAT_1438487b8;
    referenceFlags = source->referenceFlags;
    cell = source->cell;
    world = TESObjectREFR_GetWorldSpace(source);
    source->dispatch->getBounds(source, &minimum, &maximum, false);
    return this;
}
}   // namespace f4m_1401f8830

// @f4 0x1401f8930
// Workshop::WorkshopMenuNode::Clear   workshop.cpp:7034
namespace f4m_1401f8940 {
uint64_t ClearArray_3(uint64_t, uint8_t);

uint64_t Workshop_WorkshopMenuNode_Clear(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x44) = 0;
    *reinterpret_cast<uint8_t*>(arg1 + 0x48) = static_cast<uint8_t>(0);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0x20);
    if (value6 <= 0) {
        return static_cast<uint64_t>(0);
    }
    return ClearArray_3((arg1 + 16), 1);
}
}   // namespace f4m_1401f8940

// @f4 0x1401f8960
// Workshop::WorkshopMenuNode::AddFormList   workshop.cpp:7055
namespace f4m_1401f8970 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A form.  src: RTTI
class TESForm;

// A list of forms.  src: RTTI
class BGSListForm {
public:
    uint8_t pad000[0x20];  // src: reasoned (the forms start at +0x20)
    PointerArray<TESForm> forms;
};

namespace Workshop {
// A node of the workshop build menu.  src: modding community (Buffout 4 PDB)
class WorkshopMenuNode {
public:
    // The step run on each form of the list (a lambda of the game, called as its own function).  src: reasoned
    struct AddForm {
        // _lambda_73129c84541bfde391f8dbef643cbd40_::operator()  // src: modding community (Buffout 4 PDB)
        int32_t lambda_73129c84_op_call(TESForm* form);

        WorkshopMenuNode* node;
        uint16_t& depth;
    };

    // Workshop::WorkshopMenuNode::AddFormList  // src: modding community (Buffout 4 PDB)
    void AddFormList(BGSListForm& list, uint16_t depth);
};

// Adds every form of the list under this node.
void WorkshopMenuNode::AddFormList(BGSListForm& list, uint16_t depth)
{
    AddForm add = { this, depth };
    for (TESForm* form : list.forms) {
        if (!add.lambda_73129c84_op_call(form)) {
            break;
        }
    }
}
}
}   // namespace f4m_1401f8970

// @f4 0x1401f89d0
// Workshop::WorkshopMenuNode::RenumberWorkshopNodes   workshop.cpp:7282
namespace f4m_1401f89e0 {
struct Node_1401f89e0
{
    char pad00[0x10];
    Node_1401f89e0** children;      // 0x10
    char pad18[0x8];
    uint32_t childCount;            // 0x20
    char pad24[0x44 - 0x24];
    uint16_t depth;                 // 0x44
    uint16_t index;                 // 0x46

    void Workshop_WorkshopMenuNode_RenumberWorkshopNodes(uint16_t value);
};

void Node_1401f89e0::Workshop_WorkshopMenuNode_RenumberWorkshopNodes(uint16_t value)
{
    for (uint16_t i = 0; i < childCount; ++i)
    {
        children[i]->Workshop_WorkshopMenuNode_RenumberWorkshopNodes(value + 1);
        children[i]->depth = value;
        children[i]->index = i;
    }
}
}   // namespace f4m_1401f89e0

// @f4 0x1401f8a60
// Workshop::WorkshopMenuNode::CheckForValidChildren   workshop.cpp:7298
namespace f4m_1401f8a70 {
// The form's type as the engine's enum.
inline ENUM_FORM_ID GetFormTypeOf(const TESForm* apForm) { return static_cast<ENUM_FORM_ID>(apForm->cFormType); }

class BGSKeyword : public TESForm
{
};

class BGSConstructibleObject : public TESForm
{
};

// A form list: only its forms (PC_PDB_2019 layout: ArrayOfForms at 0x20, its size at 0x30).
class BGSListForm : public TESForm
{
public:
    TESForm* const* begin() const { return uiCount == 0 ? 0 : ppForms; }
    TESForm* const* end() const { return uiCount == 0 ? 0 : ppForms + uiCount; }

    TESForm** ppForms;              // 0x20
    unsigned int uiCapacity;        // 0x28
    unsigned int uiPad2C;
    unsigned int uiCount;           // 0x30
};

// The constructible object (recipe) form type; ENUM_FORM_ID's enumerators are not shared yet.
const ENUM_FORM_ID ENUM_FORM_ID_COBJ = static_cast<ENUM_FORM_ID>(0x8F);

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// The default objects: only the one compared here (at 0xC10).
class BGSDefaultObjectManager : public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    char cPad000[0xC10];
    TESForm* pWorkshopDefaultKeyword;   // 0xC10
};

namespace Workshop
{
bool WorkshopCanShowRecipe(BGSConstructibleObject* apRecipe, BGSKeyword* apFilter);
}

// The functor CheckForValidChildren hands to ForEachFormOfType (a lambda in the game; the shared map names its type
// WorkshopRecipeFilterFunctor): whether any recipe the keyword filters for can be shown.
struct WorkshopRecipeFilterFunctor
{
    void operator()(TESForm* apForm) const
    {
        if (apForm && *ppKeyword && !((*ppKeyword)->iFormFlags >> 5 & 1))
        {
            TESForm* pKeyword = *ppKeyword;
            if (BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pWorkshopDefaultKeyword == pKeyword)
                pKeyword = 0;
            if (Workshop::WorkshopCanShowRecipe(static_cast<BGSConstructibleObject*>(apForm), static_cast<BGSKeyword*>(pKeyword)))
                *pbFound = true;
        }
    }

    TESForm** ppKeyword;
    bool* pbFound;
};

// The form tables (PC_PDB_2019 layout: one BSTArray<TESForm*> of 0x18 bytes per form type from 0x68).
class TESDataHandler
{
public:
    struct FormArray
    {
        TESForm** ppForms;
        unsigned int uiCapacity;
        unsigned int uiPad0C;
        unsigned int uiCount;
        unsigned int uiPad14;
    };

    // Hands every form of a type to the functor. The game compiles this template member out of line in the file and
    // the caller's code depends on its body being visible; this body follows the game's function but is not checked
    // byte for byte here.
    template <class T>
    void ForEachFormOfType(ENUM_FORM_ID aeType, const T& arFunctor)
    {
        FormArray& rArray = kFormArrays[aeType];
        TESForm** ppEnd = rArray.uiCount ? rArray.ppForms + rArray.uiCount : 0;
        for (TESForm** ppForm = rArray.uiCount ? rArray.ppForms : 0; ppForm != ppEnd; ++ppForm)
            arFunctor(*ppForm);
    }

    char cPad00[0x68];
    FormArray kFormArrays[0x9F];    // 0x68
};

extern TESDataHandler* DAT_1458cf080;

namespace Workshop
{
// One node of the workshop menu: only the filter keyword is read here.  src: PC_PDB_2019 (layout)
class WorkshopMenuNode
{
public:
    bool CheckForValidChildren(BGSListForm* apList);

    BGSKeyword* pFilterKeyword;     // 0x00
};
}

// src: PC_PDB_2019 0x1401f8a70
// Whether a form list holds anything the menu can show: a keyword (other than the node's own filter) with a
// showable recipe, or a nested list that does.
bool Workshop::WorkshopMenuNode::CheckForValidChildren(BGSListForm* apList)
{
    Workshop::WorkshopMenuNode* pThis = this;
    bool bValid = false;
    for (TESForm* const* ppIter = apList->begin(), *const* ppEnd = apList->end(); ppIter != ppEnd; ++ppIter)
    {
        TESForm* pForm = *ppIter;
        if (!pForm)
            continue;
        switch (GetFormTypeOf(pForm))
        {
        case 4:
            if (pForm == pThis->pFilterKeyword)
                continue;
            {
                WorkshopRecipeFilterFunctor kFilter = { &pForm, &bValid };
                DAT_1458cf080->ForEachFormOfType(ENUM_FORM_ID_COBJ, kFilter);
            }
            break;
        case 0x5E:
            bValid |= pThis->CheckForValidChildren(static_cast<BGSListForm*>(pForm));
            break;
        default:
            continue;
        }
        if (bValid)
            break;
    }
    return bValid;
}
}   // namespace f4m_1401f8a70

// @f4 0x1401f8b40
// Workshop::WorkshopMenuNode::FindAndSetSelectedNode   workshop.cpp:7351
namespace f4m_1401f8b50 {
struct SizedForm
{
    uint8_t unk00[0x14];
    int32_t size;
};

struct SearchNode
{
    SizedForm* parent;
    uint8_t unk08[8];
    SearchNode** children;
    uint8_t unk18[8];
    uint32_t childCount;
    uint8_t unk24[0x14];
    SizedForm* owner;
    uint8_t unk40[4];
    uint16_t slot;
    uint16_t unk46;
    bool visited;

    bool Workshop_WorkshopMenuNode_FindAndSetSelectedNode(uint16_t depth, int32_t expected, uint16_t* result);
    SearchNode* GetChild(uint16_t index) const { return children[index]; }
    bool Record(uint16_t* result)
    {
        if (*result == 0)
        {
            *result = slot;
        }
        visited = true;
        return true;
    }
};

void BSCRC32_GenerateCRC(int32_t* value, int32_t arg, int32_t flags);

// Looks for the expected value in this node's subtree and records the slot of the match.
bool SearchNode::Workshop_WorkshopMenuNode_FindAndSetSelectedNode(uint16_t depth, int32_t expected, uint16_t* result)
{
    bool found = false;
    uint16_t index = 0;
    while (!found && index < childCount)
    {
        SearchNode** list = children;
        found = list[index]->Workshop_WorkshopMenuNode_FindAndSetSelectedNode(depth + 1, expected, result);
        index = index + 1;
    }
    if (!found)
    {
        int32_t value = 0;
        int32_t ownerSize = owner ? owner->size : 0;
        int32_t parentSize = parent ? parent->size : 0;
        BSCRC32_GenerateCRC(&value, slot + parentSize + ownerSize, 0);
        if (value != expected)
        {
            return false;
        }
    }
    return Record(result);
}
}   // namespace f4m_1401f8b50

// @f4 0x1401f8c10
// Workshop::WorkshopMenuNode::FindLocation   workshop.cpp:7388
namespace f4m_1401f8c20 {
// A node of a tree whose children are kept in a BSTArray of node pointers.
struct TreeNode {
    void* unk00;
    void* unk08;
    BSTArrayHeapAllocator children;
    BSTArrayBase childCount;
    uint32_t unk24;
    void* unk28;
    void* unk30;
    void* unk38;
    uint32_t id;
    uint16_t valueA;
    uint16_t valueB;

    TreeNode** GetChildren() const { return static_cast<TreeNode**>(children.data); }
    bool Workshop_WorkshopMenuNode_FindLocation(uint32_t searchId, uint16_t* outA, uint16_t* outB);
};

// Searches this node and its subtree, depth first, for the node with the given id; when found, copies that node's
// two values out and returns true.
bool TreeNode::Workshop_WorkshopMenuNode_FindLocation(uint32_t searchId, uint16_t* outA, uint16_t* outB)
{
    bool found = false;
    if (id == searchId) {
        *outA = valueA;
        *outB = valueB;
        found = true;
    } else {
        for (uint16_t i = 0; !found && i < childCount.size; ++i) {
            found = GetChildren()[i]->Workshop_WorkshopMenuNode_FindLocation(searchId, outA, outB);
        }
    }
    return found;
}
}   // namespace f4m_1401f8c20

// @f4 0x1401f8db0
// Workshop::GetPathTextToWorkshopMenuNode   workshop.cpp:15006
namespace f4m_1401f8dc0 {
// candidate for Workshop::GetPathTextToWorkshopMenuNode (0x1401f8dc0)

enum { MAX_PATH_LENGTH = 260 };

extern "C" __declspec(dllimport) errno_t __cdecl strncpy_s(char* apDest, size_t auiDestSize, const char* apSrc, size_t auiCount);
extern "C" __declspec(dllimport) errno_t __cdecl strcat_s(char* apDest, size_t auiDestSize, const char* apSrc);

class TESForm;
class BGSKeyword;
class BGSConstructibleObject;

class TESFullName {
public:
    static const char* GetFullName(const TESForm* apForm);
};

namespace Workshop {
class WorkshopMenuNode;
}

// cursor over a BSTArray; begin() and end() hand out these objects
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}

    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arRhs) const { return pEntry != arRhs.pEntry; }

    T* pEntry;
};

// an empty array keeps a null cursor
template <>
class BSTArray<Workshop::WorkshopMenuNode*, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<Workshop::WorkshopMenuNode*> iterator;

    iterator begin()
    {
        Workshop::WorkshopMenuNode** first;
        if (!size)
            first = 0;
        else
            first = static_cast<Workshop::WorkshopMenuNode**>(this->data);
        return iterator(first);
    }

    iterator end()
    {
        Workshop::WorkshopMenuNode** last;
        if (!size)
            last = 0;
        else
            last = static_cast<Workshop::WorkshopMenuNode**>(this->data) + size;
        return iterator(last);
    }

    Workshop::WorkshopMenuNode*& operator[](uint32_t auiIndex) { return static_cast<Workshop::WorkshopMenuNode**>(this->data)[auiIndex]; }
};

namespace Workshop {

class WorkshopMenuNode {
public:
    bool GetSelectedChild(WorkshopMenuNode*& arpChild)
    {
        for (WorkshopMenuNode* pChild : ChildA) {
            arpChild = pChild;
            if (arpChild->bSelected)
                return true;
        }
        ChildA[0]->bSelected = true;
        arpChild = ChildA[0];
        return false;
    }

    BGSKeyword* pFilterKeyword;
    WorkshopMenuNode* pParent;
    BSTArray<WorkshopMenuNode*, BSTArrayHeapAllocator> ChildA;
    BGSConstructibleObject* pRecipe;
    BGSConstructibleObject* pSourceFormListRecipe;
    TESForm* pForm;
    unsigned int uiUniqueID;
    unsigned short uiRow;
    unsigned short uiColumn;
    bool bSelected;
};

bool GetPathTextToWorkshopMenuNode(char* pPath, char const* pDelimiter);
}

// The workshop menu's root node and its current depth
extern Workshop::WorkshopMenuNode Workshop_RootNode;
extern unsigned short Workshop_uiCurrentRow;
extern const char DAT_142c65dd4[];

__forceinline void AppendNodeName(char* apPath, const char* apDelimiter, const Workshop::WorkshopMenuNode* apNode)
{
    if (strlen(apPath) > 0)
        strcat_s(apPath, MAX_PATH_LENGTH, apDelimiter);
    strcat_s(apPath, MAX_PATH_LENGTH, TESFullName::GetFullName((const TESForm*)apNode->pFilterKeyword));
}

// src: PC_PDB_2019 0x1401f8dc0
bool Workshop::GetPathTextToWorkshopMenuNode(char* pPath, char const* pDelimiter)
{
    strncpy_s(pPath, MAX_PATH_LENGTH + 1, DAT_142c65dd4, MAX_PATH_LENGTH);

    WorkshopMenuNode* pNode;
    Workshop_RootNode.GetSelectedChild(pNode);

    unsigned int uiDepth = 0;
    while (uiDepth < Workshop_uiCurrentRow && pNode && pNode->ChildA.size > 0) {
        if (pNode->pFilterKeyword && pPath && pDelimiter)
            AppendNodeName(pPath, pDelimiter, pNode);
        if (pNode->GetSelectedChild(pNode))
            ++uiDepth;
    }

    if (pNode && pNode->ChildA.size > 0 && pNode->pFilterKeyword && pPath && pDelimiter)
        AppendNodeName(pPath, pDelimiter, pNode);

    if (uiDepth == Workshop_uiCurrentRow)
        return true;
    return false;
}
}   // namespace f4m_1401f8dc0

// @f4 0x1401f8fa0
// Workshop::GetSelectedNodeInRowHasChildren   workshop.cpp:15082
namespace f4m_1401f8fb0 {
struct Local10;
struct Result0;

struct Local10
{
	unsigned int u0;
	char pad04[0x4];
};

struct Result0
{
	char pad00[0x20];
	unsigned int u20;
};

Result0* Workshop_GetSelectedWorkshopMenuNode(unsigned __int64, void*);

unsigned char Workshop_GetSelectedNodeInRowHasChildren(unsigned __int64 auiArg0)
{
	Local10 kLocal10;
	kLocal10.u0 = 0;
	Result0* r0 = Workshop_GetSelectedWorkshopMenuNode(auiArg0, &kLocal10);
	if (r0)
	{
	if (r0->u20 > 0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1401f8fb0
