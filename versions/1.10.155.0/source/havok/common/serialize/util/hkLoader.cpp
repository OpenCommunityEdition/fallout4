#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/base/reflection/registry/hktypeinforegistry.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"
#include "havok/source/common/serialize/util/hkloader.h"
#include "havok/source/common/serialize/util/hkrootlevelcontainer.h"

extern hkClass hkRootLevelContainerClass;

hkRootLevelContainer *hkLoader::load(const char *apString, hkTypeInfoRegistry *apTypeInfoRegistry) {
    return static_cast<hkRootLevelContainer *>(load(apString, hkRootLevelContainerClass, apTypeInfoRegistry));
}

hkRootLevelContainer *hkLoader::load(hkStreamReader *apStreamReader, hkTypeInfoRegistry *apTypeInfoRegistry) {
    return static_cast<hkRootLevelContainer *>(load(apStreamReader, hkRootLevelContainerClass, apTypeInfoRegistry));
}
