#include "f4_common.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x1413edf70
// GameScript::`anonymous namespace'::mem_Form_HasKeyword   bgstesformbindings.cpp:92
namespace f4m_1413edf80 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

class TESObjectREFR;
class BGSKeyword;

namespace GameScript
{
// src: PC_PDB_2019 (GameScript::RefrOrInventoryObj)
struct RefrOrInventoryObj
{
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    unsigned short usUniqueID;
};
} // namespace GameScript

// src: PC_PDB_2019 (BSTObjectArenaScrapAllocBase)
class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();

    void* pScrapHeap;
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAlloc)
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
    void* Allocate(unsigned int auiSize) const;
};

// src: PC_PDB_2019 (BSTObjectArena<const BGSKeyword*,BSTObjectArenaScrapAlloc,32>)
template <class T, class Allocator, int N> class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pAllocPage(0), pFreeEntry(0), pNextEntry(0), pFirstPage(0), uiSize(0) {}
    ~BSTObjectArena();

    void push_back(const T& arItem)
    {
        T* pEntry = AllocateEntry();
        if (pEntry)
            *pEntry = arItem;
    }

    T* AllocateEntry()
    {
        T* pEntry;
        if (pNextEntry == pFreeEntry)
        {
            Page* pPage = static_cast<Page*>(this->Allocate(sizeof(Page)));
            if (pPage)
            {
                pPage->pNext = 0;
                *ppTail = pPage;
                ppTail = &pPage->pNext;
            }
            else
            {
                pPage = 0;
            }
            pAllocPage = pPage;
            if (!pFirstPage)
                pFirstPage = pPage;
            pEntry = pPage->kItems;
        }
        else
        {
            pEntry = pNextEntry;
        }
        ++uiSize;
        pNextEntry = pEntry + 1;
        return pEntry;
    }

    Page* pHead;
    Page** ppTail;
    Page* pAllocPage;
    T* pFreeEntry;
    T* pNextEntry;
    Page* pFirstPage;
    unsigned int uiSize;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript


namespace GameScript
{
bool GameScript_HasKeywordsImpl(RefrOrInventoryObj* apSelf, const BSTObjectArena<const BGSKeyword*, BSTObjectArenaScrapAlloc, 32>& arKeywords);

// src: PC_PDB_2019 0x1414085f0
bool GameScript_mem_Form_HasKeyword(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, RefrOrInventoryObj* apSelf, BGSKeyword* arg1)
{
    bool bResult = false;
    if (arg1)
    {
        BSTObjectArena<const BGSKeyword*, BSTObjectArenaScrapAlloc, 32> keywords;
        keywords.push_back(arg1);
        bResult = GameScript_HasKeywordsImpl(apSelf, keywords);
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot check for a None keyword"), auiStackID, BSScript::Severity_Error);
    }
    return bResult;
}
} // namespace GameScript
}   // namespace f4m_1413edf80

// @f4 0x1413ee0c0
// GameScript::`anonymous namespace'::mem_Form_HasKeywordInFormList   bgstesformbindings.cpp:114
namespace f4m_1413ee0d0 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

class TESForm;
class BGSKeyword;
class BGSListForm;

// src: PC_PDB_2019 (BSTObjectArenaScrapAllocBase)
class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();

    void* pScrapHeap;
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAlloc)
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
    void* Allocate(unsigned int auiSize) const;
};

// src: PC_PDB_2019 (BSTObjectArena<const BGSKeyword*,BSTObjectArenaScrapAlloc,32>)
template <class T, class Allocator, int N> class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pAllocPage(0), pFreeEntry(0), pNextEntry(0), pFirstPage(0), uiSize(0) {}
    ~BSTObjectArena();

    Page* pHead;
    Page** ppTail;
    Page* pAllocPage;
    T* pFreeEntry;
    T* pNextEntry;
    Page* pFirstPage;
    unsigned int uiSize;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript

// Collects the keywords of a form list into an arena.
struct CollectKeywordsFunctor
{
    BSTObjectArena<const BGSKeyword*, BSTObjectArenaScrapAlloc, 32>* pKeywords;
};

void BGSListForm_ForEachIDAndItemInList(BGSListForm* apList, CollectKeywordsFunctor& arFunctor);
bool GameScript_HasKeywordsImpl(const TESForm& arForm, const BSTObjectArena<const BGSKeyword*, BSTObjectArenaScrapAlloc, 32>& arKeywords);

namespace GameScript
{
// src: PC_PDB_2019 0x1413ee0d0
bool mem_Form_HasKeywordInFormList(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESForm* apSelf, BGSListForm* arg1)
{
    bool bResult = false;
    if (arg1)
    {
        BSTObjectArena<const BGSKeyword*, BSTObjectArenaScrapAlloc, 32> keywords;
        CollectKeywordsFunctor kCollector;
        kCollector.pKeywords = &keywords;
        BGSListForm_ForEachIDAndItemInList(arg1, kCollector);
        bResult = keywords.uiSize > 0 && GameScript_HasKeywordsImpl(*apSelf, keywords);
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot check for keywords in a None form list"), auiStackID, BSScript::Severity_Error);
    }
    return bResult;
}
} // namespace GameScript
}   // namespace f4m_1413ee0d0
