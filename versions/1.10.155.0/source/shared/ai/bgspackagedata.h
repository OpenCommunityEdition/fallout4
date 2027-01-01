#pragma once
#include "bsmain/bspointerhandle.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/packagelocation.h"
#include "shared/ai/packagetarget.h"
#include "shared/sharedenums.h"
#ifdef BETAVERSION
class IDebugText;
#endif

class AITargetContext;
class AIWorldLocationContext;
class BGSLoadFormBuffer;
class BGSPackageDataValidationContext;
class BGSSaveFormBuffer;
class BSFixedString;
class IAITarget;
class IAIWorldLocation;
class IPackageData;
class IPackageDataAIWorldLocationHandle;
class PackageLocation;
class PackageTarget;
class TESBoundObject;
class TESFile;
class TESForm;
class TESObjectREFR;
class TESQuest;
template <class T, class U> class BSPointerHandle;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <int T, int U> class BSUntypedPointerHandle;

extern const BSFixedString kPackageDataBoolTypeName;
extern const BSFixedString kPackageDataFloatTypeName;
extern const BSFixedString kPackageDataIntTypeName;
extern const BSFixedString kPackageDataLocationTypeName;
extern const BSFixedString kPackageDataRefTypeName;
extern const BSFixedString kPackageDataTargetSelectorTypeName;
extern const float fPackageDataFloatDefault;
extern const int iPackageDataIntDefault;

class BGSPackageDataValidationContext {
    BGSPackageDataValidationContext(const BGSPackageDataValidationContext &);
public:
    BGSPackageDataValidationContext(TESObjectREFR & arUser, const TESQuest * apQuest);
    TESObjectREFR &QUser() { return rUser; }
    const TESQuest *QQuest() const { return pQuest; }
private:
    const BGSPackageDataValidationContext & operator=(const BGSPackageDataValidationContext &);
    TESObjectREFR & rUser;  // 0x0
    const TESQuest * pQuest;  // 0x8
};

class BGSPackageDataBool : public BGSNamedPackageData<IPackageData> {
public:
    struct PACKAGE_DATA_BOOL_DATA {
        bool Data;  // 0x0
    };
    virtual void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> &, TESForm *) const;
    virtual void Copy(const IPackageData * apSource);
    virtual bool Compare(const IPackageData * apCompare) const;
    virtual void Load(TESFile * apFile);
    virtual bool Validate(BGSPackageDataValidationContext &) const;
    virtual const BSFixedString & QType() const;
    static const BSFixedString &QTypeS() { return kPackageDataBoolTypeName; }
    void SetData(bool abData) { SetUserFlag(abData); }
    bool QData() const { return QUserFlag(); }
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
};

class BGSPackageDataFloat : public BGSPackageDataSaveableTemplate<IPackageData, float, kPackageDataFloatTypeName, &fPackageDataFloatDefault> {
    virtual void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> &, TESForm *) const;
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
};

class BGSPackageDataInt : public BGSPackageDataSaveableTemplate<IPackageData, int, kPackageDataIntTypeName, &iPackageDataIntDefault> {
    virtual void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> &, TESForm *) const;
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
};

class BGSPackageDataRefOLD : public BGSPackageDataBasicTemplate<IAITarget, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, kPackageDataRefTypeName, 0> {
public:
    struct PACKAGE_DATA_DATA {
        unsigned int iData;  // 0x0
    };
    virtual void InitItem(TESForm * apForm);
    virtual const IAIWorldLocation * AllocateLocation(AIWorldLocationContext &) const;
    virtual bool IsRefAtLocation(AIWorldLocationContext &, TESObjectREFR *) const { return false; }
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetRefOrContainer(AITargetContext &) const;
    virtual TESBoundObject * GetObjectA(AITargetContext &) const;
    virtual unsigned int GetAcquireType() const;
    virtual bool IsValidTarget(AITargetContext &, const TESObjectREFR &) const;
    virtual bool GetHasFurtherTargets() const;
    virtual void AdvanceToNextTarget();
    virtual int GetCount() const;
    virtual void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> &, TESForm *) const;
private:
    virtual void InternalLoad(TESFile * apFile);
};

class BGSPackageDataLocation : public BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, kPackageDataLocationTypeName> {
public:
    virtual void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> & arBuf, TESForm * apParentForm) const;
    virtual const IAIWorldLocation * AllocateLocation(AIWorldLocationContext & arContext) const;
    virtual const PackageLocation * GetAsPackageLocation() const;
    virtual bool IsRefAtLocation(AIWorldLocationContext & arUser, TESObjectREFR * apThatRef) const;
    virtual void RemapInterruptData(PACK_INTERRUPT_TARGET, PACK_INTERRUPT_LOCATION, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
    virtual bool QIsCurrLoc() const;
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
private:
    virtual void InternalLoad(TESFile * apFile);
};

class BGSPackageDataLocationWrapper : public IPackageDataAIWorldLocationHandle {
public:
    BGSPackageDataLocationWrapper(const IAIWorldLocation * apLocation);
    BGSPackageDataLocationWrapper();
    virtual ~BGSPackageDataLocationWrapper();
    virtual void InitItem(TESForm *);
    virtual void Load(TESFile *);
    virtual void Copy(const IPackageData * apSource);
    virtual bool Compare(const IPackageData *) const;
    virtual bool Validate(BGSPackageDataValidationContext &) const;
    virtual void RemapInterruptData(PACK_INTERRUPT_TARGET, PACK_INTERRUPT_LOCATION, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
#ifdef BETAVERSION
    virtual void RenderDebugInfo(IDebugText *, Actor *, TESForm *, const char *) const;
#endif
    virtual void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> &, TESForm *) const;
    virtual const BSFixedString & QType() const;
    virtual const IAIWorldLocation * AllocateLocation(AIWorldLocationContext &) const;
    virtual const PackageLocation * GetAsPackageLocation() const;
    virtual bool IsRefAtLocation(AIWorldLocationContext &, TESObjectREFR *) const;
    static const BSFixedString & QTypeS();
private:
    const IAIWorldLocation * pLocation;  // 0x10
};

class BGSPackageDataTargetSelector : public BGSPackageDataPointerTemplate<IPackageData, PackageTarget, kPackageDataTargetSelectorTypeName> {
public:
    virtual void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> & arBuf, TESForm * apParentForm) const;
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    virtual void LoadGame(BGSLoadFormBuffer *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
private:
    virtual void InternalLoad(TESFile * apFile);
};
