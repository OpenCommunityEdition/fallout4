#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/utilities/utils/hkbassetloader.h"

extern hkClass hkbAssetBundleStringDataClass;
extern hkClass hkbAssetBundleClass;

const hkClass &hkbAssetBundle::staticClass() {
    return hkbAssetBundleClass;
}

const hkClass &hkbAssetBundleStringData::staticClass() {
    return hkbAssetBundleStringDataClass;
}
