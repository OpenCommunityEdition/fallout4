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
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    void LoadOverridePack(TESFile *apFile);
    virtual void InitComponent(TESForm *apOwner);
    BGSListForm *QSpectatorOverridePackList() const { return pSpectatorOverRidePackList; }
    BGSListForm *QObserveCorpsePackList() const { return pObserveCorpseOverRidePackList; }
    BGSListForm *QGuardWarnOverridePackList() const { return pGuardWarnOverRidePackList; }
    BGSListForm *QEnterCombatOverridePackList() const { return pEnterCombatOverRidePackList; }
    BGSListForm *QFollowerCommandPackList() const { return pFollowerCommandPackList; }
    BGSListForm *QElevatorOverridePackList() const { return pElevatorOverRidePackList; }
    static bool ValidPackListForQuestFilter(TESForm *apForm, __int64 apQuest);
    void ValidateDataForQuest(TESQuest *apQuest);
    static const unsigned int uiComponentType = 'CPOC';
protected:
    BGSListForm *pSpectatorOverRidePackList;
    BGSListForm *pObserveCorpseOverRidePackList;
    BGSListForm *pGuardWarnOverRidePackList;
    BGSListForm *pEnterCombatOverRidePackList;
    BGSListForm *pFollowerCommandPackList;
    BGSListForm *pElevatorOverRidePackList;
};
