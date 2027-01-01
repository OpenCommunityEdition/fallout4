#include <string.h>
#include "bscore/bsstring.h"
#include "bscore/newoverloads.inl"
#include "shared/sharedenums.h"
#include "shared/tesforms/gameplay/expression.h"
#include "shared/tesforms/gameplay/genericstack.h"
#include "shared/tesforms/gameplay/tesscriptshared.h"

extern SCRIPT_OPERATOR scriptOperators[16];

namespace TESScript {

bool IsAnInteger(char *apStr) {
    bool bresult = false;
    if (apStr) {
        char ch = *apStr++;
        if ((ch >= '0' && ch <= '9') || ch == '-') {
            char iValue = *apStr;
            if (iValue || ch != '-') {
                ++apStr;
                bresult = true;
                while (bresult && iValue) {
                    if (iValue < '0' || iValue > '9')
                        bresult = false;
                    iValue = *apStr++;
                }
            }
        }
    }
    return bresult;
}

bool IsAFloat(char *apStr) {
    bool bresult = false;
    if (apStr && ((*apStr >= '0' && *apStr <= '9') || *apStr == '-' || *apStr == '.') && (apStr[1] || (*apStr != '-' && *apStr != '.'))) {
        bresult = true;
        bool dot = *apStr == '.';
        char ch = apStr[1];
        apStr += 2;
        while (ch && bresult) {
            if ((ch >= '0' && ch <= '9') || (ch == '.' && !dot)) {
                dot = ch == '.';
                ch = *apStr++;
            } else {
                bresult = false;
            }
        }
    }
    return bresult;
}

}  // namespace TESScript

CExpression::CExpression() {
    m_ExpressionError = ERROR_EXPRESSION_NOERROR;
}

CExpression::~CExpression() {}

void CExpression::SetError(EXPRESSION_ERROR errorCode) {
    m_ExpressionError = errorCode;
}

char *CExpression::InfixToPostfix(char *apInfix, unsigned int &auiSize) {
    m_charStack.reset();
    m_operandStack.reset();
    m_ExpressionError = ERROR_EXPRESSION_NOERROR;
    char *pfptr = m_Infix;
    *pfptr = '(';
    char *ifptr = &pfptr[1];
    ourMemcpy(ifptr, apInfix, auiSize);
    ifptr += auiSize;
    char *pcString = m_Infix;
    *ifptr++ = ')';
    *ifptr = '\0';
    char *output = m_Postfix;
    *output = '\0';
    bool bPrevWasValue = false;
    unsigned int uiSize;
    do {
        char token[64];
        EXPRESSION_OPERATORS eNewOperator = EXP_COUNT;
        uiSize = GetNextToken(&pcString, token, eNewOperator, false, 0);
        int current;
        if (uiSize) {
            current = eNewOperator;
            if (current < 16) {
                switch (current) {
                case 0:
                    if (m_charStack.full()) {
                        m_ExpressionError = ERROR_EXPRESSION_STACKOVERFLOW;
                        return 0;
                    }
                    m_charStack.push(EXP_LEFTPAREN);
                    break;
                case 1: {
                    if (m_charStack.empty()) {
                        m_ExpressionError = ERROR_EXPRESSION_SYNTAX;
                        return 0;
                    }
                    EXPRESSION_OPERATORS eOperator = m_charStack.pop();
                    while (eOperator) {
                        *output++ = ' ';
                        char *op = scriptOperators[eOperator].pOperator;
                        unsigned __int64 iLen = BSstrlen(op);
                        ourMemcpy(output, op, iLen);
                        output += iLen;
                        eOperator = m_charStack.pop();
                    }
                    break;
                }
                case 10:
                    if (!bPrevWasValue)
                        current = 15;
                default:
                    if (!m_charStack.empty()) {
                        int incoming = current;
                        while (!m_charStack.empty()) {
                            EXPRESSION_OPERATORS popped = m_charStack.pop();
                            if (scriptOperators[popped].cPrecedence < scriptOperators[incoming].cPrecedence) {
                                m_charStack.push(popped);
                                break;
                            }
                            *output++ = ' ';
                            char *otherOp = scriptOperators[popped].pOperator;
                            unsigned __int64 size = BSstrlen(otherOp);
                            ourMemcpy(output, otherOp, size);
                            output += size;
                        }
                    }
                    if (m_charStack.full()) {
                        m_ExpressionError = ERROR_EXPRESSION_STACKOVERFLOW;
                        return 0;
                    }
                    m_charStack.push(static_cast<EXPRESSION_OPERATORS>(current));
                    break;
                }
            } else {
                *output++ = ' ';
                ourMemcpy(output, token, uiSize);
                output += uiSize;
            }
        } else {
            current = eNewOperator;
        }
        if (current == 16) {
            bPrevWasValue = true;
        } else if (current >= 2 && current <= 15)
            bPrevWasValue = false;
    } while (uiSize);
    *output = '\0';
    if (!m_charStack.empty()) {
        m_ExpressionError = ERROR_EXPRESSION_SYNTAX;
        return 0;
    }
    auiSize = output - m_Postfix;
    return m_Postfix;
}

EXPRESSION_OPERATORS CExpression::GetOperator(char *apOperator) {
    unsigned __int64 iLen = BSstrlen(apOperator);
    for (int i = 0; i < 16; ++i) {
        if (!strncmp(scriptOperators[i].pOperator, apOperator, iLen))
            return static_cast<EXPRESSION_OPERATORS>(i);
    }
    return EXP_COUNT;
}
