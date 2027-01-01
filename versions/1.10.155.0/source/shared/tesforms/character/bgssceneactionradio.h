#pragma once
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgssceneaction.h"

class BGSKeyword;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSScene;
class BGSSoundDescriptorForm;
class BGSSoundOutput;
class TESFile;
class TESTopic;

class BGSSceneActionRadio : public BGSSceneAction {
public:
    BGSSceneActionRadio();
    virtual bool Load(TESFile * apFile);
    virtual void InitItem(BGSScene * apParentScene);
    BGSSoundOutput * QSoundOutputModel() const;
    void SetSoundOutputModel(BGSSoundOutput *);
    virtual void Copy(BGSSceneAction * apCopy);
    virtual SCENE_ACTION_TYPE GetActionType() const;
    TESTopic * QTopic() const;
    BGSSoundDescriptorForm * QSound() const;
    bool QStartedTalking() const;
    void SetStartedTalking(bool abTalk);
    bool QUseSubtype() const;
    void SetUseSubType(bool);
    void SetSubtypeKeyword(BGSKeyword *);
    BGSKeyword * QSubtypeKeyword() const;
    virtual void StartAction(BGSScene * apParentScene);
    virtual void EndAction(BGSScene * apParentScene);
    virtual void UpdateAction(BGSScene * apParentScene);
    virtual void LoadGame(BGSScene * apParentScene, BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSScene *, BGSLoadFormBuffer *);
    void SetTopicSound(BGSSoundDescriptorForm * apSound);
    void SetSoundID(unsigned int aiID);
protected:
    TESTopic * pTopic;  // 0x20
    BGSSoundDescriptorForm * pSound;  // 0x28
    BGSSoundOutput * pOutputModel;  // 0x30
    BGSKeyword * pSubtypeKeyword;  // 0x38
private:
    BGSSoundDescriptorForm * pTopicSound;  // 0x40
    float fSoundDuration;  // 0x48
    unsigned int uiSoundID;  // 0x4c
    bool bSoundDone;  // 0x50
    TESTopic * pCurrentTopic;  // 0x58
    float fFailTimer;  // 0x60
};
