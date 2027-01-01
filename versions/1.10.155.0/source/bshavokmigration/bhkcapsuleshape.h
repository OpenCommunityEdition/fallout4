#pragma once
#include "bshavokmigration/bhkconvexshape.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "havok/physics2012/collide/shape/convex/capsule/hkpcapsuleshape.h"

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
class hkpShape;
struct hkGeometry;
template <class T> class NiTPrimitiveArray;

struct hkCapsuleShapeCinfo : public hkConvexShapeCinfo {
    hkCapsuleShapeCinfo() { m_vertexB.set(1.0f, 0.0f, 0.0f, 0.0f); }
    void Scale(float afScale);
    void WriteCInfo(NiStream &) const;
    __declspec(align(16)) bhkVector4 m_vertexA;
    bhkVector4 m_vertexB;
};

class bhkCapsuleShape : public bhkConvexShape {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkCapsuleShape(const hkVector4f &arVA, const hkVector4f &arVB, float afRad);
    bhkCapsuleShape(const NiPoint3 &arVA, const NiPoint3 &arVB, float afRad);
    bhkCapsuleShape(const hkCapsuleShapeCinfo &);
    bhkCapsuleShape() { ++iCount; }
    virtual ~bhkCapsuleShape();
    hkpCapsuleShape *Gethk() const { return static_cast<hkpCapsuleShape *>(phkObject); }
    hkpCapsuleShape *operator*() const { return Gethk(); }
    hkCapsuleShapeCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkCapsuleShapeCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    void Init(const hkVector4f &arTop, const hkVector4f &arBottom, float afRad);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const { return sizeof(hkCapsuleShapeCinfo); }
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual void BuildDisplayGeometry(NiNode *apNode, const NiColor &arDefColor);
    void SetVertex(int, const hkVector4f &);
    void SetVertex(int, const NiPoint3 &);
    NiPoint3 GetVertex(int aiInd);
    const hkVector4f &GethkVertex(int aiInd);
    static bhkCapsuleShape *Getbhk(const hkpShape *);
    bool GetClosestPoints(const hkSphere &arSphere, const hkTransformf &arTrans, hkContactPoint &arCPoint);
    void GetDisplayGeometry(hkGeometry &outGeometry);
protected:
    void CopyCinfo(hkCapsuleShapeCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
