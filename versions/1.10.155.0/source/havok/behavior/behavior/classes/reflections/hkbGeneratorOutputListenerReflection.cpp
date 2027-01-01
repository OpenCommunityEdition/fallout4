#include "havok/behavior/behavior/generator/hkbgeneratoroutputlistener.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbGeneratorOutputListenerClass;

const hkClass &hkbGeneratorOutputListener::staticClass() {
    return hkbGeneratorOutputListenerClass;
}
