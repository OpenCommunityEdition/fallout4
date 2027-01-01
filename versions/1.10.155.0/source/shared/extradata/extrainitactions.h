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
    virtual ~InitActionI();
    virtual unsigned int OnInit(TESObjectREFR &) = 0;
    virtual unsigned int OnDetach(TESObjectREFR &) = 0;
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer *, ExtraInitActions &);
    virtual void OnFinishLoadGame(TESObjectREFR &);
    virtual unsigned int GetType() const;
    InitActionI();
    static unsigned int CountEntries(const InitActionI * apHead);
protected:
    static void Append(std::unique_ptr<InitActionI, std::default_delete<InitActionI> > & arHead, std::unique_ptr<InitActionI, std::default_delete<InitActionI> > aAction);
    static void Prepend(std::unique_ptr<InitActionI, std::default_delete<InitActionI> > & arHead, std::unique_ptr<InitActionI, std::default_delete<InitActionI> > aAction);
    static void Remove(std::unique_ptr<InitActionI, std::default_delete<InitActionI> > & arHead, InitActionI * apAction);
    void SetNext(std::unique_ptr<InitActionI, std::default_delete<InitActionI> > aAction);
private:
    std::unique_ptr<InitActionI, std::default_delete<InitActionI> > upNext;  // 0x8
};

class ExtraInitActions : public BSExtraData {
public:
    ExtraInitActions();
    virtual ~ExtraInitActions();
    InitActionI * Find(unsigned int aType) const;
    bool QEmpty() const;
    void Append(std::unique_ptr<InitActionI, std::default_delete<InitActionI> > aAction);
    void Prepend(std::unique_ptr<InitActionI, std::default_delete<InitActionI> > aAction);
    bool Remove(InitActionI * apAction);
    void OnInit(TESObjectREFR & arRef);
    void OnDetach(TESObjectREFR & arRef);
    static void RemoveAction(TESObjectREFR & arReference, InitActionI * apAction);
    static ExtraInitActions * GetOrCreate(TESObjectREFR & arReference);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void FinishLoadGame(TESObjectREFR & arRef);
private:
    std::unique_ptr<InitActionI, std::default_delete<InitActionI> > upHead;  // 0x18
};
