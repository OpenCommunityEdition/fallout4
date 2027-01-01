#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/physics/physics/extensions/actions/hknpaction.h"

extern const hkClass hknpActionClass;
extern const hkClass hknpArrayActionClass;
extern const hkClass hknpBinaryActionClass;
extern const hkClass hknpUnaryActionClass;
extern const hkClass hkReferencedObjectClass;

static const hkInternalClassEnumItem hknpActionResultEnumItems[] = {
    {0, "RESULT_OK"},
    {1, "RESULT_REMOVE"},
};

static const hkInternalClassEnum hknpActionEnums[] = {
    {"Result", hknpActionResultEnumItems, 2, 0, 0},
};

const hkClassEnum *hknpActionResultEnum = reinterpret_cast<const hkClassEnum *>(&hknpActionEnums[0]);

static const hkInternalClassMember hknpActionClass_Members[] = {
    {"userData", 0, 0, hkClassMember::TYPE_ULONG, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpAction, m_userData), 0},
};

const hkClass hknpActionClass(
    "hknpAction",
    &hkReferencedObjectClass,
    sizeof(hknpAction),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hknpActionEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hknpActionClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hknpAction::staticClass() {
    return hknpActionClass;
}

const hkInternalClassMember hknpArrayAction::Members[] = {
    {"bodyIds", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hknpArrayAction, m_bodyIds), 0},
};

const hkClass hknpArrayActionClass(
    "hknpArrayAction",
    &hknpActionClass,
    sizeof(hknpArrayAction),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpArrayAction::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hknpArrayAction::staticClass() {
    return hknpArrayActionClass;
}

static const hkInternalClassMember hknpBinaryActionClass_Members[] = {
    {"bodyIdA", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBinaryAction, m_bodyIdA), 0},
    {"bodyIdB", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBinaryAction, m_bodyIdB), 0},
};

const hkClass hknpBinaryActionClass(
    "hknpBinaryAction",
    &hknpActionClass,
    sizeof(hknpBinaryAction),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpBinaryActionClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hknpBinaryAction::staticClass() {
    return hknpBinaryActionClass;
}

static const hkInternalClassMember hknpUnaryActionClass_Members[] = {
    {"bodyId", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpUnaryAction, m_bodyId), 0},
};

const hkClass hknpUnaryActionClass(
    "hknpUnaryAction",
    &hknpActionClass,
    sizeof(hknpUnaryAction),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpUnaryActionClass_Members),
    1,
    0,
    0,
    0,
    1);

const hkClass &hknpUnaryAction::staticClass() {
    return hknpUnaryActionClass;
}
