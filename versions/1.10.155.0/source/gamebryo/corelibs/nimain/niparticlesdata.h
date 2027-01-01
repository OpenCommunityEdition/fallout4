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
        SortData(unsigned int auiVerts, const NiPoint3 & arDir);
        void Sort(unsigned int auiActive, const NiPoint3 * apVerts);
        const BSScrapArray<unsigned short> & QRenderOrder() const;
    protected:
        void QuickSort(int aiLeft, int aiRight);
        NiPoint3 SortDir;  // 0x0
        BSScrapArray<unsigned short> usRenderOrderA;  // 0x10
        BSScrapArray<float> fDepthA;  // 0x30
    };
    virtual void SetActiveVertexCount(unsigned short usActive);
    virtual unsigned short GetActiveVertexCount() const;
    virtual void RemoveParticle(unsigned short usParticle);
    virtual void CalculateNormals();
    virtual const NiRTTI * GetRTTI() const;
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    NiParticlesData();
    NiParticlesData(unsigned short usVertices);
    virtual ~NiParticlesData();
    const float * GetRadii() const;
    float * GetRadii();
    const float * GetSizes() const;
    float * GetSizes();
    const unsigned char * GetTextureIndices() const;
    unsigned char * GetTextureIndices();
    const NiColorA * GetSubTextureOffsets() const;
    NiColorA * GetSubTextureOffsets();
    unsigned int GetSubTextureOffsetCount() const;
    float QAspectRatio() const;
    void SetAspectRatio(float afRatio);
    bool QVelocityOrientation() const;
    void SetVelocityOrientation(bool abVelocityOrientation);
    bool QInitialRotationFromVelocity() const;
    void SetInitialRotationFromVelocity(bool abInitialRotationFromVelocity);
    bool QSpeedToAspectEnabled() const;
    void SetSpeedToAspectEnabled(bool abEnabled);
    float QSpeedToAspectAspect2() const;
    void SetSpeedToAspectAspect2(float afAspect2);
    float QSpeedToAspectSpeed1() const;
    void SetSpeedToAspectSpeed1(float afSpeed1);
    float QSpeedToAspectSpeed2() const;
    void SetSpeedToAspectSpeed2(float afSpeed2);
    NiPoint3 * GetPositions();
    NiColorA * GetColors();
    const NiQuaternion * GetRotations() const;
    NiQuaternion * GetRotations();
    const float * GetRotationAngles() const;
    float * GetRotationAngles();
    const NiPoint3 * GetRotationAxes() const;
    NiPoint3 * GetRotationAxes();
    NiBound & QBound();
    void ReplaceRadii(float * pfRadii);
    void ReplaceSizes(float * pfSizes);
    void ReplaceRotations(NiQuaternion * pkRotations);
    void ReplaceRotationAngles(float * pfRotationAngles);
    void ReplaceRotationAxes(NiPoint3 * pkRotationAxes);
    void ReplaceTextureIndices(unsigned char * pucTextureIndices);
    void ReplaceSubTextureOffsets(NiColorA * pkSubTextureOffsets, unsigned int auiSubTextureOffsetCount);
    void SetRadiiData(float *);
    void SetSizesData(float *);
    void SetRotationsData(NiQuaternion *);
    void SetRotationAnglesData(float *);
    void SetRotationAxesData(NiPoint3 *);
    void SetTextureIndices(unsigned char *);
    void SetSubTextureOffsets(NiColorA *, unsigned int);
    static NiObject * CreateOldRotatingParticlesObject();
    void SortParticles(NiParticlesData::SortData & arData) const;
    static const NiRTTI ms_RTTI;
    static const unsigned int MAX_SUBTEXTURE_COUNT;
protected:
    static const unsigned short usVelocityOrientationFlag;
    static const unsigned short usInitialRotationFromVelocityFlag;
    static const unsigned short usSpeedToAspectFlag;
public:
    bool m_bIsOldRotatingParticlesObject;  // 0x10
protected:
    unsigned short m_usVertices;  // 0x12
    unsigned short m_usActive;  // 0x14
    NiBound m_kBound;  // 0x20
    NiQuaternion * m_pkRotations;  // 0x30
    NiPoint3 * pPositions;  // 0x38
    NiColorA * pColors;  // 0x40
    float * m_pfRadii;  // 0x48
    float * m_pfSizes;  // 0x50
    float * m_pfRotationAngles;  // 0x58
    NiPoint3 * m_pkRotationAxes;  // 0x60
    NiColorA * m_pkSubTextureOffsets;  // 0x68
    unsigned char * m_pucTextureIndices;  // 0x70
    unsigned int m_uiSubTextureOffsetCount;  // 0x78
    float fAspectRatio;  // 0x7c
    float fSpeedToAspectAspect2;  // 0x80
    float fSpeedToAspectSpeed1;  // 0x84
    float fSpeedToAspectSpeed2;  // 0x88
    unsigned short usFlags;  // 0x8c
};
