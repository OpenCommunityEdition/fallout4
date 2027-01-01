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
    void * Allocate(unsigned int auiSize);
public:
    static void * Allocate(void * apAllocator, unsigned int auiNumItems, unsigned int aSize);
    static void Free(void *, void *);
protected:
    char * pBuffer;  // 0x0
    unsigned int uiSize;  // 0x8
    unsigned int uiPosition;  // 0xc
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
    unsigned int iCount;  // 0x0
    unsigned int iTotalDataSize;  // 0x4
    unsigned int iTotalCompressedSize;  // 0x8
    unsigned int iTotalOverhead;  // 0xc
    unsigned int iTotalDebugOverhead;  // 0x10
    unsigned int iMinSize;  // 0x14
    unsigned int iMaxSize;  // 0x18
};

namespace BGSSaveLoadGameUtil {

struct BuildStatsFunctor {
private:
    BuildStatsFunctor(const BGSSaveLoadGameUtil::BuildStatsFunctor &);
public:
    BuildStatsFunctor(BGSSaveLoadStatsMap * apMap, BGSSaveFormBuffer * apBuffer);
    ~BuildStatsFunctor();
    BSContainer::ForEachResult operator()(unsigned int aiFormID, const BGSFormChanges & arChanges) const;
private:
    const BGSSaveLoadGameUtil::BuildStatsFunctor & operator=(const BGSSaveLoadGameUtil::BuildStatsFunctor &);
    BGSSaveLoadStatsMap * pMap;  // 0x0
    BGSSaveFormBuffer * pBuffer;  // 0x8
};

struct GatherUnloadedFormsFunctor {
    BSContainer::ForEachResult operator()(unsigned int aiFormID, const BGSFormChanges & arChanges);
    BSTScrapHashMap<unsigned int, BGSFormChanges> UnloadedFormMap;  // 0x0
};

}  // namespace BGSSaveLoadGameUtil

struct BGSChangeFlagStats {
    BGSChangeFlagStats(unsigned int auiFlag);
    bool operator>(const BGSChangeFlagStats & arStats) const;
    unsigned int uiFlag;  // 0x0
    unsigned int uiCount;  // 0x4
    unsigned int uiSize;  // 0x8
};

struct BGSSaveLoadBaseObjectStats {
    BGSSaveLoadBaseObjectStats(TESForm * apBaseObject);
    bool operator>(const BGSSaveLoadBaseObjectStats & arStats) const;
    TESForm * pBaseObject;  // 0x0
    unsigned int uiCount;  // 0x8
    unsigned int uiSize;  // 0xc
    BGSChangeFlags iChangeFlags;  // 0x10
};
