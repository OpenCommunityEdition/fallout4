#pragma once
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
template <class T, class U> struct BSTDefaultScatterTable;
template <int T, int U> class BSUntypedPointerHandle;

class LoadedReferenceMap {
public:
    LoadedReferenceMap();
    ~LoadedReferenceMap();
    void AddReference(TESObjectREFR * apRef);
    bool RemoveReference(TESObjectREFR * apRef);
    unsigned int GetCount();
private:
    BSReadWriteLock Lock;  // 0x0
    BSTHashMap<unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTDefaultScatterTable> ReferenceMap;  // 0x8
};

enum FIND_OBJECT_FLAGS {
    FIND_OBJECT_ALLOW_CONTAINERS = 1,
    FIND_OBJECT_ALLOW_CORPSES,
    FIND_OBJECT_ALLOW_ACTORS = 4,
    FIND_OBJECT_ALLOW_STEALING = 8,
};

class FindObjectIterator {
public:
    struct ObjectData {
        ObjectData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, const BGSObjectInstance & arObject, float afDistanceSquared);
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x0
        BGSObjectInstance Object;  // 0x8
        float fDistanceSquared;  // 0x18
    };
    FindObjectIterator(TESBoundObject * aeFormType, TESObjectREFR * apActivatingRef, const NiPoint3 & arSearchCenter, float afSearchRadius);
    FindObjectIterator(ENUM_FORM_ID aeFormType, TESObjectREFR * apActivatingRef, const NiPoint3 & arSearchCenter, float afSearchRadius);
    unsigned int QCount() const;
    const FindObjectIterator::ObjectData & QObject(unsigned int auiIndex);
    bool IsValidObject(TESBoundObject * apObject) const;
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
protected:
    ENUM_FORM_ID eFormType;  // 0x0
    TESBoundObject * pObject;  // 0x8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActivatingRef;  // 0x10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCurrentRef;  // 0x14
    float fCurrentDistanceSquared;  // 0x18
    BSScrapArray<FindObjectIterator::ObjectData> ObjectArray;  // 0x20
    NiPoint3 SearchCenter;  // 0x40
    float fSearchRadius;  // 0x4c
};

class BGSLoadedReferenceCollection {
public:
    BGSLoadedReferenceCollection();
    ~BGSLoadedReferenceCollection();
    static void Create();
    static void Destroy();
    void AddReference(TESObjectREFR * apRef);
    void RemoveReference(TESObjectREFR * apRef);
    LoadedReferenceMap * GetActorsMap();
    LoadedReferenceMap * GetContainersMap();
    LoadedReferenceMap * GetAttractionMap();
    LoadedReferenceMap * GetWeaponsMap();
    LoadedReferenceMap * GetAmmoMap();
    LoadedReferenceMap * GetItemsMap();
    LoadedReferenceMap * GetTeleportDoorMap();
    LoadedReferenceMap * GetFurnitureMap();
    LoadedReferenceMap * GetIdleMarkerMap();
    LoadedReferenceMap * GetMovableStaticsMap();
    LoadedReferenceMap * GetFormTypeMap(ENUM_FORM_ID aeFormType);
    LoadedReferenceMap * GetHeadtrackTargetsMap();
    LoadedReferenceMap * GetPoweredItemsMap();
    LoadedReferenceMap * GetDestructibleObjectsMap();
    void GatherObjects(FindObjectIterator & arIterator, unsigned int auiFindFlags);
    void EnumTeleportDoorsCloseToPoint(const NiPoint3 & aPoint1, float afRadius1, const NiPoint3 & aPoint2, float afRadius2, bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData) const;
    void EnumIdleMarkersCloseToPoint(const NiPoint3 & aPoint, float afRadius, bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData) const;
    void EnumFurnitureCloseToPoint(const NiPoint3 & aPoint, float afRadius, bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData) const;
protected:
    LoadedReferenceMap ItemsMap;  // 0x0
    LoadedReferenceMap WeaponsMap;  // 0x38
    LoadedReferenceMap AmmoMap;  // 0x70
    LoadedReferenceMap ContainersMap;  // 0xa8
    LoadedReferenceMap ActorsMap;  // 0xe0
    LoadedReferenceMap AttractionMap;  // 0x118
    LoadedReferenceMap TeleportDoorMap;  // 0x150
    LoadedReferenceMap FurnitureMap;  // 0x188
    LoadedReferenceMap IdleMarkerMap;  // 0x1c0
    LoadedReferenceMap MovableStaticsMap;  // 0x1f8
    LoadedReferenceMap HeadtrackTargetsMap;  // 0x230
    LoadedReferenceMap PoweredItemsMap;  // 0x268
    LoadedReferenceMap DestructibleObjectsMap;  // 0x2a0
};
