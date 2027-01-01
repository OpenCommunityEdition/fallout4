#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bsmain/bstexturearray.h"
#include "bsmain/bstexturearray.local.h"
#include "bsresource/bsresourceid.h"
#include "bssystem/bstbtreefile.h"

namespace BSTextureArray {

unsigned __int64 MkKey0(const Info &arInfo) {
    return static_cast<unsigned __int64>(arInfo.uiHeight) << 32 | arInfo.uiWidth;
}

unsigned __int64 MkKey1(const Info &arInfo) {
    return static_cast<unsigned __int64>(arInfo.uiUserKey) << 32 | arInfo.uiFormat;
}

PagerType::PagerType() : BSBTreeFile::MemoryPager(0, 2048) {}

PagerType::~PagerType() {}

}  // namespace BSTextureArray

bool operator==(const BSTextureArray::Info &apLhs, const BSTextureArray::Info &aRhs) {
    return (static_cast<unsigned __int64>(apLhs.uiHeight) << 32 | apLhs.uiWidth) == (static_cast<unsigned __int64>(aRhs.uiHeight) << 32 | aRhs.uiWidth) && (static_cast<unsigned __int64>(apLhs.uiUserKey) << 32 | apLhs.uiFormat) == (static_cast<unsigned __int64>(aRhs.uiUserKey) << 32 | aRhs.uiFormat);
}

namespace BSTextureArray {

MasterTexture::IDToVirtualEntry::IDToVirtualEntry() : uiVirtualIndex(0xFFFFFFFF) {}

MasterTexture::IDToVirtualEntry::IDToVirtualEntry(const BSResource::ID &arID, unsigned int auiVirtualIndex) : ID(arID),
                                                  uiVirtualIndex(auiVirtualIndex) {}

MasterTexture::IDToVirtualEntry::~IDToVirtualEntry() {}

const BSResource::ID &MasterTexture::IDToVirtualEntry::QKey() const {
    return ID;
}

MasterTexture::VirtualToPhysicalEntry::VirtualToPhysicalEntry(const BSResource::ID &arID) : ID(arID), uiRefCount(0), pEntry(0),
                                                              uiPriority(0x7FFFFFFF), uiLastPrefetchFrame(0) {}

MasterTexture::PhysicalEntry *MasterTexture::AllocateEntry() {
    MasterTexture::PhysicalEntry *pFree2 = pFree;
    if (pFree2) {
        MasterTexture::PhysicalEntry *pRight = pFree2->pRight;
        if (pRight == pFree2) {
            pFree = 0;
        } else {
            pFree = pRight;
            pRight->pLeft = pFree2->pLeft;
            pFree2->pLeft->pRight = pRight;
        }
        pFree2->pRight = 0;
        pFree2->pLeft = 0;
        pFree2->uiPinCount = 0;
        pFree2->uiReadComplete = 1;
        ++uiUsedSlices;
    }
    return pFree2;
}

void MasterTexture::RemoveFromLRU(MasterTexture::PhysicalEntry *apEntry) {
    MasterTexture::PhysicalEntry *pRight = apEntry->pRight;
    if (pRight) {
        if (pRight == apEntry) {
            pLRU = 0;
        } else {
            if (pLRU == apEntry)
                pLRU = pRight;
            pRight->pLeft = apEntry->pLeft;
            apEntry->pLeft->pRight = pRight;
        }
        apEntry->pRight = 0;
        apEntry->pLeft = 0;
    }
}

void MasterTexture::PushMRU(MasterTexture::PhysicalEntry *apEntry) {
    if (pLRU) {
        apEntry->pRight = pLRU;
        apEntry->pLeft = pLRU->pLeft;
        pLRU->pLeft->pRight = apEntry;
        pLRU->pLeft = apEntry;
    } else {
        apEntry->pRight = apEntry;
        apEntry->pLeft = apEntry;
        pLRU = apEntry;
    }
}

void MasterTexture::PushLRU(MasterTexture::PhysicalEntry *apEntry) {
    if (pLRU) {
        apEntry->pRight = pLRU;
        apEntry->pLeft = pLRU->pLeft;
        pLRU->pLeft->pRight = apEntry;
        pLRU->pLeft = apEntry;
    } else {
        apEntry->pRight = apEntry;
        apEntry->pLeft = apEntry;
    }
    pLRU = apEntry;
}

unsigned int MasterTexture::GetVirtualTextureIndex(const BSResource::ID &arID) {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autoLock(Lock);
    return GetVirtualIndex(arID, true);
}

unsigned int MasterTexture::QUsedSlices() const {
    return uiUsedSlices;
}

MasterTextureDB::Entry::Entry(const MasterTextureDB::Entry &arRhs) : Key(arRhs.Key), pValue(arRhs.pValue) {}

MasterTextureDB::Entry::Entry(const Info &arKey, MasterTexture *apValue) {
    Key.uiWidth = arKey.uiWidth;
    Key.uiHeight = arKey.uiHeight;
    Key.uiFormat = arKey.uiFormat;
    unsigned int uiUserKey = arKey.uiUserKey;
    pValue = apValue;
    Key.uiUserKey = uiUserKey;
}

MasterTextureDB::Entry::~Entry() {}

const MasterTextureDB::Entry &MasterTextureDB::Entry::operator=(const MasterTextureDB::Entry &arRhs) {
    Key = arRhs.Key;
    pValue = arRhs.pValue;
    return *this;
}

const Info &MasterTextureDB::Entry::QKey() const {
    return Key;
}

Texture *Create(const Info &arInfo, unsigned int auiRequiredSlices) {
    return MasterTextureDB::QInstance().Create(arInfo, auiRequiredSlices);
}

Texture *GetTextureArray(const Info &arInfo, unsigned int uiSliceCount) {
    return MasterTextureDB::QInstance().GetOrCreate(arInfo, uiSliceCount);
}

void RemoveFromMasterDB(const Info &arInfo, MasterTexture *apTexture) {
    MasterTextureDB::QInstance().RemoveAt(arInfo, apTexture);
}

void AddToPendingMappings(MasterTexture *apTexture) {
    MasterTextureDB::QInstance().AddToPendingMappings(apTexture);
}

void DumpMasterDBContents() {
    MasterTextureDB::QInstance().DumpContents();
}

void UpdateMappings() {
    MasterTextureDB::QInstance().UpdateMappings();
}

StaticTexture::~StaticTexture() {}

}  // namespace BSTextureArray
