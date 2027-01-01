#include "f4_common.h"
#define _VARIADIC_MAX 10
#include "MemoryManager.h"
#include <functional>
#include <chrono>
#include <new>
#include "BSTArray.h"

// @f4 0x1425c7280
// BSPlatform::BSCreationClubManager::GetBundleChildCreations   bscreationclubmanager.cpp:1578
namespace f4m_1425c7290 {
namespace BSPlatform {
enum BNetResult { BNET_RESULT_SUCCESS = 0, BNET_RESULT_INVALID_PARAMETER = 4 };

class BSCreation {
public:
    char unk000[2];
    bool bHidden;
    char unk003[0x105];
};
}

void BSTArrayBase_ctor(void* apThis);
void BSTArrayBase_dtor(void* apThis);
void BSTArrayHeapAllocator_ctor(void* apThis);
void BSTArrayHeapAllocator_dtor(void* apThis);
void BSPlatform_BSCreation_dtor(BSPlatform::BSCreation* apThis);

struct HeapGuard : BSTArrayHeapAllocator {
    HeapGuard() { BSTArrayHeapAllocator_ctor(this); }
    __forceinline ~HeapGuard() { BSTArrayHeapAllocator_dtor(this); }
};
struct BaseGuard : BSTArrayBase {
    BaseGuard() { BSTArrayBase_ctor(this); }
    __forceinline ~BaseGuard() { BSTArrayBase_dtor(this); }
};

template <class T>
struct LocalArray : HeapGuard, BaseGuard {
    __forceinline void Clear()
    {
        T* pData = static_cast<T*>(data);
        if (pData) {
            uint32_t uiSize = size;
            if (uiSize) {
                unsigned __int64 uiCount = uiSize;
                do {
                    BSPlatform_BSCreation_dtor(pData);
                    ++pData;
                    --uiCount;
                } while (uiCount);
            }
            Deallocate();
            size = 0;
        }
    }
    ~LocalArray() { Clear(); }
};

struct UIntArray : HeapGuard, BaseGuard {
    __forceinline ~UIntArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

struct CreationArray : HeapGuard, BaseGuard {
    __forceinline void Clear()
    {
        BSPlatform::BSCreation* pData = static_cast<BSPlatform::BSCreation*>(data);
        if (pData) {
            uint32_t uiSize = size;
            if (uiSize) {
                unsigned __int64 uiCount = uiSize;
                do {
                    BSPlatform_BSCreation_dtor(pData);
                    ++pData;
                    --uiCount;
                } while (uiCount);
            }
            Deallocate();
            size = 0;
        }
    }
    __forceinline ~CreationArray() { Clear(); }
};

struct CreationIter { BSPlatform::BSCreation* p; };
CreationIter* BSTArray_begin(CreationArray* apArray, CreationIter* apOut);
CreationIter* BSTArray_end(CreationArray* apArray, CreationIter* apOut);
unsigned int BSTArray_Add(CreationArray* apArray, const BSPlatform::BSCreation* apItem);

static __forceinline bool IterNotEqual(BSPlatform::BSCreation* apItem, const CreationIter* apEnd) { return apItem != apEnd->p; }

struct ParentPlatform { char unk00[0xa]; bool bReady; };

class BSCreationClubManager {
public:
    ParentPlatform* pParent;
    void* pAccountManager;
    char unk10[0x18];

    BSPlatform::BNetResult BSPlatform_BSCreationClubManager_GetVccsCatalogItemEntitlementList(const char* apCatalogItemId, UIntArray* apOut);
    BSPlatform::BNetResult BSPlatform_BSCreationClubManager_GetCreationsListFromVccsEntitlements(const UIntArray* apIn, CreationArray* apOut);
    BSPlatform::BNetResult BSPlatform_BSCreationClubManager_GetBundleChildCreations(const char* apCatalogItemId, CreationArray& arCreationsOut);
};

BSPlatform::BNetResult BSCreationClubManager::BSPlatform_BSCreationClubManager_GetBundleChildCreations(const char* apCatalogItemId, CreationArray& arCreationsOut)
{
    arCreationsOut.Clear();
    if (!pParent || !pParent->bReady || !apCatalogItemId || !*apCatalogItemId)
        return BSPlatform::BNET_RESULT_INVALID_PARAMETER;
    UIntArray kEntitlements;
    BSPlatform::BNetResult eResult = BSPlatform_BSCreationClubManager_GetVccsCatalogItemEntitlementList(apCatalogItemId, &kEntitlements);
    if (eResult == BSPlatform::BNET_RESULT_SUCCESS && kEntitlements.size > 0) {
        CreationArray kAll;
        eResult = BSPlatform_BSCreationClubManager_GetCreationsListFromVccsEntitlements(&kEntitlements, &kAll);
        if (eResult == BSPlatform::BNET_RESULT_SUCCESS) {
            CreationIter kBegin;
            BSTArray_begin(&kAll, &kBegin);
            CreationIter kEnd;
            bool bMore = IterNotEqual(kBegin.p, BSTArray_end(&kAll, &kEnd));
            BSPlatform::BSCreation* pItem = kBegin.p;
            while (bMore) {
                if (!pItem->bHidden)
                    BSTArray_Add(&arCreationsOut, pItem);
                ++pItem;
                bMore = IterNotEqual(pItem, BSTArray_end(&kAll, &kEnd));
            }
        }
    }
    return eResult;
}
}   // namespace f4m_1425c7290
