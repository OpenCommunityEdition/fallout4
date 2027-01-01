#pragma once
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nigeometry.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/niparticle/nipsysemitter.h"

class BSTArrayHeapAllocator;
class BSTriShape;
class NiAVObject;
class NiCloningProcess;
class NiColorA;
class NiGeometry;
class NiObject;
class NiPSysMeshEmitter;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiPSysMeshEmitter : public NiPSysEmitter {
public:
    enum MeshEmissionType {
        NI_EMIT_FROM_VERTICES,
        NI_EMIT_FROM_FACE_CENTER,
        NI_EMIT_FROM_EDGE_CENTER,
        NI_EMIT_FROM_FACE_SURFACE,
        NI_EMIT_FROM_EDGE_SURFACE,
        NI_EMIT_MAX,
    };
    enum InitialVelocityType {
        NI_VELOCITY_USE_NORMALS,
        NI_VELOCITY_USE_RANDOM,
        NI_VELOCITY_USE_DIRECTION,
        NI_VELOCITY_MAX,
    };
    typedef BSTArray<float, BSTArrayHeapAllocator> CDF;
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPSysMeshEmitter *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiAlignedNewDelete
protected:
    NiPSysMeshEmitter();
public:
    NiPSysMeshEmitter(const char *pcName, BSTriShape *pkGeomEmitter, MeshEmissionType eMeshEmissionType, InitialVelocityType eInitialVelocityType, NiPoint3 kEmitAxis, float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar, float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor, float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar);
    void AddGeometryEmitter(BSTriShape *pkGeomEmitter);
    void RemoveGeometryEmitter(unsigned int);
    void RemoveAllGeometryEmitters();
    BSTriShape *GetGeometryEmitter(unsigned int uiWhichEmitter);
    unsigned int GetGeometryEmitterCount();
    unsigned int GetGeometryEmitterArrayCount();
    void AddNiGeometryEmitter(NiGeometry *pkGeomEmitter);
    NiGeometry *GetNiGeometryEmitter(unsigned int uiWhichEmitter);
    unsigned int GetNiGeometryEmitterArrayCount();
    MeshEmissionType GetMeshEmissionType();
    void SetMeshEmissionType(MeshEmissionType eMeshEmissionType) { m_eEmissionType = eMeshEmissionType; }
    InitialVelocityType GetInitialVelocityType();
    void SetInitialVelocityType(InitialVelocityType);
    const NiPoint3 &GetEmitAxis();
    void SetEmitAxis(const NiPoint3 &);
    virtual void ProcessClone(NiCloningProcess &kCloning);
    void SetUseEmitterSizeAdjustments(bool abUse) { bUseEmitterSizeAdjustments = abUse; }
protected:
    virtual float QEmitRateMultiplier();
    virtual float QRadiusMultiplier();
public:
    virtual void ComputeInitialPositionAndVelocity(NiPoint3 &kPosition, NiPoint3 &kVelocity);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
protected:
    bool EmitFromVertex(BSTriShape *, NiPoint3 &, NiPoint3 &);
    bool EmitFromFace(BSTriShape *pkGeomEmitter, const BSTArray<float, BSTArrayHeapAllocator> &TriangleCDF, NiPoint3 &kPosition, NiPoint3 &kVelocity);
    bool EmitFromEdge(BSTriShape *, NiPoint3 &, NiPoint3 &);
    void TransformIntoCoordinateSpace(NiAVObject *pkObj, NiPoint3A &kPosition, NiPoint3A &kVelocity);
    bool EmitFromSkinnedVertex(BSTriShape *pkGeomEmitter, NiPoint3 &kPosition, NiPoint3 &kVelocity);
    bool EmitFromSkinnedFace(BSTriShape *pkGeomEmitter, const BSTArray<float, BSTArrayHeapAllocator> &TriangleCDF, NiPoint3 &kPosition, NiPoint3 &kVelocity);
    bool EmitFromSkinnedEdge(BSTriShape *, NiPoint3 &, NiPoint3 &);
    void RecomputeCDFs();
public:
    static const NiRTTI ms_RTTI;
protected:
    BSTArray<float, BSTArrayHeapAllocator> GeomAreaCDF;
    BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator> TriangleAreaCDF;
    bool bGeomListChanged;
    float fSurfaceArea;
    bool bUseEmitterSizeAdjustments;
    NiTObjectArray<NiPointer<BSTriShape> > m_kGeomEmitterArray;
    NiTObjectArray<NiPointer<NiGeometry> > m_kNiGeomEmitterArray;
    InitialVelocityType m_eInitVelocityType;
    MeshEmissionType m_eEmissionType;
    NiPoint3A m_kEmitAxis;
};

#include "gamebryo/corelibs/niparticle/nipsysmeshemitter.inl"
