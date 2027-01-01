#pragma once
#include "bshavokmigration/bhkshape.h"
#include "havok/physics2012/collide/shape/heightfield/hkpheightfieldshape.h"

class NiRTTI;
class NiStream;
class hkpShape;
template <class T> class NiTPrimitiveArray;

struct hkHeightFieldShapeCinfo : public hkShapeCinfo {
};

class bhkHeightFieldShape : public bhkShape {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkHeightFieldShape() { ++iCount; }
    virtual ~bhkHeightFieldShape();
    hkpHeightFieldShape *Gethk() const { return static_cast<hkpHeightFieldShape *>(phkObject); }
    hkpHeightFieldShape *operator*() const { return Gethk(); }
    hkHeightFieldShapeCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkHeightFieldShapeCinfo &>(CreateCinfo(bc));
    }
    virtual bool WriteCInfo(NiStream &arStream);
    static bhkHeightFieldShape *Getbhk(const hkpShape *);
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
