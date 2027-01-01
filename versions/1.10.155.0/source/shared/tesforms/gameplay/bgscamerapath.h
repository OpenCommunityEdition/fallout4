#pragma once
#include "bscore/bssimplelist.h"
#include "shared/ai/tescondition.h"
#include "shared/formcomponents/tesform.h"

class BGSCameraPath;
class BGSCameraShot;
class NiFormArray;
class TESFile;
class TESObjectREFR;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;

struct PATH_PARENT_IDS {
    unsigned int iparentID;  // 0x0
    unsigned int iprevID;  // 0x4
};

struct PATH_DATA {
    unsigned char cFlags;  // 0x0
};

class BGSCameraPath : public TESForm {
public:
    enum PathFlags {
        PF_ZOOM_DISABLE = 1,
        PF_ZOOM_SHOT_LIST,
        PF_DYNAMIC_TIMES = 4,
        PF_RANDOM_PATHS = 64,
        PF_ALLOW_NOSHOTS = 128,
    };
    BGSCameraPath();
    virtual ~BGSCameraPath();
    virtual void InitializeData();
    virtual void ClearData();
    virtual TESForm * CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm *, TESForm *, BSTDefaultScatterTable> * apCopyMap);
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    bool InitParents(bool abForcePrevOnNext);
    void FixNextPaths(NiFormArray * apArray);
    bool CheckParents(NiFormArray * apParentArray);
    TESCondition * GetConditions();
    BGSCameraPath * GetParentPath();
    void SetParentPath(BGSCameraPath * apPath);
    BGSCameraPath * GetPrevPath();
    void SetPrevPath(BGSCameraPath * apPath);
    NiFormArray * GetChildArray();
    NiFormArray * CreateChildArray();
    BSSimpleList<BGSCameraShot *> * GetShotList();
    bool GetAllowNoShots();
    void SetAllowNoShots(bool abVal);
    bool GetRandomPaths();
    void SetRandomPaths(bool abVal);
    bool GetZoomDefault();
    void SetZoomDefault();
    bool GetZoomDisable();
    void SetZoomDisable();
    bool GetZoomShotList();
    void SetZoomShotList();
    bool QFlagSet(BGSCameraPath::PathFlags aeFlag) const;
    void SetFlag(BGSCameraPath::PathFlags, bool);
    BGSCameraPath * GetCameraPathToPlay(TESObjectREFR * apActionRef, TESObjectREFR * apTargetRef);
    unsigned int GetChildCount();
    BGSCameraPath * GetChildByIndex(unsigned int aiIndex);
    unsigned int GetIndexForChild(BGSCameraPath * apChild);
    void InsertChildAtIndex(unsigned int aiIndex, BGSCameraPath * apNewChild);
    void InsertChildAfterPath(BGSCameraPath * apPrevPath, BGSCameraPath * apNewChild);
    void RemoveChildAtIndex(unsigned int aiIndex);
    void RemoveChild(BGSCameraPath * apChild);
    bool ContainsChild(BGSCameraPath * apChild);
    void DetachFromParent();
    void InsertShotAfter(BGSCameraShot * apShot, BGSCameraShot * apAfterShot);
    void MoveShot(BGSCameraShot * apShot, bool abUp);
    bool CheckShotConditions(TESObjectREFR * apActionRef, TESObjectREFR * apTargetRef, BSSimpleList<BGSCameraShot *> * apShotList);
protected:
    NiFormArray * GetPathArray();
    TESCondition Conditions;  // 0x20
    BSSimpleList<BGSCameraShot *> ShotList;  // 0x28
    PATH_DATA data;  // 0x38
    NiFormArray * pChildPaths;  // 0x40
    BGSCameraPath * pParentPath;  // 0x48
    BGSCameraPath * pPrevPath;  // 0x50
};
