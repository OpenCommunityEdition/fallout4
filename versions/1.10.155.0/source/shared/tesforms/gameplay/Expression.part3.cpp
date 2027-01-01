#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <stdlib.h>

// @f4 0x1404c4d30
// CExpression::GetNextToken   expression.cpp:369
namespace f4m_1404c4d40 {
enum EXPRESSION_OPERATORS : int
{
    EO_OPEN_GROUP,
    EO_CLOSE_GROUP,
    EO_LOGICAL_AND,
    EO_LOGICAL_OR,
    EO_LESS_EQUAL,
    EO_LESS,
    EO_GREATER_EQUAL,
    EO_GREATER,
    EO_EQUAL,
    EO_NOT_EQUAL,
    EO_SUBTRACT,
    EO_ADD,
    EO_MULTIPLY,
    EO_DIVIDE,
    EO_MODULO,
    EO_NEGATE,
    EO_OPERAND,
    EO_COUNT = EO_OPERAND
};

enum EXPRESSION_ERROR : int
{
    EE_NONE = 0,
    EE_STACK_OVERFLOW = 2,
    EE_BAD_OPERATOR = 5
};

struct ExpressionOperator
{
    EXPRESSION_OPERATORS eOperator;
    signed char cPrecedence;
    char pSpelling[3];
};

extern ExpressionOperator scriptOperators[EO_COUNT];

struct ExpressionOperand
{
    bool bFloat;
    int iValue;
};

template <class T, unsigned int Capacity>
struct Stack
{
    T Items[Capacity];
    int iTop;
};

class CExpression
{
public:
    unsigned int GetNextToken(char** appInput, char* apToken, EXPRESSION_OPERATORS& aeOperator, bool abEndian, char** apScriptData);

private:
    EXPRESSION_ERROR m_ExpressionError;
    char m_Infix[512];
    char m_Postfix[512];
    Stack<EXPRESSION_OPERATORS, 64> m_charStack;
    Stack<ExpressionOperand, 32> m_operandStack;
};

// src: PC_PDB_2019 0x1404c4d40
unsigned int CExpression::GetNextToken(char** appInput, char* apToken, EXPRESSION_OPERATORS& aeOperator, bool abEndian, char** apScriptData)
{
    char* pInput = *appInput;
    char* pToken = apToken;
    bool bOperatorAllowed = true;
    aeOperator = EO_OPERAND;

    while (*pInput && *pInput < '!')
    {
        ++pInput;
        if (abEndian && apScriptData)
            ++*apScriptData;
    }

    while (*pInput)
    {
        char cCurrent = *pInput;
        unsigned short usCode = *reinterpret_cast<const unsigned short*>(pInput + 1);
        if (cCurrent == 'X' && ((usCode >= 0x1000 && usCode <= 0x1331) || (usCode >= 0x100 && usCode <= 0x308)))
        {
            short sLength = *reinterpret_cast<const short*>(pInput + 3) + 5;
            memcpy(pToken, pInput, sLength);
            pToken += sLength;
            pInput += sLength;
            break;
        }
        else if (cCurrent == 'G' || cCurrent == 'Z' || cCurrent == 'f' || cCurrent == 'l' || cCurrent == 'r' || cCurrent == 's')
        {
            for (int i = 0; i < 3; ++i)
                pToken[i] = pInput[i];
            pToken += 3;
            pInput += 3;
            if (cCurrent != 'r')
                break;
            bOperatorAllowed = false;
        }
        else if (cCurrent == 'n')
        {
            // Q14: this 5-byte copy is written out; the indexed loop used for the other copies gives other byte registers here.
            *pToken++ = *pInput++;
            *pToken++ = *pInput++;
            *pToken++ = *pInput++;
            *pToken++ = *pInput++;
            *pToken++ = *pInput++;
            break;
        }
        else if (cCurrent == 'z')
        {
            for (int i = 0; i < 9; ++i)
                pToken[i] = pInput[i];
            pToken += 9;
            pInput += 9;
            break;
        }
        else if (cCurrent == '"')
        {
            ++pInput;
            *pToken++ = '"';
            while (*pInput && *pInput != '"')
                *pToken++ = *pInput++;
            if (*pInput == '"')
                *pToken++ = *pInput++;
            break;
        }
        else if (cCurrent == ' ' || cCurrent == '\t')
        {
            break;
        }
        else
        {
            bool bPartial = false;
            bool bMatch = true;
            unsigned int uiOperator = 0;
            for (; uiOperator < EO_COUNT; ++uiOperator)
            {
                const char* pSpelling = scriptOperators[uiOperator].pSpelling;
                bMatch = true;
                for (unsigned int j = 0; *pSpelling; ++j)
                {
                    if (*pSpelling != pInput[j])
                    {
                        bMatch = false;
                        break;
                    }
                    ++pSpelling;
                    bPartial = true;
                }
                if (bMatch)
                    break;
            }
            aeOperator = (EXPRESSION_OPERATORS)uiOperator;
            if (bMatch)
            {
                if (bOperatorAllowed)
                {
                    for (const char* pSpelling = scriptOperators[aeOperator].pSpelling; *pSpelling; ++pSpelling)
                    {
                        *pToken++ = *pSpelling;
                        ++pInput;
                    }
                }
                else
                {
                    aeOperator = EO_OPERAND;
                }
                break;
            }
            if (bPartial)
                m_ExpressionError = EE_BAD_OPERATOR;
            *pToken++ = cCurrent;
            bOperatorAllowed = false;
            ++pInput;
        }
    }

    *pToken = '\0';
    *appInput = pInput;
    return (unsigned int)(pToken - apToken);
}
}   // namespace f4m_1404c4d40
