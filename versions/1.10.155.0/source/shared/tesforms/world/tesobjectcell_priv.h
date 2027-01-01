#pragma once
#include "bscore/bstscattertable.h"
#include "shared/misc/handletypes.h"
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
class NiNode;
class QueuedFile;
class TESForm;
class TESObjectREFR;
struct LOADED_CELL_DATA;
namespace BGSCombinedCellGeometryDB { class Data; struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }

struct LOADED_CELL_DATA {
    struct AnimatedRefObject {
        AnimatedRefObject(BSPointerHandle<TESObjectREFR> arHandle) : rHandle(arHandle), NumSkipFrames(0) {}
        bool operator==(const LOADED_CELL_DATA::AnimatedRefObject &arAnimatedRef) const { return rHandle == arAnimatedRef.rHandle; }
        bool operator!=(const LOADED_CELL_DATA::AnimatedRefObject &) const;
        BSPointerHandle<TESObjectREFR> rHandle;
        int NumSkipFrames;
    };
private:
    LOADED_CELL_DATA(const LOADED_CELL_DATA &);
public:
    LOADED_CELL_DATA();
private:
    LOADED_CELL_DATA &operator=(const LOADED_CELL_DATA &);
public:
    BSTHashMap<BSPointerHandle<TESObjectREFR>, TESForm *> EmittanceSourceRefMap;
    BSTHashMap<BSPointerHandle<TESObjectREFR>, NiNode *> EmittanceLightRefMap;
    BSTHashMap<BSPointerHandle<TESObjectREFR>, NiPointer<BSMultiBoundNode> > MultiboundRefMap;
    BSTHashMap<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR> > RefMultiboundMap;
    BSTArray<NiPointer<NiNode> > PreCombinedA;
    BSTArray<NiPointer<NiNode> > AttachedTransitionCellA;
    BSTArray<LOADED_CELL_DATA::AnimatedRefObject> AnimatedRefA;
    BSTArray<BSPointerHandle<TESObjectREFR> > FlickeringLightA;
    BSTArray<BSPointerHandle<TESObjectREFR> > MovingRefs;
    BSTArray<BSPointerHandle<TESObjectREFR> > DecalRefsA;
    BSTArray<BSPointerHandle<TESObjectREFR> > SkyActorsA;
    BSTArray<BSPointerHandle<TESObjectREFR> > FlightAvoidAreasA;
    BSReadWriteLock kWaterLock;
    BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>::HandleType hCombinedGeometry;
    NiPointer<QueuedFile> spCombinedGeometryTask;
    BSSimpleList<BSPointerHandle<TESObjectREFR> > ActivatingRefs;
    BSSimpleList<BSPointerHandle<TESObjectREFR> > WaterRefs;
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
