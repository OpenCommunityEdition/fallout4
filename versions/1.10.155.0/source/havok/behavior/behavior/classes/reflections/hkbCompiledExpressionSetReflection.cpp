#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/utils/hkbcompiledexpressionset.h"

extern const hkClass hkbCompiledExpressionSetClass;
extern const hkClass hkbCompiledExpressionSetTokenClass;
extern const hkClassEnum *hkbCompiledExpressionSetTokenTokenTypeEnum;
extern const hkClassEnum *hkbCompiledExpressionSetTokenOperatorEnum;
extern const hkTypeInfo hkbCompiledExpressionSetTokenTypeInfo;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbCompiledExpressionSetTypeInfo;

const hkInternalClassMember hkbCompiledExpressionSet_TokenClass_Members[] = {
    { "data", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 0, 0 },
    { "type", 0, hkbCompiledExpressionSetTokenTokenTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0,
        hkClassMember::FLAGS_NONE, 4, 0 },
    { "operator", 0, hkbCompiledExpressionSetTokenOperatorEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0,
        hkClassMember::FLAGS_NONE, 5, 0 },
};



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
