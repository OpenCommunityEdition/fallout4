#pragma once
#include "bshavokmigration/bhksphererepshape.h"

class NiRTTI;
class NiStream;
class hkpConvexShape;
class hkpShape;
template <class T> class NiTPrimitiveArray;

struct hkConvexShapeCinfo : public hkSphereRepShapeCinfo {
    hkConvexShapeCinfo();
    void Scale(float afScale);
    void WriteCInfo(NiStream &arStream) const;
    static const float fDefaultRadiusSC;
    static const float fDefaultTriMeshRadiusSC;
    float m_radius;
};

class bhkConvexShape : public bhkSphereRepShape {
public:
    virtual const NiRTTI *GetRTTI() const;
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkConvexShape();
    hkpConvexShape *Gethk() const;
    hkpConvexShape *operator*() const;
    virtual ~bhkConvexShape();
    hkConvexShapeCinfo &GetCinfo();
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
