#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "bshavokmigration/bhkshapecollection.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/physics2012/collide/shape/compound/collection/hkpshapecollection.h"

class NiStream;
class NiTriStripsData;
class hkpShape;
struct hkpShapeBufferStorage;

class MaterialGeomData : public NiGeometryData {
public:
    unsigned int GetMaterial() const { return m_uiMaterialCRC; }
    void SetMaterial(unsigned int);
};

class hkNiTriStripsData {
public:
    hkNiTriStripsData(unsigned int aiFilter);
    int GetMaterial() const;
    bool operator==(const hkNiTriStripsData &arSource) const;
    bool operator!=(const hkNiTriStripsData &arSource) const;
    NiPointer<NiTriStripsData> spGeom;
    unsigned int iFilter;
};

class hkNiTriStripsShapeCinfo : public hkShapeCollectionCinfo {
public:
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    hkNiTriStripsShapeCinfo();
    int getNumSubparts() const { return pShapesA.GetSize(); }
    hkNiTriStripsData &getAt(unsigned int aiIndex) const;
    void WriteCInfo(NiStream &arStream) const;
    float m_radius;
    NiTLargePrimitiveArray<hkNiTriStripsData> pShapesA;
    __declspec(align(16)) bhkVector4 Scale;
};

class hkNiTriStripsShape : public hkpShapeCollection {
public:
    virtual void getAabbImpl(const hkTransformf &localToWorld, float tolerance, hkAabb &out) const;
    virtual hkcdShapeType::ShapeTypeEnum getType() const;
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    hkNiTriStripsShape(const hkNiTriStripsShapeCinfo &arInfo);
    virtual ~hkNiTriStripsShape();
    void addSubpart(const hkNiTriStripsData &arData);
    int getNumSubparts() const { return pShapesA.GetSize(); }
    unsigned int getCollisionFilterAt(int aiIndex) const;
    NiTriStripsData *getGeomDataAt(int aiIndex) const;
    const hkNiTriStripsData &getSubpartAt(int aiIndex) const;
    hkNiTriStripsData &getSubpartAt(int aiIndex);
    const hkNiTriStripsData &getSubPart(unsigned int aKey) const;
    float getRadius() const;
    void setRadius(float);
    const hkVector4f &getScale();
    void setScale(float arScale);
    void setScale(const hkVector4f &arScale) { Scale = arScale; }
    const NiTLargePrimitiveArray<hkNiTriStripsData> &GetShapeArray();
    virtual unsigned int getFirstKey() const;
    virtual unsigned int getNextKey(unsigned int aOldKey) const;
    void CalcWorldAabb(const hkTransformf &localToWorld);
    bool isChildShapeDegenerate(unsigned int aKey) const;
    virtual const hkpShape *getChildShape(unsigned int aKey, hkpShapeBufferStorage &arBuffer) const;
    virtual unsigned int getCollisionFilterInfo(unsigned int aKey) const;
    virtual void getAabb(const hkTransformf &arLocalToWorld, float afTolerance, hkAabb &arOut) const;
    void CopyCinfo(hkNiTriStripsShapeCinfo &arInfo) const;
protected:
    hkTransformf AabbTransform;
    hkAabb WorldAabb;
    hkVector4f Scale;
    float m_radius;
    NiTLargePrimitiveArray<hkNiTriStripsData> pShapesA;
};
