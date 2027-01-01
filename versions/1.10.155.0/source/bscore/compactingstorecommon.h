#pragma once

namespace CompactingStore { class Accessor; class HandleType; struct FreeBlock; struct StoreBlock; }

namespace CompactingStore {

struct StoreBlock {
    union {
        void * pAddress;  // 0x0
        CompactingStore::StoreBlock * pNext;  // 0x0
    };
    volatile unsigned int uiAccessFlags;  // 0x8
};

struct BlockHeader {
    unsigned __int64 uiSize;  // 0x0
};

struct AllocatedBlock : public CompactingStore::BlockHeader {
    CompactingStore::StoreBlock * pOwner;  // 0x8
};

struct FreeBlock : public CompactingStore::BlockHeader {
    CompactingStore::FreeBlock * pLeft;  // 0x8
    CompactingStore::FreeBlock * pRight;  // 0x10
};

class HandleType {
public:
    HandleType(const CompactingStore::HandleType & aRhs) : pStoreBlock(aRhs.pStoreBlock) {}
    HandleType() : pStoreBlock(0) {}
    ~HandleType() { pStoreBlock = 0; }
    CompactingStore::HandleType & operator=(const CompactingStore::HandleType & aRhs) {
        pStoreBlock = aRhs.pStoreBlock;
        return *this;
    }
    void Access(CompactingStore::Accessor & arAccess) const;
    bool operator==(const CompactingStore::HandleType &) const;
    bool operator!=(const CompactingStore::HandleType &) const;
private:
    CompactingStore::StoreBlock * pStoreBlock;  // 0x0
};

}  // namespace CompactingStore
