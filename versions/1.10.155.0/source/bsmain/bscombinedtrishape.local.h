#pragma once
#include "bsmain/bscombinedtrishape.h"

namespace BSCombinedTriShapeUtil {

struct CombineObjectsMaterialHandle {
    unsigned int uiRefCount;  // 0x0
    BSCombinedTriShape::CombineObjectsMaterial * Data;  // 0x8
};

}  // namespace BSCombinedTriShapeUtil
