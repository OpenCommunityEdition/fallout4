#pragma once
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "shared/misc/niformarray.h"

class BGSCameraPath;
class TESObjectREFR;

class BGSCameraPathManager {
public:
    BGSCameraPathManager();
    ~BGSCameraPathManager();
    void CreateDefaultPath();
    static BGSCameraPath *GetDefaultPath();
    void AddLoadedPath(BGSCameraPath *apPath);
    void RemoveLoadedPath(BGSCameraPath *apPath);
    void InitLoadedPaths();
    void DestroyRootPathArrayForms();
    NiFormArray *GetRootPathArray();
    BGSCameraPath *GetCameraPathToPlay(TESObjectREFR *apActionRef, TESObjectREFR *apTargetRef, float &afMaxTime);
    TESObjectREFR *QEvaluatingActionRef() { return pEvaluatingActionRef; }
protected:
    static BGSCameraPath *pDefaultPath;
    NiFormArray PathArray;
    NiTPrimitiveArray<BGSCameraPath *> LoadedPathArray;
    TESObjectREFR *pEvaluatingActionRef;
};
