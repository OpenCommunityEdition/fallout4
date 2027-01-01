#include "havok/common/base/math/vector/hkpackedvector3.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkPackedVector3Class;
extern hkClass hkPackedVector8_3Class;

const hkClass &hkPackedVector3::staticClass() {
    return hkPackedVector3Class;
}

const hkClass &hkPackedVector8_3::staticClass() {
    return hkPackedVector8_3Class;
}
