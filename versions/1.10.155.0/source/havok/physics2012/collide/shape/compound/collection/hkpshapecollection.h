#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/physics2012/collide/shape/hkpshape.h"
#include "havok/physics2012/collide/shape/hkpshapecontainer.h"
#include "havok/physics2012/collide/util/welding/hkpweldingutility.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkVector4f;
class hkpCdBody;
class hkpRayHitCollector;
struct hkInternalClassMember;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;

class hkpShapeCollection : public hkpShape, public hkpShapeContainer {
public:
    enum CollectionType {
        COLLECTION_LIST,
        COLLECTION_EXTENDED_MESH,
        COLLECTION_TRISAMPLED_HEIGHTFIELD,
        COLLECTION_USER,
        COLLECTION_SIMPLE_MESH,
        COLLECTION_MESH_SHAPE,
        COLLECTION_COMPRESSED_MESH,
        COLLECTION_MAX,
    };
    virtual void initWeldingInfo(hkpWeldingUtility::WeldingType);
    virtual void setWeldingInfo(unsigned int, short);
    HK_DECLARE_CLASS_ALLOCATOR(hkpShapeCollection);
    static const hkClass &staticClass();
    hkpShapeCollection(hkFinishLoadedObjectFlag);
    hkpShapeCollection(hkcdShapeType::ShapeTypeEnum, CollectionType);
    hkpShapeCollection();
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
    virtual hkBool castRay(const hkpShapeRayCastInput &, hkpShapeRayCastOutput &) const;
    virtual void castRayWithCollector(const hkpShapeRayCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    virtual float getMaximumProjection(const hkVector4f &) const;
    virtual const hkpShapeContainer *getContainer() const;
    virtual bool isWeldingEnabled() const { return !m_disableWelding; }
    static const hkInternalClassMember Members[];
    hkBool m_disableWelding;
    hkEnum<CollectionType, unsigned char> m_collectionType;
};
