#pragma once

class BGSLightingTemplate;
class BSTimer;
class NiNode;
class TESRegion;
class TESWorldSpace;
template <class T> class NiPointer;

class WorldCameraMode {
public:
    static void ReturnAllToNormal();
    static void DoImmediateTransition();
    static void UndoImmediateTransition();
    static void DoCameraMoveTransition();
    static void UndoCameraMoveTransition();
    static void Update();
    static void KillSDM();
    static bool QCloudsVisible();
    static void SetCloudsVisible(const bool abVisible);
    static TESWorldSpace * DetermineMapWorld();
    static void SetSwitchLODImmediately(bool);
private:
    static void SwitchWorldToLOD();
    static void ReturnWorldToNormal();
    static TESWorldSpace * GetDefaultWorld();
public:
    static const unsigned int CulledCellNodes[0];
    static const unsigned int uiNumCulledNodesC;
    static BSTimer MapTimer;
private:
    static bool bLODCulled;
    static NiPointer<NiNode> spCloudLayer;
    static bool bSwitchLODImmediately;
    static bool bUndidCameraMoveTransition;
    static bool bInMapMode;
    static bool bMapPreloaded;
    static TESRegion * pPreviousRegion;
    static BGSLightingTemplate * pPreviousLightingTemplate;
    static bool bPreviousUnderwater;
};
