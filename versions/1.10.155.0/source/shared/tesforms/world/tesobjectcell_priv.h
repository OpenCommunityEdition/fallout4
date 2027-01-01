#pragma once
#include "bscore/bscoremath.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bsmain/bspointerhandle.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BGSEncounterZone;
class BSMultiBoundNode;
class BSPortalGraph;
class BSTArrayHeapAllocator;
class NiNode;
class QueuedFile;
class TESForm;
class TESObjectREFR;
struct LOADED_CELL_DATA;
template <class T, class U> struct BSTDefaultScatterTable;
template <int T, int U> class BSUntypedPointerHandle;
namespace BGSCombinedCellGeometryDB { class Data; struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }

struct LOADED_CELL_DATA {
    struct AnimatedRefObject {
        AnimatedRefObject(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > arHandle);
        bool operator==(const LOADED_CELL_DATA::AnimatedRefObject & arAnimatedRef) const;
        bool operator!=(const LOADED_CELL_DATA::AnimatedRefObject &) const;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > rHandle;  // 0x0
        int NumSkipFrames;  // 0x4
    };
private:
    LOADED_CELL_DATA(const LOADED_CELL_DATA &);
public:
    LOADED_CELL_DATA();
private:
    LOADED_CELL_DATA & operator=(const LOADED_CELL_DATA &);
public:
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, TESForm *, BSTDefaultScatterTable> EmittanceSourceRefMap;  // 0x0
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, NiNode *, BSTDefaultScatterTable> EmittanceLightRefMap;  // 0x30
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, NiPointer<BSMultiBoundNode>, BSTDefaultScatterTable> MultiboundRefMap;  // 0x60
    BSTHashMap<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTDefaultScatterTable> RefMultiboundMap;  // 0x90
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> PreCombinedA;  // 0xc0
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> AttachedTransitionCellA;  // 0xd8
    BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator> AnimatedRefA;  // 0xf0
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> FlickeringLightA;  // 0x108
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> MovingRefs;  // 0x120
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> DecalRefsA;  // 0x138
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> SkyActorsA;  // 0x150
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> FlightAvoidAreasA;  // 0x168
    BSReadWriteLock kWaterLock;  // 0x180
    BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *, BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> > hCombinedGeometry;  // 0x188
    NiPointer<QueuedFile> spCombinedGeometryTask;  // 0x190
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > ActivatingRefs;  // 0x198
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > WaterRefs;  // 0x1a8
    NiPointer<BSPortalGraph> spPortalGraph;  // 0x1b8
    NiPointer<NiNode> spCell3D;  // 0x1c0
    NiPointer<NiNode> spLightMarkerNode;  // 0x1c8
    NiPointer<NiNode> spSoundMarkerNode;  // 0x1d0
    NiPointer<NiNode> spMultiBoundNode;  // 0x1d8
    NiPointer<NiNode> spCombinedObjects;  // 0x1e0
    NiPointer<NiNode> spCombinedStaticCollision;  // 0x1e8
    BGSEncounterZone * pEncounterZone;  // 0x1f0
    unsigned __int64 uiVisibleDistantFadeInTime;  // 0x1f8
    int iCriticalQueuedRefCount;  // 0x200
    int iQueuedRefCount;  // 0x204
    int iQueuedDistantRefCount;  // 0x208
    unsigned int RefsAttachedDelay;  // 0x20c
    BSTAtomicValue<unsigned int> CombinedObjectsAttached;  // 0x210
    bool bDecalsQueued;  // 0x214
    bool bRefsFullyLoaded;  // 0x215
    bool bCombinedObjectsRegistered;  // 0x216
    bool bGrassIsShown;  // 0x217
};
