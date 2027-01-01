#include <windows.h>
#include "bscore/compactingstore.h"
#include "bscore/compactingstore.local.h"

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

unsigned int Store::QListIndexForSize(unsigned __int64 auiSize) const {
    return (auiSize + 7 >> 3) - 1;
}

void Store::EndBatchDeallocate(BatchDeallocateOperation &arBatch) {
    ProcessBatchDeallocate(arBatch);
    TlsSetValue(uiBatchDeallocateTlsSlot, 0);
}

}  // namespace CompactingStore

void UnitTestCompactingStore() {}
