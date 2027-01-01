#pragma once
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nitribasedgeom.h"
#include "gamebryo/corelibs/nimain/nitrishapedata.h"

class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPoint2;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiTriShape;
class NiTriShapeData;

class NiTriShape : public NiTriBasedGeom {
public:
    virtual void CopyTo(NiTriShape *pkDest, NiCloningProcess &kCloning);
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiTriShape *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiTriShape();
public:
    NiTriShape(NiTriShapeData *pkModelData);
    NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, unsigned short usTriangles, unsigned short *pusTriList);
    NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkColor, NiGeometryData::DataFlags pkTexture, unsigned short usTriangles, unsigned short *pusTriList);
    NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiColorA> pkTexture, unsigned short usTriangles, unsigned short *pusTriList);
    NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkTexture, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles, unsigned short *pusTriList);
    NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usTriangles, unsigned short *pusTriList);
    NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles, unsigned short *pusTriList);
    NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usTriangles, unsigned short *pusTriList);
    NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles, unsigned short *pusTriList);
    virtual ~NiTriShape();
    unsigned int GetTriListLength() const { return static_cast<NiTriShapeData *>(m_spModelData.getPtr())->GetTriListLength(); }
    unsigned short *GetTriList() const { return static_cast<NiTriShapeData *>(m_spModelData.getPtr())->GetTriList(); }
    virtual NiTriShape *IsNiTriShape() { return this; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
};
