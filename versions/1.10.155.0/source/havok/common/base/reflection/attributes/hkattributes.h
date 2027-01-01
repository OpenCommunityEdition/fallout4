#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
struct hkInternalClassMember;

struct hkRangeRealAttribute {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkRangeRealAttribute);
    static const hkClass &staticClass();
    hkRangeRealAttribute(float afValue, float afValue2, float afValue3, float afValue4) :
        m_absmin(afValue),
        m_absmax(afValue2),
        m_softmin(afValue3),
        m_softmax(afValue4) {
    }
    static const hkInternalClassMember Members[];
    float m_absmin;
    float m_absmax;
    float m_softmin;
    float m_softmax;
};

struct hkRangeInt32Attribute {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkRangeInt32Attribute);
    static const hkClass &staticClass();
    hkRangeInt32Attribute(int aiValue, int aiValue2, int aiValue3, int aiValue4) :
        m_absmin(aiValue),
        m_absmax(aiValue2),
        m_softmin(aiValue3),
        m_softmax(aiValue4) {
    }
    static const hkInternalClassMember Members[];
    int m_absmin;
    int m_absmax;
    int m_softmin;
    int m_softmax;
};

struct hkUiAttribute {
    enum HideCriteria {
        NONE,
        MODELER_IS_MAX,
        MODELER_IS_MAYA,
        UI_SCHEME_IS_DESTRUCTION = 4,
        UI_SCHEME_IS_DESTRUCTION_2012 = 8,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkUiAttribute);
    static const hkClass &staticClass();
    static const hkInternalClassMember Members[];
    hkBool m_visible;
    hkBool m_editable;
    hkEnum<HideCriteria, signed char> m_hideCriteria;
    const char *m_label;
    const char *m_group;
    const char *m_hideBaseClassMembers;
    hkBool m_endGroup;
    hkBool m_endGroup2;
    hkBool m_advanced;
};

struct hkGizmoAttribute {
    enum GizmoType {
        POINT,
        SPHERE,
        PLANE,
        ARROW,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkGizmoAttribute);
    static const hkClass &staticClass();
    static const hkInternalClassMember Members[];
    hkBool m_visible;
    const char *m_label;
    hkEnum<GizmoType, signed char> m_type;
};

struct hkModelerNodeTypeAttribute {
    enum ModelerType {
        DEFAULT,
        LOCATOR,
    };
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkModelerNodeTypeAttribute);
    static const hkInternalClassMember Members[];
    hkEnum<ModelerType, signed char> m_type;
};

struct hkLinkAttribute {
    enum Link {
        NONE,
        DIRECT_LINK,
        CHILD,
        MESH,
        PARENT_NAME,
        IMGSELECT,
    };
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkLinkAttribute);
    static const hkInternalClassMember Members[];
    hkEnum<Link, signed char> m_type;
};

struct hkSemanticsAttribute {
    enum Semantics {
        UNKNOWN,
        DISTANCE,
        ANGLE,
        NORMAL,
        POSITION,
        COSINE_ANGLE,
    };
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSemanticsAttribute);
    static const hkInternalClassMember Members[];
    hkEnum<Semantics, signed char> m_type;
};

struct hkDescriptionAttribute {
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkDescriptionAttribute);
    static const hkInternalClassMember Members[];
    const char *m_string;
};

struct hkArrayTypeAttribute {
    enum ArrayType {
        NONE,
        POINTSOUP,
        ENTITIES,
    };
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkArrayTypeAttribute);
    static const hkInternalClassMember Members[];
    hkEnum<ArrayType, signed char> m_type;
};

struct hkDataObjectTypeAttribute {
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkDataObjectTypeAttribute);
    static const hkInternalClassMember Members[];
    const char *m_typeName;
};

struct hkDocumentationAttribute {
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkDocumentationAttribute);
    static const hkInternalClassMember Members[];
    const char *m_docsSectionTag;
};

struct hkPostFinishAttribute {
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkPostFinishAttribute);
    static const hkInternalClassMember Members[];
    void (*m_postFinishFunction)(void *);
};

struct hkScriptableAttribute {
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkScriptableAttribute);
    static const hkInternalClassMember Members[];
};
