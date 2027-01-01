#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/physics2012/dynamics/action/hkpunaryaction.h"

extern const hkClass hkpUnaryActionClass;
extern const hkClass hkLinkAttributeClass;
extern const hkClass hkpEntityClass;
extern const hkClass hkpActionClass;

static const hkLinkAttribute hkpUnaryAction_entity_hkLink = {hkLinkAttribute::PARENT_NAME};
static const hkInternalCustomAttributes::Attribute hkpUnaryAction_entity_AttributesList[] = {
    {"hk.Link", &hkpUnaryAction_entity_hkLink, &hkLinkAttributeClass},
};
static const hkInternalCustomAttributes hkpUnaryAction_entity_Attributes = {hkpUnaryAction_entity_AttributesList, 1};

const hkInternalClassMember hkpUnaryAction::Members[] = {
    {"entity", &hkpEntityClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpUnaryAction, m_entity), &hkpUnaryAction_entity_Attributes},
};

const hkClass hkpUnaryActionClass(
    "hkpUnaryAction",
    &hkpActionClass,
    sizeof(hkpUnaryAction),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpUnaryAction::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpUnaryAction::staticClass() {
    return hkpUnaryActionClass;
}
