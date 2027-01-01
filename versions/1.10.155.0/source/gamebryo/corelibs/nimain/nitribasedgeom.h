#pragma once
#include "gamebryo/corelibs/nimain/nigeometry.h"
#include "gamebryo/corelibs/nimain/nitribasedgeomdata.h"

class NiCloningProcess;
class NiGeometryData;
class NiObject;
class NiRTTI;
class NiStream;
class NiTriBasedGeom;
class NiTriBasedGeomData;

class NiTriBasedGeom : public NiGeometry {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiTriBasedGeom *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    virtual ~NiTriBasedGeom();
    virtual void SetModelData(NiGeometryData *pkModelData);
    virtual unsigned int GetRenderableTris(unsigned int auiLODMode);
    unsigned short GetTriangleCount() const { return static_cast<NiTriBasedGeomData *>(m_spModelData.getPtr())->GetTriangleCount(); }
    void SetActiveTriangleCount(unsigned short);
    unsigned short GetActiveTriangleCount() const;
    virtual NiTriBasedGeom *IsNiTriBasedGeom() { return this; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void GetTriangleIndices(unsigned short, unsigned short &, unsigned short &, unsigned short &) const;
protected:
    NiTriBasedGeom();
    NiTriBasedGeom(NiTriBasedGeomData *pkModelData);
public:
    static const NiRTTI ms_RTTI;
};

#include "gamebryo/corelibs/nimain/nitribasedgeom.inl"
