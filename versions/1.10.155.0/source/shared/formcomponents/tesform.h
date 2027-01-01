#pragma once
#include "bssystem/bsfixedstring.h"
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsthashmap.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesfilecontainer.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tesobjectdef.h"

class Actor;
class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSPreviewTransform;
class BGSSaveFormBuffer;
class BGSSaveGameBuffer;
class BGSSoundTagComponent;
class BSFixedString;
class BSFixedStringCS;
class BSReadWriteLock;
class BaseFormComponent;
class IFormFactory;
class TBO_InstanceData;
class TESBoundObject;
class TESFile;
class TESForm;
class TESObjectREFR;
struct FORM;
struct FORM_GROUP;
template <class T, int U, int V, int W> class ConcreteObjectFormFactory;
template <class T, int U> class ConcreteFormFactory;
namespace BGSMod { namespace Property { class BridgeI; }}
namespace BGSMod { namespace Template { class Items; }}
namespace TESFormUtils { class IDComparator; struct SortedFormEntry; }

class IFormFactory {
public:
    class IFactoryVisitor {
    public:
        virtual ~IFactoryVisitor();
        virtual BSContainer::ForEachResult VisitFactory(const IFormFactory &) = 0;
    };
    virtual ~IFormFactory();
    virtual TESForm *Create() = 0;
    virtual const char *GetFormName() const = 0;
    virtual ENUM_FORM_ID GetFormID() const = 0;
    virtual const char *GetObjectName() const;
    virtual OBJECT_TYPE GetObjectType() const;
    virtual OBJECT_CATEGORY_TYPE GetObjectCategory() const;
    virtual const BGSMod::Property::BridgeI *GetPropertyBridge() const;
    IFormFactory() {}
    static IFormFactory *GetFormFactory(unsigned char aucType);
    static void RegisterFormFactory(unsigned char aucType, IFormFactory *apFactory);
    static void UnregisterFormFactory(unsigned char aucType);
    static void VisitFormFactories(IFormFactory::IFactoryVisitor &arVisitor);
    static void VisitObjectFactories(IFormFactory::IFactoryVisitor &arVisitor);
    static IFormFactory *FindObjectTypeFactory(OBJECT_TYPE aeType);
};

template <class T, int U>
class ConcreteFormFactory : public IFormFactory {
    ConcreteFormFactory(const ConcreteFormFactory<T, U> &apName);
public:
    ConcreteFormFactory(const char *apName) : pName(apName) { IFormFactory::RegisterFormFactory(U, this); }
    virtual ~ConcreteFormFactory() { IFormFactory::UnregisterFormFactory(U); }
    virtual TESForm *Create() { return new T; }
    virtual const char *GetFormName() const { return pName; }
    virtual ENUM_FORM_ID GetFormID() const { return static_cast<ENUM_FORM_ID>(U); }
private:
    ConcreteFormFactory<T, U> &operator=(const ConcreteFormFactory<T, U> &);
    const char *pName;
};

template <class T, int U, int V, int W>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, U> {
    ConcreteObjectFormFactory(const ConcreteObjectFormFactory<T, U, V, W> &apName);
public:
    ConcreteObjectFormFactory(const char *apName) : ConcreteFormFactory<T, U>(apName) {}
    virtual const char *GetObjectName() const { return ConcreteFormFactory<T, U>::GetFormName(); }
    virtual OBJECT_TYPE GetObjectType() const { return static_cast<OBJECT_TYPE>(V); }
    virtual OBJECT_CATEGORY_TYPE GetObjectCategory() const { return static_cast<OBJECT_CATEGORY_TYPE>(W); }
private:
    ConcreteObjectFormFactory<T, U, V, W> &operator=(const ConcreteObjectFormFactory<T, U, V, W> &);
};

class RegisterComponentAccessFunction {
    RegisterComponentAccessFunction();
public:
    RegisterComponentAccessFunction(unsigned char aeFormType, BaseFormComponent *(*apfnFunc)(TESForm *, unsigned int));
};

class TESForm : public BaseFormComponent {
public:
#ifdef BETAVERSION
    class AutoWarningScope {
        AutoWarningScope(const TESForm::AutoWarningScope &apScopeForm);
    public:
        AutoWarningScope(const TESForm *apScopeForm) {
            pLastScope = TESForm::QWarningScopeForm();
            TESForm::SetWarningScopeForm(apScopeForm);
        }
        ~AutoWarningScope() { TESForm::SetWarningScopeForm(pLastScope); }
    private:
        TESForm::AutoWarningScope &operator=(const TESForm::AutoWarningScope &);
        const TESForm *pLastScope;
    };
#endif
    struct FormSortFunc {
        int operator()(const TESForm *ap1, const TESForm *ap2) const {
            int iretval = 0;
            if (ap1 && ap2) {
                unsigned int uitype1 = formEnumString[ap1->cFormType].iFormString;
                unsigned int uitype2 = formEnumString[ap2->cFormType].iFormString;
                if (uitype1 == uitype2) {
                    iretval = _stricmp(ap1->GetFormEditorID(), ap2->GetFormEditorID());
                    if (iretval == 0 && ap1->iFormID != ap2->iFormID) {
                        if (ap1->iFormID > ap2->iFormID)
                            iretval = 1;
                        else
                            iretval = -1;
                    }
                } else {
                    if (uitype1 > uitype2)
                        iretval = 1;
                    else
                        iretval = -1;
                }
            } else if (ap1) {
                iretval = 1;
            } else if (ap2) {
                iretval = -1;
            }
            return iretval;
        }
    };
    struct InitItemFunctor {
        BSContainer::ForEachResult operator()(TESForm *apForm) {
            apForm->InitItem();
            return BSContainer::Continue;
        }
    };
    class EntryPolicy {
    public:
        EntryPolicy();
        bool QActive() const;
        bool QRemoved() const;
        bool QUnused() const;
        void SetActive(unsigned int, TESForm *);
        void SetRemoved();
        void SetUnused();
        const unsigned int QKey() const;
        TESForm *QValue() const;
        void SetValue(TESForm *);
        static void GetHash(unsigned int, unsigned int, unsigned int &, unsigned int &);
    private:
        static const unsigned __int64 uiUNUSEDVALUE = 1;
        static const unsigned __int64 uiREMOVEDVALUE = 3;
        union {
            TESForm *pForm;
            unsigned __int64 uiForm;
        };
    };
    struct AllFormsByEditorID : public BSTHashMap<BSFixedString, TESForm *> {
        AllFormsByEditorID(unsigned int auiSize) : AllFormsByEditorIDBase(auiSize) {}
        AllFormsByEditorID();
        ~AllFormsByEditorID() { Clear(true); }
        bool GetAt(const char *apStr, TESForm *&apValue) { return AllFormsByEditorIDBase::GetAt(BSFixedString(apStr), apValue); }
        bool SetAt(const char *apStr, TESForm *apValue) { return AllFormsByEditorIDBase::SetAt(BSFixedString(apStr), apValue); }
        bool RemoveAt(const char *apStr, TESForm *&apValue) { return AllFormsByEditorIDBase::RemoveAt(BSFixedString(apStr), apValue); }
    };
    template <class T>
    struct DefaultFormIDResolver {
        T *operator()(unsigned int &auiID) { return dynamic_cast<T *>(GetFormByNumericID(auiID)); }
    };
    typedef BSTHashMap<BSFixedString, TESForm *> AllFormsByEditorIDBase;
    typedef BSTHashMap<unsigned int, TESForm *> AllFormsByID;
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *) { return true; }
    virtual bool LoadPartial(TESFile *) { return true; }
    virtual bool LoadEdit(TESFile *apFile) { return Load(apFile); }
    virtual TESForm *CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm *, TESForm *> *apCopyMap);
    virtual bool AddChange(int aiChangeFlags);
    virtual void RemoveChange(int aiChangeFlags);
    virtual bool FindInFileFast(TESFile *);
    virtual bool CheckSaveGame(BGSSaveFormBuffer *) const;
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
    virtual void FinishLoadGame(BGSLoadFormBuffer *);
    virtual void Revert(BGSLoadFormBuffer *);
    virtual void InitItemImpl() {}
    virtual TESFile *GetRevertFile() const;
    virtual TESFile *GetDescriptionOwnerFile() const { return GetFile(-1); }
    virtual ENUM_FORM_ID GetSavedFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }
    virtual void GetFormDetailedString(char *apDest, unsigned int auiSize) const;
    virtual bool GetKnown() const { return (iFormFlags & 0x40) ? true : false; }
    virtual bool GetRandomAnim() const { return (iFormFlags & 0x10000) ? true : false; }
    virtual bool GetPlayable(const TBO_InstanceData *) const { return (iFormFlags & 0x4) ? false : true; }
    virtual bool IsHeadingMarker() const { return false; }
    virtual bool IsHeadtrackMarker() const { return false; }
    virtual bool GetDangerous() const { return (iFormFlags & 0x20000) ? true : false; }
    virtual bool QHasCurrents() const { return (iFormFlags & 0x80000) ? true : false; }
    virtual bool GetObstacle() const { return (iFormFlags & 0x2000000) ? true : false; }
    virtual bool QIsLODLandObject() const { return false; }
    virtual bool GetOnLocalMap() const { return (iFormFlags & 0x200) ? false : true; }
    virtual bool GetMustUpdate() const { return (iFormFlags & 0x100) ? true : false; }
    virtual void SetOnLocalMap(bool abVal);
    virtual bool GetIgnoredBySandbox() const { return false; }
    virtual void SetDelete(bool abDeleted);
    virtual void SetAltered(bool abAltered);
    virtual void SaveObjectBound() {}
    virtual void LoadObjectBound(TESFile *) {}
    virtual void SavePreviewTransform(CHUNK_ID) {}
    virtual void LoadPreviewTransform(TESFile *) {}
    virtual bool IsBoundObject() const { return false; }
    virtual bool IsObject() const { return false; }
    virtual bool IsMagicItem() const { return false; }
    virtual bool IsWater() const { return false; }
    virtual TESObjectREFR *IsReference() { return 0; }
    virtual const TESObjectREFR *IsReference() const { return 0; }
    virtual unsigned int GetRefCount() const { return 0; }
    virtual const char *GetTextForParsedSubTag(const BSFixedString &aSubTag) const;
    virtual void Copy(TESForm *apCopy);
    virtual bool BelongsInGroup(FORM *, bool, bool);
    virtual void CreateGroupData(FORM *apOutGroupFORM, FORM_GROUP *apParentGroup);
#ifdef BETAVERSION
    virtual unsigned int GetFormEditorIDLength() const { return cFormEditorID.QLength(); }
#else
    // GetFormEditorID can ask for the length itself.
    virtual unsigned int GetFormEditorIDLength() const {
        static bool bcheckingLength = false;
        if (!bcheckingLength) {
            bcheckingLength = true;
            const char *pid = GetFormEditorID();
            bcheckingLength = false;
            if (pid)
                return strlen(pid);
        }
        return 0;
    }
#endif
#ifdef BETAVERSION
    virtual const char *GetFormEditorID() const { return cFormEditorID.QString() ? cFormEditorID.QString() : ""; }
    const BSFixedString &QFormEditorIDFixedString() const { return cFormEditorID; }
#else
    virtual const char *GetFormEditorID() const { return ""; }
    virtual bool SetFormEditorID(const char *apEditorID) { return true; }
#endif
    virtual bool IsParentForm();
    virtual bool IsParentFormTree();
    virtual bool IsFormTypeChild(unsigned char) { return false; }
    virtual bool LoopingActivate(TESObjectREFR *apItemActivated, TESObjectREFR *apActionRef) {
        return Activate(apItemActivated, apActionRef, 0, 1);
    }
    virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int) { return false; }
    virtual void SetFormID(unsigned int aiID, bool abUpdateFile);
    virtual const char *GetObjectTypeName() const { return ""; }
    virtual bool QAvailableInGame() const { return true; }
    virtual BGSMod::Template::Items *GetObjectTemplate() { return 0; }
    virtual BGSPreviewTransform *GetPreviewTransform() { return 0; }
    virtual BGSSoundTagComponent *GetSoundTagComponent() { return 0; }
    virtual unsigned int GetFilledSlots() const;
    virtual unsigned int GetFilledSlotsImpl() const;
    virtual float GetDesirability(TBO_InstanceData *, const TESForm *) const;
private:
    TESForm(const TESForm &);
public:
    TESForm();
    virtual ~TESForm();
    template <class T>
    const T *GetFormComponentT() const { return static_cast<const T *>(GetFormComponent(T::uiComponentType)); }
    template <class T>
    T *GetFormComponentT() { return static_cast<T *>(GetFormComponent(T::uiComponentType)); }
    const char *GetFormTypeName() const;
    static const char *GetFormTypeName(unsigned char acFormID);
    virtual void InitializeDataComponent();
    void InitializeDataAllComponents();
    virtual void ClearDataComponent();
    void ClearDataAllComponents();
    static BaseFormComponent *GetFormComponentFromForm(TESForm *apForm, unsigned int auiFormType, unsigned int auiComponentType);
    static void CompressSaveBuffer();
    void LoadData(TESFile *apFile, void *apData, unsigned short asSize);
    unsigned int GetDataSizeAdded();
    static void MakeUniqueEditorID(char *apBuf, unsigned int auiBufSize, bool abIncludeDuplicate, const char *apBaseID,
                                   unsigned int auiMinCounterDigits);
    void ForceChange(int aiChangeFlags);
    void InitItem();
    static ENUM_FORM_ID GetFormTypeByNumericID(unsigned int aiSearchID);
    static TESForm *GetFormByNumericID(unsigned int aiSearchID);
    static TESForm *GetFormByEditorID(const char *arSearchID);
#ifdef BETAVERSION
    template <class Functor>
    static void ForEachNamedForm(const Functor &aFunc) {
        if (pAllFormsByEditorID) {
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(AllFormsMapLock);
            pAllFormsByEditorID->ForEach([&aFunc](const BSFixedString &arName, const TESForm *apForm) -> BSContainer::ForEachResult { return aFunc(arName, apForm); });
        }
    }
#endif
    static TESForm *GetFormByEditorID(const BSFixedStringCS &arSearchID);
    static TESForm *GetFormByEditorID(const BSFixedString &arSearchID);
    static void ReserveUnloadedFormID(unsigned int aID);
    static void ReleaseUnloadedFormID(unsigned int aID);
    static bool IsUnloadedFormID(unsigned int aID);
    static void SaveGameUnloadedFormData(BGSSaveGameBuffer *apSaveGameBuffer);
    static void LoadGameUnloadedFormData(BGSLoadGameBuffer *apLoadGameBuffer);
    static void RevertUnloadedFormData(BGSLoadGameBuffer *);
    static TESForm *GetFormByString(const char *apStringToParse, char acDelimiter);
    TESFile *GetFile(int aiIndex) const;
    TESFile *GetOwnerMaster() const;
    void SetFile(TESFile *apFile);
    const TESFileContainer &QSourceFiles();
    bool IsInFile(TESFile *apFile) { return SourceFiles.IsInArray(apFile); }
    void ClearFiles() { SourceFiles.RemoveAll(); }
    unsigned int GetFileCount() { return SourceFiles.GetFileCount(); }
    const TESFileContainer &QFileContainer() const;
    static const char *GetFormTypeString(ENUM_FORM_ID aeFormType) {
        return aeFormType < FORM_ID_COUNT ? formEnumString[aeFormType].pFormString : "";
    }
    const char *GetFormTypeString() const { return formEnumString[cFormType].pFormString; }
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }
    char GetFormTypeAsChar() const { return cFormType; }
    void SetFormType(ENUM_FORM_ID aType) { cFormType = aType; }
    static ENUM_FORM_ID GetFormTypeFromFormString(unsigned int aiFormString);
    static ENUM_FORM_ID GetFormTypeFromString(const char *apFormTypeString);
    static void ChunkIDToString(CHUNK_ID aeID, char *apBuffer, unsigned int uiBufSize);
    void RemoveFromDataStructures();
    bool GetMaster() const { return (iFormFlags & 1) ? true : false; }
    bool GetDelete() const { return (iFormFlags & 0x20) ? true : false; }
    bool GetAltered() const { return (iFormFlags & 0x2) ? true : false; }
    bool GetInitialized() const { return (iFormFlags & 0x8) ? true : false; }
    bool GetUnlocked() const { return (iFormFlags & 0x10000) ? true : false; }
    bool GetTreatAsPower() const;
    void SetPlayable(bool);
    bool GetNeedtoChangeProcess() const;
    void SetNeedToChangeProcess(bool abChange);
    bool GetHasSpokenFlag() const { return (iFormFlags & 0x40) ? true : false; }
    void SetHasSpokenFlag(bool abSpoke);
    bool GetHavokDeath() const;
    void SetHavokDeath(bool abDeath);
    bool GetIgnoreInteraction() const;
    bool GetBorderRegion() const { return (iFormFlags & 0x40) ? true : false; }
    bool QUsedAsMovingPlatform() const { return (iFormFlags & 0x800) > 0; }
    bool GetIgnoreFriendlyHits() const { return (iFormFlags & 0x100000) ? true : false; }
    bool GetFireOff() const { return (iFormFlags & 0x80) ? true : false; }
    bool GetTemporary() const { return (iFormFlags & 0x4000) ? true : false; }
    bool GetIgnore() const;
    bool GetNonOccluder() const { return (iFormFlags & 0x10) ? true : false; }
    bool GetHasResults() const;
    bool GetNoAIAcquire() const { return (iFormFlags & 0x2000000) ? true : false; }
    bool GetReflectedByAutoWater() const { return (iFormFlags & 0x10000000) ? true : false; }
    bool GetLockMultiBound() const;
    bool GetGlobalConstant() const { return (iFormFlags & 0x40) ? true : false; }
    bool GetChildCanUse() const { return (iFormFlags & 0x20000000) ? true : false; }
    bool GetInPlaceableWater() { return (iFormFlags & 0x40) ? true : false; }
    bool GetPersistentFlag() const { return (iFormFlags & 0x400) ? true : false; }
    void SetInPlaceableWater(bool abVal);
    bool QShowOnWorldMap() const { return (iFormFlags & 0x10000000) ? true : false; }
    void SetShowOnWorldMap(bool);
    bool QPackInUseOnly() const;
    void SetPackInUseOnly(bool);
    bool GetHiResFirstPerson() const;
    static bool CanBeOnLocalMap(ENUM_FORM_ID aeID);
    bool GetMustBeVisibleDistant() const { return (iFormFlags & 0x8000) ? true : false; }
    void SetMustBeVisibleDistant(bool);
    bool IsLooseMod() const { return cFormType == MISC_ID && ((iFormFlags & 0x80) ? true : false); }
    bool GetEmpty() const { return (iFormFlags & 0x2000) ? true : false; }
    bool GetResetDestruct() const { return (iFormFlags & 0x2000) ? true : false; }
    bool GetDestroyed() const { return (iFormFlags & 0x800000) ? true : false; }
    bool GetDestructible() const { return (iFormFlags & 0x1000000) ? true : false; }
    bool GetVATSTargetOverride() const { return (iFormFlags & 0x4000000) ? true : false; }
    bool GetDisableFade() const { return (iFormFlags & 0x8000000) ? true : false; }
    void SetDisableFade(bool abVal) { SetFormFlags(0x8000000, abVal); }
    bool IsStillLoading() const { return (iFormFlags & 0x200000) ? true : false; }
    void SetStillLoading(bool abVal) { SetFormFlags(0x200000, abVal); }
    bool QFormRetainsID() const { return (iFormFlags >> 22) & 1; }
    void SetFormRetainsID(bool aVal);
    bool IsCreated() const;
    bool QUsesHighDetailLODTexture() const;
    void SetUsesHighDetailLODTexture(bool);
    bool QAddonLOD() const;
    void SetAddonLOD(bool);
    void SetNonOccluder(bool abNonOccluder);
    void SetMaster(bool abMaster);
    bool GetDeleted() const { return (iFormFlags & 0x20) ? true : false; }
    void SetInitialized(bool abInit);
    void SetIgnore(bool abIgnore);
    void SetKnownFlag(bool abKnown);
    void SetUnlockedFlag(bool abUnlocked);
    void SetTreatAsPowerFlag(bool abPower);
    void SetRandomAnim(bool abVal);
    void SetFireOff(bool abVal);
    void SetTemporary();
    void SetBorderRegion(bool abBorder);
    void SetHasCurrents(bool abVal);
    void SetIgnoreFriendlyHits(bool abIgnoreFriendlyHits);
    void SetObstacle(bool abObstacle);
    void SetNoAIAcquire(bool abNoAcquire);
    void SetReflectedByAutoWater(bool abVal);
    void SetLockMultiBound(bool abVal);
    void SetGlobalConstant(bool abValue);
    void SetChildCanUse(bool abChild);
    void SetPersistentFlag(bool abValue);
    bool GetInitiallyDisabled() const { return (iFormFlags &0x800) ? true : false; }
    bool GetDisabled() const { return (iFormFlags & 0x800) ? true : false; }
    void SetDisabled(bool abDisabled);
    bool GetDisabledOrDeleted() const { return GetDisabled() || GetDelete(); }
    void SetEmpty(bool abEmpty);
    void SetResetDestruct(bool abVal);
    void SetDestroyed(bool abVal);
    void SetDestructible(bool abVal);
    void SetVATSTargetOverride(bool abVal);
    const Actor *IsActor() const { return cFormType == ACHR_ID ? reinterpret_cast<const Actor *>(this) : 0; }
    Actor *IsActor() { return cFormType == ACHR_ID ? reinterpret_cast<Actor *>(this) : 0; }
    void SetHasResults(bool abHasResults);
    bool IsDefaultForm() const;
    static bool IsDefaultForm(unsigned int aiID);
    void LoadVMData(TESFile *apFile) const;
    void LoadSoundTagComponent(TESFile *apFile);
    bool IsArmorAddon() const;
    bool IsActorBase() const { return cFormType == 45; }
    void LoadForm(TESFile *apFile);
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    void CopyAllComponents(TESForm *apCopy);
    void InitAllComponents();
    unsigned int GetFormFlags() const { return iFormFlags; }
    void SetFormFlagsExact(unsigned int aiFlags) { iFormFlags = aiFlags; }
    bool CheckFormFlags(unsigned int auiFlags) const { return (iFormFlags & auiFlags) ? true : false; }
    void SetFormFlags(unsigned int auiFlags, bool abBool) {
        if (abBool)
            iFormFlags |= auiFlags;
        else
            iFormFlags &= ~auiFlags;
    }
    bool CheckInGameFormFlags(unsigned short ausFlags) const { return (sInGameFormFlags & ausFlags) ? true : false; }
    void SetInGameFormFlags(unsigned short ausFlags, bool abBool);
    unsigned short GetInGameFormFlags() const;
    unsigned int GetFormID() const { return iFormID; }
    unsigned int GetFormIDWithoutIndex() const;
    bool FormIDMatchesWithoutIndex(unsigned int aiID) const;
    static void AddCompileIndex(unsigned int &aiID, TESFile *apFile);
    static void ReleaseFormDataStructures();

    // Turns the form ID that was loaded into a pointer's place into the pointer.
    template <class T, class Resolver>
    static bool InitItemTT(T *&apData, unsigned int &auiID, TESForm *apOwner) {
        auiID = *reinterpret_cast<unsigned int *>(&apData);
        if (auiID && apOwner) {
            AddCompileIndex(auiID, apOwner->GetFile(-1));
            apData = Resolver()(auiID);
            if (apData)
                return true;
            else
                return false;
        }
        return true;
    }
    template <class T>
    static bool InitItemT(T *&apData, unsigned int &auiID, TESForm *apOwner) {
        return InitItemTT<T, DefaultFormIDResolver<T> >(apData, auiID, apOwner);
    }
    template <class T>
    static void CopyMember(T *apFrom, T *&apTo, TESForm *apOwner) { apTo = apFrom; }
protected:
    template <class T>
    bool InitItemT(T *&apData, unsigned int &auiID) { return InitItemT(apData, auiID, this); }
    template <class T>
    void CopyMember(T *apFrom, T *&apTo) { CopyMember(apFrom, apTo, this); }
private:
    BaseFormComponent *GetFormComponent(unsigned int auiComponentType);
    const BaseFormComponent *GetFormComponent(unsigned int auiComponentType) const;
    TESForm &operator=(const TESForm &);
    static void InitializeFormDataStructures();
public:
    void *GetFormBuffer() { return pFormBuffer; }
    unsigned int GetFormBufferSize() { return iBufferSize; }
    void FreeFormBuffer();
    static bool QOptimizingESM();
    static void SetOptimizingESM(bool);
private:
    static void AddChunkArray32(CHUNK_ID, const void *, unsigned int);
    static void AddChunkArray16(CHUNK_ID, const void *, unsigned int);
public:
    static TESForm::InitItemFunctor InitItemFunc;
    static bool bFormIDsBashed;
    static BSReadWriteLock AllFormsMapLock;
    static BSTHashMap<unsigned int, TESForm *> *pAllForms;
    static BSReadWriteLock AllFormsEditorIDMapLock;
    static TESForm::AllFormsByEditorID *pAllFormsByEditorID;
private:
    static unsigned int iTotalFormCount;
public:
    static const unsigned int uiTypeID = NO_FORM;
private:
    static void *pFormBuffer;
    static unsigned int iBufferSize;
    static bool bOptimizingESM;
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
#ifdef BETAVERSION
    BSFixedString cFormEditorID;
#endif
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
#ifdef BETAVERSION
public:
    static const TESForm *QWarningScopeForm();
    static void SetWarningScopeForm(const TESForm *apForm);
    static bool FixFormEditorID(const char *apEditorID, bool abAllowExtended);
    static bool FixFormEditorID(char *apEditorID, bool abAllowExtended);
#endif
};

template <class T>
T *GetFormAsTypeChecked(TESForm *apForm) {
    return apForm && apForm->GetFormType() == T::uiTypeID ? static_cast<T *>(apForm) : 0;
}

template <class T>
const T *GetFormAsTypeChecked(const TESForm *apForm) {
    return apForm && apForm->GetFormType() == T::uiTypeID ? static_cast<const T *>(apForm) : 0;
}

namespace BGSTypedFormValuePair {

union SharedVal {
    union {
        unsigned int i;
        float f;
    };
};

unsigned int GetFormValue(BSTArray<BSTTuple<TESForm *, SharedVal> > *apPairs, const TESForm *apForm);
void SetFormValue(BSTArray<BSTTuple<TESForm *, SharedVal> > *&arpPairs, const TESForm *apForm, unsigned int auiValue);
void Clear(BSTArray<BSTTuple<TESForm *, SharedVal> > *&arpPairs);
void Load(BSTArray<BSTTuple<TESForm *, SharedVal> > *&arpPairs, TESFile *apFile);
const BSTTuple<TESForm *, SharedVal> *GetPairAtIndex(BSTArray<BSTTuple<TESForm *, SharedVal> > *apPairs, unsigned int auiIndex);

// Calls arFunc(form, value) for the pairs until it returns Stop.
template <class Functor>
void ForEachPair(const Functor &arFunc, const BSTArray<BSTTuple<TESForm *, SharedVal> > *apPairs) {
    if (apPairs) {
        for (const BSTTuple<TESForm *, SharedVal> &pair : *apPairs) {
            if (arFunc(pair.First, pair.Second.i) == BSContainer::Stop)
                break;
        }
    }
}

template <class Functor>
void ForEachPairFloat(const Functor &arFunc, BSTArray<BSTTuple<TESForm *, SharedVal> > *apPairs) {
    if (apPairs) {
        for (BSTTuple<TESForm *, SharedVal> &pair : *apPairs) {
            if (arFunc(pair.First, pair.Second.f) == BSContainer::Stop)
                break;
        }
    }
}

}  // namespace BGSTypedFormValuePair

namespace TESFormUtils {

class IDComparator {
public:
    IDComparator(const TESFormUtils::IDComparator &arCopy) : pData(arCopy.pData) {}
    IDComparator(const char *arCopy) : pData(arCopy) {}
    IDComparator() : pData(0) {}
    bool operator<=(const TESFormUtils::IDComparator &arComp) const { return _stricmp(pData, arComp.pData) <= 0; }
    bool operator>=(const TESFormUtils::IDComparator &) const;
    bool operator==(const TESFormUtils::IDComparator &arComp) const { return _stricmp(pData, arComp.pData) == 0; }
    bool operator!=(const TESFormUtils::IDComparator &) const;
    const char *QData() const { return pData; }
private:
    const char *pData;
};

struct SortedFormEntry {
    SortedFormEntry(const TESFormUtils::SortedFormEntry &arEntry) : Key(arEntry.Key), pValue(arEntry.pValue) {}
    SortedFormEntry(const TESFormUtils::IDComparator &, const TESForm *);
    SortedFormEntry() : pValue(0) {}
    const TESFormUtils::SortedFormEntry &operator=(const TESFormUtils::SortedFormEntry &arEntry) {
        Key = arEntry.Key;
        pValue = arEntry.pValue;
        return *this;
    }
    const TESFormUtils::IDComparator &QKey() const { return Key; }
    const TESForm *QValue() const { return pValue; }
    void Set(const TESFormUtils::IDComparator &arKey, const TESForm *apValue);
    void SetKey(const TESFormUtils::IDComparator &);
    void SetValue(const TESForm *apValue) { pValue = apValue; }
    TESFormUtils::IDComparator Key;
    const TESForm *pValue;
};

}  // namespace TESFormUtils

#ifdef BETAVERSION
namespace TESFormUtils {

class FormListStringBuilder {
public:
    FormListStringBuilder(char *apBuffer, unsigned __int64 auiBufferSize);
    BSContainer::ForEachResult operator()(const TESForm *apForm) const;
    void CloseString();
    bool QFull() const;
private:
    char *pBuffer;
    unsigned __int64 uiBufferSize;
    bool bFull;
};

}  // namespace TESFormUtils
#endif
