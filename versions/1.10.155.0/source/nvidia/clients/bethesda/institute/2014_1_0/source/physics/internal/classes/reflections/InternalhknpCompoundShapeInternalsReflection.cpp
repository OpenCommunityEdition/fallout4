#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h"

extern hkClass hknpStaticCompoundShapeTreeClass;
extern hkClass hknpDynamicCompoundShapeTreeClass;
extern hkClass hknpStaticCompoundShapeDataClass;
extern hkClass hknpDynamicCompoundShapeDataClass;
extern hkClass hknpCompoundShapeInternalsKeyMaskClass;

const hkClass &hknpCompoundShapeInternalsKeyMask::staticClass() {
    return hknpCompoundShapeInternalsKeyMaskClass;
}

const hkClass &hknpDynamicCompoundShapeData::staticClass() {
    return hknpDynamicCompoundShapeDataClass;
}

const hkClass &hknpDynamicCompoundShapeTree::staticClass() {
    return hknpDynamicCompoundShapeTreeClass;
}

const hkClass &hknpStaticCompoundShapeData::staticClass() {
    return hknpStaticCompoundShapeDataClass;
}

const hkClass &hknpStaticCompoundShapeTree::staticClass() {
    return hknpStaticCompoundShapeTreeClass;
}
