#include "shared/sharedenums.h"
#include "shared/tesforms/gameplay/expression.h"

CExpression::~CExpression() {}

void CExpression::SetError(EXPRESSION_ERROR errorCode) {
    m_ExpressionError = errorCode;
}
