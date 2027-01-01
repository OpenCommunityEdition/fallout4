#pragma once
#include "shared/misc/handlemanager.h"
#include "bscore/bsautolock.h"
#include "bscore/bstscattertable.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsthashmap.h"
#include "bsmain/bspointerhandle.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"

class BGSInventoryItem;
class FindObjectIterator;
class LoadedReferenceMap;
class NiPoint3;
class TESBoundObject;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;

class LoadedReferenceMap {
public:
    LoadedReferenceMap();
    ~LoadedReferenceMap();
    void AddReference(TESObjectREFR *apRef);
    bool RemoveReference(TESObjectREFR *apRef);
    unsigned int GetCount() {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> autolock(Lock);
        return ReferenceMap.QSize();
    }

    template <class Functor>
    void ForEach(Functor &arFunctor) const {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(Lock);
        ReferenceMap.ForEach(arFunctor);
    }
    template <class Functor>
    void ForEach(const Functor &arFunctor) const {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(Lock);
        ReferenceMap.ForEach(arFunctor);
    }
    // Only the references that still exist.
    template <class Functor>
    void ForEachRef(const Functor &arFunctor) const {
        auto aFunctor = [&](unsigned int, BSPointerHandle<TESObjectREFR> ahRef) -> BSContainer::ForEachResult {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(ahRef);
            return spref ? arFunctor(*spref) : BSContainer::Continue;
        };
        ForEach(aFunctor);
    }

private:
    mutable BSReadWriteLock Lock;
    BSTHashMap<unsigned int, BSPointerHandle<TESObjectREFR> > ReferenceMap;
};

enum FIND_OBJECT_FLAGS {
    FIND_OBJECT_ALLOW_CONTAINERS = 1,
    FIND_OBJECT_ALLOW_CORPSES,
    FIND_OBJECT_ALLOW_ACTORS = 4,
    FIND_OBJECT_ALLOW_STEALING = 8,
};

class BGSLoadedReferenceCollection;

class FindObjectIterator {
    friend class BGSLoadedReferenceCollection;
public:
    struct ObjectData {
        ObjectData(BSPointerHandle<TESObjectREFR> ahRef, const BGSObjectInstance &arObject, float afDistanceSquared)
            : hRef(ahRef), Object(arObject), fDistanceSquared(afDistanceSquared) {}
        BSPointerHandle<TESObjectREFR> hRef;
        BGSObjectInstance Object;
        float fDistanceSquared;
    };
    FindObjectIterator(TESBoundObject *aeFormType, TESObjectREFR *apActivatingRef, const NiPoint3 &arSearchCenter, float afSearchRadius);
    FindObjectIterator(ENUM_FORM_ID aeFormType, TESObjectREFR *apActivatingRef, const NiPoint3 &arSearchCenter, float afSearchRadius);
    unsigned int QCount() const { return ObjectArray.QSize(); }
    const FindObjectIterator::ObjectData &QObject(unsigned int auiIndex) { return ObjectArray.GetAt(auiIndex); }
    bool IsValidObject(TESBoundObject *apObject) const;
    BSContainer::ForEachResult operator()(const BGSInventoryItem &arItem);
protected:
    ENUM_FORM_ID eFormType;
    TESBoundObject *pObject;
    BSPointerHandle<TESObjectREFR> hActivatingRef;
    BSPointerHandle<TESObjectREFR> hCurrentRef;
    float fCurrentDistanceSquared;
    BSScrapArray<FindObjectIterator::ObjectData> ObjectArray;
    NiPoint3 SearchCenter;
    float fSearchRadius;
};

class BGSLoadedReferenceCollection {
public:
    BGSLoadedReferenceCollection();
    ~BGSLoadedReferenceCollection();
    static void Create();
    static void Destroy();
    void AddReference(TESObjectREFR *apRef);
    void RemoveReference(TESObjectREFR *apRef);
    LoadedReferenceMap *GetActorsMap() { return &ActorsMap; }
    LoadedReferenceMap *GetContainersMap() { return &ContainersMap; }
    LoadedReferenceMap *GetAttractionMap() { return &AttractionMap; }
    LoadedReferenceMap *GetWeaponsMap() { return &WeaponsMap; }
    LoadedReferenceMap *GetAmmoMap() { return &AmmoMap; }
    LoadedReferenceMap *GetItemsMap() { return &ItemsMap; }
    LoadedReferenceMap *GetTeleportDoorMap() { return &TeleportDoorMap; }
    LoadedReferenceMap *GetFurnitureMap() { return &FurnitureMap; }
    LoadedReferenceMap *GetIdleMarkerMap() { return &IdleMarkerMap; }
    LoadedReferenceMap *GetMovableStaticsMap() { return &MovableStaticsMap; }
    LoadedReferenceMap *GetFormTypeMap(ENUM_FORM_ID aeFormType);
    LoadedReferenceMap *GetHeadtrackTargetsMap() { return &HeadtrackTargetsMap; }
    LoadedReferenceMap *GetPoweredItemsMap() { return &PoweredItemsMap; }
    LoadedReferenceMap *GetDestructibleObjectsMap() { return &DestructibleObjectsMap; }
    void GatherObjects(FindObjectIterator &arIterator, unsigned int auiFindFlags);
    void EnumTeleportDoorsCloseToPoint(const NiPoint3 &aPoint1, float afRadius1, const NiPoint3 &aPoint2, float afRadius2,
                                       bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData) const;
    void EnumIdleMarkersCloseToPoint(const NiPoint3 &aPoint, float afRadius, bool (*apfnEnumFunc)(TESObjectREFR *, __int64),
                                     __int64 aiEnumData) const;
    void EnumFurnitureCloseToPoint(const NiPoint3 &aPoint, float afRadius, bool (*apfnEnumFunc)(TESObjectREFR *, __int64),
                                   __int64 aiEnumData) const;
protected:
    LoadedReferenceMap ItemsMap;
    LoadedReferenceMap WeaponsMap;
    LoadedReferenceMap AmmoMap;
    LoadedReferenceMap ContainersMap;
    LoadedReferenceMap ActorsMap;
    LoadedReferenceMap AttractionMap;
    LoadedReferenceMap TeleportDoorMap;
    LoadedReferenceMap FurnitureMap;
    LoadedReferenceMap IdleMarkerMap;
    LoadedReferenceMap MovableStaticsMap;
    LoadedReferenceMap HeadtrackTargetsMap;
    LoadedReferenceMap PoweredItemsMap;
    LoadedReferenceMap DestructibleObjectsMap;
};
