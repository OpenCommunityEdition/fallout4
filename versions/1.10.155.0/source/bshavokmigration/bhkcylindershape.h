#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkconvexshape.h"
#include "bshavokmigration/bhkmigrationconvert.h"

class NiCloningProcess;
class NiColor;
class NiNode;
class NiObject;
class NiPoint3;
class NiRTTI;
class NiStream;
class bhkSerializable;
class hkContactPoint;
class hkSerializableCinfo;
class hkSphere;
class hkTransformf;
class hkVector4f;
class hkpCylinderShape;
class hkpShape;
template <class T> class NiTPrimitiveArray;

struct hkCylinderShapeCinfo : public hkConvexShapeCinfo {
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    hkCylinderShapeCinfo();
    void Scale(float afScale);
    __declspec(align(16)) bhkVector4 m_vertexA;
    bhkVector4 m_vertexB;
    float fCylinderRadius;
};

class bhkCylinderShape : public bhkConvexShape {
public:
    virtual const NiRTTI *GetRTTI() const;
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkCylinderShape(const hkVector4f &arVA, const hkVector4f &arVB, float afRad);
    bhkCylinderShape(const NiPoint3 &arVA, const NiPoint3 &arVB, float afRad);
    bhkCylinderShape(const hkCylinderShapeCinfo &);
    bhkCylinderShape();
    virtual ~bhkCylinderShape();
    hkpCylinderShape *Gethk() const;
    hkpCylinderShape *operator*() const;
    hkCylinderShapeCinfo &GetCinfo();
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    void Init(const hkVector4f &arTop, const hkVector4f &arBottom, float afRad, float afPaddingRadius);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const;
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual void BuildDisplayGeometry(NiNode *apNode, const NiColor &arDefColor);
    float GetCylinderRadius();
    void SetCylinderRadius(float);
    void SetVertex(int, const hkVector4f &);
    void SetVertex(int, const NiPoint3 &);
    NiPoint3 GetVertex(int);
    const hkVector4f &GethkVertex(int aiInd);
    static bhkCylinderShape *Getbhk(const hkpShape *);
    bool GetClosestPoints(const hkSphere &arSphere, const hkTransformf &arTrans, hkContactPoint &arCPoint);
protected:
    void CopyCinfo(hkCylinderShapeCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
