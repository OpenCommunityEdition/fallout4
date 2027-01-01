#pragma once
#include "bscore/bstscattertable.h"
#include "shared/tesforms/world/bgscombinedcellgeometrydb.h"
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
        AnimatedRefObject(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > arHandle) : rHandle(arHandle) {}
        bool operator==(const LOADED_CELL_DATA::AnimatedRefObject &arAnimatedRef) const { return rHandle == arAnimatedRef.rHandle; }
        bool operator!=(const LOADED_CELL_DATA::AnimatedRefObject &) const;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > rHandle;
        int NumSkipFrames;
    };
private:
    LOADED_CELL_DATA(const LOADED_CELL_DATA &);
public:
    LOADED_CELL_DATA();
private:
    LOADED_CELL_DATA &operator=(const LOADED_CELL_DATA &);
public:
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, TESForm *, BSTDefaultScatterTable> EmittanceSourceRefMap;
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, NiNode *, BSTDefaultScatterTable> EmittanceLightRefMap;
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, NiPointer<BSMultiBoundNode>, BSTDefaultScatterTable> MultiboundRefMap;
    BSTHashMap<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTDefaultScatterTable> RefMultiboundMap;
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> PreCombinedA;
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> AttachedTransitionCellA;
    BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator> AnimatedRefA;
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> FlickeringLightA;
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> MovingRefs;
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> DecalRefsA;
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> SkyActorsA;
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> FlightAvoidAreasA;
    BSReadWriteLock kWaterLock;
    BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *, BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> > hCombinedGeometry;
    NiPointer<QueuedFile> spCombinedGeometryTask;
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > ActivatingRefs;
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > WaterRefs;
    NiPointer<BSPortalGraph> spPortalGraph;
    NiPointer<NiNode> spCell3D;
    NiPointer<NiNode> spLightMarkerNode;
    NiPointer<NiNode> spSoundMarkerNode;
    NiPointer<NiNode> spMultiBoundNode;
    NiPointer<NiNode> spCombinedObjects;
    NiPointer<NiNode> spCombinedStaticCollision;
    BGSEncounterZone *pEncounterZone;
    unsigned __int64 uiVisibleDistantFadeInTime;
    int iCriticalQueuedRefCount;
    int iQueuedRefCount;
    int iQueuedDistantRefCount;
    unsigned int RefsAttachedDelay;
    BSTAtomicValue<unsigned int> CombinedObjectsAttached;
    bool bDecalsQueued;
    bool bRefsFullyLoaded;
    bool bCombinedObjectsRegistered;
    bool bGrassIsShown;
};
