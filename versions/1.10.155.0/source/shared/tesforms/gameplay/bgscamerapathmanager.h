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
    static BGSCameraPath * GetDefaultPath();
    void AddLoadedPath(BGSCameraPath * apPath);
    void RemoveLoadedPath(BGSCameraPath * apPath);
    void InitLoadedPaths();
    void DestroyRootPathArrayForms();
    NiFormArray * GetRootPathArray();
    BGSCameraPath * GetCameraPathToPlay(TESObjectREFR * apActionRef, TESObjectREFR * apTargetRef, float & afMaxTime);
    TESObjectREFR * QEvaluatingActionRef();
protected:
    static BGSCameraPath * pDefaultPath;
    NiFormArray PathArray;  // 0x0
    NiTPrimitiveArray<BGSCameraPath *> LoadedPathArray;  // 0x20
    TESObjectREFR * pEvaluatingActionRef;  // 0x38
};
