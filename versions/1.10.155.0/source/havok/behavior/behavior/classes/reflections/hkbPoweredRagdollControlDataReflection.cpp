#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/modifier/ragdoll/hkbpoweredragdollcontroldata.h"

extern const hkClass hkbPoweredRagdollControlDataClass;
extern const hkTypeInfo hkbPoweredRagdollControlDataTypeInfo;

const hkClass &hkbPoweredRagdollControlData::staticClass() {
    return hkbPoweredRagdollControlDataClass;
}

static void finishLoadedObjecthkbPoweredRagdollControlData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbPoweredRagdollControlData(f);
}

static void cleanupLoadedObjecthkbPoweredRagdollControlData(void *p) {
    static_cast<hkbPoweredRagdollControlData *>(p)->~hkbPoweredRagdollControlData();
}

const hkTypeInfo hkbPoweredRagdollControlDataTypeInfo(
    "hkbPoweredRagdollControlData",
    "!hkbPoweredRagdollControlData",
    finishLoadedObjecthkbPoweredRagdollControlData,
    cleanupLoadedObjecthkbPoweredRagdollControlData,
    0,
    sizeof(hkbPoweredRagdollControlData));
