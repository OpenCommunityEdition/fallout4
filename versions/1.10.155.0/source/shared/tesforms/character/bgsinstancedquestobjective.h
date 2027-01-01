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
    BGSInstancedQuestObjective();
    ~BGSInstancedQuestObjective();
    bool operator==(const BGSInstancedQuestObjective &arOtherObj) const;
    bool operator!=(const BGSInstancedQuestObjective &arOtherObj) const;
    void RefreshState();
    BGSQuestObjective *QObjective() const { return pObjective; }
    unsigned int QInstanceID() const { return uiInstanceID; }
    QUEST_OBJECTIVE_STATE QState() const { return eInstanceState; }
    void SetInstanceID(unsigned int auiID) { uiInstanceID = auiID; }
    TESQuest *QOwner() const;
    unsigned short QIndex() const;
    void GetDisplayText(BSStringT<char, -1, DynamicMemoryManagementPol> &arReturnText) const;
    bool CheckState(QUEST_OBJECTIVE_STATE aeState) const { return eInstanceState == aeState; }
    bool QCompleted() const { return eInstanceState - 2 <= 1; }
    bool QFailed() const { return eInstanceState - 4 <= 1; }
    bool QDisplayed() const;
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
