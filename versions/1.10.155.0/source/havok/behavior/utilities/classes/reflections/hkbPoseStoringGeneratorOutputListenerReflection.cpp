#include "havok/behavior/utilities/generator/listener/hkbposestoringgeneratoroutputlistener.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbPoseStoringGeneratorOutputListenerClass;
extern hkClass hkbPoseStoringGeneratorOutputListenerStoredPoseClass;

const hkClass &hkbPoseStoringGeneratorOutputListener::StoredPose::staticClass() {
    return hkbPoseStoringGeneratorOutputListenerStoredPoseClass;
}

const hkClass &hkbPoseStoringGeneratorOutputListener::staticClass() {
    return hkbPoseStoringGeneratorOutputListenerClass;
}
