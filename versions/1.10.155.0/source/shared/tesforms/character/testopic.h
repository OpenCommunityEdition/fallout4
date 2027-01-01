#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/testopicdef.h"

class BGSDialogueBranch;
class BGSKeyword;
class BGSScene;
class DialogueItem;
class TESFile;
class TESObjectREFR;
class TESQuest;
class TESTopic;
class TESTopicInfo;
struct DIALOGUE_DATA;
struct FORM;
struct FORM_GROUP;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> class BSTArray;
template <class T> class BSScrapArray;
template <class T> class BSSimpleList;

struct DIALOGUE_DATA {
    char cFlags;
    char type;
    unsigned short iSubtype;
};

template <>
struct BSTScatterTableDefaultHashPolicy<const TESTopic *> {
    BSTScatterTableDefaultHashPolicy() {}
    ~BSTScatterTableDefaultHashPolicy() {}
    // Forms are big and aligned: the address itself is the hash.
    unsigned int Hash(const TESTopic *apInfo) const { return static_cast<unsigned int>(reinterpret_cast<size_t>(apInfo) >> 3); }
};

extern DIALOGUE_SUBTYPE_DATA pTopicSubtypeData[];

class TESTopic : public TESForm, public TESFullName {
public:
    class InfoTree {
    public:
        struct Node {
            Node(const TESTopic::InfoTree::Node &arRhs);
            Node();
            ~Node();
            TESTopic::InfoTree::Node operator=(TESTopic::InfoTree::Node arRhs);
            unsigned short QLeft() const;
            unsigned short QRight() const;
            void SetLeft(unsigned short ausLeft);
            void SetRight(unsigned short ausRight);
        private:
            unsigned short usLeft;
            unsigned short usRight;
        };
        InfoTree(TESTopicInfo **apInfoA, unsigned int auiNumTopicInfos);
        InfoTree();
    private:
        InfoTree(const TESTopic::InfoTree &);
        TESTopic::InfoTree &operator=(const TESTopic::InfoTree &);
        TESTopic::InfoTree::Node *QNodeA();
        const TESTopic::InfoTree::Node *QNodeA() const;
    public:
        ~InfoTree();
        static void *operator new(unsigned __int64 auiSize, unsigned int auiNodeCount);
        static void operator delete(void *, unsigned int);
        static void operator delete(void *apMem);
        unsigned short QFirstChild(unsigned short ausNode) const;
        unsigned short QSibling(unsigned short ausNode) const;
        unsigned short QFirstRoot() const;
        static const unsigned short usIndexNull = 0xFFFF;
    private:
        TESTopic::InfoTree::Node Roots;
    };
    TESTopic(DIALOGUE_TYPE type = DT_PLAYERDIALOGUE);
    virtual ~TESTopic();
    virtual bool Load(TESFile *pFile);
    virtual void InitItemImpl();
    virtual void SetAltered(bool abVal);
    virtual bool BelongsInGroup(FORM *apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
    virtual void CreateGroupData(FORM *apOutGroupFORM, FORM_GROUP *apParentGroup);
    DIALOGUE_DATA *GetData();
    DIALOGUE_TYPE QDialogueType() const { return pTopicSubtypeData[m_Data.iSubtype].eType; }
    DIALOGUE_SUBTYPE QDialogueSubtype() const { return static_cast<DIALOGUE_SUBTYPE>(m_Data.iSubtype); }
    void SetDialogueSubtype(DIALOGUE_SUBTYPE);
    static DIALOGUE_SUBTYPE GetDialogueSubtypeFrom4CC(unsigned int ui4CC);
    bool QDoAllBeforeRepeating() const { return m_Data.cFlags & 1; }
    void SetDoAllBeforeRepeating(bool);
    bool QDefaultHighlight() const;
    bool QNeverHighlight() const { return (m_Data.cFlags & AUDIO_HIGHLIGHT_MASK) == AUDIO_HIGHLIGHT_NEVER; }
    bool QTreatAsDialogue() const { return (m_Data.cFlags & AUDIO_HIGHLIGHT_MASK) == AUDIO_HIGHLIGHT_DIALOGUE; }
    bool QTreatAsInteresting() const { return (m_Data.cFlags & AUDIO_HIGHLIGHT_MASK) == AUDIO_HIGHLIGHT_INTERESTING; }
    void SetDefaultHighlight();
    void SetNeverHighlight();
    void SetTreatAsDialogue();
    void SetTreatAsInteresting();
    float GetTopicPriority() const { return static_cast<float>((m_uiPriorityAndJournalIndex >> 24)); }
    unsigned int GetTPriority() const { return (m_uiPriorityAndJournalIndex >> 24); }
    void SetTopicPriority(float afPriority);
    bool IsPersuasion();
    bool IsNonMenuTopic();
    unsigned int GetNumTopicInfos() const { return uiNumTopicInfos; }
    TESTopicInfo *GetInfoByID(unsigned int aiInfoID, bool abReverse);
    TESTopicInfo *GetInfoByIndex(unsigned int auiInfoIndex) const;
    TESTopicInfo *GetValidInfoByIndex(unsigned int auiInfoIndex) const;
    unsigned int GetValidInfoCount() const;
    TESQuest *GetOwnerQuest() const { return pOwnerQuest; }
    void SetOwnerQuest(TESQuest *apQuest) { pOwnerQuest = apQuest; }
    void ClearSaidOnceInfos();
    static void ClearAllSaidOnceInfos();
    virtual unsigned int GetFullNameLength() const;
    virtual const char *GetFullName() const;
    void ResetInfoIndexes();
    bool InsertInfo(TESTopicInfo *apInfo, unsigned int auiPrevInfoID);
    void RemoveTopicInfo(TESTopicInfo *apInfo);
    TESTopicInfo *CreateInfoAtIndex(int aiIndex);
    static void AlterOwner(TESTopicInfo *pInfo);
    static void AddTopicToSortedList(TESTopic *apTopic, BSSimpleList<TESTopic *> *apTopicList, bool abUsePriority);
    static bool CompareTopics(TESTopic *apTopic1, TESTopic *apTopic2, bool abUsePriority);
    static void SortTopics(bool abSortByPriority, BSSimpleList<TESTopic *> *apTopicList);
    bool SortQuests();
    static bool SortQuestsOnAllTopics(TESQuest *);
    virtual bool IsParentForm();
    virtual bool IsFormTypeChild(unsigned char aeType);
    static bool IsFormTypeDialogueChild(unsigned char aeType);
    BGSScene *GetSceneforTopic() const {
        BGSScene *pscene = 0;
        AllTopicInSceneMap.GetAt(this, pscene);
        return pscene;
    }
    void SetSceneforTopic(BGSScene *apScene) {
        if (!apScene)
            AllTopicInSceneMap.Remove(this);
        else
            AllTopicInSceneMap.SetAt(this, apScene);
    }
    DialogueItem *CreateDialogueItem(TESObjectREFR *apSpeaker, TESObjectREFR *apTarget, TESTopicInfo *apInfo, TESTopic *apPreviousTopic,
                                     BSSimpleList<DialogueItem *> *apConversationList);
    bool InitDialogueItem(DialogueItem &arOutItem, TESObjectREFR *apSpeaker, TESObjectREFR *apTarget, TESTopicInfo *apInfo,
                          TESTopic *apPreviousTopic, BSSimpleList<DialogueItem *> *apConversationList);
protected:
    static TESTopicInfo *GetMatchingInfo(const TESTopic *abDispositionFailure, bool &apSpeaker, TESObjectREFR *apTarget,
                                         TESObjectREFR *abIsConversation, bool apPreviousTopic, TESTopic *apConversationList,
                                         BSSimpleList<DialogueItem *> *apAllowedInfoGroup);
public:
    TESTopicInfo *GetMatchingInfo(bool &abDispositionFailure, TESObjectREFR *apSpeaker, TESObjectREFR *apTarget, bool abIsConversation,
                                  TESTopic *apPreviousTopic, BSSimpleList<DialogueItem *> *apConversationList,
                                  TESTopicInfo *apAllowedInfoGroup) const;
    TESTopicInfo *GetMatchingInfo(bool &abDispositionFailure, TESObjectREFR *apSpeaker, TESObjectREFR *apTarget) const;
    TESTopicInfo *GetMatchingInfo(TESObjectREFR *apSpeaker, TESObjectREFR *apTarget) const;
    bool GetAllMatchingInfos(BSTArray<TESTopicInfo *> *apAddToArray, bool &abDispositionFailure, TESObjectREFR *apSpeaker,
                             TESObjectREFR *apTarget, bool abIsConversation, TESTopic *apPreviousTopic) const;
    CHARISMA_CHALLENGE_SUCCESS GetTopicChallangeSuccess();
    void ResetChallengeInfos();
    static void ResetAllTopics();
    void ResetTopics();
    int GetJournalIndex() const;
    void SetJournalIndex(int index) {
        m_uiPriorityAndJournalIndex &= ~0xFFFFFF;
        m_uiPriorityAndJournalIndex |= index & 0xFFFFFF;
    }
    static void SetShowConversationStats(bool abShow) { bShowConversationStats = abShow; }
    static bool GetShowConversationStats() { return bShowConversationStats; }
#ifndef BETAVERSION
    virtual unsigned int GetFormEditorIDLength() const { return cFormEditorID.QLength(); }
    virtual const char *GetFormEditorID() const;
    virtual bool SetFormEditorID(const char *apEditorID);
#endif
    BGSDialogueBranch *QOwnerBranch() const { return pOwnerBranch; }
    void SetOwnerBranch(BGSDialogueBranch *apBranch);
    BGSKeyword *QSubtypeKeyword() const { return pSubtypeKeyword; }
    void SetSubtypeKeyword(BGSKeyword *);
    bool GetHasSameOwnerQuest(TESTopic *apTopic) const;
    bool IsExclusiveOrBlockingTopic() const;
    static void InitSDM();
    static void KillSDM();
private:
    TESTopicInfo *GetMatchingInfoHelper(TESQuest *apQuest, bool &abDispositionFailure, TESObjectREFR *apSpeaker, TESObjectREFR *apTarget,
                                        bool abIsConversation, TESTopic *apPreviousTopic, BSSimpleList<DialogueItem *> *apConversationList,
                                        TESTopicInfo *apAllowedInfoGroup) const;
    bool GetAllMatchingInfosHelper(BSTArray<TESTopicInfo *> *apAddToArray, bool &abDispositionFailure, TESObjectREFR *apSpeaker,
                                   TESObjectREFR *apTarget, bool abIsConversation, TESTopic *apPreviousTopic,
                                   TESTopicInfo *apAllowedInfoGroup) const;
    void Compact(bool abForceReallocate);
    void InsertTopicInfoAt(unsigned int auiIndex, TESTopicInfo *apInfo);
    void InsertTopicInfosAt(unsigned int auiIndex, BSScrapArray<TESTopicInfo *> &arInsertA);
    void InitInfoTree();
public:
    template <class Functor>
    BSContainer::ForEachResult VisitTopicInfos(Functor &arFunc) const {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (unsigned int i = 0; eresult == BSContainer::Continue && i < uiNumTopicInfos; ++i)
            eresult = arFunc(pTopicInfosA[i]);
        return eresult;
    }
public:
    static TESTopic *pLastTopic;
    static const unsigned int uiTypeID = DIAL_ID;
private:
    static const unsigned int PRIORITY_MASK = 0xFF000000;
    static const unsigned int PRIORITY_SHIFT = 24;
    static const unsigned int JOURNAL_INDEX_MASK = 0xFFFFFF;
    static const unsigned int JOURNAL_INDEX_SHIFT = 0;
    static const unsigned int DF_DO_ALL_BEFORE_REPEATING = 1;
    static const unsigned int DF_RESERVED1 = 2;
    static const unsigned int DF_RESERVED2 = 4;
    static const unsigned int AUDIO_HIGHLIGHT_MASK = 0x6;
    static const unsigned int AUDIO_HIGHLIGHT_DEFAULT = 0;
    static const unsigned int AUDIO_HIGHLIGHT_NEVER = 2;
    static const unsigned int AUDIO_HIGHLIGHT_DIALOGUE = 4;
    static const unsigned int AUDIO_HIGHLIGHT_INTERESTING = 6;
    static BSTArray<TESQuest *> QuestsImplementingDialogueSubtypesA[125];
    static bool bShowConversationStats;
    static BSTHashMap<const TESTopic *, BGSScene *> AllTopicInSceneMap;
    DIALOGUE_DATA m_Data;
    unsigned int m_uiPriorityAndJournalIndex;
    BGSDialogueBranch *pOwnerBranch;
    TESQuest *pOwnerQuest;
    BGSKeyword *pSubtypeKeyword;
    TESTopicInfo **pTopicInfosA;
    TESTopic::InfoTree *pInfoTree;
    unsigned int uiNumTopicInfos;
    unsigned int uiTopicInfoAllocSize;
    unsigned int uiFirstFileOffset;
#ifndef BETAVERSION
    BSFixedString cFormEditorID;
#endif
};
