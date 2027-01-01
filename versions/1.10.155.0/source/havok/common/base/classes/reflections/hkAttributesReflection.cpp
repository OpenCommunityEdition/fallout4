#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkRangeRealAttributeClass;
extern hkClass hkRangeInt32AttributeClass;
extern hkClass hkUiAttributeClass;
extern hkClass hkGizmoAttributeClass;
extern hkClass hkModelerNodeTypeAttributeClass;
extern hkClass hkLinkAttributeClass;
extern hkClass hkSemanticsAttributeClass;
extern hkClass hkDescriptionAttributeClass;
extern hkClass hkArrayTypeAttributeClass;
extern hkClass hkDataObjectTypeAttributeClass;
extern hkClass hkDocumentationAttributeClass;
extern hkClass hkPostFinishAttributeClass;
extern hkClass hkScriptableAttributeClass;

const hkClass &hkArrayTypeAttribute::staticClass() {
    return hkArrayTypeAttributeClass;
}

const hkClass &hkDataObjectTypeAttribute::staticClass() {
    return hkDataObjectTypeAttributeClass;
}

const hkClass &hkDescriptionAttribute::staticClass() {
    return hkDescriptionAttributeClass;
}

const hkClass &hkDocumentationAttribute::staticClass() {
    return hkDocumentationAttributeClass;
}

const hkClass &hkGizmoAttribute::staticClass() {
    return hkGizmoAttributeClass;
}

const hkClass &hkLinkAttribute::staticClass() {
    return hkLinkAttributeClass;
}

const hkClass &hkModelerNodeTypeAttribute::staticClass() {
    return hkModelerNodeTypeAttributeClass;
}

const hkClass &hkPostFinishAttribute::staticClass() {
    return hkPostFinishAttributeClass;
}

const hkClass &hkRangeInt32Attribute::staticClass() {
    return hkRangeInt32AttributeClass;
}

const hkClass &hkRangeRealAttribute::staticClass() {
    return hkRangeRealAttributeClass;
}

const hkClass &hkScriptableAttribute::staticClass() {
    return hkScriptableAttributeClass;
}

const hkClass &hkSemanticsAttribute::staticClass() {
    return hkSemanticsAttributeClass;
}

const hkClass &hkUiAttribute::staticClass() {
    return hkUiAttributeClass;
}
