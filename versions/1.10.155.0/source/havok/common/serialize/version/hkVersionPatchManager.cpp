#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/data/dict/hkdataobjectdict.h"
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/common/serialize/data/hkdataobjectimpl.h"
#include "havok/common/serialize/version/hkversionpatchmanager.h"
#include "havok/common/serialize/version/hkversionpatchmanager.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/reflection/registry/hkclassnameregistry.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/serialize/util/hkbuiltintyperegistry.h"

hkResult applyPatchesFinally(hkDataWorld &, const hkArray<const hkVersionPatchManager::PatchInfo *, hkContainerHeapAllocator> &);
class Dummy;

hkDefaultClassWrapper::hkDefaultClassWrapper(const hkClassNameRegistry *apClassNameRegistry) {
    hkClassNameRegistry *pClassNameRegistry = const_cast<hkClassNameRegistry *>(apClassNameRegistry);
    if (!apClassNameRegistry)
        pClassNameRegistry = hkSingleton<hkBuiltinTypeRegistry>::s_instance->getClassNameRegistry();
    m_nameReg = pClassNameRegistry;
}

hkDataClassImpl *hkDefaultClassWrapper::wrapClass(hkDataWorld *world, const char *typeName) {
    hkDataClassImpl *clsImpl = world->findClass(typeName);
    if (clsImpl)
        return clsImpl;
    const hkClass *klass = const_cast<hkClassNameRegistry *>(m_nameReg.val())->getClassByName(typeName);
    if (!klass)
        return 0;
    if (world->getType() == hkDataWorld::TYPE_DICTIONARY)
        return static_cast<hkDataWorldDict *>(world)->wrapClass(*klass);
    return 0;
}

hkVersionPatchManager::UidFromClassVersion::~UidFromClassVersion() {
    for (Dummy *it = m_cachedNames.getIterator(); m_cachedNames.isValid(it); it = m_cachedNames.getNext(it))
        hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), m_cachedNames.getValue(it));
}

const char *hkVersionPatchManager::UidFromClassVersion::getName(unsigned __int64 aiValue) const {
    return m_names[static_cast<int>(static_cast<unsigned int>(aiValue))];
}

int hkVersionPatchManager::UidFromClassVersion::getVersion(unsigned __int64 aiValue) const {
    return aiValue >> 32;
}

void hkVersionPatchManager::clearPatches() {
    reinterpret_cast<hkArrayBase<const void *> *>(&m_patchInfos)->clear();
    m_patchIndexFromUid.clear();
    delete m_uidFromClassVersion;
    m_uidFromClassVersion = new hkVersionPatchManager::UidFromClassVersion;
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

hkResult hkVersionPatchManager::applyPatchesDebug(hkDataWorld &apArg3) const {
    return applyPatchesFinally(apArg3, m_patchInfos);
}
