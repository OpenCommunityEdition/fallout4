// The inline functions and templates of headers that the original's compiler wrote out for Expression.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/tesforms/gameplay/expression.h"
#include "shared/tesforms/gameplay/genericstack.h"
#include "shared/tesforms/gameplay/tesscriptshared.h"

template Stack<ExpressionOperand, 32>::Stack();
template Stack<EXPRESSION_OPERATORS, 64>::Stack();
template int Stack<ExpressionOperand, 32>::empty();
template int Stack<EXPRESSION_OPERATORS, 64>::empty();
template int Stack<EXPRESSION_OPERATORS, 64>::full();
template ExpressionOperand Stack<ExpressionOperand, 32>::pop();
template EXPRESSION_OPERATORS Stack<EXPRESSION_OPERATORS, 64>::pop();
template void Stack<ExpressionOperand, 32>::push(ExpressionOperand);
template void Stack<EXPRESSION_OPERATORS, 64>::push(EXPRESSION_OPERATORS);
template void Stack<ExpressionOperand, 32>::reset();
template void Stack<EXPRESSION_OPERATORS, 64>::reset();
