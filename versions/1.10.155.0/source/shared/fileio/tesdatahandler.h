#pragma once
#include <functional>
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitlist.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesformdef.h"

class BGSAddonNode;
class BGSObjectInstanceExtra;
class BGSPrimitive;
class BSFixedString;
class BSFixedStringCS;
class BSTArrayHeapAllocator;
class ExtraDataList;
class NiAVObject;
class NiPoint3;
class TESBoundObject;
class TESDataHandler;
class TESDataHandlerPostBuildFileListSource;
class TESFile;
class TESForm;
class TESObjectCELL;
class TESObjectList;
class TESObjectREFR;
class TESRegionDataManager;
class TESRegionList;
class TESWorldSpace;
struct BGSHotloadCompletedEvent;
struct FORM;
struct INSTANCE_FILTER;
struct NEW_REFR_DATA;
struct TESDataHandlerPostBuildFileListEvent;
template <class T, class U> class BSPointerHandle;
template <class T> class BSScrapArray;
template <class T> class NiPointer;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSResource { namespace Archive2 { class RegisteredEvent; }}
namespace BSStaticTriShapeDB { struct PSGRegisteredEvent; }

enum DAT_ERROR {
    DAT_ERROR_GENERIC,
    DAT_ERROR_NO_FILE,
    DAT_ERROR_LINK,
    DAT_ERROR_UNKNOWN_FORM,
    DAT_ERROR_FILE_FAILURE,
};

enum COUNT_TYPE {
    COUNT_ALL,
    COUNT_MASTERS,
    COUNT_PLUGINS,
    COUNT_ACTIVE,
};

enum MASTER_FILE_CACHE_SIZE {
    MASTER_FILE_CACHE_NORMAL = -1,
    MASTER_FILE_CACHE_LOADING = -2,
    MASTER_FILE_CACHE_LARGEST = -3,
};

struct BGSHotloadCompletedEvent {
};

struct NEW_REFR_DATA {
    virtual void HandlePre3D(TESObjectREFR &);
    NEW_REFR_DATA(TESBoundObject * apObject, const NiPoint3 & aLocation, const NiPoint3 & aDirection, TESObjectCELL * apInterior, TESWorldSpace * apWorld, TESObjectREFR * apReference, BGSPrimitive * apAddPrimitive, void * apAdditionalData, bool abForcePersist, bool abClearStillLoadingFlag, ExtraDataList * apExtra, INSTANCE_FILTER * apInstanceFilter, bool abInitiallyDisabled);
    NEW_REFR_DATA();
    const NEW_REFR_DATA & operator=(const NEW_REFR_DATA &);
    NiPoint3 kLocation;  // 0x8
    NiPoint3 kDirection;  // 0x14
    TESBoundObject * pObject;  // 0x20
    TESObjectCELL * pInterior;  // 0x28
    TESWorldSpace * pWorld;  // 0x30
    TESObjectREFR * pReference;  // 0x38
    BGSPrimitive * pAddPrimitive;  // 0x40
    void * pAdditionalData;  // 0x48
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;  // 0x50
    INSTANCE_FILTER * pInstanceFilter;  // 0x58
    BGSObjectInstanceExtra * pModExtra;  // 0x60
    unsigned short uiMaxLevel;  // 0x68
    bool bForcePersist;  // 0x6a
    bool bClearStillLoadingFlag;  // 0x6b
    bool bInitializeScripts;  // 0x6c
    bool bInitiallyDisabled;  // 0x6d
};

class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>, public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    struct ArchiveRegistrationListener : public BSTEventSink<BSResource::Archive2::RegisteredEvent> {
        virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::RegisteredEvent &, BSTEventSource<BSResource::Archive2::RegisteredEvent> *);
    };
    struct PSGRegistrationListener : public BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent> {
        virtual BSEventNotifyControl ProcessEvent(const BSStaticTriShapeDB::PSGRegisteredEvent &, BSTEventSource<BSStaticTriShapeDB::PSGRegisteredEvent> *);
    };
    TESDataHandler();
    ~TESDataHandler();
    static bool LoadForm(TESForm * apForm, TESFile * apFile);
    const char * GetFormName(unsigned char aeType) const;
    void CleanUpBadForms();
    void CheckModels(bool abUpdateBounds);
    void OutputModelSizeList();
    static bool CheckForSegmentDataRecurse(NiAVObject * apObject, const char * apModel);
    void CheckIcons();
    bool AddFormToDataHandler(TESForm * pNew);
    void ReleaseForm(TESForm * pKill);
    unsigned char NotUniqueID(const char * newID);
    void GetObjectCounts();
    void UpdateAutoCalcNPCs();
    void GenerateDefaultObjects();
    void EnumReferencesCloseToPoint(TESObjectCELL * apPoint1Cell, const NiPoint3 & aPoint1, float afRadius1, const NiPoint3 & aPoint2, float afRadius2, bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData);
    void EnumReferencesCloseToPoint(const NiPoint3 & aPoint1, float afRadius1, const NiPoint3 & aPoint2, float afRadius2, bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData);
    void EnumReferencesCloseToRef(TESObjectREFR * apRef, float afRadius1, const NiPoint3 & aPoint2, float afRadius2, bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData);
    TESObjectList * GetObjectList();
    BSSimpleList<TESFile *> * GetFileList();
    NiTList<TESForm *> * GetBadFormList();
    TESRegionList * GetRegionList();
    TESForm * GetFormOfTypeAtIndex(unsigned char aeType, unsigned int uiIndex);
    unsigned int GetIndexOfTypeForm(unsigned char aeType, const TESForm * apForm);
    void RemoveFastFromFormList(unsigned char aeType, TESForm * apForm);
    bool IsIndexValidForType(unsigned char aeType, unsigned int uiIndex);
    unsigned int GetSizeOfFormList(unsigned char aeType);
    void SortScriptList();
    unsigned int GetAddonNodeCount();
    BGSAddonNode * GetAddonNode(unsigned int aiIndex);
    void AddAddonNode(BGSAddonNode * apAddonNode);
    void RemoveAddonNode(BGSAddonNode * apAddonNode);
    TESObjectCELL * NewCell(const char * apName);
    TESObjectCELL * NewCell(const char * apName, int aiX, int aiY, TESWorldSpace * apWorldSpace);
    unsigned int GetInteriorCellCount() const;
    TESObjectCELL * GetInteriorCellByIndex(unsigned int aiIndex);
    void SortInteriorCells();
    unsigned int GetCellCount() const;
    TESObjectCELL * GetCellByNumericID(unsigned int);
    TESWorldSpace * GetExtCellDataFromFileByEditorID(const char * apCellID, int & aiOutX, int & aiOutY);
    TESObjectCELL * GetCellFromWorldCoord(float afX, float afY, TESWorldSpace * apWorldSpace, bool abCreateCell);
    TESObjectCELL * GetCellFromCellCoord(int aiX, int aiY, TESWorldSpace * apWorldSpace, bool abCreateCell);
    void RunCellEditorIDLookUp(std::function<void __cdecl(char const *,char const *)> & arFunc, bool abComplete);
    TESWorldSpace * GetWorldSpaceForCell(const TESObjectCELL * apCell);
    void UnloadCell(TESObjectCELL * apCell);
    void UnloadCell(short aiX, short aiY, TESWorldSpace * apWorldSpace);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > CreateReferenceInLoadedArea(TESBoundObject * apObject, const NiPoint3 & aLocation, const NiPoint3 & aDirection, bool abCalcLocation, BGSPrimitive * apAddPrimitive, void * apAdditionalData);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > CreateReferenceAtLocation(NEW_REFR_DATA & arData);
    TESObjectCELL * SelectCell(NiPoint3 location, bool * cellCreated, TESWorldSpace * apWorldSpace);
    bool AssignToCell(TESObjectCELL * apCell, TESObjectREFR * apRef);
    bool PlaceInExterior(TESObjectREFR * apRef, TESWorldSpace * apWorldSpace);
    void RemoveDuplicateReferences();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > CreateProjectileAtLocation(TESBoundObject * apObject, const NiPoint3 & aLocation, const NiPoint3 & aDirection, TESObjectCELL * apInterior, TESWorldSpace * apWorld);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > CreateExplosionAtLocation(TESBoundObject * apObject, const NiPoint3 & aLocation, const NiPoint3 & aDirection, TESObjectCELL * apInterior, TESWorldSpace * apWorld);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > CreateHazardAtLocation(TESBoundObject * apObject, const NiPoint3 & aLocation, TESObjectCELL * apInterior, TESWorldSpace * apWorld, bool abForcePersist);
    TESFile * GetListFile(unsigned int pname);
    TESFile * GetListFile(const char * pname);
    bool RemoveListFile(TESFile * apFile);
    void UpdateCachedFiles();
    const char * GetActiveFileName();
    void SetActiveFile(TESFile * pFile);
    TESFile * GetActiveFile();
    void RemoveIDFromDataHandler(unsigned int aiID);
    unsigned int GetNextID();
    void AddCompiledFile(TESFile * apFile);
    void ClearFileList();
    bool BuildFileList(const char * pdirectory);
    void FindAndInsertFiles(const char * apDirectory);
    void SortFileListByParentage();
    void RegenFileListIndexTables();
    void MoveFileAfterFileInFileList(TESFile * apFileToMove, TESFile * apFileToFollow);
    void CreateThreadSafeFiles();
    int CountCheckedFiles(COUNT_TYPE type);
    unsigned int CountFiles();
    unsigned int CountCompiled() const;
    bool CompileFiles(bool abDownloadedContentOnly);
    bool ClearData();
    bool CheckModsLoaded(bool abEverModded);
    bool SortAndLoadPluginsFromPluginsFile(bool abSortOnly);
    void CloseAllTES(bool abForceClose);
    bool ConstructObjectList(TESFile * pFile, bool abNoExistingForms);
    void ClearLoadedFormCount();
    void AddDownloadedContentToFileList();
    bool ConstructObject(TESFile * pFile, bool abNoExistingForms, TESForm * apOldForm, bool abIgnoreMissingLastLoadedCell);
    bool FormGroupLoadsInGame(TESFile * apFile, FORM * apFormGroup);
    static TESForm * CreateFormOfType(ENUM_FORM_ID aType);
    void SetMasterFileLargeBuffer(int aiLargeBuffer);
    void SetBlockSave(bool);
    bool GetMasterSave();
    void SetMasterSave(bool);
    bool GetSaveLoadGame();
    void SetSaveLoadGame(bool);
    bool GetSaveLoad();
    void SetSaveLoad(bool abNewbool);
    bool GetAutoSaving();
    void SetAutoSaving(bool);
    bool GetClearingData();
    void SetClearingData(bool abNewbool);
    bool GetHasDesiredFiles();
    void SetHasDesiredFiles(bool);
    bool IsSavingLoading();
    void SetCheckingModels(bool abNewbool);
    bool GetCheckingModels();
    void SetLoadingFiles(bool abNewbool);
    bool GetLoadingFiles();
    bool GetGameSettingsLoaded() const;
    void SetPromoteReferences(bool abNewbool);
    bool QPromoteReferences() const;
    void SetConstructingObject(bool abNewbool);
    bool QConstructingObject() const;
    bool QHotLoading() const;
    void SortAllList();
    void FlushSoundBuffers();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > CreateBarterContainer(TESObjectREFR * apVendor);
    void ClearBarterContainer();
    static bool FillBarterContainer(TESObjectREFR * apRef, __int64 aiFilterData);
    static TESObjectREFR * GetBarterContainer();
    TESRegionDataManager * GetRegionDataManager();
    void CloseRegisteredArchive(const BSFixedString & aFileName);
    void CloseAllRegisteredArchives();
    void RegisterSingleArchive(const BSFixedString & aFileName);
    unsigned __int64 GetModFileSize(const char * apPluginName);
    TESFile * GetCompiledFileForFormID(unsigned int auiFormID);
    TESFile * GetCompiledFile(int index);
    TESFile * GetHighestMasterFile() const;
    const TESFileCollection & QCompiledFiles() const;
    void CollectFiles(BSScrapArray<BSFixedStringCS> & arFileA, bool abMasterOnly, bool abDependentOnly);
    unsigned int GetNextFormID();
    void SetNextFormID(unsigned int);
    bool IsFormIDCreated(unsigned int aiFormID);
    void SetDontRemoveIDs(bool abValue);
    bool GetDontRemoveIDs();
    NiTPrimitiveArray<TESObjectCELL *> & QArrayInteriorCells();
    void InitAllForms();
    void HotLoadPlugin(const char * apPluginName);
    void TemplateActorBaseCopy();
    static void RegisterBaseArchivesForFile(const char * apPluginName);
    static void RegisterAdditionalArchivesForFile(const char * apPluginName, unsigned int aCompileIndex);
protected:
    void DataError(DAT_ERROR error);
    bool IsFormIDInUse(unsigned int aiFormID);
    void AdvanceNextID();
public:
    static const char * pMainArchiveSuffixC;
    static const char * pTexturesArchivesSuffixC;
    static const char * pGeometryPSGSuffixC;
    static const char * pGeometryCSGSuffixC;
    static const char * pCDXSuffixC;
    static const char * pVoiceArchivePreLangSuffixC;
    static const char * pVoiceArchivePostLangSuffixC;
protected:
    static bool bSaveLoad;
    static bool bPromoteReferences;
    static bool bConstructingObject;
    static bool bHotLoading;
    static NiPointer<TESObjectREFR> spBarterContainer;
    TESObjectList * pObjectList;  // 0x60
    BSTArray<TESForm *, BSTArrayHeapAllocator> pFormArrayA[159];  // 0x68
    TESRegionList * pRegionList;  // 0xf50
    NiTPrimitiveArray<TESObjectCELL *> arrayInteriorCells;  // 0xf58
    NiTPrimitiveArray<BGSAddonNode *> arrayAddonNodes;  // 0xf70
    NiTList<TESForm *> listBadForms;  // 0xf88
    unsigned int iNextID;  // 0xfa0
    TESFile * pActiveFile;  // 0xfa8
    BSSimpleList<TESFile *> listFiles;  // 0xfb0
    TESFileCollection CompiledFileCollection;  // 0xfc0
    BSTArray<unsigned int, BSTArrayHeapAllocator> ReleasedFormIDArray;  // 0xff0
    bool bMasterSave;  // 0x1008
    bool bBlockSave;  // 0x1009
    bool bSaveLoadGame;  // 0x100a
    bool bAutoSaving;  // 0x100b
    bool bExportingPlugin;  // 0x100c
    bool bClearingData;  // 0x100d
    bool bHasDesiredFiles;  // 0x100e
    bool bCheckingModels;  // 0x100f
    bool bLoadingFiles;  // 0x1010
    bool bDontRemoveIDs;  // 0x1011
    unsigned char ucGameSettingsLoadState;  // 0x1012
    TESRegionDataManager * pRegionDataManager;  // 0x1018
};

struct TESDataHandlerPostBuildFileListEvent {
    TESDataHandlerPostBuildFileListEvent(const TESDataHandlerPostBuildFileListEvent & apHandler);
    TESDataHandlerPostBuildFileListEvent(TESDataHandler * apHandler);
    TESDataHandlerPostBuildFileListEvent();
    const TESDataHandlerPostBuildFileListEvent & operator=(const TESDataHandlerPostBuildFileListEvent &);
    TESDataHandler * pHandler;  // 0x0
};

class TESDataHandlerPostBuildFileListSource : public BSTEventSource<TESDataHandlerPostBuildFileListEvent>, public BSTSingletonExplicit<TESDataHandlerPostBuildFileListSource> {
};
