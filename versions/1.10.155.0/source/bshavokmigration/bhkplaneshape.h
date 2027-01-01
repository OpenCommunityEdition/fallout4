#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkheightfieldshape.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "havok/physics2012/collide/shape/heightfield/plane/hkpplaneshape.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class bhkSerializable;
class hkAabb;
class hkSerializableCinfo;
class hkVector4f;
class hkpShape;
template <class T> class NiTPrimitiveArray;

struct hkPlaneShapeCinfo : public hkHeightFieldShapeCinfo {
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    void Scale(float afScale);
    __declspec(align(16)) bhkVector4 m_plane;
    bhkVector4 m_aabbHalfExtents;
    bhkVector4 m_aabbCenter;
};

class ahkpPlaneShape : public hkpPlaneShape {
public:
    ahkpPlaneShape(const hkVector4f &, const hkAabb &);
    const hkVector4f &getAabbCenter() const { return m_aabbCenter; }
    const hkVector4f &getAabbHalfExtents() const { return m_aabbHalfExtents; }
};

class bhkPlaneShape : public bhkHeightFieldShape {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkPlaneShape(const hkPlaneShapeCinfo &);
    bhkPlaneShape() { ++iCount; }
    virtual ~bhkPlaneShape();
    ahkpPlaneShape *Gethk() const { return static_cast<ahkpPlaneShape *>(phkObject); }
    ahkpPlaneShape *operator*() const { return static_cast<ahkpPlaneShape *>(phkObject); }
    hkPlaneShapeCinfo &GetCinfo() {
        bool bResult;
        return static_cast<hkPlaneShapeCinfo &>(CreateCinfo(bResult));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const { return 64; }
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool WriteCInfo(NiStream &arStream);
    void GetPlane(hkVector4f &arPlane);
    static bhkPlaneShape *Getbhk(const hkpShape *);
protected:
    void CopyCinfo(hkPlaneShapeCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
