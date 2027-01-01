#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"

extern hkClass hknpBodyClass;
extern hkClass hknpBodyCinfoClass;

const hkClass &hknpBody::staticClass() {
    return hknpBodyClass;
}

const hkClass &hknpBodyCinfo::staticClass() {
    return hknpBodyCinfoClass;
}
