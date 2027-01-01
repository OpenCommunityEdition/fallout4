#pragma once
#include "bscore/bssimplelist.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/sharedenums.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESForm;
struct GROUP_REACTION;
namespace BSStreamer { class ScrapStreamer; }

struct GROUP_REACTION {
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
    TESForm *pForm;
    int iReaction;
    int iFightReaction;
};

class TESReactionForm : public BaseFormComponent {
public:
    TESReactionForm();
    virtual ~TESReactionForm();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    virtual void InitComponent(TESForm *apOwner);
    void FreeReactionList();
    int GetLowestReaction(TESForm **retForm, bool (*apfnFilter)(TESForm *, __int64), __int64 aiFilterData);
    int GetHighestReaction(TESForm **retForm, bool (*apfnFilter)(TESForm *, __int64), __int64 aiFilterData);
    void SetReaction(TESForm *apForm, int aiReaction);
    int GetReaction(TESForm *apForm);
    void ModReaction(TESForm *apForm, int aiReaction);
    FIGHT_REACTION GetFactionCombatRelation(TESForm *apForm);
    void SetFightReaction(TESForm *apForm, int aiFightReaction);
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void InitLoadGame(BGSLoadFormBuffer *);
protected:
    const BSSimpleList<GROUP_REACTION *> *GetReactionList() const;
    BSSimpleList<GROUP_REACTION *> *GetReactionList() { return &m_reactionList; }
    void RemoveReactionItem(GROUP_REACTION *apRemove);
public:
    template <class Functor>
    void ForEachReaction(Functor &arFunc) {
        BSSimpleList<GROUP_REACTION *> *plist = GetReactionList();
        if (!plist->IsEmpty()) {
            while (plist) {
                if (arFunc(plist->GetItem()) != BSContainer::Continue)
                    break;
                plist = plist->GetNext();
            }
        }
    }
public:
    static const unsigned int uiComponentType = 'AERC';
private:
    BSSimpleList<GROUP_REACTION *> m_reactionList;
    unsigned char m_cGroupFormType;
};
