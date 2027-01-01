#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/physics2012/dynamics/action/hkpbinaryaction.h"

extern const hkClass hkpBinaryActionClass;
extern const hkClass hkUiAttributeClass;
extern const hkClass hkLinkAttributeClass;
extern const hkClass hkpEntityClass;
extern const hkClass hkpActionClass;

static const hkUiAttribute hkpBinaryAction_entityA_hkUi = {false, true, hkUiAttribute::NONE, "", "Attach to", "", false, false, false};
static const hkLinkAttribute hkpBinaryAction_entityA_hkLink = {hkLinkAttribute::PARENT_NAME};
static const hkInternalCustomAttributes::Attribute hkpBinaryAction_entityA_AttributesList[] = {
    {"hk.Ui", &hkpBinaryAction_entityA_hkUi, &hkUiAttributeClass},
    {"hk.Link", &hkpBinaryAction_entityA_hkLink, &hkLinkAttributeClass},
};
static const hkInternalCustomAttributes hkpBinaryAction_entityA_Attributes = {hkpBinaryAction_entityA_AttributesList, 2};

static const hkUiAttribute hkpBinaryAction_entityB_hkUi = {true, true, hkUiAttribute::NONE, "Other Body", "", "", true, false, false};
static const hkLinkAttribute hkpBinaryAction_entityB_hkLink = {hkLinkAttribute::MESH};
static const hkInternalCustomAttributes::Attribute hkpBinaryAction_entityB_AttributesList[] = {
    {"hk.Ui", &hkpBinaryAction_entityB_hkUi, &hkUiAttributeClass},
    {"hk.Link", &hkpBinaryAction_entityB_hkLink, &hkLinkAttributeClass},
};
static const hkInternalCustomAttributes hkpBinaryAction_entityB_Attributes = {hkpBinaryAction_entityB_AttributesList, 2};

const hkInternalClassMember hkpBinaryAction::Members[] = {
    {"entityA", &hkpEntityClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpBinaryAction, m_entityA), &hkpBinaryAction_entityA_Attributes},
    {"entityB", &hkpEntityClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpBinaryAction, m_entityB), &hkpBinaryAction_entityB_Attributes},
};

const hkClass hkpBinaryActionClass(
    "hkpBinaryAction",
    &hkpActionClass,
    sizeof(hkpBinaryAction),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpBinaryAction::Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkpBinaryAction::staticClass() {
    return hkpBinaryActionClass;
}
