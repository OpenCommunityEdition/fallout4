#pragma once
#include "bshavokmigration/bhkshape.h"

class NiRTTI;
class NiStream;
class hkSphere;
class hkpShape;
class hkpSphereRepShape;
template <class T> class NiTPrimitiveArray;

struct hkSphereRepShapeCinfo : public hkShapeCinfo {
    hkSphereRepShapeCinfo();
    void WriteCInfo(NiStream &arStream) const { hkShapeCinfo::WriteCInfo(arStream); }
};

class bhkSphereRepShape : public bhkShape {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkSphereRepShape();
    virtual ~bhkSphereRepShape();
    hkpSphereRepShape *Gethk() const;
    hkpSphereRepShape *operator*() const;
    const hkSphere *GethkCollisionSpheres(hkSphere *) const;
    static bhkSphereRepShape *Getbhk(const hkpShape *);
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
