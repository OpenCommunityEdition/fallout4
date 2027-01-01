#include <float.h>
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/objects/tesobjectcont.h"
#include "shared/tesforms/world/bgsloadedreferencecollection.h"
#include "shared/tesforms/world/bgsloadedreferencecollection.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

LoadedReferenceMap::LoadedReferenceMap() {}

BGSLoadedReferenceCollection::~BGSLoadedReferenceCollection() {}

LoadedReferenceMap *BGSLoadedReferenceCollection::GetFormTypeMap(ENUM_FORM_ID aeFormType) {
    LoadedReferenceMap *pmap = 0;
    switch (aeFormType) {
    case AMMO_ID:
        pmap = &AmmoMap;
        break;
    case WEAP_ID:
        pmap = &WeaponsMap;
        break;
    case NPC__ID:
        pmap = &ActorsMap;
        break;
    case CONT_ID:
        pmap = &ContainersMap;
        break;
    case FURN_ID:
    case TERM_ID:
        pmap = &FurnitureMap;
        break;
    case IDLM_ID:
        pmap = &IdleMarkerMap;
        break;
    case MSTT_ID:
        pmap = &MovableStaticsMap;
        break;
    }
    return pmap;
}

bool FindObjectIterator::IsValidObject(TESBoundObject *apObject) const {
    return pObject ? apObject == pObject : apObject->GetFormType() == eFormType;
}

BSContainer::ForEachResult FindObjectIterator::operator()(const BGSInventoryItem &arItem) {
    if (arItem.CanBePickedUp() && IsValidObject(arItem.QObject())) {
        // Only one entry for all stacks without an instance of their own.
        bool bnullInstanceData = false;
        arItem.ForEachStack([&](const BGSInventoryItem::Stack &arStack) -> BSContainer::ForEachResult {
            TBO_InstanceData *pinstance = arStack.QExtra().GetInstanceData();
            if (pinstance || !bnullInstanceData)
                ObjectArray.Add(hCurrentRef, BGSObjectInstance(arItem.QObject(), pinstance), fCurrentDistanceSquared);
            bnullInstanceData = bnullInstanceData || !pinstance;
            return BSContainer::Continue;
        });
    }
    return BSContainer::Continue;
}

static bool CheckCanAccess(TESObjectREFR &arRef, TESObjectREFR *apActivatingRef) {
    bool bret = true;
    if (apActivatingRef) {
        const Actor *pactor = static_cast<const Actor *>(apActivatingRef->IsActor());
        if (pactor && !arRef.QExtra().GetOwnedNoCrime())
            bret = arRef.IsAnOwner(pactor, true, false);
    }
    return bret;
}

void BGSLoadedReferenceCollection::GatherObjects(FindObjectIterator &arIterator, unsigned int auiFindFlags) {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spactivatingRef(arIterator.hActivatingRef);
    BSScrapArray<LoadedReferenceMap *> mapArray(3);

    LoadedReferenceMap *pformTypemap = GetFormTypeMap(arIterator.eFormType);
    mapArray.Add(pformTypemap ? pformTypemap : &ItemsMap);
    if (auiFindFlags & FIND_OBJECT_ALLOW_CONTAINERS)
        mapArray.Add(&ContainersMap);
    if (auiFindFlags & (FIND_OBJECT_ALLOW_CORPSES | FIND_OBJECT_ALLOW_ACTORS))
        mapArray.Add(&ActorsMap);

    for (LoadedReferenceMap *pmap : mapArray) {
        pmap->ForEach([&](unsigned int, BSPointerHandle<TESObjectREFR> ahRef) -> BSContainer::ForEachResult {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(ahRef);
            if (spref && !spref->GetDisabled() && !spref->GetDelete() && !spref->GetQuestObject() && !spref->GetNoAIAcquire()) {
                float fdistanceSquared = arIterator.fSearchRadius > 0.0f ? spref->GetDistanceSqFromPoint(arIterator.SearchCenter) : -FLT_MAX;
                if (fdistanceSquared < arIterator.fSearchRadius * arIterator.fSearchRadius) {
                    // The first map has the objects themselves, the others have what can hold them.
                    if (pmap != mapArray[0]) {
                        arIterator.hCurrentRef = ahRef;
                        arIterator.fCurrentDistanceSquared = fdistanceSquared;
                        if (spref->GetObjectReference()->GetFormType() == CONT_ID) {
                            TESObjectCONT *pcontainer = static_cast<TESObjectCONT *>(spref->GetObjectReference());
                            if (pcontainer->CanActivate(spref, spactivatingRef, false) &&
                                ((auiFindFlags & FIND_OBJECT_ALLOW_STEALING) || CheckCanAccess(*spref, spactivatingRef)))
                                spref->ForEachInventoryItem(arIterator);
                        } else if (spref->IsActor() && (auiFindFlags & (spref->IsDead(false) ? FIND_OBJECT_ALLOW_CORPSES : FIND_OBJECT_ALLOW_ACTORS))) {
                            spref->ForEachInventoryItem(arIterator);
                        }
                    } else if (arIterator.IsValidObject(spref->GetObjectReference()) &&
                               ((auiFindFlags & FIND_OBJECT_ALLOW_STEALING) || CheckCanAccess(*spref, spactivatingRef))) {
                        arIterator.ObjectArray.Add(ahRef, BGSObjectInstance(spref->GetObjectReference(), spref->GetInstanceData()), fdistanceSquared);
                    }
                }
            }
            return BSContainer::Continue;
        });
    }

    if (arIterator.fSearchRadius > 0.0f)
        QuickSort(arIterator.ObjectArray, [](const FindObjectIterator::ObjectData &arObject1, const FindObjectIterator::ObjectData &arObject2) -> int { return arObject1.fDistanceSquared > arObject2.fDistanceSquared ? 1 : (arObject2.fDistanceSquared > arObject1.fDistanceSquared ? -1 : 0); });
}

namespace {

RunEnumRefsFunc::RunEnumRefsFunc(const NiPoint3 &aPoint1, float afRadius1, const NiPoint3 &aPoint2, float afRadius2,
                                 bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData) : Point1(aPoint1),
                                 fRadius1(afRadius1), Point2(aPoint2), fRadius2(afRadius2), pfnFunc(apfnEnumFunc), iData(aiEnumData) {}

RunEnumRefsFunc::~RunEnumRefsFunc() {}

RunEnumRefsSimplifiedFunc::RunEnumRefsSimplifiedFunc(const NiPoint3 &aPoint, float afRadius,
                                                     bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData) : Point(aPoint),
                                                     fRadius(afRadius), pfnFunc(apfnEnumFunc), iData(aiEnumData) {}

RunEnumRefsSimplifiedFunc::~RunEnumRefsSimplifiedFunc() {}

}  // namespace
