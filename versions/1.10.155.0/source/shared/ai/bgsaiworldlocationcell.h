#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/bgsaiworldlocation.h"
#include "shared/ai/bgstypeditem.h"

class BGSAIWorldLocation;
class BGSAIWorldLocationInteriorCell;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSWorldLocation;
class IAIWorldLocation;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
template <class T> struct IBSTCreator;

class BGSAIWorldLocationInteriorCell : public BGSTypedItem<BGSAIWorldLocationInteriorCell, BGSAIWorldLocation> {
    BGSAIWorldLocationInteriorCell(const BGSAIWorldLocationInteriorCell &);
public:
    BGSAIWorldLocationInteriorCell();
    virtual IAIWorldLocation * Clone() const;
    virtual float GetRefDistanceSqFrom(TESObjectREFR * apThatRef) const;
    virtual bool IsRefAt(TESObjectREFR * apThatRef) const;
    virtual float GetOrientation() const { return 1.0f; }
    virtual const NiPoint3 &GetLocationCoord() const { return Point; }
    virtual TESObjectCELL *GetParentCell() const { return pCell; }
    virtual TESWorldSpace *GetWorldSpace() const { return 0; }
    virtual float GetRadius() const { return 2.2e+09f; }
    virtual bool IsMobile() const { return false; }
    virtual bool GetPathingShouldOrientAtEnd() const { return false; }
    virtual float GetPathingOrientAtEndTolerance() const { return FLT_MAX; }
    virtual bool GetWorldLocation(BGSWorldLocation & arWorldLocation) const;
    virtual bool IsSpherical() const;
    virtual bool GetPreferSoftPathing() const;
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
    static BGSAIWorldLocationInteriorCell * Allocate(TESObjectCELL * apCell);
    static void RegisterFactory(const IBSTCreator<IAIWorldLocation> *aFactory) { LocFactory = aFactory; }
private:
    BGSAIWorldLocationInteriorCell & operator=(const BGSAIWorldLocationInteriorCell &);
protected:
    static const IBSTCreator<IAIWorldLocation> * LocFactory;
    TESObjectCELL * pCell;  // 0x8
    NiPoint3 Point;  // 0x10
};
