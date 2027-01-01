#pragma once
#include "bscore/bstarray.h"

class Actor;
class BGSLoadFormBuffer;
class BGSPerk;
class BGSSaveFormBuffer;
class BSTArrayHeapAllocator;
class PerkRankVisitor;
struct PerkRankData;
struct ReferenceCountedPerk;
template <class T, class U> class BSTArray;

struct ReferenceCountedPerk {
    ReferenceCountedPerk(BGSPerk * apPerk) : pPerk(apPerk), uiCount(1) {}
    ReferenceCountedPerk() : pPerk(0), uiCount(0) {}
    BGSPerk * pPerk;  // 0x0
    unsigned int uiCount;  // 0x8
};

class Perks {
public:
    Perks() : pPerkRankA(0), pPermanentPerksA(0), pTemporaryPerksA(0) {}
    ~Perks();
    void AddPerk(Actor & arOwner, BGSPerk * apPerk, unsigned char acRank);
    void RemovePerk(Actor & arOwner, BGSPerk * apPerk);
    void AddTemporaryPerk(Actor & arOwner, BGSPerk * apPerk);
    void RemoveTemporaryPerk(Actor & arOwner, BGSPerk * apPerk);
    void ForEachPerk(PerkRankVisitor & arVisitor);
    void ApplyPerksFromBase(Actor & arOwner);

    bool QEmpty() const {
        return (!pPerkRankA || !pPerkRankA->QSize()) && (!pPermanentPerksA || !pPermanentPerksA->QSize()) &&
               (!pTemporaryPerksA || !pTemporaryPerksA->QSize());
    }

    void DoRemovePerk(Actor & arOwner, BGSPerk * apPerk, bool abTemporary);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    bool AddPerkImpl(Actor & arOwner, BGSPerk * apPerk, unsigned char acRank);
    void RemovePerkImpl(Actor & arOwner, BGSPerk * apPerk);
    BSTArray<PerkRankData *, BSTArrayHeapAllocator> * pPerkRankA;  // 0x0
    BSTArray<BGSPerk *, BSTArrayHeapAllocator> * pPermanentPerksA;  // 0x8
    BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator> * pTemporaryPerksA;  // 0x10
};
