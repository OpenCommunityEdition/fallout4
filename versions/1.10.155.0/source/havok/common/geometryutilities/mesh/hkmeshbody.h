#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix4f;
class hkMeshShape;
class hkMeshVertexBuffer;
class hkStringPtr;
struct hkInternalClassMember;
struct hkMeshBoneIndexMapping;
struct hkResult;

class hkMeshBody : public hkReferencedObject {
public:
    enum PickDataIdentifier {
        PICK_RIGID_BODY_WITH_BREAKABLE_BODY = 1,
        PICK_USER = 0x1000,
    };
    virtual const hkMeshShape *getMeshShape() const = 0;
    virtual void getTransform(hkMatrix4f &) const = 0;
    virtual void setTransform(const hkMatrix4f &) = 0;
    virtual hkMeshVertexBuffer *getVertexBuffer(int) = 0;
    virtual int getNumIndexedTransforms() = 0;
    virtual void setIndexedTransforms(int, const hkMatrix4f *, int) = 0;
    virtual void getIndexedTransforms(int, hkMatrix4f *, int) = 0;
    virtual void getIndexedInverseTransforms(int, hkMatrix4f *, int) = 0;
    virtual const short *getIndexTransformsOrder() const { return 0; }
    virtual const hkStringPtr *getIndexTransformNames() const { return 0; }
    virtual const hkMeshBoneIndexMapping *getIndexMappings() const { return 0; }
    virtual int getNumIndexMappings() const { return 0; }
    virtual hkResult setPickingData(int, void *) { return hkResult(HK_SUCCESS); }
    virtual void completeUpdate() = 0;
    virtual void completeUpdate(const hkMatrix4f &) = 0;
    virtual const char *getName() const { return 0; }
    virtual void setName(const char *) {}
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkMeshBody);
    hkMeshBody(hkFinishLoadedObjectFlag f) : hkReferencedObject(f) {}
    hkMeshBody() {}
    static const hkInternalClassMember Members[];
};
