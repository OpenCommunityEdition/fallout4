#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialpalette.h"

extern hkClass hknpMaterialPaletteClass;

const hkClass &hknpMaterialPalette::staticClass() {
    return hknpMaterialPaletteClass;
}
