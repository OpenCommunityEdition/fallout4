#pragma once
#include "bscore/bscoretypes.h"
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
template <class T, class U> struct BSTDefaultScatterTable;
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
    virtual TESForm * Create() = 0;
    virtual const char * GetFormName() const = 0;
    virtual ENUM_FORM_ID GetFormID() const = 0;
    virtual const char * GetObjectName() const;
    virtual OBJECT_TYPE GetObjectType() const;
    virtual OBJECT_CATEGORY_TYPE GetObjectCategory() const;
    virtual const BGSMod::Property::BridgeI * GetPropertyBridge() const;
    IFormFactory();
    static IFormFactory * GetFormFactory(unsigned char aucType);
    static void RegisterFormFactory(unsigned char aucType, IFormFactory * apFactory);
    static void UnregisterFormFactory(unsigned char aucType);
    static void VisitFormFactories(IFormFactory::IFactoryVisitor & arVisitor);
    static void VisitObjectFactories(IFormFactory::IFactoryVisitor & arVisitor);
    static IFormFactory * FindObjectTypeFactory(OBJECT_TYPE aeType);
};

template <class T, int U>
class ConcreteFormFactory : public IFormFactory {
    ConcreteFormFactory(const ConcreteFormFactory<T, U> & apName);
public:
    ConcreteFormFactory(const char * apName);
    virtual ~ConcreteFormFactory();
    virtual TESForm * Create();
    virtual const char * GetFormName() const;
    virtual ENUM_FORM_ID GetFormID() const;
private:
    ConcreteFormFactory<T, U> & operator=(const ConcreteFormFactory<T, U> &);
    const char * pName;
};

template <class T, int U, int V, int W>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, U> {
    ConcreteObjectFormFactory(const ConcreteObjectFormFactory<T, U, V, W> & apName);
public:
    ConcreteObjectFormFactory(const char * apName);
    virtual const char * GetObjectName() const;
    virtual OBJECT_TYPE GetObjectType() const;
    virtual OBJECT_CATEGORY_TYPE GetObjectCategory() const;
private:
    ConcreteObjectFormFactory<T, U, V, W> & operator=(const ConcreteObjectFormFactory<T, U, V, W> &);
};

class RegisterComponentAccessFunction {
    RegisterComponentAccessFunction();
public:
    RegisterComponentAccessFunction(unsigned char aeFormType, BaseFormComponent * (*apfnFunc)(TESForm *, unsigned int));
};

class TESForm : public BaseFormComponent {
public:
    struct FormSortFunc {
        int operator()(const TESForm * ap1, const TESForm * ap2) const;
    };
    struct InitItemFunctor {
        BSContainer::ForEachResult operator()(TESForm * apForm);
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
        TESForm * QValue() const;
        void SetValue(TESForm *);
        static void GetHash(unsigned int, unsigned int, unsigned int &, unsigned int &);
    private:
        static const unsigned __int64 uiUNUSEDVALUE;
        static const unsigned __int64 uiREMOVEDVALUE;
        union {
            TESForm * pForm;  // 0x0
            unsigned __int64 uiForm;  // 0x0
        };
    };
    struct AllFormsByEditorID : public BSTHashMap<BSFixedString, TESForm *, BSTDefaultScatterTable> {
        AllFormsByEditorID(unsigned int auiSize);
        AllFormsByEditorID();
        ~AllFormsByEditorID();
        bool GetAt(const char * apStr, TESForm *& apValue);
        bool SetAt(const char * apStr, TESForm * apValue);
        bool RemoveAt(const char * apStr, TESForm *& apValue);
    };
    template <class T>
    struct DefaultFormIDResolver {
        T * operator()(unsigned int & auiID);
    };
    typedef BSTHashMap<BSFixedString, TESForm *, BSTDefaultScatterTable> AllFormsByEditorIDBase;
    typedef BSTHashMap<unsigned int, TESForm *, BSTDefaultScatterTable> AllFormsByID;
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *);
    virtual bool LoadPartial(TESFile *);
    virtual bool LoadEdit(TESFile * apFile);
    virtual TESForm * CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm *, TESForm *, BSTDefaultScatterTable> * apCopyMap);
    virtual bool AddChange(int aiChangeFlags);
    virtual void RemoveChange(int aiChangeFlags);
    virtual bool FindInFileFast(TESFile *);
    virtual bool CheckSaveGame(BGSSaveFormBuffer *) const;
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
    virtual void FinishLoadGame(BGSLoadFormBuffer *);
    virtual void Revert(BGSLoadFormBuffer *);
    virtual void InitItemImpl();
    virtual TESFile * GetRevertFile() const;
    virtual TESFile * GetDescriptionOwnerFile() const;
    virtual ENUM_FORM_ID GetSavedFormType() const;
    virtual void GetFormDetailedString(char * apDest, unsigned int auiSize) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(const TBO_InstanceData *) const;
    virtual bool IsHeadingMarker() const;
    virtual bool IsHeadtrackMarker() const;
    virtual bool GetDangerous() const;
    virtual bool QHasCurrents() const;
    virtual bool GetObstacle() const;
    virtual bool QIsLODLandObject() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetOnLocalMap(bool abVal);
    virtual bool GetIgnoredBySandbox() const;
    virtual void SetDelete(bool abDeleted);
    virtual void SetAltered(bool abAltered);
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile *);
    virtual void SavePreviewTransform(CHUNK_ID);
    virtual void LoadPreviewTransform(TESFile *);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual TESObjectREFR * IsReference();
    virtual const TESObjectREFR * IsReference() const;
    virtual unsigned int GetRefCount() const;
    virtual const char * GetTextForParsedSubTag(const BSFixedString & aSubTag) const;
    virtual void Copy(TESForm * apCopy);
    virtual bool BelongsInGroup(FORM *, bool, bool);
    virtual void CreateGroupData(FORM * apOutGroupFORM, FORM_GROUP * apParentGroup);
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char * GetFormEditorID() const;
    virtual bool SetFormEditorID(const char * apEditorID);
    virtual bool IsParentForm();
    virtual bool IsParentFormTree();
    virtual bool IsFormTypeChild(unsigned char);
    virtual bool LoopingActivate(TESObjectREFR * apItemActivated, TESObjectREFR * apActionRef);
    virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int);
    virtual void SetFormID(unsigned int aiID, bool abUpdateFile);
    virtual const char * GetObjectTypeName() const;
    virtual bool QAvailableInGame() const;
    virtual BGSMod::Template::Items * GetObjectTemplate();
    virtual BGSPreviewTransform * GetPreviewTransform();
    virtual BGSSoundTagComponent * GetSoundTagComponent();
    virtual unsigned int GetFilledSlots() const;
    virtual unsigned int GetFilledSlotsImpl() const;
    virtual float GetDesirability(TBO_InstanceData *, const TESForm *) const;
private:
    TESForm(const TESForm &);
public:
    TESForm();
    virtual ~TESForm();
    const char * GetFormTypeName() const;
    static const char * GetFormTypeName(unsigned char acFormID);
    virtual void InitializeDataComponent();
    void InitializeDataAllComponents();
    virtual void ClearDataComponent();
    void ClearDataAllComponents();
    static BaseFormComponent * GetFormComponentFromForm(TESForm * apForm, unsigned int auiFormType, unsigned int auiComponentType);
    static void CompressSaveBuffer();
    void LoadData(TESFile * apFile, void * apData, unsigned short asSize);
    unsigned int GetDataSizeAdded();
    static void MakeUniqueEditorID(char * apBuf, unsigned int auiBufSize, bool abIncludeDuplicate, const char * apBaseID, unsigned int auiMinCounterDigits);
    void ForceChange(int aiChangeFlags);
    void InitItem();
    static ENUM_FORM_ID GetFormTypeByNumericID(unsigned int aiSearchID);
    static TESForm * GetFormByNumericID(unsigned int aiSearchID);
    static TESForm * GetFormByEditorID(const char * arSearchID);
    static TESForm * GetFormByEditorID(const BSFixedStringCS & arSearchID);
    static TESForm * GetFormByEditorID(const BSFixedString & arSearchID);
    static void ReserveUnloadedFormID(unsigned int aID);
    static void ReleaseUnloadedFormID(unsigned int aID);
    static bool IsUnloadedFormID(unsigned int aID);
    static void SaveGameUnloadedFormData(BGSSaveGameBuffer * apSaveGameBuffer);
    static void LoadGameUnloadedFormData(BGSLoadGameBuffer * apLoadGameBuffer);
    static void RevertUnloadedFormData(BGSLoadGameBuffer *);
    static TESForm * GetFormByString(const char * apStringToParse, char acDelimiter);
    TESFile * GetFile(int aiIndex) const;
    TESFile * GetOwnerMaster() const;
    void SetFile(TESFile * apFile);
    const TESFileContainer & QSourceFiles();
    bool IsInFile(TESFile * apFile);
    void ClearFiles();
    unsigned int GetFileCount();
    const TESFileContainer & QFileContainer() const;
    static const char * GetFormTypeString(ENUM_FORM_ID aeFormType);
    const char * GetFormTypeString() const;
    ENUM_FORM_ID GetFormType() const;
    char GetFormTypeAsChar() const;
    void SetFormType(ENUM_FORM_ID aType);
    static ENUM_FORM_ID GetFormTypeFromFormString(unsigned int aiFormString);
    static ENUM_FORM_ID GetFormTypeFromString(const char * apFormTypeString);
    static void ChunkIDToString(CHUNK_ID aeID, char * apBuffer, unsigned int uiBufSize);
    void RemoveFromDataStructures();
    bool GetMaster() const;
    bool GetDelete() const;
    bool GetAltered() const;
    bool GetInitialized() const;
    bool GetUnlocked() const;
    bool GetTreatAsPower() const;
    void SetPlayable(bool);
    bool GetNeedtoChangeProcess() const;
    void SetNeedToChangeProcess(bool abChange);
    bool GetHasSpokenFlag() const;
    void SetHasSpokenFlag(bool abSpoke);
    bool GetHavokDeath() const;
    void SetHavokDeath(bool abDeath);
    bool GetIgnoreInteraction() const;
    bool GetBorderRegion() const;
    bool QUsedAsMovingPlatform() const;
    bool GetIgnoreFriendlyHits() const;
    bool GetFireOff() const;
    bool GetTemporary() const;
    bool GetIgnore() const;
    bool GetNonOccluder() const;
    bool GetHasResults() const;
    bool GetNoAIAcquire() const;
    bool GetReflectedByAutoWater() const;
    bool GetLockMultiBound() const;
    bool GetGlobalConstant() const;
    bool GetChildCanUse() const;
    bool GetInPlaceableWater();
    bool GetPersistentFlag() const;
    void SetInPlaceableWater(bool abVal);
    bool QShowOnWorldMap() const;
    void SetShowOnWorldMap(bool);
    bool QPackInUseOnly() const;
    void SetPackInUseOnly(bool);
    bool GetHiResFirstPerson() const;
    static bool CanBeOnLocalMap(ENUM_FORM_ID aeID);
    bool GetMustBeVisibleDistant() const;
    void SetMustBeVisibleDistant(bool);
    bool IsLooseMod() const;
    bool GetEmpty() const;
    bool GetResetDestruct() const;
    bool GetDestroyed() const;
    bool GetDestructible() const;
    bool GetVATSTargetOverride() const;
    bool GetDisableFade() const;
    void SetDisableFade(bool abVal);
    bool IsStillLoading() const;
    void SetStillLoading(bool abVal);
    bool QFormRetainsID() const;
    void SetFormRetainsID(bool aVal);
    bool IsCreated() const;
    bool QUsesHighDetailLODTexture() const;
    void SetUsesHighDetailLODTexture(bool);
    bool QAddonLOD() const;
    void SetAddonLOD(bool);
    void SetNonOccluder(bool abNonOccluder);
    void SetMaster(bool abMaster);
    bool GetDeleted() const;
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
    bool GetInitiallyDisabled() const;
    bool GetDisabled() const;
    void SetDisabled(bool abDisabled);
    bool GetDisabledOrDeleted() const;
    void SetEmpty(bool abEmpty);
    void SetResetDestruct(bool abVal);
    void SetDestroyed(bool abVal);
    void SetDestructible(bool abVal);
    void SetVATSTargetOverride(bool abVal);
    const Actor * IsActor() const;
    Actor * IsActor();
    void SetHasResults(bool abHasResults);
    bool IsDefaultForm() const;
    static bool IsDefaultForm(unsigned int aiID);
    void LoadVMData(TESFile * apFile) const;
    void LoadSoundTagComponent(TESFile * apFile);
    bool IsArmorAddon() const;
    bool IsActorBase() const;
    void LoadForm(TESFile * apFile);
    virtual void CopyComponent(BaseFormComponent * apCopyFC);
    void CopyAllComponents(TESForm * apCopy);
    void InitAllComponents();
    unsigned int GetFormFlags() const;
    void SetFormFlagsExact(unsigned int aiFlags);
    bool CheckFormFlags(unsigned int auiFlags) const;
    void SetFormFlags(unsigned int auiFlags, bool abBool);
    bool CheckInGameFormFlags(unsigned short ausFlags) const;
    void SetInGameFormFlags(unsigned short ausFlags, bool abBool);
    unsigned short GetInGameFormFlags() const;
    unsigned int GetFormID() const;
    unsigned int GetFormIDWithoutIndex() const;
    bool FormIDMatchesWithoutIndex(unsigned int aiID) const;
    static void AddCompileIndex(unsigned int & aiID, TESFile * apFile);
    static void ReleaseFormDataStructures();
private:
    BaseFormComponent * GetFormComponent(unsigned int auiComponentType);
    const BaseFormComponent * GetFormComponent(unsigned int auiComponentType) const;
    TESForm & operator=(const TESForm &);
    static void InitializeFormDataStructures();
public:
    void * GetFormBuffer();
    unsigned int GetFormBufferSize();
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
    static BSTHashMap<unsigned int, TESForm *, BSTDefaultScatterTable> * pAllForms;
    static BSReadWriteLock AllFormsEditorIDMapLock;
    static TESForm::AllFormsByEditorID * pAllFormsByEditorID;
private:
    static unsigned int iTotalFormCount;
public:
    static const unsigned int uiTypeID;
private:
    static void * pFormBuffer;
    static unsigned int iBufferSize;
    static bool bOptimizingESM;
    TESFileContainer SourceFiles;  // 0x8
    unsigned int iFormFlags;  // 0x10
    unsigned int iFormID;  // 0x14
    unsigned short sInGameFormFlags;  // 0x18
    unsigned char cFormType;  // 0x1a
};

namespace BGSTypedFormValuePair {

union SharedVal {
    union {
        unsigned int i;  // 0x0
        float f;  // 0x0
    };
};

}  // namespace BGSTypedFormValuePair

namespace TESFormUtils {

class IDComparator {
public:
    IDComparator(const TESFormUtils::IDComparator & arCopy);
    IDComparator(const char * arCopy);
    IDComparator();
    bool operator<=(const TESFormUtils::IDComparator & arComp) const;
    bool operator>=(const TESFormUtils::IDComparator &) const;
    bool operator==(const TESFormUtils::IDComparator & arComp) const;
    bool operator!=(const TESFormUtils::IDComparator &) const;
    const char * QData() const;
private:
    const char * pData;  // 0x0
};

struct SortedFormEntry {
    SortedFormEntry(const TESFormUtils::SortedFormEntry & arEntry);
    SortedFormEntry(const TESFormUtils::IDComparator &, const TESForm *);
    SortedFormEntry();
    const TESFormUtils::SortedFormEntry & operator=(const TESFormUtils::SortedFormEntry & arEntry);
    const TESFormUtils::IDComparator & QKey() const;
    const TESForm * QValue() const;
    void Set(const TESFormUtils::IDComparator & arKey, const TESForm * apValue);
    void SetKey(const TESFormUtils::IDComparator &);
    void SetValue(const TESForm * apValue);
    TESFormUtils::IDComparator Key;  // 0x0
    const TESForm * pValue;  // 0x8
};

}  // namespace TESFormUtils
