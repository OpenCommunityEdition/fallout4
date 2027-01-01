#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"

extern hkClass hknpBodyQualityLibraryClass;

const hkClass &hknpBodyQualityLibrary::staticClass() {
    return hknpBodyQualityLibraryClass;
}
