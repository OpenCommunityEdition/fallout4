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
    MESSAGEBOX_BUTTON();
    BGSLocalizedString Text;  // 0x0
    TESCondition Conditions;  // 0x8
};

class BGSMessage : public TESForm, public TESFullName, public TESDescription {
public:
    enum MessageFlag {
        MF_MESSAGEBOX,
        MF_INITIAL_DELAY,
    };
    BGSMessage();
    virtual ~BGSMessage();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual void ClearData();
    virtual void InitializeData();
    void SetIcon(BGSMenuIcon * apIcon);
    BGSMenuIcon * GetIcon() const;
    bool IsFlagSet(BGSMessage::MessageFlag aeFlag) const;
    void SetFlag(BGSMessage::MessageFlag, bool);
    bool GetIsMessageBox() const;
    void SetIsMessageBox(bool);
    bool GetDelayInitialShowing() const;
    void SetDelayInitialShowing(bool);
    unsigned int GetDisplayTime() const;
    void SetDisplayTime(unsigned int);
    TESQuest * QOwnerQuest() const;
    const BSFixedStringCS & QSWFFile() const;
    void SetSWFFile(const char *);
    const char * QShortName() const;
    BSSimpleList<MESSAGEBOX_BUTTON *> * GetButtonList();
    const BSSimpleList<MESSAGEBOX_BUTTON *> * GetButtonListC() const;
    void ClearButtonList();
    void AddButton(MESSAGEBOX_BUTTON * apItem);
    void InsertButtonAfter(MESSAGEBOX_BUTTON * apItem, MESSAGEBOX_BUTTON * apAfterItem);
    void RemoveButton(MESSAGEBOX_BUTTON * apItem);
    void MoveButton(MESSAGEBOX_BUTTON * apItem, bool abUp);
    unsigned int GetConvertedDescription(BSFixedString & arTextOUT) const;
    static bool IsValidMessageText(const char * apText);
    static const unsigned int uiTypeID;
protected:
    BGSMenuIcon * pIcon;  // 0x48
    TESQuest * pOwnerQuest;  // 0x50
    BSSimpleList<MESSAGEBOX_BUTTON *> ButtonList;  // 0x58
    BSFixedStringCS SWFFile;  // 0x68
    BGSLocalizedString ShortName;  // 0x70
    unsigned int Flags;  // 0x78
    unsigned int DisplayTime;  // 0x7c
};
