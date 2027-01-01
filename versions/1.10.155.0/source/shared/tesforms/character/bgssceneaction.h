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
    virtual ~BGSSceneAction() {}
    virtual bool Load(TESFile *apFile);
    virtual void InitItem(BGSScene *apParentScene);
    virtual void OnDelete() {}
    virtual void ClearData();
    virtual void Copy(BGSSceneAction *apCopy);
    virtual bool QIsLooping() const;
    virtual bool QFaceHeadTrackTarget(const BGSScene *) const;
    virtual SCENE_ACTION_TYPE GetActionType() const = 0;
    virtual bool QActionCanEnd() const { return (iFlags & 0x80000) ? true : false; }
    virtual bool IsPackageActive(BGSScene *, TESPackage *, Actor *) const;
    virtual void LoadGame(BGSScene *, BGSLoadFormBuffer *);
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *);
    virtual void InitLoadGame(BGSScene *, BGSLoadFormBuffer *);
    virtual void ResetActionData(BGSScene *apParentScene);
    virtual void SetInput() {}
    virtual float GetActionPercentDone(const BGSScene *) { return -1.0f; }
    virtual void StartAction(BGSScene *);
    virtual void EndAction(BGSScene *);
    virtual void CleanUpActionActor(BGSScene *);
    virtual void UpdateAction(BGSScene *);
    BGSSceneAction() : iActorID(0xFFFFFFFF), iStartPhase(0), iEndPhase(0), iFlags(0) {
        bActive = 0;
        bActionComplete = 0;
        iUniqueID = 0;
    }
    static BGSSceneAction *CreateAction(SCENE_ACTION_TYPE aeType);
    void SetStartPhase(unsigned int aiPhase) { iStartPhase = aiPhase; }
    void SetEndPhase(unsigned int aiPhase) { iEndPhase = aiPhase; }
    void SetActor(unsigned int aiActorID) { iActorID = aiActorID; }
    void SetID(unsigned int);
    unsigned int QStartPhase() const { return iStartPhase; }
    unsigned int QEndPhase() const { return iEndPhase; }
    unsigned int QActor() const { return iActorID; }
    unsigned int QID() const { return iUniqueID; }
    bool QDontSetComplete() const { return (iFlags & 0x2000) ? true : false; }
    void SetDontSetComplete(bool abComplete) {
        if (abComplete)
            iFlags |= 0x2000;
        else
            iFlags &= ~0x2000;
    }
    void SetActionCanEnd(bool);
    bool QComplete() { return bActionComplete; }
    void SetActionComplete(bool abDone) {
        if (!abDone || !QIsLooping())
            bActionComplete = abDone;
    }
    bool GetInPhaseRange(unsigned int aiNum);
    bool QActive() const { return bActive; }
    void SetActive(bool abFlag) { bActive = abFlag; }
protected:
    unsigned int iActorID;
    unsigned short iStartPhase;
    unsigned short iEndPhase;
    unsigned int iFlags;
private:
    bool bActive : 1;
    bool bActionComplete : 1;
    unsigned int iUniqueID : 30;
};
