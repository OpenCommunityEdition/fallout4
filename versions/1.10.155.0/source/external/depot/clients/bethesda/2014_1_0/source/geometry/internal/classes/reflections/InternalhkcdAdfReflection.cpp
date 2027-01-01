#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/datastructures/adf/hkcdadf.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkcdAdfClass;

const hkClass &hkcdAdf::staticClass() {
    return hkcdAdfClass;
}
