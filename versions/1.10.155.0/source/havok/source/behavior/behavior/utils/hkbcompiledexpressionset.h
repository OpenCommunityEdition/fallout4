#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringBuf;
class hkbContext;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U, class V> class hkPointerMap;
template <class T, class U> class hkStringMap;

class hkbCompiledExpressionSet : public hkReferencedObject {
public:
    struct Token {
        enum TokenType {
            TOKEN_TYPE_NONE,
            TOKEN_TYPE_OPERATOR,
            TOKEN_TYPE_NUMBER,
            TOKEN_TYPE_VARIABLE_INDEX,
            TOKEN_TYPE_OPENING_PAREN,
            TOKEN_TYPE_CLOSING_PAREN,
            TOKEN_TYPE_COMMA,
            TOKEN_TYPE_CHARACTER_PROPERTY_INDEX,
        };
        enum Operator {
            OP_NOP,
            OP_RAND01,
            OP_LOGICAL_NOT,
            OP_UNARY_MINUS,
            OP_UNARY_PLUS,
            OP_SIN,
            OP_COS,
            OP_ASIN,
            OP_ACOS,
            OP_SQRT,
            OP_FABS,
            OP_CEIL,
            OP_FLOOR,
            OP_SQRTINV,
            OP_MUL,
            OP_DIV,
            OP_ADD,
            OP_SUB,
            OP_LOGICAL_OR,
            OP_LOGICAL_AND,
            OP_EQ,
            OP_NEQ,
            OP_LT,
            OP_GT,
            OP_LEQ,
            OP_GEQ,
            OP_POW,
            OP_MAX2,
            OP_MIN2,
            OP_RANDRANGE,
            OP_ATAN2,
            OP_CLAMP,
            OP_MOD,
            OP_DEG2RAD,
            OP_RAD2DEG,
            OP_COSD,
            OP_SIND,
            OP_ACOSD,
            OP_ASIND,
            OP_ATAN2D,
            OP_SIGN,
            OP_LERP,
            OP_CLERP,
            OP_COND,
        };
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Token(hkFinishLoadedObjectFlag);
        Token();
        static const hkInternalClassMember Members[0];
        float m_data;  // 0x0
        hkEnum<hkbCompiledExpressionSet::Token::TokenType, signed char> m_type;  // 0x4
        hkEnum<hkbCompiledExpressionSet::Token::Operator, signed char> m_operator;  // 0x5
    };
    struct FunctionOpStruct {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const char * functionName;  // 0x0
        hkEnum<hkbCompiledExpressionSet::Token::Operator, signed char> m_operator;  // 0x8
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbCompiledExpressionSet(hkFinishLoadedObjectFlag);
    hkbCompiledExpressionSet();
    bool addExpression(const char *, hkStringMap<int, hkContainerHeapAllocator> *, hkStringMap<int, hkContainerHeapAllocator> *, hkStringBuf &);
    void clear();
    int getNumExpressions() const;
    bool evaluateExpression(const hkbContext &, int, float &) const;
    void getVariables(hkPointerMap<int, bool, hkContainerHeapAllocator> &) const;
private:
    bool getNextToken(const hkStringBuf &, hkbCompiledExpressionSet::Token &, int &, hkStringMap<int, hkContainerHeapAllocator> *, hkStringMap<int, hkContainerHeapAllocator> *, const hkbCompiledExpressionSet::Token &);
    bool getNextOperatorToken(const hkStringBuf &, hkbCompiledExpressionSet::Token &, int &, const hkbCompiledExpressionSet::Token &);
    bool getNextFunctionOperatorToken(const hkStringBuf &, hkbCompiledExpressionSet::Token &, int &);
    bool getNextNumberToken(const hkStringBuf &, hkbCompiledExpressionSet::Token &, int &);
    bool isNextCharacterOperand(const hkStringBuf &, int);
    bool isOperatorLeftAssociative(hkbCompiledExpressionSet::Token::Operator);
    bool isTokenFunction(hkbCompiledExpressionSet::Token::Operator);
    int getPrecedence(hkbCompiledExpressionSet::Token::Operator);
    int getFunctionArgumentCount(hkbCompiledExpressionSet::Token::Operator);
    void skipLeadingWhiteSpace(const hkStringBuf &, int &);
public:
    static const hkInternalClassMember Members[0];
    static const int m_functionOpCount;
    static hkbCompiledExpressionSet::FunctionOpStruct m_functionOps[27];
private:
    hkArray<hkbCompiledExpressionSet::Token, hkContainerHeapAllocator> m_rpn;  // 0x10
    hkArray<int, hkContainerHeapAllocator> m_expressionToRpnIndex;  // 0x20
    signed char m_numExpressions;  // 0x30
};
