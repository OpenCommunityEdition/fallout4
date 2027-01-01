#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"

extern hkClass hknpMaterialLibraryClass;

const hkClass &hknpMaterialLibrary::staticClass() {
    return hknpMaterialLibraryClass;
}
