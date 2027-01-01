#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

struct hkcdShapeType {
    enum ShapeTypeEnum {
        SPHERE,
        CYLINDER,
        TRIANGLE,
        BOX,
        CAPSULE,
        CONVEX_VERTICES,
        TRI_SAMPLED_HEIGHT_FIELD_COLLECTION,
        TRI_SAMPLED_HEIGHT_FIELD_BV_TREE,
        LIST,
        MOPP,
        CONVEX_TRANSLATE,
        CONVEX_TRANSFORM,
        SAMPLED_HEIGHT_FIELD,
        EXTENDED_MESH,
        TRANSFORM,
        COMPRESSED_MESH,
        STATIC_COMPOUND,
        BV_COMPRESSED_MESH,
        COLLECTION,
        USER0,
        USER1,
        USER2,
        BV_TREE,
        CONVEX,
        CONVEX_PIECE,
        MULTI_SPHERE,
        CONVEX_LIST,
        TRIANGLE_COLLECTION,
        HEIGHT_FIELD,
        SPHERE_REP,
        BV,
        PLANE,
        PHANTOM_CALLBACK,
        MULTI_RAY,
        INVALID,
        FIRST_SHAPE_TYPE = 0,
        MAX_SPU_SHAPE_TYPE = 22,
        MAX_PPU_SHAPE_TYPE = 35,
        ALL_SHAPE_TYPES = -1,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkcdShapeType);
    static const hkClass &staticClass();
    static const hkInternalClassMember Members[];
};

struct hkcdShapeDispatchType {
    enum ShapeDispatchTypeEnum {
        CONVEX_IMPLICIT,
        CONVEX,
        HEIGHT_FIELD,
        COMPOSITE,
        USER,
        NUM_DISPATCH_TYPES,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkcdShapeDispatchType);
    static const hkClass &staticClass();
    static const hkInternalClassMember Members[];
};

struct hkcdShapeInfoCodecType {
    enum ShapeInfoCodecTypeEnum {
        NULL_CODEC,
        UFM358,
        MAX_NUM_CODECS = 16,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkcdShapeInfoCodecType);
    static const hkClass &staticClass();
    static const hkInternalClassMember Members[];
};

class hkcdShape : public hkReferencedObject {
public:
    typedef hkcdShapeType::ShapeTypeEnum ShapeType;
    typedef hkcdShapeDispatchType::ShapeDispatchTypeEnum DispatchType;
    typedef hkcdShapeInfoCodecType::ShapeInfoCodecTypeEnum ShapeInfoCodecType;
    HK_DECLARE_CLASS_ALLOCATOR(hkcdShape);
    static const hkClass &staticClass();
    hkcdShape(hkFinishLoadedObjectFlag);
    hkcdShape();
    hkcdShape(hkcdShapeType::ShapeTypeEnum);
    hkcdShapeType::ShapeTypeEnum getType() const;
    void setType(hkcdShapeType::ShapeTypeEnum);
    static const hkInternalClassMember Members[];
    hkEnum<hkcdShapeType::ShapeTypeEnum, unsigned char> m_type;
    hkEnum<hkcdShapeDispatchType::ShapeDispatchTypeEnum, unsigned char> m_dispatchType;
    unsigned char m_bitsPerKey;
    hkEnum<hkcdShapeInfoCodecType::ShapeInfoCodecTypeEnum, unsigned char> m_shapeInfoCodecType;
};
