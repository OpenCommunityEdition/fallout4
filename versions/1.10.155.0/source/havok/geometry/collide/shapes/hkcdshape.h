#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/types/hkbasetypes.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    static const hkInternalClassMember Members[0];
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    static const hkInternalClassMember Members[0];
};

struct hkcdShapeInfoCodecType {
    enum ShapeInfoCodecTypeEnum {
        NULL_CODEC,
        UFM358,
        MAX_NUM_CODECS = 16,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    static const hkInternalClassMember Members[0];
};

class hkcdShape : public hkReferencedObject {
public:
    typedef hkcdShapeType::ShapeTypeEnum ShapeType;
    typedef hkcdShapeDispatchType::ShapeDispatchTypeEnum DispatchType;
    typedef hkcdShapeInfoCodecType::ShapeInfoCodecTypeEnum ShapeInfoCodecType;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkcdShape(hkFinishLoadedObjectFlag);
    hkcdShape();
    hkcdShape(hkcdShapeType::ShapeTypeEnum);
    hkcdShapeType::ShapeTypeEnum getType() const;
    void setType(hkcdShapeType::ShapeTypeEnum);
    static const hkInternalClassMember Members[0];
    hkEnum<hkcdShapeType::ShapeTypeEnum, unsigned char> m_type;  // 0x10
    hkEnum<hkcdShapeDispatchType::ShapeDispatchTypeEnum, unsigned char> m_dispatchType;  // 0x11
    unsigned char m_bitsPerKey;  // 0x12
    hkEnum<hkcdShapeInfoCodecType::ShapeInfoCodecTypeEnum, unsigned char> m_shapeInfoCodecType;  // 0x13
};
