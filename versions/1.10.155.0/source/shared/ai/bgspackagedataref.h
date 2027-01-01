#pragma once
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/packagelocation.h"
#include "shared/ai/packagetarget.h"
#include "shared/sharedenums.h"

class AITargetContext;
class AIWorldLocationContext;
class BGSLoadFormBuffer;
class BGSPackageDataValidationContext;
class BGSSaveFormBuffer;
class IAITarget;
class IAIWorldLocation;
class PackageTarget;
class TESBoundObject;
class TESFile;
class TESForm;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <int T, int U> class BSUntypedPointerHandle;

extern const BSFixedString kPackageDataRef2TypeName;

class BGSPackageDataRef : public BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName> {
public:
    struct PACKAGE_DATA_DATA {
        unsigned int iData;  // 0x0
    };
    virtual const IAIWorldLocation * AllocateLocation(AIWorldLocationContext & arContext) const;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetRefOrContainer(AITargetContext & arContext) const;
    virtual TESBoundObject * GetObjectA(AITargetContext & arContext) const;
    virtual unsigned int GetAcquireType() const;
    virtual bool IsValidTarget(AITargetContext & arContext, const TESObjectREFR & apRef) const;
    virtual bool GetHasFurtherTargets() const;
    virtual void AdvanceToNextTarget();
    virtual int GetCount() const;
    virtual bool Validate(BGSPackageDataValidationContext & arContext) const;
    virtual void RemapInterruptData(PACK_INTERRUPT_TARGET, PACK_INTERRUPT_LOCATION, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
    virtual bool IsRefAtLocation(AIWorldLocationContext & arContext, TESObjectREFR * apThatRef) const;
    virtual void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> & arBuf, TESForm * apParentForm) const;
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    virtual void InternalLoad(TESFile * apFile);
};
