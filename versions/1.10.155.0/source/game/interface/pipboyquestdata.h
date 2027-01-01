#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboydatagroup.h"
#include "game/interface/pipboyobject.h"

class BGSInstancedQuestObjective;
class BSFixedString;
class BSTArrayHeapAllocator;
class PipboyArray;
class PipboyObject;
class PipboyQuestData;
class PipboyThrottleManager;
class TESQuest;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTTuple;
template <class T> class BSTEventSource;
namespace PlayerCharacterQuestEvent { struct Event; }
namespace TESQuestEvent { struct Event; }

class PipboyQuestData : public PipboyDataGroup, public BSTEventSink<PlayerCharacterQuestEvent::Event>,
        public BSTEventSink<TESQuestEvent::Event> {
public:
    typedef BSTTuple<TESQuest *, unsigned __int64> QuestKey;
private:
    PipboyQuestData(const PipboyQuestData &);
public:
    PipboyQuestData(PipboyThrottleManager &arThrottleManager, PipboyArray &arQuestArray);

    template <class Functor>
    void ForEachQuest(const Functor &arFunc) const {
        for (unsigned int i = 0; i < rQuestArray.GetSize(); ++i)
            arFunc(rQuestArray.GetElement<PipboyObject>(i));
    }

    virtual void Populate(bool);
    virtual void DoClearData();
    virtual void DoClearSink();

    template <class Functor>
    void ForEachObjective(unsigned int auiQuestFormID, unsigned int auiInstanceID, const Functor &arFunc) const {
        ForEachQuest([&auiQuestFormID, &auiInstanceID, &arFunc](const PipboyObject *apQuest) -> BSContainer::ForEachResult {
            if (auiQuestFormID == *apQuest->GetPrimitiveMember<unsigned int>(FormIDKeySC) &&
                auiInstanceID == *apQuest->GetPrimitiveMember<unsigned int>(InstanceKeySC)) {
                const PipboyArray *pObjectives = apQuest->GetMember<PipboyArray>(ObjectiveArrayKeySC);
                for (int i = pObjectives->GetSize() - 1; i >= 0; --i)
                    arFunc(pObjectives->GetElement<PipboyObject>(i));
                return BSContainer::Stop;
            }
            return BSContainer::Continue;
        });
    }

    static TESQuest *GetQuestFromInfo(const unsigned int auiFormID);
protected:
    virtual BSEventNotifyControl ProcessEvent(const TESQuestEvent::Event &, BSTEventSource<TESQuestEvent::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const PlayerCharacterQuestEvent::Event &, BSTEventSource<PlayerCharacterQuestEvent::Event> *);
private:
    PipboyObject *GenerateMiscQuest();
    PipboyObject *GenerateStandardQuest(const BGSInstancedQuestObjective *apQuestObjective);
    PipboyObject *CreateQuest(const BGSInstancedQuestObjective *apQuestObjective);
    void PopulateObjectivesData(const int aiQuestId, const unsigned int aiInstanceId, PipboyArray *apObjectiveArray);
    PipboyObject *GetQuest(const BSTTuple<TESQuest *, unsigned __int64> &arQuestKey);
    PipboyObject *GetObjective(const BGSInstancedQuestObjective *apQuestObjective, PipboyObject *apQuestStructure);
    static bool GetQuestTargetInfo(const BGSInstancedQuestObjective &apQuestObjective, int &ariFormId);
    void UpdateQuestTarget(const BGSInstancedQuestObjective *apQuestObjective);
    void RemoveQuestObjective(const BGSInstancedQuestObjective *apQuestObjective, PipboyObject *apQuestData);
    void RemoveQuest(const BGSInstancedQuestObjective *apQuestObjective);
    void AddObjectiveToQuest(const BGSInstancedQuestObjective &arQuestObjective, PipboyArray *apObjectiveDataArray);
    void SetObjectiveToPipboyData(const BGSInstancedQuestObjective &arQuestObjective, PipboyObject &arObjectiveStructure,
                                  bool abIsOrObjective);
    void UpdateObjective(const BGSInstancedQuestObjective &arQuestObjective, PipboyObject &arObjectiveStructure);
    static bool IsMiscQuest(const TESQuest *apQuest);
    static bool IsMiscObjective(const BGSInstancedQuestObjective *apObjective);
    static BSTTuple<TESQuest *, unsigned __int64> GetQuestKey(const BGSInstancedQuestObjective *apQuestObjective);
    void operator=(const PipboyQuestData &);
public:
    static const BSFixedString TextKeySC;
    static const BSFixedString SWFFileKeySC;
    static const BSFixedString FormIDKeySC;
    static const BSFixedString InstanceKeySC;
    static const BSFixedString ActiveKeySC;
    static const BSFixedString EnableKeySC;
    static const BSFixedString CompleteKeySC;
    static const BSFixedString TypeKeySC;
    static const BSFixedString ObjectiveArrayKeySC;
    static const BSFixedString TargetIDKeySC;
    static const BSFixedString SortValKeySC;
    static const BSFixedString DescriptionKeySC;
    static const BSFixedString FailedKeySC;
    static const BSFixedString ObjectiveOrKeySC;
private:
    static const BSTTuple<TESQuest *, unsigned __int64> MiscQuestKeySC;
    unsigned int uiSortIndex;
    PipboyArray &rQuestArray;
    BSTHashMap<BSTTuple<TESQuest *, unsigned __int64>, BSTArray<BGSInstancedQuestObjective> *> ObjectivesByQuest;
};
