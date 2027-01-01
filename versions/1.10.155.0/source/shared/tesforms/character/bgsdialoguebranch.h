#pragma once
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/testopicdef.h"

class TESFile;
class TESQuest;
class TESTopic;
struct FORM;
struct FORM_GROUP;

class BGSDialogueBranch : public TESForm {
public:
    enum Flag {
        TopLevel,
        Blocking,
        Exclusive,
    };
    BGSDialogueBranch();
    virtual ~BGSDialogueBranch();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual void SetAltered(bool abVal);
    virtual bool BelongsInGroup(FORM * apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
    virtual void CreateGroupData(FORM * apOutGroupFORM, FORM_GROUP * apParentGroup);
    bool QIsDefaultBranch() const;
    bool GetContainsDialogueOfSubtype(DIALOGUE_SUBTYPE aeSubtype);
    DIALOGUE_SUBTYPE QStartingSubtype() const;
    DIALOGUE_TYPE QType() const;
    void SetType(DIALOGUE_TYPE);
    TESQuest * QQuest() const;
    void ClearQuest();
    void SetQuest(TESQuest * apQuest);
    TESTopic * QStartingTopic() const;
    void SetStartingTopic(TESTopic * apStartingTopic);
    bool QFlagIsSet(BGSDialogueBranch::Flag aeFlag) const;
    void SetFlag(BGSDialogueBranch::Flag aeFlag, bool abValue);
protected:
    unsigned int uiFlags;  // 0x20
    TESQuest * pQuest;  // 0x28
    TESTopic * pStartingTopic;  // 0x30
    DIALOGUE_TYPE eType;  // 0x38
};
