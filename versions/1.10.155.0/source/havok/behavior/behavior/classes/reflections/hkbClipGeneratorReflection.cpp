#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/generator/clip/hkbclipgenerator.h"

extern hkClass hkbClipTriggerClass;
extern hkClass hkbClipTriggerArrayClass;
extern hkClass hkbClipGeneratorClass;
extern hkClass hkbClipGeneratorEchoClass;

const hkClass &hkbClipGenerator::Echo::staticClass() {
    return hkbClipGeneratorEchoClass;
}

const hkClass &hkbClipGenerator::staticClass() {
    return hkbClipGeneratorClass;
}

const hkClass &hkbClipTrigger::staticClass() {
    return hkbClipTriggerClass;
}

const hkClass &hkbClipTriggerArray::staticClass() {
    return hkbClipTriggerArrayClass;
}
