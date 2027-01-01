#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstscraphashmap.h"
#include "game/savegame/bgschangeflags.h"

class BGSFormChanges;
class BGSSaveFormBuffer;
class BGSSaveLoadStatsMap;
class TESForm;
struct BGSChangeFlagStats;
struct BGSSaveLoadBaseObjectStats;
namespace BGSSaveLoadGameUtil { struct BuildStatsFunctor; }

namespace BGSSaveLoadUtilities {

class ZLibAllocator {
public:
    ZLibAllocator(unsigned int auiSize);
    ~ZLibAllocator();
protected:
    void *Allocate(unsigned int auiSize);
public:
    static void *Allocate(void *apAllocator, unsigned int auiNumItems, unsigned int aSize);
    static void Free(void *, void *);
protected:
    char *pBuffer;
    unsigned int uiSize;
    unsigned int uiPosition;
};

class ZLibDeflateAllocator : public BGSSaveLoadUtilities::ZLibAllocator {
public:
    ZLibDeflateAllocator();
};

class ZLibInflateAllocator : public BGSSaveLoadUtilities::ZLibAllocator {
public:
    ZLibInflateAllocator();
};

}  // namespace BGSSaveLoadUtilities

class SizeTracker {
public:
    SizeTracker();
    void AddSize(unsigned int aiDataSize, unsigned int aiCompressedSize, unsigned int aiOverhead, unsigned int aiDebugOverhead);
    unsigned int GetTotalSize();
    float GetAverageSize();
    unsigned int GetTotalCompressedSize();
    float GetAverageCompressedSize();
    unsigned int iCount;
    unsigned int iTotalDataSize;
    unsigned int iTotalCompressedSize;
    unsigned int iTotalOverhead;
    unsigned int iTotalDebugOverhead;
    unsigned int iMinSize;
    unsigned int iMaxSize;
};

namespace BGSSaveLoadGameUtil {

struct BuildStatsFunctor {
private:
    BuildStatsFunctor(const BGSSaveLoadGameUtil::BuildStatsFunctor &);
public:
    BuildStatsFunctor(BGSSaveLoadStatsMap *apMap, BGSSaveFormBuffer *apBuffer);
    ~BuildStatsFunctor();
    BSContainer::ForEachResult operator()(unsigned int aiFormID, const BGSFormChanges &arChanges) const;
private:
    const BGSSaveLoadGameUtil::BuildStatsFunctor & operator=(const BGSSaveLoadGameUtil::BuildStatsFunctor &);
    BGSSaveLoadStatsMap *pMap;
    BGSSaveFormBuffer *pBuffer;
};

struct GatherUnloadedFormsFunctor {
    BSContainer::ForEachResult operator()(unsigned int aiFormID, const BGSFormChanges &arChanges);
    BSTScrapHashMap<unsigned int, BGSFormChanges> UnloadedFormMap;
};

}  // namespace BGSSaveLoadGameUtil

struct BGSChangeFlagStats {
    BGSChangeFlagStats(unsigned int auiFlag);
    bool operator>(const BGSChangeFlagStats &arStats) const;
    unsigned int uiFlag;
    unsigned int uiCount;
    unsigned int uiSize;
};

struct BGSSaveLoadBaseObjectStats {
    BGSSaveLoadBaseObjectStats(TESForm *apBaseObject);
    bool operator>(const BGSSaveLoadBaseObjectStats &arStats) const;
    TESForm *pBaseObject;
    unsigned int uiCount;
    unsigned int uiSize;
    BGSChangeFlags iChangeFlags;
};
