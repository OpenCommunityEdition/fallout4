#pragma once
#include "bscore/bstarray.h"

class BSFadeNode;
class BSLight;
class BSShaderProperty;
class BSTArrayHeapAllocator;
class NiBound;
class NiLight;
class NiPoint3;
class ShadowSceneNode;

class BSShaderPropertyLightData {
public:
    typedef BSTArray<BSLight *, BSTArrayHeapAllocator> SceneLightList;
    BSShaderPropertyLightData() : uiLightListFence(0xFFFFFFFF), uiShadowAccumFlags(0), uiLightListChanged(0) {}
    unsigned int QLightListChanged() const { return uiLightListChanged; }
    void SetLightListChanged(unsigned int auiChanged) { uiLightListChanged = auiChanged; }
    unsigned int QShadowAccumFlags() const { return uiShadowAccumFlags; }
    bool IsAttachedToLight(BSLight *, NiBound *, unsigned int &) const;
    bool AreLightsSorted(NiBound * apObjBound);
    void RemoveFromLights(BSFadeNode * apFadeNode);
    float GetTotaledLuminanceAtPoint(const NiPoint3 & arPoint, NiLight * apTorch, unsigned int auiStartIndex) const;
    void AttachLight(BSLight * apSSLight, NiBound * apObjBound);
    void RemoveLight(BSLight * apSSLight);
    unsigned int GetNumberofLights() const;
    unsigned int GetNumberofActiveLights() const;
    unsigned int GetNumberofShadowLights(BSShaderProperty * apProperty);
    void FenceAllLights();
    void RemoveFencedLights(BSFadeNode * apFadeNode);
    void SetShadowAccumFlag(unsigned int);
    void SetShadowAccumMask(unsigned int);
    bool GetShadowAccumFlag(unsigned int aiBit) const;
    bool GetShadowAccumMask(unsigned int) const;
    bool QAnyShadowAccumFlag() const { return uiShadowAccumFlags > 0; }
    bool ClearShadowAccumFlags();
    unsigned int CreateActiveLightList(BSLight ** apLights, unsigned int auiLightArraySize, ShadowSceneNode * apSSN, bool abShadowDir);
protected:
    unsigned int uiLightListFence;  // 0x0
    unsigned int uiShadowAccumFlags;  // 0x4
    unsigned int uiLightListChanged;  // 0x8
    BSTArray<BSLight *, BSTArrayHeapAllocator> lLightList;  // 0x10
};
