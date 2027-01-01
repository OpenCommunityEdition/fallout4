#pragma once
#include "shared/sharedenums.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSScene;
class BGSSceneAction;
class TESFile;
class TESPackage;

class BGSSceneAction {
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile * apFile);
    virtual void InitItem(BGSScene * apParentScene);
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy(BGSSceneAction * apCopy);
    virtual bool QIsLooping() const;
    virtual bool QFaceHeadTrackTarget(const BGSScene *) const;
    virtual SCENE_ACTION_TYPE GetActionType() const = 0;
    virtual bool QActionCanEnd() const;
    virtual bool IsPackageActive(BGSScene *, TESPackage *, Actor *) const;
    virtual void LoadGame(BGSScene *, BGSLoadFormBuffer *);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *);
    virtual void InitLoadGame(BGSScene *, BGSLoadFormBuffer *);
    virtual void ResetActionData(BGSScene * apParentScene);
    virtual void SetInput();
    virtual float GetActionPercentDone(const BGSScene *);
    virtual void StartAction(BGSScene *);
    virtual void EndAction(BGSScene *);
    virtual void CleanUpActionActor(BGSScene *);
    virtual void UpdateAction(BGSScene *);
    BGSSceneAction();
    static BGSSceneAction * CreateAction(SCENE_ACTION_TYPE aeType);
    void SetStartPhase(unsigned int aiPhase);
    void SetEndPhase(unsigned int aiPhase);
    void SetActor(unsigned int aiActorID);
    void SetID(unsigned int);
    unsigned int QStartPhase() const;
    unsigned int QEndPhase() const;
    unsigned int QActor() const;
    unsigned int QID() const;
    bool QDontSetComplete() const;
    void SetDontSetComplete(bool abComplete);
    void SetActionCanEnd(bool);
    bool QComplete();
    void SetActionComplete(bool abDone);
    bool GetInPhaseRange(unsigned int aiNum);
    bool QActive() const;
    void SetActive(bool abFlag);
protected:
    unsigned int iActorID;  // 0x8
    unsigned short iStartPhase;  // 0xc
    unsigned short iEndPhase;  // 0xe
    unsigned int iFlags;  // 0x10
private:
    bool bActive : 1;  // 0x14
    bool bActionComplete : 1;  // 0x14
    unsigned int iUniqueID : 30;  // 0x18
};
