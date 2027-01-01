#pragma once
#include "bsmain/bspointerhandle.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/ai/bgsaiworldlocation.h"
#include "shared/ai/bgstypeditem.h"

class BGSAIWorldLocation;
class BGSAIWorldLocationPrimitive;
class BGSLoadFormBuffer;
class BGSPrimitive;
class BGSSaveFormBuffer;
class BGSWorldLocation;
class IAIWorldLocation;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
template <class T> class NiPointer;
template <class T> struct IBSTCreator;
template <int T, int U> class BSUntypedPointerHandle;

class BGSAIWorldLocationPrimitive : public BGSTypedItem<BGSAIWorldLocationPrimitive, BGSAIWorldLocation> {
    BGSAIWorldLocationPrimitive(const BGSAIWorldLocationPrimitive & aspRef);
public:
    BGSAIWorldLocationPrimitive(const NiPointer<TESObjectREFR> & aspRef);
    BGSAIWorldLocationPrimitive();
    virtual IAIWorldLocation * Clone() const;
    virtual float GetRefDistanceSqFrom(TESObjectREFR * apThatRef) const;
    virtual bool IsRefAt(TESObjectREFR * apThatRef) const;
    virtual float GetOrientation() const;
    virtual const NiPoint3 & GetLocationCoord() const;
    virtual TESObjectCELL * GetParentCell() const;
    virtual TESWorldSpace * GetWorldSpace() const;
    virtual float GetOuterBoundRadius() const;
    virtual float GetRadius() const;
    virtual bool IsMobile() const;
    virtual bool GetPathingShouldOrientAtEnd() const;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAsRef() const;
    virtual float GetPathingOrientAtEndTolerance() const;
    virtual bool GetWorldLocation(BGSWorldLocation & arWorldLocation) const;
    virtual bool IsValid() const;
    virtual bool IsSpherical() const;
    virtual bool GetPreferSoftPathing() const;
    virtual float GetHeight() const;
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
    static BGSAIWorldLocationPrimitive * Allocate(const NiPointer<TESObjectREFR> & aspRef);
    static void RegisterFactory(const IBSTCreator<IAIWorldLocation> *aFactory) { LocFactory = aFactory; }
protected:
    void Setup();
    bool Resolve() const;
private:
    BGSAIWorldLocationPrimitive & operator=(const BGSAIWorldLocationPrimitive &);
protected:
    static const IBSTCreator<IAIWorldLocation> * LocFactory;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x8
    BGSPrimitive * pPrim;  // 0x10
    NiPoint3 Point;  // 0x18
    NiTransform InvTransform;  // 0x30
    bool bResolved;  // 0x70
};
