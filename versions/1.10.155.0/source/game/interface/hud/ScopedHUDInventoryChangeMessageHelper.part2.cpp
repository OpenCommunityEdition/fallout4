#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140ae1370
// ScopedHUDInventoryChangeMessageHelper::HandleRemoveFromStack   scopedhudinventorychangemessagehelper.cpp:86
namespace f4m_140ae1380 {
class TESBoundObject;
class ExtraDataList;

class BGSInventoryItem {
public:
    static const char* GetDisplayFullName(TESBoundObject& arObject, const ExtraDataList& arExtra);
};

class BSFixedStringCS {
public:
    BSFixedStringCS(const char* apString);
    ~BSFixedStringCS();

    const char* pData;
};

struct HUDInventoryChangeMessageEvent {
    TESBoundObject* pObject;
    BSFixedStringCS DisplayName;
    unsigned int uiCount;
    unsigned int uiType;

private:
    static bool MatchesDisplayName(const HUDInventoryChangeMessageEvent& arA, const HUDInventoryChangeMessageEvent& arB);
    friend class ScopedHUDInventoryChangeMessageHelper;
};

template <int N>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return (uiCapacity & 0x80000000) ? static_cast<void*>(Data.cLocal) : Data.pHeap; }

    unsigned int uiCapacity;
    union {
        void* pHeap;
        char cLocal[N];
    } Data;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(const T& arElement);
    T& operator[](unsigned int aIndex) { return static_cast<T*>(this->QBuffer())[aIndex]; }

    template <class Compare>
    int GetIndex(const T& value, Compare equal) {
        int found = -1;
        const unsigned int count = this->size;
        for (unsigned int i = 0; i < count && found == -1; ++i) {
            if (equal((*this)[i], value)) {
                found = i;
            }
        }
        return found;
    }
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {};

class ScopedHUDInventoryChangeMessageHelper {
public:
    void HandleRemoveFromStack(const ExtraDataList& arExtra, unsigned int aNumRemoved);

    TESBoundObject* pBoundObject;
    BSTSmallArray<HUDInventoryChangeMessageEvent, 4> RemoveItemDataA;
};

// src: PC_PDB_2019 0x140ae1380
void ScopedHUDInventoryChangeMessageHelper::HandleRemoveFromStack(const ExtraDataList& arExtra, unsigned int aNumRemoved)
{
    if (aNumRemoved) {
        const char* name = BGSInventoryItem::GetDisplayFullName(*pBoundObject, arExtra);
        HUDInventoryChangeMessageEvent newData = {pBoundObject, name, aNumRemoved, 1};
        int iFound = RemoveItemDataA.GetIndex(newData, HUDInventoryChangeMessageEvent::MatchesDisplayName);
        if (iFound == -1) {
            RemoveItemDataA.Add(newData);
        } else {
            RemoveItemDataA[iFound].uiCount += aNumRemoved;
        }
    }
}
}   // namespace f4m_140ae1380
