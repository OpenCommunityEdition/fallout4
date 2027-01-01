#pragma once
#include "bsmain/bspointerhandle.h"
#include "shared/ai/bgsaiworldlocation.h"
#include "shared/ai/bgstypeditem.h"

class BGSAIWorldLocation;
class BGSAIWorldLocationRefRadius;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSWorldLocation;
class IAIWorldLocation;
class NiPoint3;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
template <class T> class NiPointer;
template <class T> struct IBSTCreator;
template <int T, int U> class BSUntypedPointerHandle;

class BGSAIWorldLocationRefRadius : public BGSTypedItem<BGSAIWorldLocationRefRadius, BGSAIWorldLocation> {
    BGSAIWorldLocationRefRadius(const BGSAIWorldLocationRefRadius &);
public:
    BGSAIWorldLocationRefRadius(const NiPointer<TESObjectREFR> & aspRef, float afRadius, float afHeight);
    BGSAIWorldLocationRefRadius(const NiPointer<TESObjectREFR> & aspRef, float afRadius);
    BGSAIWorldLocationRefRadius();
    virtual IAIWorldLocation * Clone() const;
    virtual float GetRefDistanceSqFrom(TESObjectREFR * apThatRef) const;
    virtual bool IsRefAt(TESObjectREFR * apThatRef) const;
    virtual float GetOrientation() const;
    virtual const NiPoint3 & GetLocationCoord() const;
    virtual TESObjectCELL * GetParentCell() const;
    virtual TESWorldSpace * GetWorldSpace() const;
    virtual float GetRadius() const { return fRadius; }
    virtual bool IsMobile() const;
    virtual bool GetPathingShouldOrientAtEnd() const;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAsRef() const;
    virtual float GetPathingOrientAtEndTolerance() const;
    virtual bool GetWorldLocation(BGSWorldLocation & arWorldLocation) const;
    virtual bool IsValid() const;
    virtual bool GetPreferSoftPathing() const;
    virtual bool IsAirborne() const;
    virtual void SetRadius(float afRadius);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
    static BGSAIWorldLocationRefRadius * Allocate(const NiPointer<TESObjectREFR> & aspRef, float afRadius, float afHeight);
    static BGSAIWorldLocationRefRadius * Allocate(const NiPointer<TESObjectREFR> & aspRef, float afRadius);
    static void RegisterFactory(const IBSTCreator<IAIWorldLocation> *aFactory) { LocFactory = aFactory; }
private:
    BGSAIWorldLocationRefRadius & operator=(const BGSAIWorldLocationRefRadius &);
protected:
    static const IBSTCreator<IAIWorldLocation> * LocFactory;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x8
    float fRadius;  // 0xc
    float fHeight;  // 0x10
    float fAngleTolerance;  // 0x14
    bool bPreferSoftPathing;  // 0x18
};
