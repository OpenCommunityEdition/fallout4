#pragma once
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"

class AIWorldLocationContext;
class BGSLoadFormBuffer;
class BGSPackageDataList;
class BGSSaveFormBuffer;
class BGSWorldLocation;
class BSFixedString;
class IAIWorldLocation;
class NiPoint3;
class PackageLocation;
class TESObjectCELL;
class TESObjectREFR;
class TESQuest;
class TESWorldSpace;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;

class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation() {}
    virtual IAIWorldLocation * Clone() const = 0;
    virtual void RecycleChildren() const = 0;
    virtual bool IsInSameSpaceAs(TESObjectREFR *) const = 0;
    virtual float GetRefDistanceSqFrom(TESObjectREFR *) const = 0;
    virtual bool IsRefAt(TESObjectREFR *) const = 0;
    virtual float GetOrientation() const = 0;
    virtual const NiPoint3 & GetLocationCoord() const = 0;
    virtual TESObjectCELL * GetParentCell() const = 0;
    virtual TESWorldSpace * GetWorldSpace() const = 0;
    virtual float GetOuterBoundRadius() const = 0;
    virtual float GetRadius() const = 0;
    virtual bool IsMobile() const = 0;
    virtual bool GetPathingShouldOrientAtEnd() const = 0;
    virtual bool GetPreferSoftPathing() const = 0;
    virtual float GetPathingOrientAtEndTolerance() const = 0;
    virtual bool GetWorldLocation(BGSWorldLocation &) const = 0;
    virtual bool IsSpherical() const = 0;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAsRef() const = 0;
    virtual bool IsValid() const = 0;
    virtual bool IsAirborne() const = 0;
    virtual float GetHeight() const = 0;
    virtual void SetRadius(float) {}
    virtual const BSFixedString & QType() const = 0;
    virtual void SaveGame(BGSSaveFormBuffer *) const = 0;
    virtual void LoadGame(BGSLoadFormBuffer *) = 0;
    virtual void InitLoadGame(BGSLoadFormBuffer *) = 0;
};

inline bool QValidLocation(const IAIWorldLocation *apLocation) { return apLocation && apLocation->IsValid(); }

class AIWorldLocationContext {
    AIWorldLocationContext(const AIWorldLocationContext &);
public:
    AIWorldLocationContext(TESObjectREFR &arUser, const BGSPackageDataList &arPackageData, const TESQuest *apQuest)
        : rUser(arUser), rPackageData(arPackageData), pQuest(apQuest) {}
    TESObjectREFR &QUser() { return rUser; }
    const BGSPackageDataList &QPackageData() const { return rPackageData; }
    const TESQuest *QQuest() const { return pQuest; }
private:
    const AIWorldLocationContext & operator=(const AIWorldLocationContext &);
protected:
    TESObjectREFR & rUser;  // 0x0
    const BGSPackageDataList & rPackageData;  // 0x8
    const TESQuest * pQuest;  // 0x10
};

class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle() {}
    virtual const IAIWorldLocation * AllocateLocation(AIWorldLocationContext &) const = 0;
    virtual const PackageLocation *GetAsPackageLocation() const { return 0; }
    virtual bool IsRefAtLocation(AIWorldLocationContext &, TESObjectREFR *) const = 0;

    static const BSFixedString &QTypeS() {
        static BSFixedString str("Location");
        return str;
    }
};

class BGSAIWorldLocationFactory : public BSTCreateFactoryManager<BSFixedString, IAIWorldLocation, 16> {
public:
    static void DestroySafe(const IAIWorldLocation * apLoc);
};
