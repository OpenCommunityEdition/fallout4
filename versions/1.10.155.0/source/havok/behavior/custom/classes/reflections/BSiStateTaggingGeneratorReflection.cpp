#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/custom/generator/bsistatetagging/bsistatetagginggenerator.h"

extern hkClass BSiStateTaggingGeneratorClass;
extern hkClass BSiStateTaggingStateListenerClass;

const hkClass &BSiStateTaggingGenerator::staticClass() {
    return BSiStateTaggingGeneratorClass;
}

const hkClass &BSiStateTaggingStateListener::staticClass() {
    return BSiStateTaggingStateListenerClass;
}
