#pragma once
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSCullingProcess;
class INISettingCollection;
class NiCamera;
class NiRTTI;
class NiVisibleArray;
template <class T> class SettingT;

class BSSceneGraph : public NiNode {
public:
    virtual float GetFarDistance();
    virtual float GetNearDistance();
    virtual void SetViewDistanceBasedOnFrameRate(float afTime);
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    BSSceneGraph(const char * apSceneGraphName, bool abMenuSceneGraph, NiCamera * apCamera);
    virtual ~BSSceneGraph();
    NiNode * GetCameraRoot();
    NiCamera * GetCamera();
    void SetCameraScene();
    float GetCameraFOV() { return fCurrentFOV; }
    void SetCurrentFOV(float afFOV) { fCurrentFOV = afFOV; }
    bool QMenuSceneGraph() const { return bMenuSceneGraph; }
    void SetFarDistancePct(float);
    void Clear() {}
    BSCullingProcess * GetCullingProcess() { return pCuller; }
    static const NiRTTI ms_RTTI;
    static SettingT<INISettingCollection> fNoLODFarDistanceMin;
    static SettingT<INISettingCollection> fNoLODFarDistanceMax;
    static SettingT<INISettingCollection> fNoLODFarDistancePct;
    static SettingT<INISettingCollection> fNearDistance;
    static SettingT<INISettingCollection> fNear1stPersonDistance;
    static SettingT<INISettingCollection> fDefaultWorldFOV;
    static SettingT<INISettingCollection> fDefault1stPersonFOV;
    static SettingT<INISettingCollection> fPipboy1stPersonFOV;
    static const float fLODFarDistance;
protected:
    NiPointer<NiCamera> spCamera;  // 0x140
    NiVisibleArray * pVisArray;  // 0x148
    BSCullingProcess * pCuller;  // 0x150
    bool bMenuSceneGraph;  // 0x158
    float fCurrentFOV;  // 0x15c
};
