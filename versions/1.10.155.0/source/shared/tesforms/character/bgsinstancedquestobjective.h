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
    BGSInstancedQuestObjective(BGSQuestObjective * apObj, unsigned int auiInstanceID);
    BGSInstancedQuestObjective();
    ~BGSInstancedQuestObjective();
    bool operator==(const BGSInstancedQuestObjective & arOtherObj) const;
    bool operator!=(const BGSInstancedQuestObjective & arOtherObj) const;
    void RefreshState();
    BGSQuestObjective * QObjective() const;
    unsigned int QInstanceID() const;
    QUEST_OBJECTIVE_STATE QState() const;
    void SetInstanceID(unsigned int auiID);
    TESQuest * QOwner() const;
    unsigned short QIndex() const;
    void GetDisplayText(BSStringT<char, -1, DynamicMemoryManagementPol> & arReturnText) const;
    bool CheckState(QUEST_OBJECTIVE_STATE aeState) const;
    bool QCompleted() const;
    bool QFailed() const;
    bool QDisplayed() const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    bool IsValid() const;
protected:
    BGSQuestObjective * pObjective;  // 0x0
    unsigned int uiInstanceID;  // 0x8
    QUEST_OBJECTIVE_STATE eInstanceState;  // 0xc
};
