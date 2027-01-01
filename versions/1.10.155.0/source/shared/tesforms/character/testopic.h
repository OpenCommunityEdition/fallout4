#pragma once
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/testopicdef.h"

class BGSDialogueBranch;
class BGSKeyword;
class BGSScene;
class BSTArrayHeapAllocator;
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
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSScrapArray;
template <class T> class BSSimpleList;

struct DIALOGUE_DATA {
    char cFlags;  // 0x0
    char type;  // 0x1
    unsigned short iSubtype;  // 0x2
};

class TESTopic : public TESForm, public TESFullName {
public:
    class InfoTree {
    public:
        struct Node {
            Node(const TESTopic::InfoTree::Node & arRhs);
            Node();
            ~Node();
            TESTopic::InfoTree::Node operator=(TESTopic::InfoTree::Node arRhs);
            unsigned short QLeft() const;
            unsigned short QRight() const;
            void SetLeft(unsigned short ausLeft);
            void SetRight(unsigned short ausRight);
        private:
            unsigned short usLeft;  // 0x0
            unsigned short usRight;  // 0x2
        };
        InfoTree(TESTopicInfo ** apInfoA, unsigned int auiNumTopicInfos);
        InfoTree();
    private:
        InfoTree(const TESTopic::InfoTree &);
        TESTopic::InfoTree & operator=(const TESTopic::InfoTree &);
        TESTopic::InfoTree::Node * QNodeA();
        const TESTopic::InfoTree::Node * QNodeA() const;
    public:
        ~InfoTree();
        static void * operator new(unsigned __int64 auiSize, unsigned int auiNodeCount);
        static void operator delete(void *, unsigned int);
        static void operator delete(void * apMem);
        unsigned short QFirstChild(unsigned short ausNode) const;
        unsigned short QSibling(unsigned short ausNode) const;
        unsigned short QFirstRoot() const;
        static const unsigned short usIndexNull;
    private:
        TESTopic::InfoTree::Node Roots;  // 0x0
    };
    TESTopic(DIALOGUE_TYPE type);
    virtual ~TESTopic();
    virtual bool Load(TESFile * pFile);
    virtual void InitItemImpl();
    virtual void SetAltered(bool abVal);
    virtual bool BelongsInGroup(FORM * apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
    virtual void CreateGroupData(FORM * apOutGroupFORM, FORM_GROUP * apParentGroup);
    DIALOGUE_DATA * GetData();
    DIALOGUE_TYPE QDialogueType() const;
    DIALOGUE_SUBTYPE QDialogueSubtype() const;
    void SetDialogueSubtype(DIALOGUE_SUBTYPE);
    static DIALOGUE_SUBTYPE GetDialogueSubtypeFrom4CC(unsigned int ui4CC);
    bool QDoAllBeforeRepeating() const;
    void SetDoAllBeforeRepeating(bool);
    bool QDefaultHighlight() const;
    bool QNeverHighlight() const;
    bool QTreatAsDialogue() const;
    bool QTreatAsInteresting() const;
    void SetDefaultHighlight();
    void SetNeverHighlight();
    void SetTreatAsDialogue();
    void SetTreatAsInteresting();
    float GetTopicPriority() const;
    unsigned int GetTPriority() const;
    void SetTopicPriority(float afPriority);
    bool IsPersuasion();
    bool IsNonMenuTopic();
    unsigned int GetNumTopicInfos() const;
    TESTopicInfo * GetInfoByID(unsigned int aiInfoID, bool abReverse);
    TESTopicInfo * GetInfoByIndex(unsigned int auiInfoIndex) const;
    TESTopicInfo * GetValidInfoByIndex(unsigned int auiInfoIndex) const;
    unsigned int GetValidInfoCount() const;
    TESQuest * GetOwnerQuest() const;
    void SetOwnerQuest(TESQuest * apQuest);
    void ClearSaidOnceInfos();
    static void ClearAllSaidOnceInfos();
    virtual unsigned int GetFullNameLength() const;
    virtual const char * GetFullName() const;
    void ResetInfoIndexes();
    bool InsertInfo(TESTopicInfo * apInfo, unsigned int auiPrevInfoID);
    void RemoveTopicInfo(TESTopicInfo * apInfo);
    TESTopicInfo * CreateInfoAtIndex(int aiIndex);
    static void AlterOwner(TESTopicInfo * pInfo);
    static void AddTopicToSortedList(TESTopic * apTopic, BSSimpleList<TESTopic *> * apTopicList, bool abUsePriority);
    static bool CompareTopics(TESTopic * apTopic1, TESTopic * apTopic2, bool abUsePriority);
    static void SortTopics(bool abSortByPriority, BSSimpleList<TESTopic *> * apTopicList);
    bool SortQuests();
    static bool SortQuestsOnAllTopics(TESQuest *);
    virtual bool IsParentForm();
    virtual bool IsFormTypeChild(unsigned char aeType);
    static bool IsFormTypeDialogueChild(unsigned char aeType);
    BGSScene * GetSceneforTopic() const;
    void SetSceneforTopic(BGSScene * apScene);
    DialogueItem * CreateDialogueItem(TESObjectREFR * apSpeaker, TESObjectREFR * apTarget, TESTopicInfo * apInfo, TESTopic * apPreviousTopic, BSSimpleList<DialogueItem *> * apConversationList);
    bool InitDialogueItem(DialogueItem & arOutItem, TESObjectREFR * apSpeaker, TESObjectREFR * apTarget, TESTopicInfo * apInfo, TESTopic * apPreviousTopic, BSSimpleList<DialogueItem *> * apConversationList);
protected:
    static TESTopicInfo * GetMatchingInfo(const TESTopic * abDispositionFailure, bool & apSpeaker, TESObjectREFR * apTarget, TESObjectREFR * abIsConversation, bool apPreviousTopic, TESTopic * apConversationList, BSSimpleList<DialogueItem *> * apAllowedInfoGroup);
public:
    TESTopicInfo * GetMatchingInfo(bool & abDispositionFailure, TESObjectREFR * apSpeaker, TESObjectREFR * apTarget, bool abIsConversation, TESTopic * apPreviousTopic, BSSimpleList<DialogueItem *> * apConversationList, TESTopicInfo * apAllowedInfoGroup) const;
    TESTopicInfo * GetMatchingInfo(bool & abDispositionFailure, TESObjectREFR * apSpeaker, TESObjectREFR * apTarget) const;
    TESTopicInfo * GetMatchingInfo(TESObjectREFR * apSpeaker, TESObjectREFR * apTarget) const;
    bool GetAllMatchingInfos(BSTArray<TESTopicInfo *, BSTArrayHeapAllocator> * apAddToArray, bool & abDispositionFailure, TESObjectREFR * apSpeaker, TESObjectREFR * apTarget, bool abIsConversation, TESTopic * apPreviousTopic) const;
    CHARISMA_CHALLENGE_SUCCESS GetTopicChallangeSuccess();
    void ResetChallengeInfos();
    static void ResetAllTopics();
    void ResetTopics();
    int GetJournalIndex() const;
    void SetJournalIndex(int index);
    static void SetShowConversationStats(bool abShow);
    static bool GetShowConversationStats();
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char * GetFormEditorID() const;
    virtual bool SetFormEditorID(const char *);
    BGSDialogueBranch * QOwnerBranch() const;
    void SetOwnerBranch(BGSDialogueBranch * apBranch);
    BGSKeyword * QSubtypeKeyword() const;
    void SetSubtypeKeyword(BGSKeyword *);
    bool GetHasSameOwnerQuest(TESTopic * apTopic) const;
    bool IsExclusiveOrBlockingTopic() const;
    static void InitSDM();
    static void KillSDM();
private:
    TESTopicInfo * GetMatchingInfoHelper(TESQuest * apQuest, bool & abDispositionFailure, TESObjectREFR * apSpeaker, TESObjectREFR * apTarget, bool abIsConversation, TESTopic * apPreviousTopic, BSSimpleList<DialogueItem *> * apConversationList, TESTopicInfo * apAllowedInfoGroup) const;
    bool GetAllMatchingInfosHelper(BSTArray<TESTopicInfo *, BSTArrayHeapAllocator> * apAddToArray, bool & abDispositionFailure, TESObjectREFR * apSpeaker, TESObjectREFR * apTarget, bool abIsConversation, TESTopic * apPreviousTopic, TESTopicInfo * apAllowedInfoGroup) const;
    void Compact(bool abForceReallocate);
    void InsertTopicInfoAt(unsigned int auiIndex, TESTopicInfo * apInfo);
    void InsertTopicInfosAt(unsigned int auiIndex, BSScrapArray<TESTopicInfo *> & arInsertA);
    void InitInfoTree();
public:
    static TESTopic * pLastTopic;
    static const unsigned int uiTypeID;
private:
    static const unsigned int PRIORITY_MASK;
    static const unsigned int PRIORITY_SHIFT;
    static const unsigned int JOURNAL_INDEX_MASK;
    static const unsigned int JOURNAL_INDEX_SHIFT;
    static const unsigned int DF_DO_ALL_BEFORE_REPEATING;
    static const unsigned int DF_RESERVED1;
    static const unsigned int DF_RESERVED2;
    static const unsigned int AUDIO_HIGHLIGHT_MASK;
    static const unsigned int AUDIO_HIGHLIGHT_DEFAULT;
    static const unsigned int AUDIO_HIGHLIGHT_NEVER;
    static const unsigned int AUDIO_HIGHLIGHT_DIALOGUE;
    static const unsigned int AUDIO_HIGHLIGHT_INTERESTING;
    static BSTArray<TESQuest *, BSTArrayHeapAllocator> QuestsImplementingDialogueSubtypesA[125];
    static bool bShowConversationStats;
    static BSTHashMap<const TESTopic *, BGSScene *, BSTDefaultScatterTable> AllTopicInSceneMap;
    DIALOGUE_DATA m_Data;  // 0x30
    unsigned int m_uiPriorityAndJournalIndex;  // 0x34
    BGSDialogueBranch * pOwnerBranch;  // 0x38
    TESQuest * pOwnerQuest;  // 0x40
    BGSKeyword * pSubtypeKeyword;  // 0x48
    TESTopicInfo ** pTopicInfosA;  // 0x50
    TESTopic::InfoTree * pInfoTree;  // 0x58
    unsigned int uiNumTopicInfos;  // 0x60
    unsigned int uiTopicInfoAllocSize;  // 0x64
    unsigned int uiFirstFileOffset;  // 0x68
    BSFixedString cFormEditorID;  // 0x70
};
