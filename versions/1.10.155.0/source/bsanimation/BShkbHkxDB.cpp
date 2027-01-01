#include "bsanimation/bshkbhkxdb.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/serialize/util/hkloader.h"

extern BSFixedString hkxDBDataName;
extern BSFixedString ProjecthkxDBDataName;

SettingT<INISettingCollection> sHkxDBNameContextPrefixS("sHkxDBNameContextPrefix:Animation", "meshes\\");

namespace BShkbHkxDBUtils {

bool IsHkxDerivativeDBData(const BSFixedString &arDBData) {
    return arDBData == hkxDBDataName || arDBData == ProjecthkxDBDataName;
}

}  // namespace BShkbHkxDBUtils

namespace BShkbHkxDB {

hkxDBData::hkxDBData() : pContainer(0) {}

void hkxDBData::ReleaseContainer() {
    pContainer = 0;
}

}  // namespace BShkbHkxDB
