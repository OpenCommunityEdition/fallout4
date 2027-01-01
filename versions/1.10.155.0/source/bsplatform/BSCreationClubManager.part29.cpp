#include "f4_common.h"
#define _VARIADIC_MAX 10
#include "BSTArray.h"
#include "MemoryManager.h"
#include <functional>
#include <new>
#include <utility>

// @f4 0x1425c67f0
// BSPlatform::BSCreationClubManager::GetCategoriesListCached   bscreationclubmanager.cpp:1312
namespace f4m_1425c6800 {
extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];

class MemoryManager
{
public:
    void Deallocate(void* apMem, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* auiInitState);
    friend class DynamicMemoryManagementPol;
};

class DynamicMemoryManagementPol
{
public:
    void Free(void* apMem)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(apMem, false);
    }
};

template <class CharT, int N, class Policy>
class BSStringT : public Policy
{
public:
    ~BSStringT()
    {
        if (pData)
        {
            Free(pData);
            pData = 0;
        }
    }

    CharT* pData;
    uint16_t sLen;
    uint16_t sMaxLen;
    uint32_t uiPad;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    __forceinline void Clear()
    {
        if (data)
        {
            if (size)
            {
                T* items = static_cast<T*>(data);
                uint64_t count = size;
                do
                {
                    items->~T();
                    ++items;
                } while (--count);
            }
            Deallocate();
            size = 0;
        }
    }

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arTarget) const;
};

namespace BSPlatform
{

enum BNetResult
{
    BNET_RESULT_OK = 0,
    BNET_RESULT_FAILED = 6
};

class BSBNetAccountManager;

class BSBethesdaPlatform
{
public:
    uint8_t unk00[0x0a];
    uint8_t bInitialized;
};

class BSCreationClubManager
{
public:
    BNetResult GetCategoriesListCached(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arCategoriesOut) const;

private:
    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> CachedCategories;
};

// src: PC_PDB_2019 0x1425c6800
BNetResult BSCreationClubManager::GetCategoriesListCached(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arCategoriesOut) const
{
    arCategoriesOut.Clear();

    BNetResult eResult = BNET_RESULT_OK;
    if (!pParent || pParent->bInitialized == 0)
    {
        eResult = BNET_RESULT_FAILED;
    }
    else
    {
        CachedCategories.CopyTo(arCategoriesOut);
    }
    return eResult;
}

}
}   // namespace f4m_1425c6800
