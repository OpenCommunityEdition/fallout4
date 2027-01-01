#pragma once
#include "bsmain/bspointerhandle.h"
#include "shared/extradata/extradatalist.h"
#include "bscore/bstarrayalg.h"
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
    virtual void HandlePre3D(TESObjectREFR &) {}
    NEW_REFR_DATA(TESBoundObject *apObject, const NiPoint3 &aLocation, const NiPoint3 &aDirection, TESObjectCELL *apInterior,
                  TESWorldSpace *apWorld, TESObjectREFR *apReference, BGSPrimitive *apAddPrimitive, void *apAdditionalData,
                  bool abForcePersist, bool abClearStillLoadingFlag, ExtraDataList *apExtra, INSTANCE_FILTER *apInstanceFilter,
                  bool abInitiallyDisabled)
        : kLocation(aLocation), kDirection(aDirection), pObject(apObject), pInterior(apInterior), pWorld(apWorld), pReference(apReference),
          pAddPrimitive(apAddPrimitive), pAdditionalData(apAdditionalData), spExtra(apExtra), pInstanceFilter(apInstanceFilter),
          pModExtra(0), uiMaxLevel(0), bForcePersist(abForcePersist), bClearStillLoadingFlag(abClearStillLoadingFlag),
          bInitializeScripts(true), bInitiallyDisabled(abInitiallyDisabled) {}
    NEW_REFR_DATA();
    const NEW_REFR_DATA &operator=(const NEW_REFR_DATA &);
    NiPoint3 kLocation;
    NiPoint3 kDirection;
    TESBoundObject *pObject;
    TESObjectCELL *pInterior;
    TESWorldSpace *pWorld;
    TESObjectREFR *pReference;
    BGSPrimitive *pAddPrimitive;
    void *pAdditionalData;
    BSTSmartPointer<ExtraDataList> spExtra;
    INSTANCE_FILTER *pInstanceFilter;
    BGSObjectInstanceExtra *pModExtra;
    unsigned short uiMaxLevel;
    bool bForcePersist;
    bool bClearStillLoadingFlag;
    bool bInitializeScripts;
    bool bInitiallyDisabled;
};

class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>,
        public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    struct ArchiveRegistrationListener : public BSTEventSink<BSResource::Archive2::RegisteredEvent> {
        virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::RegisteredEvent &,
                                                  BSTEventSource<BSResource::Archive2::RegisteredEvent> *);
    };
    struct PSGRegistrationListener : public BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent> {
        virtual BSEventNotifyControl ProcessEvent(const BSStaticTriShapeDB::PSGRegisteredEvent &,
                                                  BSTEventSource<BSStaticTriShapeDB::PSGRegisteredEvent> *);
    };
    TESDataHandler();
    ~TESDataHandler();
    static bool LoadForm(TESForm *apForm, TESFile *apFile);
    const char *GetFormName(unsigned char aeType) const;
    void CleanUpBadForms();
    void CheckModels(bool abUpdateBounds);
    void OutputModelSizeList();
    static bool CheckForSegmentDataRecurse(NiAVObject *apObject, const char *apModel);
    void CheckIcons();
    bool AddFormToDataHandler(TESForm *pNew);
    void ReleaseForm(TESForm *pKill);
    unsigned char NotUniqueID(const char *newID);
    void GetObjectCounts();
    void UpdateAutoCalcNPCs();
    void GenerateDefaultObjects();
    void EnumReferencesCloseToPoint(TESObjectCELL *apPoint1Cell, const NiPoint3 &aPoint1, float afRadius1, const NiPoint3 &aPoint2,
                                    float afRadius2, bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData);
    void EnumReferencesCloseToPoint(const NiPoint3 &aPoint1, float afRadius1, const NiPoint3 &aPoint2, float afRadius2,
                                    bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData);
    void EnumReferencesCloseToRef(TESObjectREFR *apRef, float afRadius1, const NiPoint3 &aPoint2, float afRadius2,
                                  bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData);
    TESObjectList *GetObjectList();
    BSSimpleList<TESFile *> *GetFileList() { return &listFiles; }
    NiTList<TESForm *> *GetBadFormList();
    TESRegionList *GetRegionList() { return pRegionList; }
    TESForm *GetFormOfTypeAtIndex(unsigned char aeType, unsigned int uiIndex);
    unsigned int GetIndexOfTypeForm(unsigned char aeType, const TESForm *apForm);
    void RemoveFastFromFormList(unsigned char aeType, TESForm *apForm);
    bool IsIndexValidForType(unsigned char aeType, unsigned int uiIndex);
    unsigned int GetSizeOfFormList(unsigned char aeType);
    void SortScriptList();
    unsigned int GetAddonNodeCount() { return arrayAddonNodes.GetSize(); }
    BGSAddonNode *GetAddonNode(unsigned int aiIndex);
    void AddAddonNode(BGSAddonNode *apAddonNode);
    void RemoveAddonNode(BGSAddonNode *apAddonNode);
    TESObjectCELL *NewCell(const char *apName);
    TESObjectCELL *NewCell(const char *apName, int aiX, int aiY, TESWorldSpace *apWorldSpace);
    unsigned int GetInteriorCellCount() const;
    TESObjectCELL *GetInteriorCellByIndex(unsigned int aiIndex);
    void SortInteriorCells();
    unsigned int GetCellCount() const;
    TESObjectCELL *GetCellByNumericID(unsigned int);
    TESWorldSpace *GetExtCellDataFromFileByEditorID(const char *apCellID, int &aiOutX, int &aiOutY);
    TESObjectCELL *GetCellFromWorldCoord(float afX, float afY, TESWorldSpace *apWorldSpace, bool abCreateCell);
    TESObjectCELL *GetCellFromCellCoord(int aiX, int aiY, TESWorldSpace *apWorldSpace, bool abCreateCell);
    void RunCellEditorIDLookUp(std::function<void __cdecl(char const *,char const *)> &arFunc, bool abComplete);
    TESWorldSpace *GetWorldSpaceForCell(const TESObjectCELL *apCell);
    void UnloadCell(TESObjectCELL *apCell);
    void UnloadCell(short aiX, short aiY, TESWorldSpace *apWorldSpace);
    BSPointerHandle<TESObjectREFR> CreateReferenceInLoadedArea(TESBoundObject *apObject, const NiPoint3 &aLocation,
                                                               const NiPoint3 &aDirection, bool abCalcLocation,
                                                               BGSPrimitive *apAddPrimitive, void *apAdditionalData);
    BSPointerHandle<TESObjectREFR> CreateReferenceAtLocation(NEW_REFR_DATA &arData);
    TESObjectCELL *SelectCell(NiPoint3 location, bool *cellCreated, TESWorldSpace *apWorldSpace);
    bool AssignToCell(TESObjectCELL *apCell, TESObjectREFR *apRef);
    bool PlaceInExterior(TESObjectREFR *apRef, TESWorldSpace *apWorldSpace);
    void RemoveDuplicateReferences();
    BSPointerHandle<TESObjectREFR> CreateProjectileAtLocation(TESBoundObject *apObject, const NiPoint3 &aLocation,
                                                              const NiPoint3 &aDirection, TESObjectCELL *apInterior,
                                                              TESWorldSpace *apWorld);
    BSPointerHandle<TESObjectREFR> CreateExplosionAtLocation(TESBoundObject *apObject, const NiPoint3 &aLocation,
                                                             const NiPoint3 &aDirection, TESObjectCELL *apInterior, TESWorldSpace *apWorld);
    BSPointerHandle<TESObjectREFR> CreateHazardAtLocation(TESBoundObject *apObject, const NiPoint3 &aLocation, TESObjectCELL *apInterior,
                                                          TESWorldSpace *apWorld, bool abForcePersist);
    TESFile *GetListFile(unsigned int pname);
    TESFile *GetListFile(const char *pname);
    bool RemoveListFile(TESFile *apFile);
    void UpdateCachedFiles();
    const char *GetActiveFileName();
    void SetActiveFile(TESFile *pFile);
    TESFile *GetActiveFile() { return pActiveFile; }
    void RemoveIDFromDataHandler(unsigned int aiID);
    unsigned int GetNextID();
    void AddCompiledFile(TESFile *apFile);
    void ClearFileList();
    bool BuildFileList(const char *pdirectory);
    void FindAndInsertFiles(const char *apDirectory);
    void SortFileListByParentage();
    void RegenFileListIndexTables();
    void MoveFileAfterFileInFileList(TESFile *apFileToMove, TESFile *apFileToFollow);
    void CreateThreadSafeFiles();
    int CountCheckedFiles(COUNT_TYPE type);
    unsigned int CountFiles();
    unsigned int CountCompiled() const { return CompiledFileCollection.QNormalFileCount(); }
    bool CompileFiles(bool abDownloadedContentOnly);
    bool ClearData();
    bool CheckModsLoaded(bool abEverModded);
    bool SortAndLoadPluginsFromPluginsFile(bool abSortOnly);
    void CloseAllTES(bool abForceClose);
    bool ConstructObjectList(TESFile *pFile, bool abNoExistingForms);
    void ClearLoadedFormCount();
    void AddDownloadedContentToFileList();
    bool ConstructObject(TESFile *pFile, bool abNoExistingForms, TESForm *apOldForm, bool abIgnoreMissingLastLoadedCell);
    bool FormGroupLoadsInGame(TESFile *apFile, FORM *apFormGroup);
    static TESForm *CreateFormOfType(ENUM_FORM_ID aType);
    void SetMasterFileLargeBuffer(int aiLargeBuffer);
    void SetBlockSave(bool);
    bool GetMasterSave();
    void SetMasterSave(bool);
    bool GetSaveLoadGame() { return bSaveLoadGame; }
    void SetSaveLoadGame(bool);
    bool GetSaveLoad() { return bSaveLoad; }
    void SetSaveLoad(bool abNewbool) { bSaveLoad = abNewbool; }
    bool GetAutoSaving();
    void SetAutoSaving(bool);
    bool GetClearingData() { return bClearingData; }
    void SetClearingData(bool abNewbool) { bClearingData = abNewbool; }
    bool GetHasDesiredFiles();
    void SetHasDesiredFiles(bool);
    bool IsSavingLoading();
    void SetCheckingModels(bool abNewbool) { bCheckingModels = abNewbool; }
    bool GetCheckingModels();
    void SetLoadingFiles(bool abNewbool) { bLoadingFiles = abNewbool; }
    bool GetLoadingFiles() { return bLoadingFiles; }
    bool GetGameSettingsLoaded() const;
    void SetPromoteReferences(bool abNewbool) { bPromoteReferences = abNewbool; }
    bool QPromoteReferences() const { return bPromoteReferences; }
    void SetConstructingObject(bool abNewbool) { bConstructingObject = abNewbool; }
    bool QConstructingObject() const { return bConstructingObject; }
    bool QHotLoading() const { return bHotLoading; }
    void SortAllList();
    void FlushSoundBuffers();
    BSPointerHandle<TESObjectREFR> CreateBarterContainer(TESObjectREFR *apVendor);
    void ClearBarterContainer();
    static bool FillBarterContainer(TESObjectREFR *apRef, __int64 aiFilterData);
    static TESObjectREFR *GetBarterContainer() { return spBarterContainer; }
    TESRegionDataManager *GetRegionDataManager() { return pRegionDataManager; }
    void CloseRegisteredArchive(const BSFixedString &aFileName);
    void CloseAllRegisteredArchives();
    void RegisterSingleArchive(const BSFixedString &aFileName);
    unsigned __int64 GetModFileSize(const char *apPluginName);
    TESFile *GetCompiledFileForFormID(unsigned int auiFormID);
    TESFile *GetCompiledFile(int index);
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, Functor &arFunc) {
        for (TESForm *pform : pFormArrayA[aeType]) {
            BSContainer::ForEachResult result = pform ? arFunc(pform) : BSContainer::Continue;
            if (result == BSContainer::Stop)
                break;
        }
    }

    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, const Functor &arFunc) {
        for (TESForm *pform : pFormArrayA[aeType]) {
            BSContainer::ForEachResult result = pform ? arFunc(pform) : BSContainer::Continue;
            if (result == BSContainer::Stop)
                break;
        }
    }

    // The same for a class of forms, which the functor gets as what they are.
    template <class T, class Functor>
    void ForEachFormOfTypeT(const Functor &arFunc) {
        BSTArray<TESForm *> &rformA = pFormArrayA[T::uiTypeID];
        for (TESForm *pform : rformA) {
            if (pform) {
                BSContainer::ForEachResult result = arFunc(static_cast<T *>(pform));
                if (result == BSContainer::Stop)
                    break;
            }
        }
    }

    template <class Functor>
    void SortForEachFormOfTypeWithFunctor(unsigned char aeType, Functor &arFunc) {
        HeapSort(pFormArrayA[aeType], arFunc);
    }

    // The active file is the last one.
    template <class Functor>
    BSContainer::ForEachResult ForEachCompiledFileInLoadOrder(const Functor &arFunc) {
        BSContainer::ForEachResult eres = BSContainer::Continue;
        BSSimpleList<TESFile *> *plist = GetFileList();
        while (plist && !plist->IsEmpty() && eres == BSContainer::Continue) {
            TESFile *pfile = plist->GetItem();
            plist = plist->GetNext();
            if (pfile->IsCompiledFile() && pfile != pActiveFile)
                eres = arFunc(pfile);
        }
        if (eres == BSContainer::Continue && pActiveFile)
            eres = arFunc(pActiveFile);
        return eres;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachInteriorCell(const Functor &arFunc, TESObjectCELL *apStartInt) {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        unsigned int uicount = arrayInteriorCells.GetSize();
        unsigned int uistart = 0;
        if (apStartInt) {
            for (; uistart < uicount; ++uistart) {
                if (arrayInteriorCells.GetAt(uistart) == apStartInt)
                    break;
            }
        }
        for (unsigned int i = uistart; i < uicount && eresult == BSContainer::Continue; ++i) {
            TESObjectCELL *pcell = arrayInteriorCells.GetAt(i);
            if (pcell)
                eresult = arFunc(pcell);
        }
        return eresult;
    }
    TESFile *GetHighestMasterFile() const;
    const TESFileCollection &QCompiledFiles() const { return CompiledFileCollection; }
    void CollectFiles(BSScrapArray<BSFixedStringCS> &arFileA, bool abMasterOnly, bool abDependentOnly);
    unsigned int GetNextFormID() { return iNextID; }
    void SetNextFormID(unsigned int);
    bool IsFormIDCreated(unsigned int aiFormID);
    void SetDontRemoveIDs(bool abValue) { bDontRemoveIDs = abValue; }
    bool GetDontRemoveIDs();
    NiTPrimitiveArray<TESObjectCELL *> &QArrayInteriorCells() { return arrayInteriorCells; }
    void InitAllForms();
    void HotLoadPlugin(const char *apPluginName);
    void TemplateActorBaseCopy();
    static void RegisterBaseArchivesForFile(const char *apPluginName);
    static void RegisterAdditionalArchivesForFile(const char *apPluginName, unsigned int aCompileIndex);
protected:
    void DataError(DAT_ERROR error);
    bool IsFormIDInUse(unsigned int aiFormID);
    void AdvanceNextID();
public:
    static const char *pMainArchiveSuffixC;
    static const char *pTexturesArchivesSuffixC;
    static const char *pGeometryPSGSuffixC;
    static const char *pGeometryCSGSuffixC;
    static const char *pCDXSuffixC;
    static const char *pVoiceArchivePreLangSuffixC;
    static const char *pVoiceArchivePostLangSuffixC;
protected:
    static __declspec(thread) bool bSaveLoad;
    static __declspec(thread) bool bPromoteReferences;
    static __declspec(thread) bool bConstructingObject;
    static __declspec(thread) bool bHotLoading;
    static NiPointer<TESObjectREFR> spBarterContainer;
    TESObjectList *pObjectList;
    BSTArray<TESForm *> pFormArrayA[159];
    TESRegionList *pRegionList;
    NiTPrimitiveArray<TESObjectCELL *> arrayInteriorCells;
    NiTPrimitiveArray<BGSAddonNode *> arrayAddonNodes;
    NiTList<TESForm *> listBadForms;
    unsigned int iNextID;
    TESFile *pActiveFile;
    BSSimpleList<TESFile *> listFiles;
    TESFileCollection CompiledFileCollection;
    BSTArray<unsigned int> ReleasedFormIDArray;
    bool bMasterSave;
    bool bBlockSave;
    bool bSaveLoadGame;
    bool bAutoSaving;
    bool bExportingPlugin;
    bool bClearingData;
    bool bHasDesiredFiles;
    bool bCheckingModels;
    bool bLoadingFiles;
    bool bDontRemoveIDs;
    unsigned char ucGameSettingsLoadState;
    TESRegionDataManager *pRegionDataManager;
#ifdef BETAVERSION
    char cDeferredHotLoadPluginName[260];
#endif
#ifdef BETAVERSION
public:
    void SetDeferredHotLoadPluginName(const char *apPluginName);
    void UpdateDeferredHotLoading();
#endif
};

struct TESDataHandlerPostBuildFileListEvent {
    TESDataHandlerPostBuildFileListEvent(const TESDataHandlerPostBuildFileListEvent &apHandler);
    TESDataHandlerPostBuildFileListEvent(TESDataHandler *apHandler) : pHandler(apHandler) {}
    TESDataHandlerPostBuildFileListEvent();
    const TESDataHandlerPostBuildFileListEvent &operator=(const TESDataHandlerPostBuildFileListEvent &);
    TESDataHandler *pHandler;
};

class TESDataHandlerPostBuildFileListSource : public BSTEventSource<TESDataHandlerPostBuildFileListEvent>,
        public BSTSingletonExplicit<TESDataHandlerPostBuildFileListSource> {
};
