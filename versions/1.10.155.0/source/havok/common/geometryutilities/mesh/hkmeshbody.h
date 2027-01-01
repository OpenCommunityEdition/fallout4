#pragma once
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
    virtual const hkMeshShape * getMeshShape() const = 0;
    virtual void getTransform(hkMatrix4f &) const = 0;
    virtual void setTransform(const hkMatrix4f &) = 0;
    virtual hkMeshVertexBuffer * getVertexBuffer(int) = 0;
    virtual int getNumIndexedTransforms() = 0;
    virtual void setIndexedTransforms(int, const hkMatrix4f *, int) = 0;
    virtual void getIndexedTransforms(int, hkMatrix4f *, int) = 0;
    virtual void getIndexedInverseTransforms(int, hkMatrix4f *, int) = 0;
    virtual const short * getIndexTransformsOrder() const;
    virtual const hkStringPtr * getIndexTransformNames() const;
    virtual const hkMeshBoneIndexMapping * getIndexMappings() const;
    virtual int getNumIndexMappings() const;
    virtual hkResult setPickingData(int, void *);
    virtual void completeUpdate() = 0;
    virtual void completeUpdate(const hkMatrix4f &) = 0;
    virtual const char * getName() const;
    virtual void setName(const char *);
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMeshBody(hkFinishLoadedObjectFlag);
    hkMeshBody();
    static const hkInternalClassMember Members[0];
};
