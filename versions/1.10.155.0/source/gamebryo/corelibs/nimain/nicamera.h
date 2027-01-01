#pragma once
#include <xmmintrin.h>
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nifrustum.h"
#include "gamebryo/corelibs/nimain/nirect.h"

class NiBound;
class NiCamera;
class NiCloningProcess;
class NiObject;
class NiPoint2;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiCamera : public NiAVObject {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiCamera * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    NiCamera();
    virtual ~NiCamera();
    const NiPoint3 & GetWorldLocation() const;
    NiPoint3 GetWorldDirection() const;
    NiPoint3 GetWorldUpVector() const;
    NiPoint3 GetWorldRightVector() const;
    __m128 GetWorldDirectionXM() const;
    __m128 GetWorldUpVectorXM() const;
    __m128 GetWorldRightVectorXM() const;
    const float * GetWorldToCameraMatrix() const;
    void SetViewFrustum(const NiFrustum & kFrustum);
    const NiFrustum & GetViewFrustum() const;
    void SetMinNearPlaneDist(float fMin);
    float GetMinNearPlaneDist() const;
    void SetMaxFarNearRatio(float fMax);
    float GetMaxFarNearRatio() const;
    void AdjustAspectRatio(float fTargetAspectRatio, bool bAdjustVerticalDims);
    void SetViewPort(const NiRect<float> & kPort);
    const NiRect<float> & GetViewPort() const;
    bool FitNearAndFarToBound(const NiBound & kBound);
    bool LookAtWorldPoint(const NiPoint3 & kWorldPt, const NiPoint3 & kWorldUp);
    bool WindowPointToRay(long lWx, long lWy, NiPoint3 & kOrigin, NiPoint3 & kDir, float afWindowWidth, float afWindowHeight) const;
    void ViewPointToRay(float fVx, float fVy, NiPoint3 & kOrigin, NiPoint3 & kDir) const;
    void ScreenSpaceBoundBound(const NiBound & kSBound, NiPoint3 & kMinBound, NiPoint3 & kMaxBound, float fZeroTolerance) const;
    void ScreenSpaceBoundBoundNoClip(const NiBound & kSBound, NiPoint3 & kMinBound, NiPoint3 & kMaxBound, float fZeroTolerance) const;
    void ScreenSpaceBoundSize(const NiBound & kSBound, NiPoint2 & kBoundSize, float fZeroTolerance) const;
    bool WorldPtToScreenPt(const NiPoint3 & kPt, float & fBx, float & fBy, float fZeroTolerance) const;
    void WorldPtToScreenPtNoClip(const NiPoint3 & kPt, float & fBx, float & fBy, float fZeroTolerance) const;
    static bool WorldPtToScreenPt3(const float (*afMatrix)[4], const NiRect<float> & arPort, const NiPoint3 & kPt, float & fBx, float & fBy, float & fBz, float fZeroTolerance);
    bool WorldPtToScreenPt3(const NiPoint3 & kPt, float & fBx, float & fBy, float & fBz, float fZeroTolerance) const;
    void SetLODAdjust(float fLODAdjust);
    float GetLODAdjust() const;
    void WorldToCameraMatrix();
    virtual void UpdateWorldData(NiUpdateData * apData);
protected:
    virtual void UpdateWorldBound();
public:
    static const NiRTTI ms_RTTI;
protected:
    float m_aafWorldToCam[4][4];  // 0x120
    NiFrustum m_kViewFrustum;  // 0x160
    float m_fMinNearPlaneDist;  // 0x17c
    float m_fMaxFarNearRatio;  // 0x180
    NiRect<float> m_kPort;  // 0x184
    float m_fLODAdjust;  // 0x194
};
