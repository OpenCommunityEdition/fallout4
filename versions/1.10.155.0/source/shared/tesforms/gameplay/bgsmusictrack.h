#pragma once
#include "bsmusic/bsimusictrack.h"
#include "shared/formcomponents/tesformdef.h"

class TESCondition;
class TESFile;
class TESForm;

class BGSMusicTrack : public BSIMusicTrack {
public:
    virtual void InitItem(TESForm * apOwner);
    virtual void Load(TESFile *) = 0;
protected:
    virtual bool TestCanPlay() const;
public:
    BGSMusicTrack();
    virtual ~BGSMusicTrack();
    bool IsConditionChunk(CHUNK_ID aeChunk);
    void LoadConditions(TESFile * apFile);
    void SaveConditions();
protected:
    static const float fMaxPlayTimeC;
private:
    TESCondition * pConditions;  // 0x10
};
