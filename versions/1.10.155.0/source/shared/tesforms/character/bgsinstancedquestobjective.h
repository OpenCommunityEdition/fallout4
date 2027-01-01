#pragma once
#include "shared/tesforms/character/bgsquestobjective.h"

class BGSInstancedQuestObjective;
class BGSLoadFormBuffer;
class BGSQuestObjective;
class BGSSaveFormBuffer;
class TESQuest;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;

class BGSInstancedQuestObjective {
public:
    BGSInstancedQuestObjective(BGSQuestObjective *apObj, unsigned int auiInstanceID);
    BGSInstancedQuestObjective() : pObjective(0), uiInstanceID(0), eInstanceState(QOS_DORMANT) {}
    ~BGSInstancedQuestObjective() {}
    bool operator==(const BGSInstancedQuestObjective &arOtherObj) const;
    bool operator!=(const BGSInstancedQuestObjective &arOtherObj) const;
    void RefreshState();
    BGSQuestObjective *QObjective() const { return pObjective; }
    unsigned int QInstanceID() const { return uiInstanceID; }
    QUEST_OBJECTIVE_STATE QState() const { return eInstanceState; }
    void SetInstanceID(unsigned int auiID) { uiInstanceID = auiID; }
    TESQuest *QOwner() const { return pObjective->GetOwner(); }
    unsigned short QIndex() const { return pObjective->QIndex(); }
    void GetDisplayText(BSStringT<char, -1, DynamicMemoryManagementPol> &arReturnText) const;
    bool CheckState(QUEST_OBJECTIVE_STATE aeState) const { return eInstanceState == aeState; }
    bool QCompleted() const { return eInstanceState == QOS_COMPLETED || eInstanceState == QOS_COMPLETED_DISPLAYED; }
    bool QFailed() const { return eInstanceState == QOS_FAILED || eInstanceState == QOS_FAILED_DISPLAYED; }
    bool QDisplayed() const { return (eInstanceState - 1 & ~0x6) == 0 && eInstanceState != static_cast<QUEST_OBJECTIVE_STATE>(7); }
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    bool IsValid() const;

    template <class Functor>
    void VisitTargets(Functor &arFunc) { pObjective->VisitTargets(arFunc); }
    template <class Functor>
    void VisitTargets(Functor &arFunc) const { pObjective->VisitTargets(arFunc); }
protected:
    BGSQuestObjective *pObjective;
    unsigned int uiInstanceID;
    QUEST_OBJECTIVE_STATE eInstanceState;
};
