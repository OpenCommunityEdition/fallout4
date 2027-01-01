#pragma once
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiCloningProcess;
class NiColorA;
class NiObject;
class NiParticles;
class NiParticlesData;
class NiPoint3;
class NiQuaternion;
class NiRTTI;
class NiStream;

class NiParticles : public BSGeometry {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiParticles *pDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &stream);
    virtual void LinkObject(NiStream &stream);
    virtual bool RegisterStreamables(NiStream &stream);
    virtual void SaveBinary(NiStream &stream);
    virtual bool IsEqual(NiObject *pObject);
    static NiObject *CreateObject();
protected:
    NiParticles();
public:
    NiParticles(NiParticlesData *pModelData);
    virtual ~NiParticles();
    unsigned int GetActiveVertexCount() const { return m_spModelData->GetActiveVertexCount(); }
    float *GetRadii();
    float *GetSizes();
    NiQuaternion *GetRotations();
    unsigned int GetSubTextureOffsetCount();
    NiColorA *GetSubTextureOffsets();
    NiParticlesData *QModelData() { return m_spModelData; }
    void SetModelData(NiParticlesData *);
    virtual NiParticles *IsParticlesGeom();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    bool ShouldSort();
    static float GetGlobalEmissionScale() { return fGlobalEmissionScaleS; }
    static void SetGlobalEmissionScale(float);
    static void UpdateGlobalEmissionScale(unsigned int uiMaxDesiredParticles);
    static void RecordParticleUpdate(unsigned int auiUpdateCount);
    void SetDistanceFadeSettings(unsigned int, unsigned int, unsigned int, unsigned int);
    float ComputeParticleDistanceFadeSettings(const NiPoint3 &aCameraPos, const NiPoint3 &aParticlePos) const;
    unsigned int QFarBegin() const;
    unsigned int QFarEnd() const;
    unsigned int QNearBegin() const;
    unsigned int QNearEnd() const;
    static const NiRTTI ms_RTTI;
protected:
    static float fGlobalEmissionScaleS;
    static unsigned int uiParticlesUpdatedThisFrameS;
    NiPointer<NiParticlesData> m_spModelData;
    unsigned short sFarFadeBegin;
    unsigned short sFarFadeEnd;
    unsigned short sNearFadeBegin;
    unsigned short sNearFadeEnd;
};

#include "gamebryo/corelibs/nimain/niparticles.inl"
