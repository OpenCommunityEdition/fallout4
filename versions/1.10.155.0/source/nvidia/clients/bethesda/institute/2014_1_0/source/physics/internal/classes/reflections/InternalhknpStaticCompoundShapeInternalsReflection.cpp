#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/internal/collide/shape/composite/compound/static/hknpstaticcompoundshapeinternals.h"

extern hkClass hknpStaticCompoundShapeInternalsClass;
extern hkClass hknpStaticCompoundShapeKeyMaskClass;

const hkClass &hknpStaticCompoundShapeInternals::staticClass() {
    return hknpStaticCompoundShapeInternalsClass;
}

const hkClass &hknpStaticCompoundShapeKeyMask::staticClass() {
    return hknpStaticCompoundShapeKeyMaskClass;
}
