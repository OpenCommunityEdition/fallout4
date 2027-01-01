#pragma once
#include "bscore/bssimplelist.h"
#include "bssystem/bsfixedstring.h"
#include "shared/ai/tescondition.h"
#include "shared/formcomponents/tesdescription.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/misc/bgslocalizedstring.h"

class BGSMenuIcon;
class BSFixedString;
class TESFile;
class TESQuest;
struct MESSAGEBOX_BUTTON;

struct MESSAGEBOX_BUTTON {
    MESSAGEBOX_BUTTON() {}
    BGSLocalizedString Text;
    TESCondition Conditions;
};

class BGSMessage : public TESForm, public TESFullName, public TESDescription {
public:
    enum MessageFlag {
        MF_MESSAGEBOX,
        MF_INITIAL_DELAY,
    };
    BGSMessage();
    virtual ~BGSMessage();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual void ClearData();
    virtual void InitializeData();
    void SetIcon(BGSMenuIcon *apIcon) { pIcon = apIcon; }
    BGSMenuIcon *GetIcon() const;
    bool IsFlagSet(BGSMessage::MessageFlag aeFlag) const { return (Flags & (1 << aeFlag)) != 0; }
    void SetFlag(BGSMessage::MessageFlag, bool);
    bool GetIsMessageBox() const { return Flags & 1; }
    void SetIsMessageBox(bool);
    bool GetDelayInitialShowing() const { return (Flags >> 1) & 1; }
    void SetDelayInitialShowing(bool);
    unsigned int GetDisplayTime() const;
    void SetDisplayTime(unsigned int);
    TESQuest *QOwnerQuest() const { return pOwnerQuest; }
    const BSFixedStringCS &QSWFFile() const { return SWFFile; }
    void SetSWFFile(const char *);
    const char *QShortName() const { return ShortName.QString(); }
    BSSimpleList<MESSAGEBOX_BUTTON *> *GetButtonList() { return &ButtonList; }
    const BSSimpleList<MESSAGEBOX_BUTTON *> *GetButtonListC() const;
    void ClearButtonList();
    void AddButton(MESSAGEBOX_BUTTON *apItem);
    void InsertButtonAfter(MESSAGEBOX_BUTTON *apItem, MESSAGEBOX_BUTTON *apAfterItem);
    void RemoveButton(MESSAGEBOX_BUTTON *apItem);
    void MoveButton(MESSAGEBOX_BUTTON *apItem, bool abUp);
    unsigned int GetConvertedDescription(BSFixedString &arTextOUT) const;
    static bool IsValidMessageText(const char *apText);
    static const unsigned int uiTypeID = MESG_ID;
protected:
    BGSMenuIcon *pIcon;
    TESQuest *pOwnerQuest;
    BSSimpleList<MESSAGEBOX_BUTTON *> ButtonList;
    BSFixedStringCS SWFFile;
    BGSLocalizedString ShortName;
    unsigned int Flags;
    unsigned int DisplayTime;
};
