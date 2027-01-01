#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/extensions/actions/hknpaction.h"

extern hkClass hknpActionClass;
extern hkClass hknpArrayActionClass;
extern hkClass hknpBinaryActionClass;
extern hkClass hknpUnaryActionClass;

const hkClass &hknpAction::staticClass() {
    return hknpActionClass;
}

const hkClass &hknpArrayAction::staticClass() {
    return hknpArrayActionClass;
}

const hkClass &hknpBinaryAction::staticClass() {
    return hknpBinaryActionClass;
}

const hkClass &hknpUnaryAction::staticClass() {
    return hknpUnaryActionClass;
}
