#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <functional>
#include <new>
#include <utility>
#define _VARIADIC_MAX 10

// 1.10.163: 0x1425c6430
namespace f4m_1425c6430 {
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void* DAT_143048bf8;

void FUN_141b0f450(char* apBuffer, uint32_t* apInitState);

static inline void* AllocateGameMemory(uint64_t auiSize)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Allocate(auiSize, 0, false);
}

static inline void DeallocateGameMemory(void* apMemory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Deallocate(apMemory, false);
}

template <class T>
class DynamicMemoryManagementPol
{
};

template <class CharT, int Size, template <class> class MemPol>
class BSStringT
{
public:
    CharT* pData;
    uint16_t sLen;
    uint16_t sMaxLen;
    uint32_t pad0c;

    ~BSStringT()
    {
        if (pData)
        {
            DeallocateGameMemory(pData);
            pData = 0;
        }
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Release()
    {
        T* pData = static_cast<T*>(this->data);
        if (pData)
        {
            uint32_t uiCount = this->size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pData[i].~T();
            this->Deallocate();
            this->size = 0;
        }
    }

    template <class U, class UAlloc>
    bool CopyTo(BSTArray<U, UAlloc>& arDest) const;
};

namespace BSPlatform
{
enum BNetResult
{
    kSuccess = 0,
    kError = 2,
    kDefault = 4,
    kNotInitialized = 6
};

class BSBethesdaPlatform
{
public:
    uint64_t unk00;
    uint16_t unk08;
    bool bInitialized;

private:
    BNetResult FlushRequest(uint64_t auiRequestID);

    friend class BSCreationClubManager;
};

class BSBNetAccountManager;

struct CategoriesCapture
{
    BNetResult& rResult;
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& rCategoriesOut;

    CategoriesCapture(
        BNetResult& arResult,
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arCategoriesOut)
        : rResult(arResult)
        , rCategoriesOut(arCategoriesOut)
    {
    }
};

struct CategoriesCallbackImpl
{
    void* pVtable;
    CategoriesCapture capture;
    uint64_t unk18;

    CategoriesCallbackImpl(const CategoriesCapture& arCapture)
        : pVtable(&DAT_143048bf8)
        , capture(arCapture)
    {
    }
};

struct CallbackBase
{
    uint64_t space0;
    uint64_t space1;
    uint64_t space2;
    CategoriesCallbackImpl* pImpl;

    ~CallbackBase();

    static CategoriesCallbackImpl* AllocImpl(const CategoriesCapture& arCapture)
    {
        void* pMem = AllocateGameMemory(sizeof(CategoriesCallbackImpl));
        if (!pMem)
            std::_Xbad_alloc();
        return ::new (pMem) CategoriesCallbackImpl(arCapture);
    }

    void Reset(const CategoriesCapture& arCapture)
    {
        pImpl = AllocImpl(arCapture);
    }
};

struct CategoriesCallback : public CallbackBase
{
    CategoriesCallback(const CategoriesCapture& arCapture)
    {
        Reset(arCapture);
    }

    CategoriesCallback(const CategoriesCallback&);
};

class BSCreationClubManager
{
public:
    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> CachedCategories;

    BNetResult GetCategoriesList(
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arCategoriesOut,
        bool abUseCacheIfAvailable);
};
}

uint64_t FUN_1425c65c0(
    BSPlatform::BSCreationClubManager* apManager,
    BSPlatform::CategoriesCallback aCallback);

// src: PC_PDB_2019 0x1425c6430
BSPlatform::BNetResult BSPlatform::BSCreationClubManager::GetCategoriesList(
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arCategoriesOut,
    bool abUseCacheIfAvailable)
{
    BNetResult eresult = kDefault;
    BSStringT<char, -1, DynamicMemoryManagementPol>* pData =
        static_cast<BSStringT<char, -1, DynamicMemoryManagementPol>*>(arCategoriesOut.data);
    BNetResult eReturn = kSuccess;
    if (pData)
    {
        uint32_t uiCount = arCategoriesOut.size;
        for (uint32_t i = 0; i < uiCount; ++i)
            pData[i].~BSStringT();
        arCategoriesOut.Deallocate();
        arCategoriesOut.size = 0;
    }

    if (pParent && pParent->bInitialized)
    {
        if (CachedCategories.size != 0 && abUseCacheIfAvailable)
        {
            CachedCategories.CopyTo(arCategoriesOut);
        }
        else
        {
            uint64_t uiRequest = FUN_1425c65c0(this, CategoriesCapture(eresult, arCategoriesOut));
            if (uiRequest != static_cast<uint64_t>(-1))
            {
                pParent->FlushRequest(uiRequest);
                eReturn = eresult;
            }
            else
            {
                eReturn = kError;
            }
        }
    }
    else
    {
        eReturn = kNotInitialized;
    }
    return eReturn;
}
}   // namespace f4m_1425c6430
