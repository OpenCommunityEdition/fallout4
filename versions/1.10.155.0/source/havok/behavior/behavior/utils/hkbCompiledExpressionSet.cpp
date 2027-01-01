#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/behavior/behavior/utils/hkbcompiledexpressionset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"

int hkbCompiledExpressionSet::getPrecedence(hkbCompiledExpressionSet::Token::Operator op) {
    switch (op) {
    case Token::OP_RAND01:
    case Token::OP_SIN:
    case Token::OP_COS:
    case Token::OP_ASIN:
    case Token::OP_ACOS:
    case Token::OP_SQRT:
    case Token::OP_FABS:
    case Token::OP_CEIL:
    case Token::OP_FLOOR:
    case Token::OP_SQRTINV:
    case Token::OP_POW:
    case Token::OP_MAX2:
    case Token::OP_MIN2:
    case Token::OP_RANDRANGE:
    case Token::OP_ATAN2:
    case Token::OP_CLAMP:
    case Token::OP_DEG2RAD:
    case Token::OP_RAD2DEG:
    case Token::OP_COSD:
    case Token::OP_SIND:
    case Token::OP_ACOSD:
    case Token::OP_ASIND:
    case Token::OP_ATAN2D:
    case Token::OP_SIGN:
    case Token::OP_LERP:
    case Token::OP_CLERP:
    case Token::OP_COND:
        return 6;
    case Token::OP_LOGICAL_NOT:
    case Token::OP_UNARY_MINUS:
    case Token::OP_UNARY_PLUS:
        return 5;
    case Token::OP_MUL:
    case Token::OP_DIV:
    case Token::OP_MOD:
        return 4;
    case Token::OP_ADD:
    case Token::OP_SUB:
        return 3;
    case Token::OP_LOGICAL_OR:
    case Token::OP_LOGICAL_AND:
        return 2;
    case Token::OP_EQ:
    case Token::OP_NEQ:
    case Token::OP_LT:
    case Token::OP_GT:
    case Token::OP_LEQ:
    case Token::OP_GEQ:
        return 1;
    default:
        return -1;
    }
}

bool hkbCompiledExpressionSet::isOperatorLeftAssociative(hkbCompiledExpressionSet::Token::Operator op) {
    switch (op) {
    case Token::OP_RAND01:
    case Token::OP_LOGICAL_NOT:
    case Token::OP_UNARY_MINUS:
    case Token::OP_UNARY_PLUS:
    case Token::OP_SIN:
    case Token::OP_COS:
    case Token::OP_ASIN:
    case Token::OP_ACOS:
    case Token::OP_SQRT:
    case Token::OP_FABS:
    case Token::OP_CEIL:
    case Token::OP_FLOOR:
    case Token::OP_SQRTINV:
    case Token::OP_POW:
    case Token::OP_MAX2:
    case Token::OP_MIN2:
    case Token::OP_RANDRANGE:
    case Token::OP_ATAN2:
    case Token::OP_CLAMP:
    case Token::OP_DEG2RAD:
    case Token::OP_RAD2DEG:
    case Token::OP_COSD:
    case Token::OP_SIND:
    case Token::OP_ACOSD:
    case Token::OP_ASIND:
    case Token::OP_ATAN2D:
    case Token::OP_SIGN:
    case Token::OP_LERP:
    case Token::OP_CLERP:
    case Token::OP_COND:
        return false;
    case Token::OP_MUL:
    case Token::OP_DIV:
    case Token::OP_ADD:
    case Token::OP_SUB:
    case Token::OP_LOGICAL_OR:
    case Token::OP_LOGICAL_AND:
    case Token::OP_EQ:
    case Token::OP_NEQ:
    case Token::OP_LT:
    case Token::OP_GT:
    case Token::OP_LEQ:
    case Token::OP_GEQ:
    case Token::OP_MOD:
        return true;
    }
    return false;
}

bool hkbCompiledExpressionSet::isTokenFunction(hkbCompiledExpressionSet::Token::Operator formType) {
    if (static_cast<unsigned int>(formType) > 43)
        return false;
    if (formType == Token::OP_RAND01 || (formType >= Token::OP_SIN && formType <= Token::OP_SQRTINV) || (formType >= Token::OP_POW
        && formType <= Token::OP_CLAMP) || (formType >= Token::OP_DEG2RAD && formType <= Token::OP_COND))
        return true;
    return false;
}

void hkbCompiledExpressionSet::getVariables(hkPointerMap<int, bool, hkContainerHeapAllocator> &variables) const {
    int numTokens = m_rpn.getSize();
    for (int i = 0; i < numTokens; ++i) {
        if (m_rpn[i].m_type.val() == 3)
            variables.insert(static_cast<int>(m_rpn[i].m_data), true);
    }
}
