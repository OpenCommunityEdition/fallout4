#pragma once
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nitribasedgeom.h"

class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPoint2;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiTriStrips;
class NiTriStripsData;

class NiTriStrips : public NiTriBasedGeom {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiTriStrips *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pObject);
    static NiObject *CreateObject();
protected:
    NiTriStrips();
public:
    NiTriStrips(NiTriStripsData *pkModelData);
    NiTriStrips(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, unsigned short usTriangles, unsigned short usStrips, unsigned short *pusStripLengths, unsigned short *pusStripLists);
    NiTriStrips(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkColor, NiGeometryData::DataFlags pkTexture, unsigned short usTriangles, unsigned short usStrips, unsigned short *pusStripLengths, unsigned short *pusStripLists);
    NiTriStrips(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiColorA> pkTexture, unsigned short usTriangles, unsigned short usStrips, unsigned short *pusStripLengths, unsigned short *pusStripLists);
    NiTriStrips(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkTexture, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles, unsigned short usStrips, unsigned short *pusStripLengths, unsigned short *pusStripLists);
    NiTriStrips(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usTriangles, unsigned short usStrips, unsigned short *pusStripLengths, unsigned short *pusStripLists);
    NiTriStrips(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles, unsigned short usStrips, unsigned short *pusStripLengths, unsigned short *pusStripLists);
    NiTriStrips(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usTriangles, unsigned short usStrips, unsigned short *pusStripLengths, unsigned short *pusStripLists);
    NiTriStrips(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles, unsigned short usStrips, unsigned short *pusStripLengths, unsigned short *pusStripLists);
    virtual NiTriStrips *IsTriStrips() { return this; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
};
