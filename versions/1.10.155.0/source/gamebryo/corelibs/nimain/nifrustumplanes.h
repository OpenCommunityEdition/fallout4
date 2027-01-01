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
    void Set(const NiFrustum &kFrust, const NiTransform &kXform);
    void Set(const NiCamera &kCam);
    const NiPlane &GetPlane(unsigned int ePlane) const { return m_akCullingPlanes[ePlane]; }
    void SetPlane(unsigned int ePlane, const NiPlane &kPlane);
    bool IsPlaneActive(unsigned int ePlane) const;
    bool IsPlaneActivePreShifted(unsigned int ePlane) const { return (m_uiActivePlanes & ePlane) != 0; }
    bool IsAnyPlaneInSetActive(unsigned int) const;
    bool IsAnyPlaneActive() const;
    bool AreAllPlanesActive() const;
    void EnablePlane(unsigned int ePlane) { m_uiActivePlanes |= 1 << ePlane; }
    void DisablePlane(unsigned int ePlane) { m_uiActivePlanes &= ~(1 << ePlane); }
    void DisablePlanePreShifted(unsigned int);
    void EnableAllPlanes() { m_uiActivePlanes = 63; }
    void DisableAllPlanes() { m_uiActivePlanes = 0; }
    void InitializeBasePlaneStates();
    unsigned int GetActivePlaneState() const { return m_uiActivePlanes; }
    void SetActivePlaneState(unsigned int uiState) { m_uiActivePlanes = uiState; }
    void CopyToViewOffset(NiFrustumPlanes &aTarget, const NiPoint3 &aOffset) const;
protected:
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiBasePlaneStates;
    unsigned int m_Pad[2];
};

#include "gamebryo/corelibs/nimain/nifrustumplanes.inl"
