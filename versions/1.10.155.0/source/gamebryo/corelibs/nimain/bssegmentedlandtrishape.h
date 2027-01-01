#pragma once
#include "gamebryo/corelibs/nimain/bssegmentedtrishape.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"

class BSSegmentedLandTriShape;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPoint2;
class NiPoint3;
class NiRTTI;

class BSSegmentedLandTriShape : public BSSegmentedTriShape {
public:
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSSegmentedLandTriShape *, NiCloningProcess &);
    BSSegmentedLandTriShape();
    BSSegmentedLandTriShape(unsigned short, NiGeometryData::TPtrAllocation<NiPoint3>, NiGeometryData::TPtrAllocation<NiPoint3>, NiGeometryData::TPtrAllocation<NiColorA>, NiGeometryData::TPtrAllocation<NiPoint2>, NiGeometryData::DataFlags, unsigned short, unsigned short *, unsigned int);
    virtual ~BSSegmentedLandTriShape();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void SetSegment(unsigned int, unsigned int, unsigned int, unsigned int);
    unsigned int QMaskForSegment(unsigned int) const;
    static void SetSystemSingleDraw(bool);
    static bool QSystemSingleDraw();
    static const NiRTTI ms_RTTI;
protected:
    static bool bForceSingleDraw;
    unsigned int *puiTextureMask;
};
