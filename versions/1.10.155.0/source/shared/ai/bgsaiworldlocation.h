#pragma once
#include "shared/ai/iaiworldlocation.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;

class BGSAIWorldLocation : public IAIWorldLocation {
public:
    virtual ~BGSAIWorldLocation();
    virtual void RecycleChildren() const;
    virtual bool IsInSameSpaceAs(TESObjectREFR * apThatRef) const;
    virtual bool IsSpherical() const;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAsRef() const;
    virtual bool IsValid() const;
    virtual float GetOuterBoundRadius() const;
    virtual bool IsAirborne() const;
    virtual float GetHeight() const;
    static void SaveLocation(const IAIWorldLocation * apLocation, BGSSaveFormBuffer * apSaveGameBuffer);
    static IAIWorldLocation * LoadLocation(BGSLoadFormBuffer * apLoadGameBuffer);
};
