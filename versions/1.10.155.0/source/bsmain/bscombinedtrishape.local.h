#pragma once
#include "bsmain/bscombinedtrishape.h"

namespace BSCombinedTriShapeUtil {

struct CombineObjectsMaterialHandle {
    unsigned int uiRefCount;
    BSCombinedTriShape::CombineObjectsMaterial *Data;
};

}  // namespace BSCombinedTriShapeUtil
