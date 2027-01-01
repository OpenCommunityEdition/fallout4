#include "bsmain/bstexturearray.h"
#include "bsmain/bstexturearray.local.h"
#include "bsresource/bsresourceid.h"

namespace BSTextureArray {

PagerType::~PagerType() {}

MasterTexture::IDToVirtualEntry::IDToVirtualEntry() : uiVirtualIndex(0xFFFFFFFF) {}

MasterTexture::IDToVirtualEntry::~IDToVirtualEntry() {}

const BSResource::ID &MasterTexture::IDToVirtualEntry::QKey() const {
    return ID;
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

unsigned int MasterTexture::QUsedSlices() const {
    return uiUsedSlices;
}

MasterTextureDB::Entry::Entry(const MasterTextureDB::Entry &arRhs) : Key(arRhs.Key), pValue(arRhs.pValue) {}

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
