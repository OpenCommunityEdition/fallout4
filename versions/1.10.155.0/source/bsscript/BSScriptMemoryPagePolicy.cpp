#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bsscript/bsscriptmemorypagepolicy.h"
#include "bssystem/bstsmartpointer.h"

namespace BSScript {

IMemoryPagePolicy::~IMemoryPagePolicy() {}

SimpleAllocMemoryPagePolicy::~SimpleAllocMemoryPagePolicy() {}

unsigned int SimpleAllocMemoryPagePolicy::MaximumPageSize() const {
    return uiMaxPageSizeC;
}

unsigned int SimpleAllocMemoryPagePolicy::MaximumStackDepth() const {
    return MaxStackDepthC;
}

}  // namespace BSScript

BSScript::IMemoryPagePolicy::AllocationStatus BSScript::SimpleAllocMemoryPagePolicy::AllocatePage(unsigned int auiSizeInBytes,
    BSScript::IMemoryPagePolicy::NewPageStrategy aeStrategy, BSTSmartPointer<BSScript::MemoryPage, BSTSmartPointerAutoPtr> &apNewPage) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, false, __FILE__, __LINE__);
    int status = 0;
    DisposePage(apNewPage);
    BSAutoLock<BSSpinLock> klock(kDataLock);
    unsigned int uiallocSize = BSMAX(auiSizeInBytes, uiMinPageSizeC);
    if (uiMaxAllocatedMemoryC > uiCurrentMemorySize && uiMaxAllocatedMemoryC - uiCurrentMemorySize >= uiallocSize) {
        if (CreatePage(uiallocSize, apNewPage))
            uiCurrentMemorySize += uiallocSize;
        else
            status = 1;
        bOutOfMemory = status ? true : false;
    } else {
        bool outOfMem = false;
        if (aeStrategy != STRATEGY_ALLOC_IF_NEEDED && !bIgnoreMemoryLimit) {
            status = 2;
            outOfMem = true;
        } else {
            bOutOfMemory = bIgnoreMemoryLimit;
            if (CreatePage(uiallocSize, apNewPage)) {
                uiCurrentMemorySize += uiallocSize;
                unsigned int uioverflow = uiCurrentMemorySize - uiMaxAllocatedMemoryC;
                uiMaxAdditionalAllocations = BSMAX(uiMaxAdditionalAllocations, uioverflow);
            } else {
                status = 1;
                outOfMem = true;
            }
        }
        if (outOfMem)
            bOutOfMemory = true;
    }
    return static_cast<IMemoryPagePolicy::AllocationStatus>(status);
}

BSScript::IMemoryPagePolicy::AllocationStatus BSScript::SimpleAllocMemoryPagePolicy::GetLargestAvailablePage(BSTSmartPointer<BSScript::MemoryPage, BSTSmartPointerAutoPtr> &apNewPage) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, false, __FILE__, __LINE__);
    IMemoryPagePolicy::AllocationStatus eresult = ALLOC_SUCCESS;
    DisposePage(apNewPage);
    {
        BSAutoLock<BSSpinLock> klock(kDataLock);
        unsigned int uipageSize = uiMaxAllocatedMemoryC - uiCurrentMemorySize;
        if (uiMaxPageSizeC < uipageSize)
            uipageSize = uiMaxPageSizeC;
        if (uipageSize) {
            if (CreatePage(uipageSize, apNewPage))
                uiCurrentMemorySize += uipageSize;
            else
                eresult = ALLOC_FAILED;
        } else {
            eresult = ALLOC_WAIT;
        }
    }
    return eresult;
}
