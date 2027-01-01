#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"

class Actor;
class AttractionObjectLOSManager;
class BSTArrayHeapAllocator;
class TESObjectREFR;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class NiPointer;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace AttractionObjectLOSUtils { class CacheEntry; }

class AttractionObjectLOSManager : public BSTSingletonSDM<AttractionObjectLOSManager, BSTSingletonSDMOpStaticBuffer> {
public:
    AttractionObjectLOSManager();
    ~AttractionObjectLOSManager();
    void Clear();
    bool CalculateAttractionObjectLOS(Actor * apActor, TESObjectREFR * apTarget, float afFOV);
    void ProcessAttractionObjectLOSQueue();
private:
    BSTHashMap<unsigned __int64, NiPointer<AttractionObjectLOSUtils::CacheEntry>, BSTDefaultScatterTable> CachedAttractionObjectLOSMap;  // 0x8
    BSTArray<NiPointer<AttractionObjectLOSUtils::CacheEntry>, BSTArrayHeapAllocator> QueuedCachedAttractionObjectLOSArray;  // 0x38
    BSSpinLock AttractionObjectLOSQueueLock;  // 0x50
};
