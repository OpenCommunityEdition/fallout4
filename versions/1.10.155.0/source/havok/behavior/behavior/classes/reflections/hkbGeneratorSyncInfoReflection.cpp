#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h"

extern hkClass hkbGeneratorSyncInfoClass;
extern hkClass hkbGeneratorSyncInfoSyncPointClass;
extern hkClass hkbGeneratorSyncInfoActiveIntervalClass;
extern hkClass hkbReferencedGeneratorSyncInfoClass;

const hkClass &hkbGeneratorSyncInfo::SyncPoint::staticClass() {
    return hkbGeneratorSyncInfoSyncPointClass;
}

const hkClass &hkbGeneratorSyncInfo::ActiveInterval::staticClass() {
    return hkbGeneratorSyncInfoActiveIntervalClass;
}

const hkClass &hkbGeneratorSyncInfo::staticClass() {
    return hkbGeneratorSyncInfoClass;
}

const hkClass &hkbReferencedGeneratorSyncInfo::staticClass() {
    return hkbReferencedGeneratorSyncInfoClass;
}
