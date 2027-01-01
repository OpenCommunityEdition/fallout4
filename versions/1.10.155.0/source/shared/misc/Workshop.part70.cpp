#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"

// @f4 0x1401f77c0
// Workshop::ExtraData::AreDirectlyConnected   workshop.cpp:17100
namespace f4m_1401f77d0 {
struct EntryGroup;
struct GroupDirectory;
struct GroupKey;

EntryGroup* Workshop_ExtraData_GetPowerGrid(GroupDirectory* directory, const GroupKey* key);
bool PowerUtils_PowerGrid_AreDirectlyConnected(EntryGroup* group, const GroupKey* first, const GroupKey* second);

bool Workshop_ExtraData_AreDirectlyConnected(GroupDirectory* directory, const GroupKey* first, const GroupKey* second)
{
    EntryGroup* firstGroup = Workshop_ExtraData_GetPowerGrid(directory, first);
    EntryGroup* secondGroup = Workshop_ExtraData_GetPowerGrid(directory, second);
    bool result;
    if (firstGroup && firstGroup == secondGroup)
        result = PowerUtils_PowerGrid_AreDirectlyConnected(firstGroup, first, second);
    else
        result = false;
    return result;
}
}   // namespace f4m_1401f77d0

// @f4 0x1401f7a80
// Workshop::ExtraData::UpdateWirelessConnection   workshop.cpp:17191
namespace f4m_1401f7a90 {
// Workshop::ExtraData::UpdateWirelessConnection  // src: PDB 1.10.155

struct PowerGrid;  // PowerUtils::PowerGrid  // src: PDB 1.10.155
struct ExtraDataList;
struct BGSKeyword;

extern unsigned char Workshop_hCurrentWorkshop[];  // Workshop::hCurrentWorkshop  // src: PDB 1.10.155
extern void* DAT_1458dff40;             // Workshop::WorkshopItemKeyword.pForm  // src: PDB 1.10.155

struct BSHandleRefObject  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual void DeleteThis();  // src: PDB 1.10.155
    unsigned int m_uiRefCount;  // src: PDB 1.10.155

    void DecRefHandle()  // src: F4SE
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct ExtraDataListSmartPointer  // BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
{
    ExtraDataList* pPtr;
};

struct TESObjectREFR  // src: PDB 1.10.155
{
    unsigned char pad0[0x20];
    BSHandleRefObject BSHandleRefObject;  // src: PDB 1.10.155
    unsigned char pad1[0xD0];
    ExtraDataListSmartPointer spExtraList;  // src: PDB 1.10.155
};

// BSTArrayIterator<PowerUtils::PowerGrid *>  // src: PDB 1.10.155
struct PowerGridIterator
{
    PowerGrid* const* pCurrent;
};

struct PowerGridArray : BSTArrayHeapAllocator, BSTArrayBase  // BSTArray<PowerUtils::PowerGrid *,BSTArrayHeapAllocator>  // src: PDB 1.10.155
{
    PowerGridIterator begin() const
    {
        PowerGridIterator it;
        it.pCurrent = size == 0 ? nullptr : reinterpret_cast<PowerGrid* const*>(data);
        return it;
    }

    PowerGrid* const* end() const
    {
        return size == 0 ? nullptr : reinterpret_cast<PowerGrid* const*>(data) + size;
    }
};

struct WorkshopExtraData  // Workshop::ExtraData  // src: PDB 1.10.155
{
    unsigned char pad0[0x18];
    PowerGrid* pCurrentPowerGrid;  // src: PDB 1.10.155
    PowerGridArray PowerGridA;     // src: PDB 1.10.155
};

struct UpdateWirelessConnectionFunc  // UpdateWirelessConnection::<lambda>  // src: PDB 1.10.155
{
    WorkshopExtraData* __this;
    TESObjectREFR* arRefr;
    TESObjectREFR** ppowerRadiator;
};

struct WorkshopSmartPointerBase
{
    WorkshopSmartPointerBase() {}
    WorkshopSmartPointerBase(const WorkshopSmartPointerBase&) {}
};

struct WorkshopSmartPointer : WorkshopSmartPointerBase  // BSPointerHandleSmartPointer<TESObjectREFR,...>  // src: PDB 1.10.155
{
    TESObjectREFR* m_pObject;
};

bool PowerUtils_ItemIsPowerReceiver(TESObjectREFR* arRefr);  // PowerUtils::ItemIsPowerReceiver  // src: PDB 1.10.155
bool Workshop_IsPowered(TESObjectREFR* arRefr);  // Workshop::IsPowered  // src: PDB 1.10.155
TESObjectREFR* PowerUtils_PowerGrid_FindRadiatorToPowerItem(PowerGrid* apGrid, TESObjectREFR* arRefr);  // PowerUtils::PowerGrid::FindRadiatorToPowerItem  // src: PDB 1.10.155
void BSPointerHandleManagerInterface_GetSmartPointer(void* apHandle, WorkshopSmartPointer* spOut);  // BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer  // src: PDB 1.10.155
void ExtraDataList_ForEachLinkedRefChild(ExtraDataList* pExtraData, UpdateWirelessConnectionFunc* apFunc, void* apKeyword);  // ExtraDataList::ForEachLinkedRefChild  // src: PDB 1.10.155
void PowerUtils_ConnectToRadiator(TESObjectREFR* apRadiator, TESObjectREFR* arRefr, WorkshopExtraData* apExtra);  // PowerUtils::ConnectToRadiator  // src: PDB 1.10.155

// Finds the power radiator feeding arRefr through this workshop's power grids,
// then through the workshop's linked children when the grids have none.
bool Workshop_ExtraData_UpdateWirelessConnection(WorkshopExtraData* extraData, TESObjectREFR* arRefr)
{
    if (!PowerUtils_ItemIsPowerReceiver(arRefr) || Workshop_IsPowered(arRefr))
        return false;

    TESObjectREFR* ppowerRadiator = nullptr;
    WorkshopSmartPointer spworkshop;
    PowerGridIterator it[1];
    it[0] = extraData->PowerGridA.begin();
    PowerGrid* const* itEnd = extraData->PowerGridA.end();

    for (; it[0].pCurrent != itEnd; ++it[0].pCurrent)
    {
        if (*it[0].pCurrent != nullptr)
        {
            ppowerRadiator = PowerUtils_PowerGrid_FindRadiatorToPowerItem(*it[0].pCurrent, arRefr);
            if (ppowerRadiator != nullptr)
                goto connectToRadiator;
        }
    }

    spworkshop.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(Workshop_hCurrentWorkshop, &spworkshop);

    TESObjectREFR* m_pObject;
    m_pObject = spworkshop.m_pObject;
    if (m_pObject != nullptr)
    {
        UpdateWirelessConnectionFunc func;
        func.ppowerRadiator = &ppowerRadiator;
        func.__this = extraData;
        func.arRefr = arRefr;
        ExtraDataList_ForEachLinkedRefChild(m_pObject->spExtraList.pPtr, &func, DAT_1458dff40);
        m_pObject->BSHandleRefObject.DecRefHandle();
    }

    if (ppowerRadiator != nullptr)
    {
connectToRadiator:
        PowerUtils_ConnectToRadiator(ppowerRadiator, arRefr, extraData);
        return true;
    }
    return false;
}
}   // namespace f4m_1401f7a90

// @f4 0x1401f7d60
// Workshop::ExtraData::FindDeletedItem   workshop.cpp:17272
namespace f4m_1401f7d70 {
struct Entry {
    uint32_t id;
};

struct EntryArray {
    Entry** data;
    uint64_t capacity;
    uint32_t size;
};

struct Owner {
    void* base;
    uint8_t pad[0x38 - 0x8];
    EntryArray entries;
};

uint32_t Workshop_ExtraData_FindDeletedItem(Owner* self, uint32_t id)
{
    uint32_t index = 0;
    EntryArray* arr = &self->entries;
    Entry** it = arr->size == 0 ? 0 : arr->data;
    Entry** last = arr->size == 0 ? 0 : arr->data + arr->size;
    for (; it != last; ++it, ++index) {
        if ((*it)->id == id) {
            return index;
        }
    }
    return (uint32_t)-1;
}
}   // namespace f4m_1401f7d70

// @f4 0x1401f7db0
// Workshop::ExtraData::FindDeletedItem   workshop.cpp:17293
namespace f4m_1401f7dc0 {
// A read-only position in a BSTArray (the array's const_iterator).
template <class T>
class BSTArrayConstIterator
{
public:
    explicit BSTArrayConstIterator(const T* apItem) : pItem(apItem) {}
    bool operator!=(const BSTArrayConstIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayConstIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    const T& operator*() const { return *pItem; }

private:
    const T* pItem;
};

// BSTArray::begin() and end().
template <class T, class Allocator>
inline BSTArrayConstIterator<T> ArrayBegin(const BSTArray<T, Allocator>& arArray)
{
    return BSTArrayConstIterator<T>(arArray.size == 0 ? 0 : static_cast<const T*>(arArray.data));
}

template <class T, class Allocator>
inline BSTArrayConstIterator<T> ArrayEnd(const BSTArray<T, Allocator>& arArray)
{
    return BSTArrayConstIterator<T>(arArray.size == 0 ? 0 : static_cast<const T*>(arArray.data) + arArray.size);
}

void* ResolveExtraOrBaseReferenceData(const void* apReference);

namespace PowerUtils
{
    class PowerGrid;
}

namespace Workshop
{
    // src: modding community (Workshop::DeletedItemInfo: a form ID and a count)
    struct DeletedItemInfo
    {
        unsigned int uiFormID;   // 0x00
        unsigned int uiCount;    // 0x04
    };

    // src: PC_PDB_2019 (Workshop::ExtraData: the power grids at 0x20, the deleted items at 0x38)
    class ExtraData
    {
    public:
        unsigned int FindDeletedItem(const TESObjectREFR& arRefr) const;

        char cData00[0x20];
        BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator> PowerGrids;          // 0x20
        BSTArray<DeletedItemInfo*, BSTArrayHeapAllocator> DeletedItems;              // 0x38
    };
}

// The base object of a reference (an actor's comes through its extra data).
inline const TESForm* GetBaseObject(const TESObjectREFR& arRef)
{
    const TESObjectREFR* pActor = arRef.cFormType == 0x41 ? &arRef : 0;   // an actor
    if (pActor)
        return static_cast<const TESForm*>(ResolveExtraOrBaseReferenceData(&arRef));
    return reinterpret_cast<const TESForm*>(arRef.data.pObjectReference);
}

// The index of the deleted item recorded for the reference's base object, or -1.
// src: PC_PDB_2019 0x1401f7dc0
unsigned int Workshop::ExtraData::FindDeletedItem(const TESObjectREFR& arRefr) const
{
    const unsigned int uiFormID = GetBaseObject(arRefr)->iFormID;
    unsigned int uiIndex = 0;
    for (BSTArrayConstIterator<DeletedItemInfo*> it = ArrayBegin(DeletedItems), itEnd = ArrayEnd(DeletedItems); it != itEnd; ++it, ++uiIndex)
    {
        if ((*it)->uiFormID == uiFormID)
            return uiIndex;
    }
    return (unsigned int)-1;
}
}   // namespace f4m_1401f7dc0

// @f4 0x1401f7e40
// Workshop::ExtraData::UseDeletedItem   workshop.cpp:17301
namespace f4m_1401f7e50 {
// A slot in the reference table: the key it stands for and how many references are still held.
struct RefEntry {
    uint32_t key;
    uint32_t refCount;
};

// Owner of the reference table. The pointers live at +0x38; the companion BSTArrayBase,
// whose size is decremented when a slot is removed, starts at +0x48.
struct RefTable {
    uint8_t reserved[0x38];
    RefEntry** entries;
    uint64_t reserved2;
    BSTArrayBase base;
};

// Returns the slot holding key, or -1 when the key is not in the table.
uint32_t Workshop_ExtraData_FindDeletedItem_2(RefTable* table, void* key);

// Releases one reference to key. The slot is dropped from the table when its count reaches zero,
// by overwriting it with the last slot and shrinking the array.
// src: reasoned name (table layout and refcount/size updates at the two call sites).
bool ReleaseReference(RefTable* table, void* key)
{
    bool released = false;
    uint32_t index = Workshop_ExtraData_FindDeletedItem_2(table, key);
    if (index != 0xFFFFFFFFu) {
        RefEntry* entry = table->entries[index];
        if (entry->refCount != 0) {
            --entry->refCount;
            released = true;
        }
        if (entry->refCount == 0) {
            uint32_t count = table->base.size;
            uint32_t moveCount = 1;
            uint32_t tail = count - index - 1;
            if (tail < moveCount)
                moveCount = tail;
            table->base.MoveItems(table->entries, index, count - moveCount, moveCount, sizeof(void*));
            --table->base.size;
        }
    }
    return released;
}
}   // namespace f4m_1401f7e50

// @f4 0x1401f7ee0
// Workshop::ExtraData::SaveGame   workshop.cpp:17329
namespace f4m_1401f7ef0 {
// Workshop::ExtraData::SaveGame: saves the power grid count and every grid, then the deleted item
// count and every deleted item's form id and count, into the save buffer.

// src: PDB 1.10.155 (class, struct, member, method and layout names of the stand-in types; untouched ranges are gaps named by their offset)


class TESForm;
class TESObjectREFR;
class Actor;

class BGSSaveFormBuffer;

// src: PDB 1.10.155 (class and members)
class BSExtraData
{
public:
    virtual ~BSExtraData();
    virtual bool CompareImpl(const BSExtraData& arOther) const;
    virtual bool CompareForUI(const BSExtraData* apOther) const;

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    virtual TESForm* GetForm();
    virtual TESObjectREFR* GetReference();
    virtual Actor* GetActor();

    void ExpandBuffer(unsigned int auiMinSize);
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize, unsigned int aiUnusuedMetaDataArg);
    void SaveFormID(unsigned int aiFormID, unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
        {
            unsigned int uiValue = *apData;
            unsigned int uiNewPosition = iBufferPosition + auiSize;
            if (uiNewPosition > iBufferSize)
                ExpandBuffer(uiNewPosition);
            *reinterpret_cast<unsigned int*>(Buffer.pBuffer + iBufferPosition) = uiValue;
            iBufferPosition = uiNewPosition;
        }
        else
        {
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
        }
    }

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

struct BGSSaveLoadFormHeader
{
    uint8_t unknown000[0x9];
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    BGSSaveLoadFormHeader Header;
    uint8_t unknown021[0x7];
    TESForm* pForm;
};

template <class T>
class BSTArrayConstIterator
{
    // the PDB's protected pointer constructor, which BSTArray::begin and end build, implies this friend
    template <class, class> friend class BSTArray;

public:
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

protected:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    const T* pCurrent;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    // the PDB's protected pointer constructor, which BSTArray::begin and end build, implies this friend
    template <class, class> friend class BSTArray;

protected:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}

public:
    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    bool QEmpty() const { return size == 0; }
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(data) + size); }
};

namespace PowerUtils
{
class PowerGrid
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t unknown000[0x70];
};
}

namespace Workshop
{
struct DeletedItemInfo
{
    unsigned int uiFormID;
    unsigned int uiCount;
};

class ExtraData : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    PowerUtils::PowerGrid* pCurrentPowerGrid;
    BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator> PowerGridA;
    BSTArray<DeletedItemInfo*, BSTArrayHeapAllocator> DeletedItemA;
    int PowerRating;
    bool OffGridItems;
};

// src: PC_PDB_2019 0x1401f7ef0
void ExtraData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    unsigned int uinumGrids = PowerGridA.size;
    apSaveGameBuffer->SaveData(&uinumGrids, 4, 0);
    for (PowerUtils::PowerGrid* pGrid : PowerGridA)
        pGrid->SaveGame(apSaveGameBuffer);
    unsigned int uinumDeletedItems = DeletedItemA.size;
    apSaveGameBuffer->SaveData(&uinumDeletedItems, 4, 0);
    for (DeletedItemInfo* pItem : DeletedItemA)
    {
        apSaveGameBuffer->SaveFormID(pItem->uiFormID, 0);
        apSaveGameBuffer->SaveData(&pItem->uiCount, 4, 0);
    }
}
}
}   // namespace f4m_1401f7ef0
