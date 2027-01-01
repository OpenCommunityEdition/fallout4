#include <intrin.h>
#include <windows.h>
#include "bscore/compactingstore.h"
#include "bscore/compactingstore.local.h"
#include "bscore/compactingstorecommon.h"
#include "bscore/imemorystore.h"
#ifdef BETAVERSION
#include "bscore/imemorymanagerfile.h"
#endif

namespace CompactingStore { extern unsigned int uiWantFree; }

namespace CompactingStore {

void NoopMoveCallback::operator()(void *apBuffer, const void *apBuffer2, unsigned __int64 aiValue) {}

MoveCallback::~MoveCallback() {}

Accessor::Accessor() : pStoreBlock(0), pAddress(0) {}

Accessor::Accessor(StoreBlock *aRhs) : pStoreBlock(aRhs) {
    pAddress = BeginStoreBlockAccess(aRhs);
}

Accessor::Accessor(Accessor &aRhs) : pStoreBlock(aRhs.pStoreBlock), pAddress(aRhs.pAddress) {
    aRhs.pStoreBlock = 0;
    aRhs.pAddress = 0;
}

}  // namespace CompactingStore

CompactingStore::Accessor::~Accessor() {
    StoreBlock *object = pStoreBlock;
    if (object)
        _InterlockedDecrement(&object->uiAccessFlags);
}

void CompactingStore::Accessor::Replicate(CompactingStore::Accessor &arDest) const {
    if (pStoreBlock != arDest.pStoreBlock) {
        if (arDest.pStoreBlock)
            _InterlockedDecrement(&arDest.pStoreBlock->uiAccessFlags);
        arDest.pStoreBlock = pStoreBlock;
        arDest.pAddress = pStoreBlock ? BeginStoreBlockAccess(pStoreBlock) : 0;
    }
}

CompactingStore::Store::~Store() {
    VirtualFree(pAllocBase, 0, 32768);
    TlsFree(uiBatchDeallocateTlsSlot);
}

namespace CompactingStore {

unsigned int Store::QListIndexForSize(unsigned __int64 auiSize) const {
    return (auiSize + 7 >> 3) - 1;
}

}  // namespace CompactingStore

unsigned __int64 CompactingStore::Store::RequestCompact(unsigned __int64 auiAmount) {
    unsigned __int64 uiresult = 0;
    bool bResult = uiCompacted < 1 && uiNumFreeBlocks > 1;
    if (bResult) {
        BlockHeader *piter = pLastBlock;
        for (unsigned int i = 0; i < 66; ++i)
            piter = MergeBlockList(pSmallFreeA[i], piter);
        piter = MergeBlockList(pCurrentFree, piter);
        if (piter != pLastBlock) {
            FreeBlock *pgap = static_cast<FreeBlock *>(piter);
            unsigned __int64 uiresultFlags = PushFree(pgap, true);
            do {
                if (CompactingStore::uiWantFree) {
                    uiresultFlags = 0;
                } else if (uiresultFlags) {
                    if (!(uiresultFlags & 1)) {
                        unsigned __int64 uimergeResult = MergeFrom(pgap);
                        if (uimergeResult >= auiAmount) {
                            uiresultFlags = 0;
                            uiresult = uimergeResult;
                        } else {
                            uiresultFlags = PushFree(pgap, true);
                        }
                    } else {
                        uiresultFlags = UpdateFree(pgap);
                    }
                }
            } while (pgap && uiresultFlags);
        }
        ++uiCompacted;
    }
    return uiresult;
}

namespace CompactingStore {

void Store::EndBatchDeallocate(BatchDeallocateOperation &arBatch) {
    ProcessBatchDeallocate(arBatch);
    TlsSetValue(uiBatchDeallocateTlsSlot, 0);
}

#ifdef BETAVERSION
int Store::OutputBucketInfo(IMemoryManagerFile *apFile) {
    if (apFile) {
        int iValue = 0;
        return apFile->Write(&iValue, 4);
    }
    return 0;
}
#endif

}  // namespace CompactingStore

CompactingStore::BatchDeallocateOperation::BatchDeallocateOperation() {
    pStore = 0;
    pTrack = 0;
    bTrack = false;
}

void UnitTestCompactingStore() {}
