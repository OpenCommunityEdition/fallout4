#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/system/io/istream/hkistream.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/reflection/registry/hktypeinforegistry.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"
#include "havok/source/common/serialize/util/hkbuiltintyperegistry.h"
#include "havok/source/common/serialize/util/hkloader.h"
#include "havok/source/common/serialize/util/hkrootlevelcontainer.h"

extern hkClass hkRootLevelContainerClass;

hkRootLevelContainer *hkLoader::load(const char *apString) {
    hkTypeInfoRegistry *pTypeInfoRegistry = hkSingleton<hkBuiltinTypeRegistry>::s_instance->getTypeInfoRegistry();
    hkRootLevelContainer *pLoad = load(apString, pTypeInfoRegistry);
    return pLoad;
}

hkRootLevelContainer *hkLoader::load(hkStreamReader *apStreamReader) {
    hkTypeInfoRegistry *pTypeInfoRegistry = hkSingleton<hkBuiltinTypeRegistry>::s_instance->getTypeInfoRegistry();
    hkRootLevelContainer *pLoad = load(apStreamReader, pTypeInfoRegistry);
    return pLoad;
}

hkRootLevelContainer *hkLoader::load(const char *apString, hkTypeInfoRegistry *apTypeInfoRegistry) {
    return static_cast<hkRootLevelContainer *>(load(apString, hkRootLevelContainerClass, apTypeInfoRegistry));
}

hkRootLevelContainer *hkLoader::load(hkStreamReader *apStreamReader, hkTypeInfoRegistry *apTypeInfoRegistry) {
    return static_cast<hkRootLevelContainer *>(load(apStreamReader, hkRootLevelContainerClass, apTypeInfoRegistry));
}

void *hkLoader::load(const char *apString, const hkClass &arClass) {
    hkTypeInfoRegistry *pTypeInfoRegistry = hkSingleton<hkBuiltinTypeRegistry>::s_instance->getTypeInfoRegistry();
    void *pLoad = load(apString, arClass, pTypeInfoRegistry);
    return pLoad;
}

void *hkLoader::load(hkStreamReader *apStreamReader, const hkClass &arClass) {
    hkTypeInfoRegistry *pTypeInfoRegistry = hkSingleton<hkBuiltinTypeRegistry>::s_instance->getTypeInfoRegistry();
    void *pLoad = load(apStreamReader, arClass, pTypeInfoRegistry);
    return pLoad;
}

void *hkLoader::load(const char *apString, const hkClass &arClass, hkTypeInfoRegistry *apTypeInfoRegistry) {
    hkIstream kIstream(apString);
    return kIstream.isOk() ? load(kIstream.getStreamReader(), arClass, apTypeInfoRegistry) : 0;
}
