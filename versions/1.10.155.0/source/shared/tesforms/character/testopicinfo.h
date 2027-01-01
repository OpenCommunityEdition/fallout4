#pragma once
#include "bscore/bsstring.h"
#include "bsmain/bspointerhandle.h"
#include "shared/tesforms/character/tesresponse.h"
#include "bscore/bsassert.h"
#include "shared/ai/tescondition.h"
#include "shared/formcomponents/tesform.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/testopicdef.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\tesforms\\character\\TESTopicInfo.h"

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

struct TOPIC_INFO_DATA {
    unsigned short usFlags;
    unsigned short usTimeUntilReset;
};

struct TOPIC_INFO_SCENEDATA {
    TOPIC_INFO_SCENEDATA() : pScene(0), uiPhase(0) {}
    BGSScene *pScene;
    unsigned int uiPhase;
};

struct TOPIC_INFO_QUESTSTAGEDATA {
    TOPIC_INFO_QUESTSTAGEDATA();
    unsigned short usBeginStageID;
    unsigned short usEndStageID;
};

class ResponseListWrapper {
public:
    ResponseListWrapper() : pHead(0) {}
    ~ResponseListWrapper() { ClearResponseList(); }
    TESResponse *QResponseList() const { return pHead; }
    void AddTail(TESResponse *apRes) {
        if (!pHead)
            pHead = apRes;
        else
            pHead->AddTail(apRes);
    }
    void Remove(TESResponse *);
    unsigned int GetListCount() const;
    void ClearResponseList();
    void CopyResponseList(TESResponse *apHead);
    void ClearHead();
    void InsertBefore(TESResponse *apLocation, TESResponse *apItem);
    void InsertAfter(TESResponse *apLocation, TESResponse *apItem);
protected:
    TESResponse *pHead;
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
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual void InitializeData();
    virtual void ClearData();
    void RemoveInfoFromTopic(TESTopic *apTopic);
    virtual void SetAltered(bool abVal);
    virtual bool BelongsInGroup(FORM *apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
    virtual void CreateGroupData(FORM *apOutGroupFORM, FORM_GROUP *apParentGroup);
    virtual void GetFormDetailedString(char *apDest, unsigned int auiSize) const;
    DIALOGUE_TYPE GetTopicType();
    unsigned short GetInfoIndex() const { return iInfoIndex; }
    void SetInfoIndex(unsigned short iIdx);
    TESCondition *GetInfoConditions() { return &objConditions; }
    const TESCondition *GetInfoConditionsC() const;
    void SetInfoConditions(TESCondition *);
    void GetInfoDisplayText(BSString &aString, bool abFirstOnly);
    TESTopic *GetOwnerTopic() const { return pParentTopic; }
    void SetOwnerTopic(TESTopic *apTopic) { pParentTopic = apTopic; }
    bool IsPlayerAddress() const { return m_Data.usFlags & TIF_PLAYERADDRESS; }
    void SetPlayerAddress(bool);
    bool QGroupTracksData() const { return m_Data.usFlags & TIF_GROUPTRACKSDATA; }
    void SetGroupTracksData(bool abVal) {
        if (GetHasSpokenFlag()) {
            if (abVal)
                m_Data.usFlags |= TIF_GROUPTRACKSDATA;
            else
                m_Data.usFlags &= ~TIF_GROUPTRACKSDATA;
        }
    }
    bool IsRandom() const { return (m_Data.usFlags & TIF_RANDOM) ? true : false; }
    void SetRandom(bool abVal) {
        if (abVal)
            m_Data.usFlags |= TIF_RANDOM;
        else
            m_Data.usFlags &= ~TIF_RANDOM;
    }
    bool IsRandomEnd() const { return (m_Data.usFlags & TIF_RANDOM_END) ? true : false; }
    void SetRandomEnd(bool abVal) {
        if (abVal)
            m_Data.usFlags |= TIF_RANDOM_END;
        else
            m_Data.usFlags &= ~TIF_RANDOM_END;
    }
    bool IsSayOnce() const { return (m_Data.usFlags & TIF_SAYONCE) ? true : false; }
    void SetSayOnce(bool);
    bool IsInfoRefusal() const { return (m_Data.usFlags & TIF_INFOREFUSAL) ? true : false; }
    void SetInfoRefusal(bool);
    bool QGroupForceRandom() const { return (m_Data.usFlags & TIF_GROUPFORCERANDOM) ? true : false; }
    void SetGroupForceRandom(bool);
    bool QCanMoveWhileGreeting() const { return (m_Data.usFlags & TIF_CANMOVEWHILEGREETING) ? true : false; }
    void SetCanMoveWhileGreeting(bool);
    bool QHasLipFile() const { return (m_Data.usFlags & TIF_NOLIPFILE) ? false : true; }
    void SetHasLipFile(bool);
    bool QDoAllBeforeRepeating() const { return (m_Data.usFlags & TIF_GROUPDONTDOALL) ? false : true; }
    void SetDoAllBeforeRepeating(bool);
    bool CheckChildInfoSaid(const TESTopicInfo &arInfo);
    void SetChildInfoSaid(const TESTopicInfo &arInfo);
    void ClearChildInfoSaidData();
    bool QHasCustomOutputModel() const {
        return ((m_Data.usFlags & TIF_CUSTOMSOUNDOUTPUT) ? true : false) ||
               (pDataInfo && ((pDataInfo->m_Data.usFlags & TIF_CUSTOMSOUNDOUTPUT) ? true : false));
    }
    bool QOwnsCustomOutputModel() const { return (m_Data.usFlags & TIF_CUSTOMSOUNDOUTPUT) != 0; }
    void SetOwnsCustomOutputModel(bool abVal) {
        if (abVal)
            m_Data.usFlags |= TIF_CUSTOMSOUNDOUTPUT;
        else
            m_Data.usFlags &= ~TIF_CUSTOMSOUNDOUTPUT;
    }
    float QTimeUntilReset() const { return m_Data.usTimeUntilReset / 65535.0f; }
    bool QHasTimeUntilReset() const { return m_Data.usTimeUntilReset != 0 || pResetGlobal; }
    void SetTimeUntilReset(float afVal) {
        BSASSERT(411, afVal >= 0.0f && afVal <= 1.0f, "Attempting to set dialog reset time outside of valid range.");
        m_Data.usTimeUntilReset = static_cast<__int64>(afVal * 65535.0f);
    }
    TESGlobal *QResetGlobal() const { return pResetGlobal; }
    void SetResetGlobal(TESGlobal *apGlobal) { pResetGlobal = apGlobal; }
    bool QStartSceneOnEnd() const { return m_Data.usFlags & TIF_STARTSCENEONEND; }
    void SetStartSceneOnEnd(bool);
    bool QEndRunningScene() const { return (m_Data.usFlags & TIF_ENDRUNNINGSCENE) != 0; }
    void SetEndRunningScene(bool);
    bool QForceGreetforScene() const { return (m_Data.usFlags & TIF_ISFORCEGREET) != 0; }
    void SetForceGreetforScene(bool);
    bool QHasSaidOnceBeforeRepeat() const { return (m_Data.usFlags & TIF_ALREADYSAID_DO_ALL_BEFORE_REPEATING) ? true : false; }
    void SetHasSaidOnceBeforeRepeat(bool abVal) {
        if (abVal)
            m_Data.usFlags |= TIF_ALREADYSAID_DO_ALL_BEFORE_REPEATING;
        else
            m_Data.usFlags &= ~TIF_ALREADYSAID_DO_ALL_BEFORE_REPEATING;
    }
    bool QHasPlayerHeardAlready() const { return (m_Data.usFlags & TIF_DIALOGUE_INFO_SAID) ? true : false; }
    void SetHasPlayerHeardAlready(bool abVal);
    bool QRequirePlayerActivation() const { return (m_Data.usFlags & TIF_REQUIRE_PLAYER_ACTIVATION) ? true : false; }
    void SetRequirePlayerActivation(bool abVal) {
        if (abVal)
            m_Data.usFlags |= TIF_REQUIRE_PLAYER_ACTIVATION;
        else
            m_Data.usFlags &= ~TIF_REQUIRE_PLAYER_ACTIVATION;
    }
    SUBTITLE_PRIORITY QSubtitlePriority() const { return static_cast<SUBTITLE_PRIORITY>(ucSubtitlePriority); }
    void SetSubtitlePriority(SUBTITLE_PRIORITY aePriority) { ucSubtitlePriority = aePriority; }
    TESTopicInfo *GetParentInfoGroup() const;
    void SetParentInfoGroup(TESTopicInfo *apGroup);
    const char *GetOverrideFilename() const;
    void SetOverrideFilename(const char *apFilename);
    unsigned int GetForcedAlias() const;
    void SetForcedAlias(unsigned int auiAliasID);
    CHARISMA_CHALLENGE_DIFFICULTY GetChallengeLevel() const;
    void SetChallengeLevel(CHARISMA_CHALLENGE_DIFFICULTY aueLevel);
    bool IsRepeatableSpeechChallenge() const;
    CHARISMA_CHALLENGE_SUCCESS GetSuccessLevel() const;
    void SetSuccessLevel(CHARISMA_CHALLENGE_SUCCESS aueLevel);
    const char *GetPrompt() const;
    void SetPrompt(const char *apPrompt);
    bool HasPrompt() const;
    TESActorBase *GetSpeaker() const;
    void SetSpeaker(TESActorBase *apActor);
    unsigned int GetGreetDistance() const;
    void SetGreetDistance(unsigned int auiDistance);
    BGSScene *GetScene() const;
    unsigned int GetSceneStartPhaseIndex() const;
    void SetScene(BGSScene *apScene);
    void SetSceneStartPhase(BGSScene *apScene, const char *acName, unsigned int auiIndex);
    void SetScenePhaseIndex(unsigned int auiIndex);
    BGSSoundOutput *GetSoundOutputModel() const;
    void SetSoundOutputModel(BGSSoundOutput *apOutputModel);
    TESTopicInfo *QDataInfo() const { return pDataInfo; }
    void SetDataInfo(TESTopicInfo *apDataInfo);
    void GetQuestStages(unsigned short &arusBeginStage, unsigned short &arusEndStage) const;
    void SetQuestStages(unsigned short ausBeginStage, unsigned short ausEndStage);
    void CloneResponseList(ResponseListWrapper &aResponseListWrapper);
    bool CheckCondition(bool &abDispositionFailure, TESObjectREFR *apActionRef, TESObjectREFR *apTargetRef);
    bool CheckCondition(TESObjectREFR *apActionRef, TESObjectREFR *apTargetRef);
    void HyperLinkCompile(const char *);
    void RemoveHyperLinks();
    BGSScene *RunResult(TOPIC_INFO_RESULT_SCRIPT aeScript, BSPointerHandle<TESObjectREFR> ahRef, bool abSkipSceneStart);
    BGSScene *StartSceneOnEnd(BSPointerHandle<TESObjectREFR> ahRef);
    bool SaidOnce() { return bSaidOnce; }
    void SetAllSaidTrackingData();
    void ResetSaidOnceFlags();
    void StartScene(TESObjectREFR *apRef);
    static void SaveGameStaticData(BGSSaveGameBuffer *apSaveGameBuffer);
    static void LoadGameStaticData(BGSLoadGameBuffer *apLoadGameBuffer);
    static void RevertStaticData(BGSLoadGameBuffer *);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
    static bool GetPlayerAddressDataForName(const BSFixedString &arPlayerName, BSFixedStringCS &arOutDisplayName,
                                            BSFixedString &arOutFileName);
protected:
    ResponseListWrapper *GetResponseList(ResponseListWrapper *apList);
    void ClearResponseList();
    TOPIC_INFO_DATA *GetData();
private:
    void ValidateQuestStage(unsigned short ausStageIndex, const char *asPhaseName);
public:
    static const unsigned int uiTypeID = INFO_ID;
    TESTopic *pParentTopic;
    TESGlobal *pResetGlobal;
protected:
    TESTopicInfo *pDataInfo;
private:
    TESCondition objConditions;
    unsigned short iInfoIndex;
    unsigned char ucSubtitlePriority;
    bool bSaidOnce;
    TOPIC_INFO_DATA m_Data;
    ResponseListWrapper m_ListResponses;
};
