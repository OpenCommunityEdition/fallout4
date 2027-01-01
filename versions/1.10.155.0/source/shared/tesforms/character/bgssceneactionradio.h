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
    BGSSceneActionRadio()
        : pTopic(0), pSound(0), pOutputModel(0), pSubtypeKeyword(0), pTopicSound(0), fSoundDuration(-1.0f), uiSoundID(0xFFFFFFFF),
          bSoundDone(false), pCurrentTopic(0), fFailTimer(0.0f) {}
    virtual bool Load(TESFile *apFile);
    virtual void InitItem(BGSScene *apParentScene);
    BGSSoundOutput *QSoundOutputModel() const;
    void SetSoundOutputModel(BGSSoundOutput *);
    virtual void Copy(BGSSceneAction *apCopy);
    virtual SCENE_ACTION_TYPE GetActionType() const;
    TESTopic *QTopic() const;
    BGSSoundDescriptorForm *QSound() const;
    bool QStartedTalking() const { return (iFlags & 0x4000) ? true : false; }
    void SetStartedTalking(bool abTalk) {
        if (abTalk)
            iFlags |= 0x4000;
        else
            iFlags &= ~0x4000;
    }
    bool QUseSubtype() const { return (iFlags & 0x400) ? true : false; }
    void SetUseSubType(bool);
    void SetSubtypeKeyword(BGSKeyword *);
    BGSKeyword *QSubtypeKeyword() const { return pSubtypeKeyword; }
    virtual void StartAction(BGSScene *apParentScene);
    virtual void EndAction(BGSScene *apParentScene);
    virtual void UpdateAction(BGSScene *apParentScene);
    virtual void LoadGame(BGSScene *apParentScene, BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void InitLoadGame(BGSScene *, BGSLoadFormBuffer *);
    void SetTopicSound(BGSSoundDescriptorForm *apSound) { pTopicSound = apSound; }
    void SetSoundID(unsigned int aiID) { uiSoundID = aiID; }
protected:
    TESTopic *pTopic;
    BGSSoundDescriptorForm *pSound;
    BGSSoundOutput *pOutputModel;
    BGSKeyword *pSubtypeKeyword;
private:
    BGSSoundDescriptorForm *pTopicSound;
    float fSoundDuration;
    unsigned int uiSoundID;
    bool bSoundDone;
    TESTopic *pCurrentTopic;
    float fFailTimer;
};
