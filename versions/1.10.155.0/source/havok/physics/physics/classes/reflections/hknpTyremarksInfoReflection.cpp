#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/tyremarks/hknptyremarksinfo.h"

extern hkClass hknpTyremarkPointClass;
extern hkClass hknpTyremarksInfoClass;
extern hkClass hknpTyremarksWheelClass;

const hkClass &hknpTyremarkPoint::staticClass() {
    return hknpTyremarkPointClass;
}

const hkClass &hknpTyremarksInfo::staticClass() {
    return hknpTyremarksInfoClass;
}

const hkClass &hknpTyremarksWheel::staticClass() {
    return hknpTyremarksWheelClass;
}
