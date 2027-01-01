#pragma once
#include "bsmain/bsscenegraph.h"

class NiCamera;
class NiRTTI;

class SceneGraph : public BSSceneGraph {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    SceneGraph(const char * apSceneGraphName, bool abMenuSceneGraph, NiCamera * apCamera);
    virtual ~SceneGraph();
    void SetCustomNearDistance(const float & afDistance);
    void RestoreDefaultNearDistance();
    void SetCustomFarDistance(float afDistance);
    void RestoreDefaultFarDistance();
    virtual float GetNearDistance();
    virtual float GetFarDistance();
    static const NiRTTI ms_RTTI;
protected:
    float fCustomNearDistance;  // 0x160
    float fCustomFarDistance;  // 0x164
    bool bCustomNearDistanceActive;  // 0x168
    bool bCustomFarDistanceActive;  // 0x169
};
