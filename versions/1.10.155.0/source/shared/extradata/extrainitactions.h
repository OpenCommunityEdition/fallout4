#pragma once
#include <memory>
#include "shared/extradata/extradatalist.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class ExtraInitActions;
class InitActionI;
class TESObjectREFR;

class InitActionI {
public:
    virtual ~InitActionI() {}
    virtual unsigned int OnInit(TESObjectREFR &) = 0;
    virtual unsigned int OnDetach(TESObjectREFR &) = 0;
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer *, ExtraInitActions &) {}
    virtual void OnFinishLoadGame(TESObjectREFR &);
    virtual unsigned int GetType() const { return 0; }
    InitActionI() {}
    static unsigned int CountEntries(const InitActionI *apHead) {
        unsigned int uicount = 0;
        for (const InitActionI *paction = apHead; paction; paction = paction->upNext.get())
            ++uicount;
        return uicount;
    }

    // Calls arFunc(action) for this action and those after it, until it returns false.
    template <class Functor>
    void ForEach(const Functor &arFunc) {
        InitActionI *paction = this;
        while (paction) {
            if (!arFunc(*paction))
                break;
            paction = paction->upNext.get();
        }
    }
protected:
    static void Append(std::unique_ptr<InitActionI, std::default_delete<InitActionI> > &arHead,
                       std::unique_ptr<InitActionI, std::default_delete<InitActionI> > aAction);
    static void Prepend(std::unique_ptr<InitActionI, std::default_delete<InitActionI> > &arHead,
                        std::unique_ptr<InitActionI, std::default_delete<InitActionI> > aAction);
    static void Remove(std::unique_ptr<InitActionI, std::default_delete<InitActionI> > &arHead, InitActionI *apAction);
    void SetNext(std::unique_ptr<InitActionI, std::default_delete<InitActionI> > aAction) { upNext = std::move(aAction); }
private:
    std::unique_ptr<InitActionI, std::default_delete<InitActionI> > upNext;
};

class ExtraInitActions : public BSExtraData {
public:
    ExtraInitActions() : BSExtraData(EXTRA_INITACTIONS) {}
    virtual ~ExtraInitActions();
    InitActionI *Find(unsigned int aType) const;
    bool QEmpty() const { return !upHead; }
    void Append(std::unique_ptr<InitActionI, std::default_delete<InitActionI> > aAction);
    void Prepend(std::unique_ptr<InitActionI, std::default_delete<InitActionI> > aAction);
    bool Remove(InitActionI *apAction);
    void OnInit(TESObjectREFR &arRef) {
        if (upHead) {
            upHead->ForEach([&arRef](InitActionI &arAction) -> bool {
                arAction.OnInit(arRef);
                return true;
            });
        }
    }
    void OnDetach(TESObjectREFR &arRef) {
        if (upHead) {
            upHead->ForEach([&arRef](InitActionI &arAction) -> bool {
                arAction.OnDetach(arRef);
                return true;
            });
        }
    }
    static void RemoveAction(TESObjectREFR &arReference, InitActionI *apAction);
    static ExtraInitActions *GetOrCreate(TESObjectREFR &arReference);
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void FinishLoadGame(TESObjectREFR &arRef) {
        if (upHead) {
            upHead->ForEach([&arRef](InitActionI &arAction) -> bool {
                arAction.OnFinishLoadGame(arRef);
                return true;
            });
        }
    }
private:
    std::unique_ptr<InitActionI, std::default_delete<InitActionI> > upHead;
};
