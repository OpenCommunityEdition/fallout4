#pragma once
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nitribasedgeomdata.h"

class NiColorA;
class NiObject;
class NiPoint2;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiTriStripsData;

class NiTriStripsData : public NiTriBasedGeomData {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiTriStripsData();
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, unsigned short usTriangles, unsigned short usStrips, unsigned short *pusStripLengths, unsigned short *pusStripLists);
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkColor, NiGeometryData::DataFlags pkTexture, unsigned short usTriangles, unsigned short usStrips, unsigned short *pusStripLengths, unsigned short *pusStripLists);
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiColorA> pkTexture, unsigned short usTriangles, unsigned short usStrips, unsigned short *pusStripLengths, unsigned short *pusStripLists);
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkTexture, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles, unsigned short usStrips, unsigned short *pusStripLengths, unsigned short *pusStripLists);
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usTriangles, unsigned short usStrips, unsigned short *pusStripLengths, unsigned short *pusStripLists);
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles, unsigned short usStrips, unsigned short *pusStripLengths, unsigned short *pusStripLists);
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usTriangles, unsigned short usStrips, unsigned short *pusStripLengths, unsigned short *pusStripLists);
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles, unsigned short usStrips, unsigned short *pusStripLengths, unsigned short *pusStripLists);
    virtual ~NiTriStripsData();
    virtual void GetTriangleIndices(unsigned short i, unsigned short &i0, unsigned short &i1, unsigned short &i2) const;
    unsigned short GetStripCount() const { return m_usStrips; }
    unsigned short *GetStripLengths() const { return m_pusStripLengths; }
    unsigned short *GetStripLists() const;
    unsigned short GetStripLengthSum() const { return m_usTriangles + m_usStrips * 2; }
    virtual NiTriStripsData *IsTriStripsData() { return this; }
    void SetData(unsigned short usStrips, unsigned short *pusStripLengths, unsigned short *pusStripLists);
    void Replace(unsigned short usStrips, unsigned short *pusStripLengths, unsigned short *pusStripLists);
    virtual void CalculateNormals();
    virtual void GetStripData(unsigned short &usStrips, const unsigned short *&pusStripLengths, const unsigned short *&pusTriList, unsigned int &uiStripLengthSum) const;
    virtual unsigned int GetBlockAllocationSize() const;
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
protected:
    void CheckStrips() const {}
public:
    static const NiRTTI ms_RTTI;
protected:
    unsigned short m_usStrips;
    unsigned short *m_pusStripLengths;
    unsigned short *m_pusStripLists;
};
