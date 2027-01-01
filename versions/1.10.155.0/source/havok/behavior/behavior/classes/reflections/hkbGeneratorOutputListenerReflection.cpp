#include "havok/behavior/behavior/generator/hkbgeneratoroutputlistener.h"
#include "havok/common/base/reflection/hkclass.h"

extern const hkClass hkbGeneratorOutputListenerClass;
extern const hkClass hkReferencedObjectClass;

const hkClass hkbGeneratorOutputListenerClass(
    "hkbGeneratorOutputListener",
    &hkReferencedObjectClass,
    sizeof(hkbGeneratorOutputListener),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkbGeneratorOutputListener::staticClass() {
    return hkbGeneratorOutputListenerClass;
}
