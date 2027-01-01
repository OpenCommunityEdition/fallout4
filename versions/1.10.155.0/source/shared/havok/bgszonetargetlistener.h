#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavok/bhkttnode.h"
#include "havok/common/base/math/vector/hkvector4f.h"

class TESObjectREFR;
class TargetEntry;
class ZoneEntry;
class bhkWorld;
class hknpBSWorld;
struct hknpBodyId;
struct hknpCollisionResult;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;

class TargetEntry : public bhkTTNode<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > {
public:
    enum TARGET_FLAGS {
        TGE_HIT = 1,
    };
    virtual void Run(const bhkWorld &, ZoneEntry *, bool &) {}
    virtual void DataSetupFinished(ZoneEntry *, bool) {}
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    TargetEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, hknpBodyId aBodyId);
    const TargetEntry *QNextEntry() const;
    TargetEntry *QNextEntry() { return static_cast<TargetEntry *>(pNext); }
    const TargetEntry *GetTargetEntry(hknpBodyId ahTarget) const;
    TargetEntry *GetTargetEntry(hknpBodyId ahTarget);
    const TargetEntry *GetTargetEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget) const;
    TargetEntry *GetTargetEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget);
    void SetHit(bool abTF) {
        if (abTF)
            uiFlags |= 1;
        else
            uiFlags &= ~0x1;
    }
    bool QHit() const { return uiFlags & 1; }
    void SetPositionAtHit(const hkVector4f &arPos) { PositionAtHit = arPos; }
    void SetVelocityAtHit(const hkVector4f &arVel) { VelocityAtHit = arVel; }
    void SetMaterialAtHit(const unsigned int aeMat);
    const hkVector4f &QPositionAtHit() const { return PositionAtHit; }
    const hkVector4f &QVelocityAtHit() const { return VelocityAtHit; }
    unsigned int QMaterialAtHit() const { return eMaterialAtHit; }
protected:
    hkVector4f PositionAtHit;
    hkVector4f VelocityAtHit;
    unsigned int eMaterialAtHit;
};

class ZoneEntry : public bhkTTNode<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > {
public:
    virtual TargetEntry *AddTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget, hknpBodyId aBodyId, unsigned int aiFlags, bool &arbAdded);
    virtual void Run(const bhkWorld &, bool &) {}
    ZoneEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, hknpBodyId aBodyId);
    virtual ~ZoneEntry();
    void RemoveTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget);
    TargetEntry *AddTrapTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget, hknpBodyId aBodyId, unsigned int aiFlags, bool &arbAdded);
    ZoneEntry *QNextEntry() { return static_cast<ZoneEntry *>(pNext); }
    ZoneEntry *GetZoneEntry(hknpBodyId aZoneBodyId);
    ZoneEntry *GetZoneEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aZoneBodyId);
    TargetEntry *GetTargetEntry(hknpBodyId ahTarget);
    TargetEntry *GetTargetEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget);
    TargetEntry *QTargetEntryList() { return pTargets; }
    void EmptyList();
    unsigned int GetObjectCount() const;
protected:
    void RemoveTargetEntry(TargetEntry *ahTarget);
    TargetEntry *pTargets;
};

class BGSZoneTargetListener {
public:
    virtual ~BGSZoneTargetListener();
    virtual ZoneEntry *CreateZoneEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahZone, hknpBodyId aBodyId);
    virtual TargetEntry *CreateTargetEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahZone, hknpBodyId aBodyId);
    BGSZoneTargetListener();
    ZoneEntry *QZoneEntryList() { return pZones; }
    TargetEntry *GetTargetList(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
    ZoneEntry *GetZoneEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahZone);
    void RemoveZone(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahZone);
    void RemoveTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget);
    void EmptyList();
    unsigned int GetObjectCount(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahZone);
    ZoneEntry *AddZoneTargetPair(const hknpBSWorld &arWorld, const hknpCollisionResult &arPoint, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahZone, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget, unsigned int aiFlags, bool abTrap);
protected:
    void RemoveTargetFromZone(ZoneEntry *aZoneBodyId, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget);
public:
    ZoneEntry *RemoveTargetFromZone(hknpBodyId aZoneBodyId, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget);
protected:
    ZoneEntry *AddZone(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahZone, hknpBodyId aBodyId);
    void RemoveZoneEntry(ZoneEntry *apZone);
    ZoneEntry *pZones;
};
