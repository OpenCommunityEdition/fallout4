#pragma once
#include "gamebryo/corelibs/nimain/bsgeometry.h"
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
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiParticles * pDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & stream);
    virtual void LinkObject(NiStream & stream);
    virtual bool RegisterStreamables(NiStream & stream);
    virtual void SaveBinary(NiStream & stream);
    virtual bool IsEqual(NiObject * pObject);
    static NiObject * CreateObject();
protected:
    NiParticles();
public:
    NiParticles(NiParticlesData * pModelData);
    virtual ~NiParticles();
    unsigned int GetActiveVertexCount() const;
    float * GetRadii();
    float * GetSizes();
    NiQuaternion * GetRotations();
    unsigned int GetSubTextureOffsetCount();
    NiColorA * GetSubTextureOffsets();
    NiParticlesData * QModelData();
    void SetModelData(NiParticlesData *);
    virtual NiParticles * IsParticlesGeom();
    bool ShouldSort();
    static float GetGlobalEmissionScale();
    static void SetGlobalEmissionScale(float);
    static void UpdateGlobalEmissionScale(unsigned int uiMaxDesiredParticles);
    static void RecordParticleUpdate(unsigned int auiUpdateCount);
    void SetDistanceFadeSettings(unsigned int, unsigned int, unsigned int, unsigned int);
    float ComputeParticleDistanceFadeSettings(const NiPoint3 & aCameraPos, const NiPoint3 & aParticlePos) const;
    unsigned int QFarBegin() const;
    unsigned int QFarEnd() const;
    unsigned int QNearBegin() const;
    unsigned int QNearEnd() const;
    static const NiRTTI ms_RTTI;
protected:
    static float fGlobalEmissionScaleS;
    static unsigned int uiParticlesUpdatedThisFrameS;
    NiPointer<NiParticlesData> m_spModelData;  // 0x160
    unsigned short sFarFadeBegin;  // 0x168
    unsigned short sFarFadeEnd;  // 0x16a
    unsigned short sNearFadeBegin;  // 0x16c
    unsigned short sNearFadeEnd;  // 0x16e
};
