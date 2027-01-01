#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkshapecollection.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/physics2012/collide/shape/compound/collection/hkpshapecollection.h"

class NiPoint3;
class NiRTTI;
class NiStream;
class hkNiTriStripsShapeCinfo;
class hkpShape;
struct hkpShapeBufferStorage;

struct TriangleData {
    unsigned short us1;
    unsigned short us2;
    unsigned short us3;
    unsigned short unused;
    NiPoint3 vNormal;
};

struct SubPartData {
    unsigned int uiFilter;
    unsigned int uiNumVerts;
    unsigned int uiMaterial;
};

class hkPackedNiTriStripsData : public NiObject {
public:
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    static NiObject *CreateObject();
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    hkPackedNiTriStripsData() :
        uiKeyCount(0),
        uiVertCount(0),
        usPartCount(0),
        paTriData(0),
        paVertData(0),
        paCompressedVertData(0),
        paSubPartData(0) {
    }
    virtual ~hkPackedNiTriStripsData();
    static const NiRTTI ms_RTTI;
    unsigned int uiKeyCount;
    unsigned int uiVertCount;
    unsigned short usPartCount;
    TriangleData *paTriData;
    NiPoint3 *paVertData;
    unsigned short *paCompressedVertData;
    SubPartData *paSubPartData;
};

class hkPackedNiTriStripsShapeCinfo : public hkShapeCollectionCinfo {
public:
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    hkPackedNiTriStripsShapeCinfo();
    ~hkPackedNiTriStripsShapeCinfo() { spData = 0; }
    void WriteCInfo(NiStream &arStream) const;
    NiPointer<hkPackedNiTriStripsData> spData;
    float fRadius;
    hkVector4f vScale;
};

class hkPackedNiTriStripsShape : public hkpShapeCollection {
public:
    virtual hkcdShapeType::ShapeTypeEnum getType() const;
    virtual void getAabbImpl(const hkTransformf &localToWorld, float tolerance, hkAabb &out) const;
    hkPackedNiTriStripsShape(const hkPackedNiTriStripsShapeCinfo &arInfo);
    hkPackedNiTriStripsShape(const hkNiTriStripsShapeCinfo &arInfo);
    virtual ~hkPackedNiTriStripsShape();
    float getRadius() const { return fRadius; }
    void setRadius(float);
    const hkVector4f &getScale() { return vScale; }
    void setScale(float);
    void setScale(const hkVector4f &);
    hkPackedNiTriStripsData *getDataPtr() { return spTriStripsData; }
    virtual unsigned int getFirstKey() const;
    virtual unsigned int getNextKey(unsigned int aOldKey) const;
    virtual const hkpShape *getChildShape(unsigned int aKey, hkpShapeBufferStorage &arBuffer) const;
    virtual unsigned int getCollisionFilterInfo(unsigned int aKey) const;
    virtual void getAabb(const hkTransformf &arLocalToWorld, float afTolerance, hkAabb &arOut) const;
    void CalcWorldAabb(const hkTransformf &localToWorld);
    void CopyCinfo(hkPackedNiTriStripsShapeCinfo &arInfo) const;
protected:
    hkPackedNiTriStripsData *CreateDataArrays(const hkNiTriStripsShapeCinfo &arInfo);
    hkTransformf AabbTransform;
    hkAabb WorldAabb;
    float fAabbScale;
    NiPointer<hkPackedNiTriStripsData> spTriStripsData;
    hkVector4f vScale;
    float fRadius;
};
