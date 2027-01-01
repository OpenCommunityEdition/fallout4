#pragma once
#include "shared/ai/tescondition.h"
#include "shared/formcomponents/tesform.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/testopicdef.h"

class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSScene;
class BGSSoundOutput;
class BSFixedString;
class BSFixedStringCS;
class ResponseListWrapper;
class TESActorBase;
class TESFile;
class TESGlobal;
class TESObjectREFR;
class TESResponse;
class TESTopic;
class TESTopicInfo;
struct FORM;
struct FORM_GROUP;
struct TOPIC_INFO_DATA;
template <class T, class U> class BSPointerHandle;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <int T, int U> class BSUntypedPointerHandle;

struct TOPIC_INFO_DATA {
    unsigned short usFlags;  // 0x0
    unsigned short usTimeUntilReset;  // 0x2
};

struct TOPIC_INFO_SCENEDATA {
    TOPIC_INFO_SCENEDATA();
    BGSScene * pScene;  // 0x0
    unsigned int uiPhase;  // 0x8
};

struct TOPIC_INFO_QUESTSTAGEDATA {
    TOPIC_INFO_QUESTSTAGEDATA();
    unsigned short usBeginStageID;  // 0x0
    unsigned short usEndStageID;  // 0x2
};

class ResponseListWrapper {
public:
    ResponseListWrapper();
    ~ResponseListWrapper();
    TESResponse * QResponseList() const;
    void AddTail(TESResponse * apRes);
    void Remove(TESResponse *);
    unsigned int GetListCount() const;
    void ClearResponseList();
    void CopyResponseList(TESResponse * apHead);
    void ClearHead();
    void InsertBefore(TESResponse * apLocation, TESResponse * apItem);
    void InsertAfter(TESResponse * apLocation, TESResponse * apItem);
protected:
    TESResponse * pHead;  // 0x0
};

class TESTopicInfo : public TESForm {
public:
    enum TOPIC_INFO_FLAGS {
        TIF_STARTSCENEONEND = 1,
        TIF_RANDOM,
        TIF_SAYONCE = 4,
        TIF_REQUIRE_PLAYER_ACTIVATION = 8,
        TIF_INFOREFUSAL = 16,
        TIF_RANDOM_END = 32,
        TIF_ENDRUNNINGSCENE = 64,
        TIF_ISFORCEGREET = 128,
        TIF_PLAYERADDRESS = 256,
        TIF_GROUPTRACKSDATA = 256,
        TIF_FORCE_SUBTITLE = 512,
        TIF_GROUPFORCERANDOM = 512,
        TIF_CANMOVEWHILEGREETING = 0x400,
        TIF_NOLIPFILE = 0x800,
        TIF_GROUPDONTDOALL = 0x800,
        TIF_POSTPROCESS = 0x1000,
        TIF_CUSTOMSOUNDOUTPUT = 0x2000,
        TIF_DIALOGUE_INFO_SAID = 0x4000,
        TIF_HAS_CAP_DATA = 0x4000,
        TIF_ALREADYSAID_DO_ALL_BEFORE_REPEATING = 0x8000,
        TIF_EDITOR_ONLY = 0x4000,
    };
    TESTopicInfo();
    virtual ~TESTopicInfo();
    static void KillSDM();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual void InitializeData();
    virtual void ClearData();
    void RemoveInfoFromTopic(TESTopic * apTopic);
    virtual void SetAltered(bool abVal);
    virtual bool BelongsInGroup(FORM * apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
    virtual void CreateGroupData(FORM * apOutGroupFORM, FORM_GROUP * apParentGroup);
    virtual void GetFormDetailedString(char * apDest, unsigned int auiSize) const;
    DIALOGUE_TYPE GetTopicType();
    unsigned short GetInfoIndex() const;
    void SetInfoIndex(unsigned short iIdx);
    TESCondition * GetInfoConditions();
    const TESCondition * GetInfoConditionsC() const;
    void SetInfoConditions(TESCondition *);
    void GetInfoDisplayText(BSStringT<char, -1, DynamicMemoryManagementPol> & aString, bool abFirstOnly);
    TESTopic * GetOwnerTopic() const;
    void SetOwnerTopic(TESTopic * apTopic);
    bool IsPlayerAddress() const;
    void SetPlayerAddress(bool);
    bool QGroupTracksData() const;
    void SetGroupTracksData(bool abVal);
    bool IsRandom() const;
    void SetRandom(bool abVal);
    bool IsRandomEnd() const;
    void SetRandomEnd(bool abVal);
    bool IsSayOnce() const;
    void SetSayOnce(bool);
    bool IsInfoRefusal() const;
    void SetInfoRefusal(bool);
    bool QGroupForceRandom() const;
    void SetGroupForceRandom(bool);
    bool QCanMoveWhileGreeting() const;
    void SetCanMoveWhileGreeting(bool);
    bool QHasLipFile() const;
    void SetHasLipFile(bool);
    bool QDoAllBeforeRepeating() const;
    void SetDoAllBeforeRepeating(bool);
    bool CheckChildInfoSaid(const TESTopicInfo & arInfo);
    void SetChildInfoSaid(const TESTopicInfo & arInfo);
    void ClearChildInfoSaidData();
    bool QHasCustomOutputModel() const;
    bool QOwnsCustomOutputModel() const;
    void SetOwnsCustomOutputModel(bool abVal);
    float QTimeUntilReset() const;
    bool QHasTimeUntilReset() const;
    void SetTimeUntilReset(float afVal);
    TESGlobal * QResetGlobal() const;
    void SetResetGlobal(TESGlobal * apGlobal);
    bool QStartSceneOnEnd() const;
    void SetStartSceneOnEnd(bool);
    bool QEndRunningScene() const;
    void SetEndRunningScene(bool);
    bool QForceGreetforScene() const;
    void SetForceGreetforScene(bool);
    bool QHasSaidOnceBeforeRepeat() const;
    void SetHasSaidOnceBeforeRepeat(bool abVal);
    bool QHasPlayerHeardAlready() const;
    void SetHasPlayerHeardAlready(bool abVal);
    bool QRequirePlayerActivation() const;
    void SetRequirePlayerActivation(bool abVal);
    SUBTITLE_PRIORITY QSubtitlePriority() const;
    void SetSubtitlePriority(SUBTITLE_PRIORITY aePriority);
    TESTopicInfo * GetParentInfoGroup() const;
    void SetParentInfoGroup(TESTopicInfo * apGroup);
    const char * GetOverrideFilename() const;
    void SetOverrideFilename(const char * apFilename);
    unsigned int GetForcedAlias() const;
    void SetForcedAlias(unsigned int auiAliasID);
    CHARISMA_CHALLENGE_DIFFICULTY GetChallengeLevel() const;
    void SetChallengeLevel(CHARISMA_CHALLENGE_DIFFICULTY aueLevel);
    bool IsRepeatableSpeechChallenge() const;
    CHARISMA_CHALLENGE_SUCCESS GetSuccessLevel() const;
    void SetSuccessLevel(CHARISMA_CHALLENGE_SUCCESS aueLevel);
    const char * GetPrompt() const;
    void SetPrompt(const char * apPrompt);
    bool HasPrompt() const;
    TESActorBase * GetSpeaker() const;
    void SetSpeaker(TESActorBase * apActor);
    unsigned int GetGreetDistance() const;
    void SetGreetDistance(unsigned int auiDistance);
    BGSScene * GetScene() const;
    unsigned int GetSceneStartPhaseIndex() const;
    void SetScene(BGSScene * apScene);
    void SetSceneStartPhase(BGSScene * apScene, const char * acName, unsigned int auiIndex);
    void SetScenePhaseIndex(unsigned int auiIndex);
    BGSSoundOutput * GetSoundOutputModel() const;
    void SetSoundOutputModel(BGSSoundOutput * apOutputModel);
    TESTopicInfo * QDataInfo() const;
    void SetDataInfo(TESTopicInfo * apDataInfo);
    void GetQuestStages(unsigned short & arusBeginStage, unsigned short & arusEndStage) const;
    void SetQuestStages(unsigned short ausBeginStage, unsigned short ausEndStage);
    void CloneResponseList(ResponseListWrapper & aResponseListWrapper);
    bool CheckCondition(bool & abDispositionFailure, TESObjectREFR * apActionRef, TESObjectREFR * apTargetRef);
    bool CheckCondition(TESObjectREFR * apActionRef, TESObjectREFR * apTargetRef);
    void HyperLinkCompile(const char *);
    void RemoveHyperLinks();
    BGSScene * RunResult(TOPIC_INFO_RESULT_SCRIPT aeScript, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, bool abSkipSceneStart);
    BGSScene * StartSceneOnEnd(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    bool SaidOnce();
    void SetAllSaidTrackingData();
    void ResetSaidOnceFlags();
    void StartScene(TESObjectREFR * apRef);
    static void SaveGameStaticData(BGSSaveGameBuffer * apSaveGameBuffer);
    static void LoadGameStaticData(BGSLoadGameBuffer * apLoadGameBuffer);
    static void RevertStaticData(BGSLoadGameBuffer *);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    static bool GetPlayerAddressDataForName(const BSFixedString & arPlayerName, BSFixedStringCS & arOutDisplayName, BSFixedString & arOutFileName);
protected:
    ResponseListWrapper * GetResponseList(ResponseListWrapper * apList);
    void ClearResponseList();
    TOPIC_INFO_DATA * GetData();
private:
    void ValidateQuestStage(unsigned short ausStageIndex, const char * asPhaseName);
public:
    static const unsigned int uiTypeID;
    TESTopic * pParentTopic;  // 0x20
    TESGlobal * pResetGlobal;  // 0x28
protected:
    TESTopicInfo * pDataInfo;  // 0x30
private:
    TESCondition objConditions;  // 0x38
    unsigned short iInfoIndex;  // 0x40
    unsigned char ucSubtitlePriority;  // 0x42
    bool bSaidOnce;  // 0x43
    TOPIC_INFO_DATA m_Data;  // 0x44
    ResponseListWrapper m_ListResponses;  // 0x48
};
