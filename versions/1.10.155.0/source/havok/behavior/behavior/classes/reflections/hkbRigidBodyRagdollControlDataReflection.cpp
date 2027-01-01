#include "havok/behavior/behavior/modifier/ragdoll/hkbrigidbodyragdollcontroldata.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbKeyFrameControlDataClass;
extern hkClass hkbRigidBodyRagdollControlDataClass;

const hkClass &hkbKeyFrameControlData::staticClass() {
    return hkbKeyFrameControlDataClass;
}

const hkClass &hkbRigidBodyRagdollControlData::staticClass() {
    return hkbRigidBodyRagdollControlDataClass;
}
