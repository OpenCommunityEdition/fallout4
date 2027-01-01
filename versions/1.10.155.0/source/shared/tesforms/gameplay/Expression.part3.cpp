#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <stdlib.h>

// @f4 0x1404c49e0
// CExpression::CExpression   expression.cpp:167
namespace f4m_1404c49f0 {
struct Object
{
	volatile unsigned int u0;
	char pad04[0x500];
	volatile unsigned int u504;
	char pad508[0x100];
	volatile unsigned int u608;
};


Object* CExpression_ctor(Object* apThis)
{
	apThis->u504 = 0xffffffff;
	apThis->u608 = 0xffffffff;
	apThis->u0 = 0;
	return apThis;
}
}   // namespace f4m_1404c49f0

// @f4 0x1404c4a20
// CExpression::InfixToPostfix   expression.cpp:203
namespace f4m_1404c4a30 {
enum EXPRESSION_OPERATORS {
  OpenGroup, CloseGroup, LogicalAnd, LogicalOr, LessEqual, Less, GreaterEqual,
  Greater, Equal, NotEqual, Subtract, Add, Multiply, Divide, Modulo, Negate,
  Operand
};

struct ExpressionOperator {
  EXPRESSION_OPERATORS token;
  signed char precedence;
  char spelling[3];
};

extern ExpressionOperator scriptOperators[];

struct ExpressionOperand {
  char Type;
  union { int eoLong; float eoDouble; };
};

template <class T, unsigned Capacity> struct Stack {
  T items[Capacity];
  int top;
  void clear() { top = -1; }
  bool empty() const { return top == -1; }
  bool full() const { return top + 1 == Capacity; }
  T pop() { return items[top--]; }
  void push(T value) { items[++top] = value; }
};

enum EXPRESSION_ERROR { Success = 0, StackOverflow = 2, MismatchedGroups = 5 };

class CExpression {
public:
  char *InfixToPostfix(char *apInfix, unsigned &auiSize);
  EXPRESSION_ERROR m_ExpressionError;
  char m_Infix[512], m_Postfix[512];
  Stack<EXPRESSION_OPERATORS, 64> m_charStack;
  Stack<ExpressionOperand, 32> m_operandStack;
};

extern unsigned int CExpression_GetNextToken(CExpression *self, char **appInput, char *apToken,
                                    EXPRESSION_OPERATORS &aeOperator, bool abEndian,
                                    char **apScriptData);

// src: PC_PDB_2019 0x1404c4a30
char *CExpression::InfixToPostfix(char *apInfix, unsigned &auiSize) {
  m_charStack.clear();
  m_operandStack.clear();
  m_ExpressionError = Success;
  char *start = m_Infix;
  *start = '(';
  char *input = start + 1;
  memcpy(input, apInfix, auiSize);
  input += auiSize;
  char *ifptr = m_Infix;
  *input++ = ')';
  *input = 0;
  char *output = m_Postfix;
  *output = 0;
  bool afterOperand = false;

  unsigned count;
  do {
    char token[64];
    EXPRESSION_OPERATORS eNewOperator = Operand;
    count = CExpression_GetNextToken(this, &ifptr, token, eNewOperator, false, 0);
    EXPRESSION_OPERATORS current;
    if (count) {
      current = eNewOperator;
      if (current < Operand) {
        switch (current) {
        case OpenGroup:
          if (m_charStack.full()) {
            m_ExpressionError = StackOverflow;
            return 0;
          }
          m_charStack.push(OpenGroup);
          break;
        case CloseGroup: {
          if (m_charStack.empty()) {
            m_ExpressionError = MismatchedGroups;
            return 0;
          }
          EXPRESSION_OPERATORS popped = m_charStack.pop();
          while (popped != OpenGroup) {
            *output++ = ' ';
            const char *op = scriptOperators[popped].spelling;
            size_t size = strlen(op);
            memcpy(output, op, size);
            output += size;
            popped = m_charStack.pop();
          }
          break;
        }
        case Subtract:
          if (!afterOperand)
            current = Negate;
          // Fall through to place the operator on the stack.
        default:
          if (!m_charStack.empty()) {
            const EXPRESSION_OPERATORS incoming = current;
            while (!m_charStack.empty()) {
              EXPRESSION_OPERATORS popped = m_charStack.pop();
              if (scriptOperators[popped].precedence <
                  scriptOperators[incoming].precedence) {
                m_charStack.push(popped);
                break;
              }
              *output++ = ' ';
              const char *op = scriptOperators[popped].spelling;
              size_t size = strlen(op);
              memcpy(output, op, size);
              output += size;
            }
          }
          if (m_charStack.full()) {
            m_ExpressionError = StackOverflow;
            return 0;
          }
          m_charStack.push(current);
          break;
        }
      } else {
        *output++ = ' ';
        memcpy(output, token, count);
        output += count;
      }
    } else {
      current = eNewOperator;
    }
    if (current == Operand)
      afterOperand = true;
    else if (current >= LogicalAnd && current <= Negate)
      afterOperand = false;
  } while (count);
  *output = 0;
  if (!m_charStack.empty()) {
    m_ExpressionError = MismatchedGroups;
    return 0;
  }
  auiSize = static_cast<unsigned>(output - m_Postfix);
  return m_Postfix;
}
}   // namespace f4m_1404c4a30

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

// @f4 0x1404c5080
// CExpression::GetOperator   expression.cpp:580
namespace f4m_1404c5090 {
extern "C" char DAT_1436f3145[16][8];
extern "C" int (__cdecl* imp_strncmp)(const char*, const char*, size_t);

int CExpression_GetOperator(void* unused, const char* name)
{
    size_t length = strlen(name);
    for (int index = 0; index < 16; ++index) {
        if (imp_strncmp(DAT_1436f3145[index], name, length) == 0)
            return index;
    }
    return 16;
}
}   // namespace f4m_1404c5090

// @f4 0x1404c5cb0
// TESScript::IsAnInteger   expression.cpp:73
namespace f4m_1404c5cc0 {
// src: PC_PDB_2019 0x1404c5cc0
namespace TESScript
{
    bool IsAnInteger(char* apStr)
    {
        bool valid = false;
        if (apStr)
        {
            const char first = *apStr++;
            if ((first >= '0' && first <= '9') || first == '-')
            {
                char ch = *apStr;
                if (ch || first != '-')
                {
                    ++apStr;
                    valid = true;
                    while (valid && ch)
                    {
                        if (ch < '0' || ch > '9')
                            valid = false;
                        ch = *apStr++;
                    }
                }
            }
        }
        return valid;
    }
}
}   // namespace f4m_1404c5cc0

// @f4 0x1404c5d10
// TESScript::IsAFloat   expression.cpp:118
namespace f4m_1404c5d20 {
namespace TESScript
{
// src: PC_PDB_2019 0x1404c5d20
bool IsAFloat(char* text)
{
    bool valid = false;
    if (text && ((*text >= '0' && *text <= '9') || *text == '-' || *text == '.') &&
        (text[1] || (*text != '-' && *text != '.'))) {
        valid = true;
        bool previousWasPoint = *text == '.';
        char current = text[1];
        text += 2;
        while (current && valid) {
            if ((current >= '0' && current <= '9') || (current == '.' && !previousWasPoint)) {
                previousWasPoint = current == '.';
                current = *text++;
            } else {
                valid = false;
            }
        }
    }
    return valid;
}
}
}   // namespace f4m_1404c5d20
