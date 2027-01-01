#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyquality.h"

extern hkClass hknpBodyQualityClass;

const hkClass &hknpBodyQuality::staticClass() {
    return hknpBodyQualityClass;
}
