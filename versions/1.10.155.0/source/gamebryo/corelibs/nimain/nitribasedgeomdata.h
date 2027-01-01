#pragma once
#include "gamebryo/corelibs/nimain/nigeometrydata.h"

class NiColorA;
class NiObject;
class NiPoint2;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiTriBasedGeomData : public NiGeometryData {
public:
    virtual void SetActiveTriangleCount(unsigned short);
    virtual unsigned short GetActiveTriangleCount() const;
    virtual void GetTriangleIndices(unsigned short, unsigned short &, unsigned short &, unsigned short &) const;
    virtual void GetStripData(unsigned short &, const unsigned short *&, const unsigned short *&, unsigned int &) const;
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    virtual ~NiTriBasedGeomData();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    unsigned short GetTriangleCount() const { return m_usTriangles; }
    void SetTriangleCount(unsigned short);
protected:
    NiTriBasedGeomData();
    NiTriBasedGeomData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles);
public:
    static const NiRTTI ms_RTTI;
protected:
    unsigned short m_usTriangles;
};

#include "gamebryo/corelibs/nimain/nitribasedgeomdata.inl"
