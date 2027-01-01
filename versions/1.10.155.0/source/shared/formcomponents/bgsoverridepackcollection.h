#pragma once
#include "shared/formcomponents/baseformcomponent.h"

class BGSListForm;
class TESFile;
class TESForm;
class TESQuest;

class BGSOverridePackCollection : public BaseFormComponent {
public:
    BGSOverridePackCollection();
    virtual ~BGSOverridePackCollection();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent * apCopyFC);
    void LoadOverridePack(TESFile * apFile);
    virtual void InitComponent(TESForm * apOwner);
    BGSListForm * QSpectatorOverridePackList() const;
    BGSListForm * QObserveCorpsePackList() const;
    BGSListForm * QGuardWarnOverridePackList() const;
    BGSListForm * QEnterCombatOverridePackList() const;
    BGSListForm * QFollowerCommandPackList() const;
    BGSListForm * QElevatorOverridePackList() const;
    static bool ValidPackListForQuestFilter(TESForm * apForm, __int64 apQuest);
    void ValidateDataForQuest(TESQuest * apQuest);
    static const unsigned int uiComponentType;
protected:
    BGSListForm * pSpectatorOverRidePackList;  // 0x8
    BGSListForm * pObserveCorpseOverRidePackList;  // 0x10
    BGSListForm * pGuardWarnOverRidePackList;  // 0x18
    BGSListForm * pEnterCombatOverRidePackList;  // 0x20
    BGSListForm * pFollowerCommandPackList;  // 0x28
    BGSListForm * pElevatorOverRidePackList;  // 0x30
};
