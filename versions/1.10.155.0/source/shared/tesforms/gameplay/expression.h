#pragma once
#include "shared/sharedenums.h"
#include "shared/tesforms/gameplay/genericstack.h"
#include "shared/tesforms/gameplay/tesscriptshared.h"

class Script;
class ScriptLocals;
class TESObjectREFR;
struct ExpressionOperand;

struct ExpressionOperand {
    char Type;
    union {
        int eoLong;
        float eoDouble;
    };
};

class CExpression {
    void SetError(EXPRESSION_ERROR errorCode);
public:
    CExpression();
    ~CExpression();
    char *InfixToPostfix(char *apInfix, unsigned int &auiSize);
    unsigned int GetNextToken(char **appInput, char *apToken, EXPRESSION_OPERATORS &aeOperator, bool abEndian, char **apScriptData);
    EXPRESSION_OPERATORS GetOperator(char *apOperator);
    float Eval(const char *sptr, TESObjectREFR *apFunctionOwner, TESObjectREFR *apContainer, Script *script, ScriptLocals *scriptLocals,
               int postfixSize, bool abEndian);
    EXPRESSION_ERROR ExpressionError() { return m_ExpressionError; }
private:
    EXPRESSION_ERROR m_ExpressionError;
    char m_Infix[512];
    char m_Postfix[512];
    Stack<EXPRESSION_OPERATORS, 64> m_charStack;
    Stack<ExpressionOperand, 32> m_operandStack;
};
