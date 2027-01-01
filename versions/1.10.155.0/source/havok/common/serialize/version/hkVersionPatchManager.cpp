#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/serialize/version/hkversionpatchmanager.h"
#include "havok/common/serialize/version/hkversionpatchmanager.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/reflection/registry/hkclassnameregistry.h"
#include "havok/source/common/serialize/util/hkbuiltintyperegistry.h"

hkDefaultClassWrapper::hkDefaultClassWrapper(const hkClassNameRegistry *apClassNameRegistry) {
    hkClassNameRegistry *pClassNameRegistry = const_cast<hkClassNameRegistry *>(apClassNameRegistry);
    if (!apClassNameRegistry)
        pClassNameRegistry = hkSingleton<hkBuiltinTypeRegistry>::s_instance->getClassNameRegistry();
    m_nameReg = pClassNameRegistry;
}

const char *hkVersionPatchManager::UidFromClassVersion::getName(unsigned __int64 aiValue) const {
    return m_names[static_cast<int>(static_cast<unsigned int>(aiValue))];
}

int hkVersionPatchManager::UidFromClassVersion::getVersion(unsigned __int64 aiValue) const {
    return aiValue >> 32;
}

const hkArray<const hkVersionPatchManager::PatchInfo *, hkContainerHeapAllocator> &hkVersionPatchManager::getPatches() const {
    return m_patchInfos;
}

unsigned __int64 hkVersionPatchManager::getUid(const char *apString, int aiValue) const {
    return m_uidFromClassVersion->get(apString, aiValue);
}

const char *hkVersionPatchManager::getClassName(unsigned __int64 aiValue) const {
    return m_uidFromClassVersion->getName(aiValue);
}

int hkVersionPatchManager::getClassVersion(unsigned __int64 aiValue) const {
    return m_uidFromClassVersion->getVersion(aiValue);
}

bool UidItem::operator<(UidItem aUidItem) const {
    return patchIndex < aUidItem.patchIndex;
}

bool UidItem::operator==(UidItem aUidItem) const {
    return uid == aUidItem.uid;
}
