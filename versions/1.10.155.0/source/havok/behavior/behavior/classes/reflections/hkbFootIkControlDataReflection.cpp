#include "havok/behavior/behavior/modifier/footik/hkbfootikcontroldata.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbFootIkControlDataClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbFootIkGainsClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkTypeInfo hkbFootIkControlDataTypeInfo;

static const hkDescriptionAttribute hkbFootIkControlData_gains_hkDescription = {"The gains that smooth out the foot IK."};
static const hkInternalCustomAttributes::Attribute hkbFootIkControlData_gains_AttributesList[] = {
    {"hk.Description", &hkbFootIkControlData_gains_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkControlData_gains_Attributes = {hkbFootIkControlData_gains_AttributesList, 1};

static const hkbRoleAttribute hkbFootIkControlData_enabled_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkDescriptionAttribute hkbFootIkControlData_enabled_hkDescription = {"Whether or not each foot is enabled."};
static const hkInternalCustomAttributes::Attribute hkbFootIkControlData_enabled_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbFootIkControlData_enabled_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbFootIkControlData_enabled_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkControlData_enabled_Attributes = {hkbFootIkControlData_enabled_AttributesList, 2};

const hkInternalClassMember hkbFootIkControlData::Members[] = {
    {"gains", &hkbFootIkGainsClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hkbFootIkControlData, m_gains), &hkbFootIkControlData_gains_Attributes},
    {"enabled", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 8, 0, HK_OFFSET_OF(hkbFootIkControlData, m_enabled), &hkbFootIkControlData_enabled_Attributes},
};

const hkClass hkbFootIkControlDataClass(
    "hkbFootIkControlData",
    0,
    sizeof(hkbFootIkControlData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbFootIkControlData::Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hkbFootIkControlData::staticClass() {
    return hkbFootIkControlDataClass;
}

static void finishLoadedObjecthkbFootIkControlData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbFootIkControlData(f);
}

static void cleanupLoadedObjecthkbFootIkControlData(void *p) {
    static_cast<hkbFootIkControlData *>(p)->~hkbFootIkControlData();
}

const hkTypeInfo hkbFootIkControlDataTypeInfo(
    "hkbFootIkControlData",
    "!hkbFootIkControlData",
    finishLoadedObjecthkbFootIkControlData,
    cleanupLoadedObjecthkbFootIkControlData,
    0,
    sizeof(hkbFootIkControlData));
