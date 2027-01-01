#pragma once
#include "bshavokmigration/bhkconvexshape.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics2012/collide/shape/convex/convexvertices/hkpconvexverticesshape.h"

class NiCloningProcess;
class NiColor;
class NiNode;
class NiObject;
class NiPoint3;
class NiRTTI;
class NiStream;
class bhkSerializable;
class hkSerializableCinfo;
class hkpShape;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;
template <class T> class NiTPrimitiveArray;

struct hkConvexVerticesShapeCinfo : public hkConvexShapeCinfo {
    hkConvexVerticesShapeCinfo() {}
    void Scale(float afScale);
    void WriteCInfo(NiStream &arStream) const;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planeEquations;
};

class bhkConvexVerticesShape : public bhkConvexShape {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkConvexVerticesShape(const hkConvexVerticesShapeCinfo &arInfo);
    bhkConvexVerticesShape() { ++iCount; }
    virtual ~bhkConvexVerticesShape();
    hkpConvexVerticesShape *Gethk() const { return static_cast<hkpConvexVerticesShape *>(phkObject); }
    hkpConvexVerticesShape *operator*() const { return Gethk(); }
    hkConvexVerticesShapeCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkConvexVerticesShapeCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const { return sizeof(hkConvexVerticesShapeCinfo); }
    virtual int LoadCInfo(NiStream &arStream);
    virtual bool WriteCInfo(NiStream &arStream);
    virtual void BuildDisplayGeometry(NiNode *apNode, const NiColor &arDefColor);
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    static bhkConvexVerticesShape *CreateFromHull(hkArray<hkVector4f, hkContainerHeapAllocator> &arVerts, float afConvexRadius);
    static bhkConvexVerticesShape *CreateFromHull(const NiPoint3 *apVerts, unsigned int aiNumVerts, float afConvexRadius);
    static bhkConvexVerticesShape *Create(const NiPoint3 *apVerts, unsigned int aiNumVerts, float afConvexRadius);
    static bhkConvexVerticesShape *Getbhk(const hkpShape *);
protected:
    void CopyCinfo(hkConvexVerticesShapeCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
