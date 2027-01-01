#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/pathfinding/pathing/pathingrequest.h"

class BSPathingLOSGridMap;
class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSTArrayHeapAllocator;
class PathingRequestLOS;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class PathingRequestLOS : public PathingRequest {
public:
    PathingRequestLOS(const PathingRequestLOS & aRequest);
    PathingRequestLOS();
    PathingRequestLOS & operator=(const PathingRequestLOS & aRequest);
    virtual void CopyTo(BSPathingRequest * apDest) const;
    void SetLOSGridMap(const BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> &);
    const BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> &GetLOSGridMap() const { return spLOSGridMap; }
    void AddIgnoreLocation(const NiPoint3 &);
    void SetIgnoreLocations(const BSTArray<NiPoint3, BSTArrayHeapAllocator> &);
    const BSTArray<NiPoint3, BSTArrayHeapAllocator> &GetIgnoreLocations() const { return IgnoreLocations; }
    void SetIgnoreLocationRadius(float);
    float GetIgnoreLocationRadius() const { return fIgnoreLocationRadius; }
    void SetSearchCenter(NiPoint3 aCenter, float afRadius) {
        SearchCenter = aCenter;
        fSearchCenterRadius = afRadius;
    }
    NiPoint3 GetSearchCenter() const { return SearchCenter; }
    float GetSearchCenterRadius() const { return fSearchCenterRadius; }
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
protected:
    BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> spLOSGridMap;  // 0x140
    BSTArray<NiPoint3, BSTArrayHeapAllocator> IgnoreLocations;  // 0x148
    float fIgnoreLocationRadius;  // 0x160
    NiPoint3 SearchCenter;  // 0x164
    float fSearchCenterRadius;  // 0x170
};
