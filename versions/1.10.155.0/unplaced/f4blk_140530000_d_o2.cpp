#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSFixedString.h"


// 1.10.163: 0x14053da70
namespace f4m_14053da70 {
extern "C" void FUN_14053c7b0(void* target, uint32_t* item);

struct ValueArray
{
    uint32_t* values;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct Object
{
    uint8_t unknown000[0xa0];
    ValueArray* arrays[1];
};

uint32_t FUN_14053da70(Object* object, void* const& target, int32_t index)
{
    ValueArray* data = object->arrays[index];
    uint32_t* current = data->count == 0 ? 0 : data->values;
    uint32_t* end = data->count == 0 ? 0 : data->values + data->count;
    for (; current != end; ++current)
        FUN_14053c7b0(target, current);
    return 1;
}
}   // namespace f4m_14053da70

// 1.10.163: 0x14053dae0
namespace f4m_14053dae0 {
extern "C" void FUN_14053c7b0(void* target, uint32_t* item);

struct ValueArray
{
    uint32_t* values;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct Object
{
    uint8_t unknown000[0xa0];
    ValueArray* arrays[1];
};

uint32_t FUN_14053dae0(Object* object, void* const& target, int32_t index)
{
    ValueArray* data = object->arrays[index];
    uint32_t* current = data->count == 0 ? 0 : data->values;
    uint32_t* end = data->count == 0 ? 0 : data->values + data->count;
    for (; current != end; ++current)
        FUN_14053c7b0(target, current);
    return 1;
}
}   // namespace f4m_14053dae0

// 1.10.163: 0x14053dca0
namespace f4m_14053dca0 {
struct TESQuestStage;
struct TESQuest;

// TESQuestStage::SetDone  // src: PDB 1.10.155
void FUN_1405f90b0(TESQuestStage* stage, TESQuest* quest, bool done);

// BSTArray<TESQuestStage*, BSTArrayHeapAllocator>  // src: PDB 1.10.155
template <class T, class Allocator>
class QuestStageArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data;
        }
        return p;
    }

    T* end() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data + size;
        }
        return p;
    }
};

// CompleteAllQuestStagesFunctor's lambda: captures the quest being finished.  // src: PDB 1.10.155
struct QuestStageFunctor {
    TESQuest* pquest;
};

// BSTArray<TESQuestStage*, BSTArrayHeapAllocator>::ForEach<CompleteAllQuestStages lambda>  // src: PDB 1.10.155
__int64 FUN_14053dca0(QuestStageArray<TESQuestStage*, BSTArrayHeapAllocator>* array, QuestStageFunctor* functor)
{
    TESQuestStage** it = array->begin();
    TESQuestStage** itEnd = array->end();
    for (; it != itEnd; ++it)
        FUN_1405f90b0(*it, functor->pquest, true);
    return 1;
}
}   // namespace f4m_14053dca0

// 1.10.163: 0x14053dd00
namespace f4m_14053dd00 {
// BSTArray<BSFixedString, BSTArrayHeapAllocator>  // src: PDB 1.10.155
template <class T, class Allocator>
class FixedStringArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data;
        }
        return p;
    }
    T* end() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data + size;
        }
        return p;
    }
};

// <lambda>::operator()  // src: PDB 1.10.155
int FUN_14053a500(void* functor, BSFixedString* element);

// BSTArray<BSFixedString,BSTArrayHeapAllocator>::ForEach<lambda>  // src: PDB 1.10.155
int FUN_14053dd00(FixedStringArray<BSFixedString, BSTArrayHeapAllocator>* array, void* functor)
{
    int result = 1;
    for (BSFixedString* it = array->begin(), *itEnd = array->end(); it != itEnd; ++it) {
        result = FUN_14053a500(functor, it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14053dd00

// 1.10.163: 0x14053dd80
namespace f4m_14053dd80 {
// src: PC_PDB_2019 callee symbols
class BSFixedString
{
public:
    ~BSFixedString();
    const char* QString() const;
    unsigned int QLength() const;

private:
    const char* data;  // src: reasoned name for the interned string pointer
};

// src: PC_PDB_2019 callee symbols
struct BSTObjectArenaScrapAlloc
{
    void Deallocate(void* memory) const;

    void* scrapHeap;  // src: reasoned name for the allocator's heap pointer
};

// src: PC_PDB_2019 return type
namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

// src: PC_PDB_2019 arena layout and callee symbols
template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T elements[PageSize];  // src: reasoned name for the page's element storage
        Page* pNext;          // src: reasoned name for the next page
    };

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& aFunctor) const;

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 arena and callee symbols
class BSInputEnableManager
{
public:
    struct ActiveDisableLayerInfo
    {
        unsigned int index;           // src: reasoned name for the printed layer index
        BSFixedString name;           // src: reasoned name for the printed layer name
        unsigned int userEventFlags;  // src: reasoned name from UserEventFlagsToStrings
        unsigned int otherEventFlags; // src: reasoned name from OtherEventFlagsToStrings
    };

    static void UserEventFlagsToStrings(unsigned int flags, bool enabled,
        BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& strings);
    static void OtherEventFlagsToStrings(unsigned int flags, bool enabled,
        BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& strings);
};

// src: PC_PDB_2019 callee symbol
class ConsoleLog
{
public:
    void PrintLine(const char* format, ...);
};

extern ConsoleLog* DAT_1458e0ae0;  // src: PC_PDB_2019 pinstanceS
extern const char DAT_142ca0328[];  // Format for a layer without a name.
extern const char DAT_142ca0338[];  // Format for a named layer.
extern const char DAT_142ca034c[];  // Prefix for the disabled flags.
extern const char DAT_142ca0300[];  // Separator between flag names.

// src: PC_PDB_2019 callee symbol
int BSsprintf(char* buffer, size_t size, const char* format, ...);

// src: reasoned names for the layer and string arenas and the captured arena
typedef BSTObjectArena<BSInputEnableManager::ActiveDisableLayerInfo, BSTObjectArenaScrapAlloc, 32> LayerArena;
typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> StringArena;
struct PrintDisableLayer
{
    StringArena& strings;
};

// src: PC_PDB_2019 0x14053dd80
template <>
template <>
BSContainer::ForEachResult LayerArena::ForEach<PrintDisableLayer>(const PrintDisableLayer& aFunctor) const
{
    const LayerArena::Page* page = this->pHead;
    unsigned int remaining = this->Size;
    const BSInputEnableManager::ActiveDisableLayerInfo* layer =
        reinterpret_cast<const BSInputEnableManager::ActiveDisableLayerInfo*>(this->pCurrHeadPos);
    const BSInputEnableManager::ActiveDisableLayerInfo* pageEnd = page->elements + 32;

    while (remaining != 0)
    {
        --remaining;
        if (layer->name.QLength() == 0)
            DAT_1458e0ae0->PrintLine(DAT_142ca0328, layer->index);
        else
            DAT_1458e0ae0->PrintLine(DAT_142ca0338, layer->index, layer->name.QString());

        StringArena& strings = aFunctor.strings;
        while (strings.Size != 0)
        {
            reinterpret_cast<BSFixedString*>(strings.pCurrHeadPos)->~BSFixedString();
            StringArena::Page* head = strings.pHead;
            strings.pCurrHeadPos += sizeof(BSFixedString);
            if (strings.pCurrHeadPos >= reinterpret_cast<char*>(head->elements + 32))
            {
                StringArena::Page* next = head->pNext;
                if (head == strings.pCurr)
                {
                    strings.ppTail = &strings.pHead;
                    strings.pCurrAddPos = 0;
                    strings.pCurrHeadPos = 0;
                    strings.pCurr = 0;
                }
                else
                    strings.pCurrHeadPos = reinterpret_cast<char*>(next);
                strings.Deallocate(head);
                strings.pHead = next;
            }
            --strings.Size;
        }

        while (strings.pHead != 0)
        {
            StringArena::Page* next = strings.pHead->pNext;
            StringArena::Page* head = strings.pHead;
            if (head == strings.pCurr)
            {
                strings.ppTail = &strings.pHead;
                strings.pCurrAddPos = 0;
                strings.pCurrHeadPos = 0;
                strings.pCurr = 0;
            }
            else
                strings.pCurrHeadPos = reinterpret_cast<char*>(next);
            strings.Deallocate(head);
            strings.pHead = next;
        }

        strings.ppTail = &strings.pHead;
        strings.pCurr = 0;
        strings.pCurrAddPos = 0;
        strings.pCurrHeadPos = 0;

        while (strings.pAvail != 0)
        {
            StringArena::Page* available = strings.pAvail;
            StringArena::Page* next = available->pNext;
            strings.Deallocate(strings.pAvail);
            strings.pAvail = next;
        }

        BSInputEnableManager::UserEventFlagsToStrings(layer->userEventFlags, false, aFunctor.strings);
        BSInputEnableManager::OtherEventFlagsToStrings(layer->otherEventFlags, false, aFunctor.strings);

        const StringArena& flagNames = aFunctor.strings;
        char line[256] = "";
        BSsprintf(line, sizeof(line), DAT_142ca034c);
        unsigned int namesRemaining = flagNames.Size;
        if (0u < namesRemaining)
        {
            const StringArena::Page* namePage = flagNames.pHead;
            const BSFixedString* name = reinterpret_cast<const BSFixedString*>(flagNames.pCurrHeadPos);
            const BSFixedString* namePageEnd = namePage->elements + 32;
            bool first = true;
            while (namesRemaining != 0)
            {
                --namesRemaining;
                if (!first)
                    strcat_s(line, sizeof(line), DAT_142ca0300);
                strcat_s(line, sizeof(line), name->QString());
                first = false;

                ++name;
                if (name >= namePageEnd)
                {
                    namePage = namePage->pNext;
                    if (namePage != 0)
                    {
                        name = namePage->elements;
                        namePageEnd = namePage->elements + 32;
                    }
                }
            }
        }
        else
            strcat_s(line, sizeof(line), "NONE");
        DAT_1458e0ae0->PrintLine(line);

        ++layer;
        if (layer >= pageEnd)
        {
            page = page->pNext;
            if (page != 0)
            {
                layer = page->elements;
                pageEnd = page->elements + 32;
            }
        }
    }

    return BSContainer::kContinue;
}
}   // namespace f4m_14053dd80
