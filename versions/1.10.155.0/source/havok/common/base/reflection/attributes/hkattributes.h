#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
struct hkInternalClassMember;

struct hkRangeRealAttribute {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkRangeRealAttribute(float, float, float, float);
    static const hkInternalClassMember Members[0];
    float m_absmin;  // 0x0
    float m_absmax;  // 0x4
    float m_softmin;  // 0x8
    float m_softmax;  // 0xc
};

struct hkRangeInt32Attribute {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkRangeInt32Attribute(int, int, int, int);
    static const hkInternalClassMember Members[0];
    int m_absmin;  // 0x0
    int m_absmax;  // 0x4
    int m_softmin;  // 0x8
    int m_softmax;  // 0xc
};

struct hkUiAttribute {
    enum HideCriteria {
        NONE,
        MODELER_IS_MAX,
        MODELER_IS_MAYA,
        UI_SCHEME_IS_DESTRUCTION = 4,
        UI_SCHEME_IS_DESTRUCTION_2012 = 8,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    static const hkInternalClassMember Members[0];
    hkBool m_visible;  // 0x0
    hkBool m_editable;  // 0x1
    hkEnum<hkUiAttribute::HideCriteria, signed char> m_hideCriteria;  // 0x2
    const char * m_label;  // 0x8
    const char * m_group;  // 0x10
    const char * m_hideBaseClassMembers;  // 0x18
    hkBool m_endGroup;  // 0x20
    hkBool m_endGroup2;  // 0x21
    hkBool m_advanced;  // 0x22
};

struct hkGizmoAttribute {
    enum GizmoType {
        POINT,
        SPHERE,
        PLANE,
        ARROW,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    static const hkInternalClassMember Members[0];
    hkBool m_visible;  // 0x0
    const char * m_label;  // 0x8
    hkEnum<hkGizmoAttribute::GizmoType, signed char> m_type;  // 0x10
};

struct hkModelerNodeTypeAttribute {
    enum ModelerType {
        DEFAULT,
        LOCATOR,
    };
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkInternalClassMember Members[0];
    hkEnum<hkModelerNodeTypeAttribute::ModelerType, signed char> m_type;  // 0x0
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
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkInternalClassMember Members[0];
    hkEnum<hkLinkAttribute::Link, signed char> m_type;  // 0x0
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
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkInternalClassMember Members[0];
    hkEnum<hkSemanticsAttribute::Semantics, signed char> m_type;  // 0x0
};

struct hkDescriptionAttribute {
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkInternalClassMember Members[0];
    const char * m_string;  // 0x0
};

struct hkArrayTypeAttribute {
    enum ArrayType {
        NONE,
        POINTSOUP,
        ENTITIES,
    };
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkInternalClassMember Members[0];
    hkEnum<hkArrayTypeAttribute::ArrayType, signed char> m_type;  // 0x0
};

struct hkDataObjectTypeAttribute {
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkInternalClassMember Members[0];
    const char * m_typeName;  // 0x0
};

struct hkDocumentationAttribute {
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkInternalClassMember Members[0];
    const char * m_docsSectionTag;  // 0x0
};

struct hkPostFinishAttribute {
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkInternalClassMember Members[0];
    void (*m_postFinishFunction)(void *);  // 0x0
};

struct hkScriptableAttribute {
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkInternalClassMember Members[0];
};
