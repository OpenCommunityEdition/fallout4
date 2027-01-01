#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/bgsaiworldlocation.h"
#include "shared/ai/bgstypeditem.h"

class BGSAIWorldLocation;
class BGSAIWorldLocationPointRadius;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSWorldLocation;
class IAIWorldLocation;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
template <class T> struct IBSTCreator;

class BGSAIWorldLocationPointRadius : public BGSTypedItem<BGSAIWorldLocationPointRadius, BGSAIWorldLocation> {
    BGSAIWorldLocationPointRadius(const BGSAIWorldLocationPointRadius &);
public:
    BGSAIWorldLocationPointRadius();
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
    virtual float GetPathingOrientAtEndTolerance() const;
    virtual bool GetWorldLocation(BGSWorldLocation & arWorldLocation) const;
    virtual bool GetPreferSoftPathing() const;
    virtual void SetRadius(float afRadius);
    static BGSAIWorldLocationPointRadius * Allocate(const NiPoint3 & arPoint, TESObjectCELL * apParentCell, TESWorldSpace * apWorldSpace, float afRadius);
    static BGSAIWorldLocationPointRadius * Allocate(const NiPoint3 & arPoint, TESObjectCELL * apParentCell, TESWorldSpace * apWorldSpace, float afRadius, float afOrientation);
    static void RegisterFactory(const IBSTCreator<IAIWorldLocation> *aFactory) { LocFactory = aFactory; }
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
private:
    BGSAIWorldLocationPointRadius & operator=(const BGSAIWorldLocationPointRadius &);
protected:
    static const IBSTCreator<IAIWorldLocation> * LocFactory;
    NiPoint3 Point;  // 0x8
    TESObjectCELL * pParentCell;  // 0x18
    TESWorldSpace * pWorldSpace;  // 0x20
    float fRadius;  // 0x28
    float fOrientation;  // 0x2c
    bool bShouldOrient;  // 0x30
    bool bPreferSoftPathing;  // 0x31
};
