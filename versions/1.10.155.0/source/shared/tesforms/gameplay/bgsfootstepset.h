#pragma once
#include "bscore/bstarray.h"
#include "shared/formcomponents/tesform.h"

class BGSFootstep;
class BSFixedString;
class BSTArrayHeapAllocator;
class TESFile;

class BGSFootstepSet : public TESForm {
public:
    BGSFootstepSet();
    void AddFootstepEntry(unsigned int, BGSFootstep *);
    void RemoveFootstepEntry(unsigned int, BGSFootstep *);
    BGSFootstep * FindFootstep(unsigned int auiMode, const BSFixedString & arTag) const;
    virtual void InitializeData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
private:
    BSTArray<BGSFootstep *, BSTArrayHeapAllocator> EntriesA[5];  // 0x20
};
