#pragma once
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nitrishape.h"

class BSGeometrySegmentSharedData;
class BSSegmentedTriShape;
class NiCloningProcess;
class NiColorA;
class NiCullingProcess;
class NiObject;
class NiPoint2;
class NiPoint3;
class NiRTTI;
class NiStream;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class BSSegmentedTriShape : public NiTriShape {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(BSSegmentedTriShape *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    BSSegmentedTriShape();
public:
    BSSegmentedTriShape(const unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, NiGeometryData::DataFlags eNBTMethod, const unsigned short usTriangles, unsigned short *pusTriList, const unsigned int auiNumSegments, const BSTSmartPointer<BSGeometrySegmentSharedData, BSTSmartPointerIntrusiveRefCount> &arspSharedData);
    virtual ~BSSegmentedTriShape();
    virtual void OnVisible(NiCullingProcess &kCuller);
    virtual BSSegmentedTriShape *IsSegmentedTriShape() { return this; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static void SetSystemDisabled(bool abDisable) { bDisableSegmentedTriShapes = abDisable; }
    static bool QSystemDisabled();
    BSGeometrySegmentData &GetSegmentData() { return SegmentData; }
    static const NiRTTI ms_RTTI;
protected:
    static bool bDisableSegmentedTriShapes;
    BSGeometrySegmentData SegmentData;
};
