#pragma once
#include "bscore/bstarray.h"

class BGSKeyword;
class BGSSoundDescriptorForm;
class BSFixedString;
class BSTArrayHeapAllocator;
class CreatureSounds;
class TESFile;
class TESNPC;
struct CREATURE_SOUND;

struct CREATURE_SOUND {
    CREATURE_SOUND(BGSSoundDescriptorForm *, BGSKeyword *);
    CREATURE_SOUND() : pSound(0), pFilterKeyword(0) {}
    bool operator==(const CREATURE_SOUND &) const;
    bool operator!=(const CREATURE_SOUND &) const;
    BGSSoundDescriptorForm *pSound;
    BGSKeyword *pFilterKeyword;
};

class CreatureSounds {
public:
    CreatureSounds() : StopLoopWhenUnconscious(false) {}
    bool LoadCreatureSoundV2(TESFile &arFile, bool &arbSkipChunkAdvance);
    void InitCreatureSounds(TESNPC *apOwner);
    void Copy(CreatureSounds *apCopy);
    const BGSSoundDescriptorForm *PickCreatureSound(const BSFixedString &arTag, const BGSKeyword *apFilterKeyword) const;
    bool QStopLoopWhenUnconscious() const { return StopLoopWhenUnconscious; }
    void SetStopLoopWhenUnconscious(bool);
    static const BSFixedString &QAwakeTag();
private:
    BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator> ConsciousLoopsA;
    bool StopLoopWhenUnconscious;
};
