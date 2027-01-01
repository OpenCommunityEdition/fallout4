#pragma once
#include "gamebryo/corelibs/nimain/niplane.h"

class NiCamera;
class NiFrustum;
class NiFrustumPlanes;
class NiPoint3;
class NiTransform;

class NiFrustumPlanes {
public:
    NiFrustumPlanes(const NiFrustum &, const NiTransform &);
    NiFrustumPlanes(const NiCamera &);
    NiFrustumPlanes();
    void Set(const NiFrustum & kFrust, const NiTransform & kXform);
    void Set(const NiCamera & kCam);
    const NiPlane & GetPlane(unsigned int ePlane) const;
    void SetPlane(unsigned int ePlane, const NiPlane & kPlane);
    bool IsPlaneActive(unsigned int ePlane) const;
    bool IsPlaneActivePreShifted(unsigned int ePlane) const;
    bool IsAnyPlaneInSetActive(unsigned int) const;
    bool IsAnyPlaneActive() const;
    bool AreAllPlanesActive() const;
    void EnablePlane(unsigned int ePlane);
    void DisablePlane(unsigned int ePlane);
    void DisablePlanePreShifted(unsigned int);
    void EnableAllPlanes();
    void DisableAllPlanes();
    void InitializeBasePlaneStates();
    unsigned int GetActivePlaneState() const;
    void SetActivePlaneState(unsigned int uiState);
    void CopyToViewOffset(NiFrustumPlanes & aTarget, const NiPoint3 & aOffset) const;
protected:
    NiPlane m_akCullingPlanes[6];  // 0x0
    unsigned int m_uiActivePlanes;  // 0x60
    unsigned int m_uiBasePlaneStates;  // 0x64
    unsigned int m_Pad[2];  // 0x68
};
