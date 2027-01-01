#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/utils/hkbcompiledexpressionset.h"

extern hkClass hkbCompiledExpressionSetClass;
extern hkClass hkbCompiledExpressionSetTokenClass;

const hkClass &hkbCompiledExpressionSet::Token::staticClass() {
    return hkbCompiledExpressionSetTokenClass;
}

const hkClass &hkbCompiledExpressionSet::staticClass() {
    return hkbCompiledExpressionSetClass;
}
