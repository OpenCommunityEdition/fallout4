#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/serialize/version/hkversionpatchmanager.h"
#include "havok/common/serialize/version/hkversionpatchmanager.local.h"
#include "havok/source/common/base/container/array/hkarray.h"

const hkArray<const hkVersionPatchManager::PatchInfo *, hkContainerHeapAllocator> &hkVersionPatchManager::getPatches() const {
    return m_patchInfos;
}

bool UidItem::operator==(UidItem aUidItem) const {
    return uid == aUidItem.uid;
}
