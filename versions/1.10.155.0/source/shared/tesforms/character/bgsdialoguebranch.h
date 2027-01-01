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
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual void SetAltered(bool abVal);
    virtual bool BelongsInGroup(FORM *apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
    virtual void CreateGroupData(FORM *apOutGroupFORM, FORM_GROUP *apParentGroup);
    bool QIsDefaultBranch() const;
    bool GetContainsDialogueOfSubtype(DIALOGUE_SUBTYPE aeSubtype);
    DIALOGUE_SUBTYPE QStartingSubtype() const;
    DIALOGUE_TYPE QType() const { return eType; }
    void SetType(DIALOGUE_TYPE);
    TESQuest *QQuest() const { return pQuest; }
    void ClearQuest() { pQuest = 0; }
    void SetQuest(TESQuest *apQuest);
    TESTopic *QStartingTopic() const { return pStartingTopic; }
    void SetStartingTopic(TESTopic *apStartingTopic);
    bool QFlagIsSet(BGSDialogueBranch::Flag aeFlag) const { return uiFlags & (1 << aeFlag); }
    void SetFlag(BGSDialogueBranch::Flag aeFlag, bool abValue) {
        if (abValue)
            uiFlags |= 1 << aeFlag;
        else
            uiFlags &= ~(1 << aeFlag);
    }
protected:
    unsigned int uiFlags;
    TESQuest *pQuest;
    TESTopic *pStartingTopic;
    DIALOGUE_TYPE eType;
};
