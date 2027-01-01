#pragma once
#include "bscore/bsscraparray.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiColorA;
class NiQuaternion;
class NiRTTI;
class NiStream;

class NiParticlesData : public NiObject {
public:
    class SortData {
    public:
        SortData(unsigned int auiVerts, const NiPoint3 &arDir);
        void Sort(unsigned int auiActive, const NiPoint3 *apVerts);
        const BSScrapArray<unsigned short> &QRenderOrder() const;
    protected:
        void QuickSort(int aiLeft, int aiRight);
        NiPoint3 SortDir;
        BSScrapArray<unsigned short> usRenderOrderA;
        BSScrapArray<float> fDepthA;
    };
    virtual void SetActiveVertexCount(unsigned short usActive);
    virtual unsigned short GetActiveVertexCount() const { return m_usActive; }
    virtual void RemoveParticle(unsigned short usParticle);
    virtual void CalculateNormals() {}
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiParticlesData();
    NiParticlesData(unsigned short usVertices);
    virtual ~NiParticlesData();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    const float *GetRadii() const;
    float *GetRadii();
    const float *GetSizes() const;
    float *GetSizes();
    const unsigned char *GetTextureIndices() const;
    unsigned char *GetTextureIndices();
    const NiColorA *GetSubTextureOffsets() const;
    NiColorA *GetSubTextureOffsets();
    unsigned int GetSubTextureOffsetCount() const;
    float QAspectRatio() const { return fAspectRatio; }
    void SetAspectRatio(float afRatio) { fAspectRatio = afRatio; }
    bool QVelocityOrientation() const;
    void SetVelocityOrientation(bool abVelocityOrientation);
    bool QInitialRotationFromVelocity() const;
    void SetInitialRotationFromVelocity(bool abInitialRotationFromVelocity);
    bool QSpeedToAspectEnabled() const;
    void SetSpeedToAspectEnabled(bool abEnabled);
    float QSpeedToAspectAspect2() const { return fSpeedToAspectAspect2; }
    void SetSpeedToAspectAspect2(float afAspect2) { fSpeedToAspectAspect2 = afAspect2; }
    float QSpeedToAspectSpeed1() const { return fSpeedToAspectSpeed1; }
    void SetSpeedToAspectSpeed1(float afSpeed1) { fSpeedToAspectSpeed1 = afSpeed1; }
    float QSpeedToAspectSpeed2() const { return fSpeedToAspectSpeed2; }
    void SetSpeedToAspectSpeed2(float afSpeed2) { fSpeedToAspectSpeed2 = afSpeed2; }
    NiPoint3 *GetPositions() { return pPositions; }
    NiColorA *GetColors() { return pColors; }
    const NiQuaternion *GetRotations() const;
    NiQuaternion *GetRotations();
    const float *GetRotationAngles() const;
    float *GetRotationAngles();
    const NiPoint3 *GetRotationAxes() const;
    NiPoint3 *GetRotationAxes();
    NiBound &QBound() { return m_kBound; }
    void ReplaceRadii(float *pfRadii);
    void ReplaceSizes(float *pfSizes);
    void ReplaceRotations(NiQuaternion *pkRotations);
    void ReplaceRotationAngles(float *pfRotationAngles);
    void ReplaceRotationAxes(NiPoint3 *pkRotationAxes);
    void ReplaceTextureIndices(unsigned char *pucTextureIndices);
    void ReplaceSubTextureOffsets(NiColorA *pkSubTextureOffsets, unsigned int auiSubTextureOffsetCount);
    void SetRadiiData(float *);
    void SetSizesData(float *);
    void SetRotationsData(NiQuaternion *);
    void SetRotationAnglesData(float *);
    void SetRotationAxesData(NiPoint3 *);
    void SetTextureIndices(unsigned char *);
    void SetSubTextureOffsets(NiColorA *, unsigned int);
    static NiObject *CreateOldRotatingParticlesObject();
    void SortParticles(SortData &arData) const;
    static const NiRTTI ms_RTTI;
    static const unsigned int MAX_SUBTEXTURE_COUNT;
protected:
    static const unsigned short usVelocityOrientationFlag;
    static const unsigned short usInitialRotationFromVelocityFlag;
    static const unsigned short usSpeedToAspectFlag;
public:
    bool m_bIsOldRotatingParticlesObject;
protected:
    unsigned short m_usVertices;
    unsigned short m_usActive;
    NiBound m_kBound;
    NiQuaternion *m_pkRotations;
    NiPoint3 *pPositions;
    NiColorA *pColors;
    float *m_pfRadii;
    float *m_pfSizes;
    float *m_pfRotationAngles;
    NiPoint3 *m_pkRotationAxes;
    NiColorA *m_pkSubTextureOffsets;
    unsigned char *m_pucTextureIndices;
    unsigned int m_uiSubTextureOffsetCount;
    float fAspectRatio;
    float fSpeedToAspectAspect2;
    float fSpeedToAspectSpeed1;
    float fSpeedToAspectSpeed2;
    unsigned short usFlags;
};

#include "gamebryo/corelibs/nimain/niparticlesdata.inl"
