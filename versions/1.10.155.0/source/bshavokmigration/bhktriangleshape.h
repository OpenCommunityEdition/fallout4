#pragma once
#include "bshavokmigration/bhkconvexshape.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "havok/physics2012/collide/shape/convex/triangle/hkptriangleshape.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class bhkSerializable;
class hkSerializableCinfo;
class hkVector4f;
class hkpShape;
template <class T> class NiTPrimitiveArray;

struct hkTriangleShapeCinfo : public hkConvexShapeCinfo {
    hkTriangleShapeCinfo() {}
    void Scale(float afScale);
    __declspec(align(16)) bhkVector4 m_vertexA;
    bhkVector4 m_vertexB;
    bhkVector4 m_vertexC;
};

class bhkTriangleShape : public bhkConvexShape {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkTriangleShape(const hkTriangleShapeCinfo &);
    bhkTriangleShape() { ++iCount; }
    virtual ~bhkTriangleShape();
    hkpTriangleShape *Gethk() const { return static_cast<hkpTriangleShape *>(phkObject); }
    hkpTriangleShape *operator*() const { return Gethk(); }
    hkTriangleShapeCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkTriangleShapeCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const { return sizeof(hkTriangleShapeCinfo); }
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    static bhkTriangleShape *Getbhk(const hkpShape *);
    const hkVector4f *GethkVertices() const;
protected:
    void CopyCinfo(hkTriangleShapeCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
