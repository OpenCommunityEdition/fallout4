#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/utils/hkbcompiledexpressionset.h"

extern const hkClass hkbCompiledExpressionSetClass;
extern const hkClass hkbCompiledExpressionSetTokenClass;
extern const hkTypeInfo hkbCompiledExpressionSetTokenTypeInfo;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbCompiledExpressionSetTypeInfo;

static const hkInternalClassEnumItem hkbCompiledExpressionSetTokenTokenTypeEnumItems[] = {
    {0, "TOKEN_TYPE_NONE"},
    {1, "TOKEN_TYPE_OPERATOR"},
    {2, "TOKEN_TYPE_NUMBER"},
    {3, "TOKEN_TYPE_VARIABLE_INDEX"},
    {4, "TOKEN_TYPE_OPENING_PAREN"},
    {5, "TOKEN_TYPE_CLOSING_PAREN"},
    {6, "TOKEN_TYPE_COMMA"},
    {7, "TOKEN_TYPE_CHARACTER_PROPERTY_INDEX"},
};

static const hkInternalClassEnumItem hkbCompiledExpressionSetTokenOperatorEnumItems[] = {
    {0, "OP_NOP"},
    {1, "OP_RAND01"},
    {2, "OP_LOGICAL_NOT"},
    {3, "OP_UNARY_MINUS"},
    {4, "OP_UNARY_PLUS"},
    {5, "OP_SIN"},
    {6, "OP_COS"},
    {7, "OP_ASIN"},
    {8, "OP_ACOS"},
    {9, "OP_SQRT"},
    {10, "OP_FABS"},
    {11, "OP_CEIL"},
    {12, "OP_FLOOR"},
    {13, "OP_SQRTINV"},
    {14, "OP_MUL"},
    {15, "OP_DIV"},
    {16, "OP_ADD"},
    {17, "OP_SUB"},
    {18, "OP_LOGICAL_OR"},
    {19, "OP_LOGICAL_AND"},
    {20, "OP_EQ"},
    {21, "OP_NEQ"},
    {22, "OP_LT"},
    {23, "OP_GT"},
    {24, "OP_LEQ"},
    {25, "OP_GEQ"},
    {26, "OP_POW"},
    {27, "OP_MAX2"},
    {28, "OP_MIN2"},
    {29, "OP_RANDRANGE"},
    {30, "OP_ATAN2"},
    {31, "OP_CLAMP"},
    {32, "OP_MOD"},
    {33, "OP_DEG2RAD"},
    {34, "OP_RAD2DEG"},
    {35, "OP_COSD"},
    {36, "OP_SIND"},
    {37, "OP_ACOSD"},
    {38, "OP_ASIND"},
    {39, "OP_ATAN2D"},
    {40, "OP_SIGN"},
    {41, "OP_LERP"},
    {42, "OP_CLERP"},
    {43, "OP_COND"},
};

static const hkInternalClassEnum hkbCompiledExpressionSetTokenEnums[] = {
    {"TokenType", hkbCompiledExpressionSetTokenTokenTypeEnumItems, 8, 0, 0},
    {"Operator", hkbCompiledExpressionSetTokenOperatorEnumItems, 44, 0, 0},
};

const hkClassEnum *hkbCompiledExpressionSetTokenTokenTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkbCompiledExpressionSetTokenEnums[0]);
const hkClassEnum *hkbCompiledExpressionSetTokenOperatorEnum = reinterpret_cast<const hkClassEnum *>(&hkbCompiledExpressionSetTokenEnums[1]);

static const hkInternalClassMember hkbCompiledExpressionSet_TokenClass_Members[] = {
    {"data", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCompiledExpressionSet::Token, m_data), 0},
    {"type", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbCompiledExpressionSet::Token, m_type), 0},
    {"operator", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbCompiledExpressionSet::Token, m_operator), 0},
};

const hkClass hkbCompiledExpressionSetTokenClass(
    "hkbCompiledExpressionSetToken",
    0,
    sizeof(hkbCompiledExpressionSet::Token),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbCompiledExpressionSetTokenEnums),
    2,
    reinterpret_cast<const hkClassMember *>(hkbCompiledExpressionSet_TokenClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkbCompiledExpressionSet::Token::staticClass() {
    return hkbCompiledExpressionSetTokenClass;
}

static void finishLoadedObjecthkbCompiledExpressionSetToken(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCompiledExpressionSet::Token(f);
}

static void cleanupLoadedObjecthkbCompiledExpressionSetToken(void *p) {
    static_cast<hkbCompiledExpressionSet::Token *>(p)->~Token();
}

const hkTypeInfo hkbCompiledExpressionSetTokenTypeInfo(
    "hkbCompiledExpressionSetToken",
    "!hkbCompiledExpressionSet::Token",
    finishLoadedObjecthkbCompiledExpressionSetToken,
    cleanupLoadedObjecthkbCompiledExpressionSetToken,
    0,
    sizeof(hkbCompiledExpressionSet::Token));

const hkInternalClassMember hkbCompiledExpressionSet::Members[] = {
    {"rpn", &hkbCompiledExpressionSetTokenClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCompiledExpressionSet, m_rpn), 0},
    {"expressionToRpnIndex", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT32, 0, 0, HK_OFFSET_OF(hkbCompiledExpressionSet, m_expressionToRpnIndex), 0},
    {"numExpressions", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCompiledExpressionSet, m_numExpressions), 0},
};

const hkClass hkbCompiledExpressionSetClass(
    "hkbCompiledExpressionSet",
    &hkReferencedObjectClass,
    sizeof(hkbCompiledExpressionSet),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbCompiledExpressionSet::Members),
    3,
    0,
    0,
    0,
    1);

const hkClass &hkbCompiledExpressionSet::staticClass() {
    return hkbCompiledExpressionSetClass;
}

static void finishLoadedObjecthkbCompiledExpressionSet(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCompiledExpressionSet(f);
}

static void cleanupLoadedObjecthkbCompiledExpressionSet(void *p) {
    static_cast<hkbCompiledExpressionSet *>(p)->~hkbCompiledExpressionSet();
}

static const void *getVtablehkbCompiledExpressionSet() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbCompiledExpressionSet)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbCompiledExpressionSet(f);
    return u.pointer;
}

const hkTypeInfo hkbCompiledExpressionSetTypeInfo(
    "hkbCompiledExpressionSet",
    "!hkbCompiledExpressionSet",
    finishLoadedObjecthkbCompiledExpressionSet,
    cleanupLoadedObjecthkbCompiledExpressionSet,
    getVtablehkbCompiledExpressionSet(),
    sizeof(hkbCompiledExpressionSet));
