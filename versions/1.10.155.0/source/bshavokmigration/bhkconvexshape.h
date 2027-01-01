#pragma once
#include "bshavokmigration/bhksphererepshape.h"
#include "havok/physics2012/collide/shape/convex/hkpconvexshape.h"

class NiRTTI;
class NiStream;
class hkpShape;
template <class T> class NiTPrimitiveArray;

struct hkConvexShapeCinfo : public hkSphereRepShapeCinfo {
    hkConvexShapeCinfo() : m_radius(fDefaultRadiusSC) {}
    void Scale(float afScale);
    void WriteCInfo(NiStream &arStream) const;
    static const float fDefaultRadiusSC;
    static const float fDefaultTriMeshRadiusSC;
    float m_radius;
};

class bhkConvexShape : public bhkSphereRepShape {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkConvexShape() { ++iCount; }
    hkpConvexShape *Gethk() const { return static_cast<hkpConvexShape *>(phkObject); }
    hkpConvexShape *operator*() const { return Gethk(); }
    virtual ~bhkConvexShape();
    hkConvexShapeCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkConvexShapeCinfo &>(CreateCinfo(bc));
    }
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    float GetRadius();
    void SetRadius(float);
    static bhkConvexShape *Getbhk(const hkpShape *);
protected:
    void CopyCinfo(hkConvexShapeCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
