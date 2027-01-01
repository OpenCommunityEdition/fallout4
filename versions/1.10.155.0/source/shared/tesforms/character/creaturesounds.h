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
    CREATURE_SOUND();
    bool operator==(const CREATURE_SOUND &) const;
    bool operator!=(const CREATURE_SOUND &) const;
    BGSSoundDescriptorForm * pSound;  // 0x0
    BGSKeyword * pFilterKeyword;  // 0x8
};

class CreatureSounds {
public:
    CreatureSounds();
    bool LoadCreatureSoundV2(TESFile & arFile, bool & arbSkipChunkAdvance);
    void InitCreatureSounds(TESNPC * apOwner);
    void Copy(CreatureSounds * apCopy);
    const BGSSoundDescriptorForm * PickCreatureSound(const BSFixedString & arTag, const BGSKeyword * apFilterKeyword) const;
    bool QStopLoopWhenUnconscious() const;
    void SetStopLoopWhenUnconscious(bool);
    static const BSFixedString & QAwakeTag();
private:
    BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator> ConsciousLoopsA;  // 0x0
    bool StopLoopWhenUnconscious;  // 0x18
};
