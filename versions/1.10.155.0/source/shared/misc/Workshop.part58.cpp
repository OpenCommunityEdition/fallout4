#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "TESForm.h"
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x140212260
// <lambda_cc0c30fc9b1ae766fd9f33bf5711b2fa>::operator()   workshop.cpp:7317
namespace f4m_140212270 {
// src: reasoned (a form: flag bit 5 at 0x10 marks it deleted)
struct Form_140212270
{
    bool IsDeleted() const { return (flags >> 5) & 1; }

    uint8_t  unk00[0x10];
    uint32_t flags; // 0x10
};

// src: reasoned (the player data: the current form at 0xC10)
struct Player_140212270
{
    uint8_t         unk000[0xC10];
    Form_140212270* current; // 0xC10
};

Player_140212270* BSTSingletonImplicit_QInstance();
bool              Workshop_WorkshopCanShowRecipe(void* reference, Form_140212270* form);

// src: reasoned (the search: the form looked for, and where to record a hit)
struct Search_140212270
{
    int32_t lambda_cc0c30fc_op_call(void* reference);

    Form_140212270** form;  // 0x00
    bool*            found; // 0x08
};

// Records a hit when the reference matches the form (or any form, when it is the player's current one). Always continues.
int32_t Search_140212270::lambda_cc0c30fc_op_call(void* reference)
{
    if (*form && !(*form)->IsDeleted())
    {
        Player_140212270* player = BSTSingletonImplicit_QInstance();
        if (Workshop_WorkshopCanShowRecipe(reference, player->current == *form ? NULL : *form))
            *found = true;
    }
    return 1;
}
}   // namespace f4m_140212270

// @f4 0x140212840
// <lambda_9f4fa36a795b03867aa439c5b8cce08c>::operator()   workshop.cpp:7512
namespace f4m_140212850 {
class BGSKeyword;

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSCRC32
{
// src: PC_PDB_2019 0x141b107a0
void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 0x14014f2a0
class TESContainer
{
public:
    static bool ContainerCanHoldForm(const TESForm* apForm);
};

// src: PC_PDB_2019 0x140243fc0
template <unsigned int N>
class BGSTypedKeywordValueArray
{
public:
    bool HasKeyword(BGSKeyword* apKeyword) const;

    void* pArray;
    unsigned int uiSize;
};

template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (class layout: arrayOfForms at +0x20)
class BGSListForm : public TESForm
{
public:
    BSTArray<TESForm*> arrayOfForms;
};

// src: PC_PDB_2019 (class layouts)
class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    void* pPickupSound;
    void* pPutdownSound;
};

class TESDescription : public BaseFormComponent
{
public:
    unsigned int uiFileOffset;
    unsigned int uiChunkOffset;
    unsigned int uiDescriptionID;
};

struct BGSConstructibleObjectData
{
    unsigned short usNumConstructed;
    unsigned short usWorkshopPriority;
};

class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds, public TESDescription
{
public:
    void* pRequiredItemA;                                  // +0x50
    void* Conditions;                                      // +0x58
    TESForm* pCreatedItem;                                 // +0x60
    BGSKeyword* pBenchKeyword;                             // +0x68
    BGSConstructibleObjectData Data;                       // +0x70
    BGSTypedKeywordValueArray<9> FilterKeywordA;           // +0x78
};

// The scatter table (BSTHashMap<unsigned int, unsigned int>); src: PC_PDB_2019 (callee names)
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void* pHeap;
    Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class PreviousValueFunctor>
    bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, const Value& akValue, PreviousValueFunctor& arFunctor);

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    const Entry* pSentinel;
    typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    __forceinline void SetAt(Key akKey, Value akValue)
    {
        const unsigned int uiHash = typename Traits::HashPolicyType()(akKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel<Traits>::SetAt(this->kAllocator.pEntries, uiHash, akKey, akValue, kFunctor))
            Rehash();
    }

    __forceinline void Insert(const Key& akKey, Value akValue)
    {
        const unsigned int uiHash = typename Traits::HashPolicyType()(akKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel<Traits>::SetAt(this->kAllocator.pEntries, uiHash, akKey, akValue, kFunctor))
            Rehash();
    }

private:
    void Rehash();
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public Table<Key, Value>::Table
{
};

// The two created-item -> recipe maps the workshop builds (names unknown).
extern BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> DAT_1436dbd80;
extern BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> DAT_1436dbdb0;

// src: reasoned name (form type of BGSListForm)
const unsigned char kFormType_BGSListForm = 0x5e;

// <lambda_2d05d3c4a723e7b941bfcf93fc91bcfe>: compiled out of line at 0x140212a90.
struct lambda_2d05d3c4a723e7b941bfcf93fc91bcfe
{
    bool& scrappable;
    BGSConstructibleObject*& precipe;

    BSContainer::ForEachResult lambda_2d05d3c4_op_call(TESForm* apForm) const;
};

// <lambda_9f4fa36a795b03867aa439c5b8cce08c> (by-reference capture of the filter keyword)
struct lambda_9f4fa36a795b03867aa439c5b8cce08c
{
    BGSKeyword* const& rpFilterKeyword;

    BSContainer::ForEachResult operator()(TESForm* apForm) const;
};

// src: PC_PDB_2019 0x140212850
BSContainer::ForEachResult lambda_9f4fa36a795b03867aa439c5b8cce08c::operator()(TESForm* apForm) const
{
    BGSConstructibleObject* precipe = static_cast<BGSConstructibleObject*>(apForm);
    if (precipe && !static_cast<bool>((precipe->iFormFlags >> 5) & 1))
    {
        TESForm* pCreatedItem = precipe->pCreatedItem;
        if (pCreatedItem)
        {
            bool scrappable = rpFilterKeyword ? precipe->FilterKeywordA.HasKeyword(rpFilterKeyword) : false;
            if (pCreatedItem->cFormType == kFormType_BGSListForm)
            {
                lambda_2d05d3c4a723e7b941bfcf93fc91bcfe kFunctor = { scrappable, precipe };
                BGSListForm* pList = static_cast<BGSListForm*>(pCreatedItem);
                for (TESForm* pForm : pList->arrayOfForms)
                {
                    if (kFunctor.lambda_2d05d3c4_op_call(pForm) == BSContainer::kStop)
                        break;
                }
            }
            else if (scrappable)
            {
                unsigned int uiRecipeID = precipe->iFormID;
                unsigned int uiFormID = pCreatedItem->iFormID;
                DAT_1436dbd80.Insert(uiFormID, uiRecipeID);
            }
            else if (!TESContainer::ContainerCanHoldForm(pCreatedItem))
            {
                unsigned int uiRecipeID = precipe->iFormID;
                unsigned int uiFormID = pCreatedItem->iFormID;
                DAT_1436dbdb0.Insert(uiFormID, uiRecipeID);
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140212850

// @f4 0x140212a80
// <lambda_2d05d3c4a723e7b941bfcf93fc91bcfe>::operator()   workshop.cpp:7526
namespace f4m_140212a90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    Object4* m8; // +0x8
};

struct Object2
{
    unsigned char m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object4
{
    Object5* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

extern unsigned char DAT_1436dbd80[];
extern unsigned char DAT_1436dbdb0[];
extern void* DAT_1436dbda0;
extern void* DAT_1436dbdd0;
unsigned char BSTScatterTableKernel_SetAt(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash(void*);
unsigned char TESContainer_ContainerCanHoldForm(Object3*);
void BSCRC32_GenerateCRC(void*, int, int);

int lambda_2d05d3c4_op_call(Object* apArg1, Object3* apArg2)
{
    int tmp;
    int tmp2;
    int tmp3;
    char tmp4;
    unsigned __int64 value10 = (unsigned __int64)apArg2;
    if (apArg2 != 0)
    {
        if (apArg1->m0->m0 != 0)
        {
            Object5* value2 = apArg1->m8->m0;
            tmp = apArg2->m14;
            int value3 = apArg2->m14;
            tmp3 = value2->m14;
            BSCRC32_GenerateCRC(&tmp2, value3, 0);
            int value4 = tmp2;
            if ((BSTScatterTableKernel_SetAt(DAT_1436dbd80, DAT_1436dbda0, tmp2, &tmp, &tmp3, &tmp4)) != 0)
            {
                return 1;
            }
            do
            {
                BSTScatterTableBase_Rehash(DAT_1436dbd80);
            } while ((BSTScatterTableKernel_SetAt(DAT_1436dbd80, DAT_1436dbda0, value4, &tmp, &tmp3, &tmp4)) == 0);
            return 1;
        }
        unsigned __int64 value9 = (unsigned __int64)apArg2;
        if (TESContainer_ContainerCanHoldForm(apArg2) == 0)
        {
            Object5* value6 = apArg1->m8->m0;
            tmp = apArg2->m14;
            int value7 = apArg2->m14;
            tmp3 = value6->m14;
            BSCRC32_GenerateCRC(&tmp2, value7, 0);
            int value8 = tmp2;
            if ((BSTScatterTableKernel_SetAt(DAT_1436dbdb0, DAT_1436dbdd0, tmp2, &tmp, &tmp3, &tmp4)) == 0)
            {
                do
                {
                    BSTScatterTableBase_Rehash(DAT_1436dbdb0);
                } while ((BSTScatterTableKernel_SetAt(DAT_1436dbdb0, DAT_1436dbdd0, value8, &tmp, &tmp3, &tmp4)) == 0);
            }
            value9 = value8;
        }
        value10 = value9;
    }
    return 1;
}
}   // namespace f4m_140212a90

// @f4 0x140212c20
// Workshop::ClearItemRecipeMaps   workshop.cpp:7555
namespace f4m_140212c30 {
struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;
template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int Minimum>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
};

template <class Traits> class BSTScatterTableKernel {
public:
    static void NoOpFunctor(const typename Traits::KeyType& key, const typename Traits::ValueType& value);
};

struct RecipeMapEntry {
    unsigned int itemID;
    unsigned int recipeID;
    RecipeMapEntry* next;
};

typedef BSTScatterTableKernel<BSTScatterTableTraits<
    unsigned int, unsigned int, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>,
    8>> RecipeMapKernel;

struct RecipeMap {
    unsigned char allocatorState[12];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int nextFree;
    const RecipeMapEntry* endOfChain;
    unsigned char allocatorPadding[8];
    RecipeMapEntry* entries;

    void ResetFreeEntries() {
        freeCount = capacity;
        nextFree = capacity;
    }
};

extern "C" RecipeMap Workshop_ScrappableItemsMap;
extern "C" RecipeMap Workshop_BuildableItemsMap;

namespace Workshop {
// src: PC_PDB_2019 0x140212c30
void ClearItemRecipeMaps() {
    RecipeMapEntry* entry = Workshop_ScrappableItemsMap.entries;
    if (entry) {
        for (unsigned int remaining = Workshop_ScrappableItemsMap.capacity; remaining; ++entry) {
            --remaining;
            if (entry->next) {
                RecipeMapKernel::NoOpFunctor(entry->itemID, entry->recipeID);
                entry->next = nullptr;
            }
        }
    } else {
        Workshop_ScrappableItemsMap.capacity = 0;
    }
    Workshop_ScrappableItemsMap.ResetFreeEntries();

    entry = Workshop_BuildableItemsMap.entries;
    if (entry) {
        for (unsigned int remaining = Workshop_BuildableItemsMap.capacity; remaining; ++entry) {
            --remaining;
            if (entry->next) {
                RecipeMapKernel::NoOpFunctor(entry->itemID, entry->recipeID);
                entry->next = nullptr;
            }
        }
    } else {
        Workshop_BuildableItemsMap.capacity = 0;
    }
    Workshop_BuildableItemsMap.ResetFreeEntries();
}
}
}   // namespace f4m_140212c30

// @f4 0x140212f70
// <lambda_36dd993db62e5d4ac450c694fa89a8cc>::operator()   workshop.cpp:7852
namespace f4m_140212f80 {
struct Arg;
struct Target;
void Workshop_AggregateItemAndCount(Target* target);

struct Holder {
    Target* target;
};

// Handles the target when the flag is set; always continues.
int lambda_36dd993d_op_call(Holder* holder, Arg* arg, int flag)
{
    if (flag)
        Workshop_AggregateItemAndCount(holder->target);
    return 1;
}
}   // namespace f4m_140212f80
