#pragma once
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nitribasedgeomdata.h"

class NiColorA;
class NiObject;
class NiPoint2;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiTriShapeData;

class NiTriShapeData : public NiTriBasedGeomData {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiTriShapeData();
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, unsigned int auiTriangles, unsigned short *pusTriList);
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkColor, NiGeometryData::DataFlags pkTexture, unsigned int auiTriangles, unsigned short *pusTriList);
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiColorA> pkTexture, unsigned int auiTriangles, unsigned short *pusTriList);
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkTexture, NiGeometryData::DataFlags eNBTMethod, unsigned int auiTriangles, unsigned short *pusTriList);
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned int auiTriangles, unsigned short *pusTriList);
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, NiGeometryData::DataFlags eNBTMethod, unsigned int auiTriangles, unsigned short *pusTriList);
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned int auiTriangles, unsigned short *pusTriList);
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, NiGeometryData::DataFlags eNBTMethod, unsigned int auiTriangles, unsigned short *pusTriList);
    virtual ~NiTriShapeData();
    unsigned int GetTriListLength() const { return m_uiTriListLength; }
    const unsigned short *GetTriList() const;
    unsigned short *GetTriList();
    virtual void GetTriangleIndices(unsigned short i, unsigned short &i0, unsigned short &i1, unsigned short &i2) const;
    void Replace(unsigned int auiTriangles, unsigned short *pusTriList);
    void LetVerticesShareNormal(unsigned short, unsigned short);
    void SetData(unsigned int auiTriangles, unsigned short *pusTriList);
    virtual NiTriShapeData *IsTriShapeData() { return this; }
    virtual void CalculateNormals();
    virtual void GetStripData(unsigned short &usStrips, const unsigned short *&pusStripLengths, const unsigned short *&pusTriList, unsigned int &uiStripLengthSum) const;
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
protected:
    unsigned int m_uiTriListLength;
    unsigned short *m_pusTriList;
};
