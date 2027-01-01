#pragma once
#include "bshavokmigration/bhkshape.h"

class NiRTTI;
class NiStream;
class hkpHeightFieldShape;
class hkpShape;
template <class T> class NiTPrimitiveArray;

struct hkHeightFieldShapeCinfo : public hkShapeCinfo {
};

class bhkHeightFieldShape : public bhkShape {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkHeightFieldShape();
    virtual ~bhkHeightFieldShape();
    hkpHeightFieldShape *Gethk() const;
    hkpHeightFieldShape *operator*() const;
    hkHeightFieldShapeCinfo &GetCinfo();
    virtual bool WriteCInfo(NiStream &arStream);
    static bhkHeightFieldShape *Getbhk(const hkpShape *);
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
