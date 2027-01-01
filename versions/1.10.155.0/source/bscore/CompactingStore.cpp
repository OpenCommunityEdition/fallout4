#include "bscore/compactingstore.h"

namespace CompactingStore {

MoveCallback::~MoveCallback() {}

Accessor::Accessor(Accessor &aRhs) : pStoreBlock(aRhs.pStoreBlock), pAddress(aRhs.pAddress) {
    aRhs.pStoreBlock = 0;
    aRhs.pAddress = 0;
}

unsigned int Store::QListIndexForSize(unsigned __int64 auiSize) const {
    return (auiSize + 7 >> 3) - 1;
}

}  // namespace CompactingStore

void UnitTestCompactingStore() {}
