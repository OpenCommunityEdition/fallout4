#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bssystem/bsfixedstring.h"
#include "game/savegame/bgsreconstructformsinallfilesmap.h"
#include "game/savegame/bgssaveloaddefines.h"
#include "game/savegame/bgssaveloadformidmap.h"
#include "game/savegame/bgssaveloadhistory.h"
#include "game/savegame/bgssaveloadreferencesmap.h"
#include "game/savegame/buffers/bgsloadgamesubbuffer.h"
#include "shared/fileio/tesfile.h"

class Actor;
class BGSChangeFlags;
class BGSLoadFormBuffer;
class BGSLoadFormData;
class BGSSaveLoadChangesMap;
class BGSSaveLoadFile;
class BSTArrayHeapAllocator;
class IDebugText;
class TESForm;
class TESObjectCELL;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSScrapArray;
template <int T, int U> class BSUntypedPointerHandle;

class BGSSaveLoadGame {
public:
    enum GLOBAL_FLAGS {
        GLOBAL_DISALLOW_CHANGES = 1,
        GLOBAL_SAVEGAME_LOADING,
        GLOBAL_SAVEGAME_SAVING = 4,
        GLOBAL_INITING_FORMS = 8,
        GLOBAL_DEFER_INIT_FORMS = 16,
        GLOBAL_POSITIONING_PLAYER = 32,
        GLOBAL_PLAYER_LOCATION_INVALID = 64,
    };
    enum THREAD_SPECIFIC_FLAGS {
        THREAD_SPECIFIC_DISALLOW_CHANGES = 1,
        THREAD_SPECIFIC_LOADING_MOVED_REFS,
        THREAD_SPECIFIC_RECONSTRUCTING_FORMS = 4,
        THREAD_SPECIFIC_LOADING_SAVE_DATA = 8,
    };
    BGSSaveLoadGame();
    ~BGSSaveLoadGame();
    static void Create();
    static void Destroy();
    void RevertCurrentChanges(BGSSaveLoadChangesMap * apNewChangesMap, BGSSaveLoadFormIDMap * apOldFormIDMap);
    void InitForms(bool abLoadModels);
    bool LoadForm(TESForm * apForm, BGSLoadFormBuffer & arBuffer);
    bool LoadForm(TESForm * apForm);
    void LoadCreatedReference(unsigned int auiRefID);
    void UnloadForm(TESForm * apForm, bool abUnloadWhileLoadingSaveGame);
    bool ShouldUnloadForm(TESForm * apForm);
    void LoadCell(TESObjectCELL * apCell, BGSLoadFormBuffer & arBuffer);
    bool HasReferenceChangedCells(unsigned int aiFormID);
    bool ShouldAddChanges(TESForm * apForm, bool abForceAdd);
    bool AddChange(TESForm * apForm, BGSChangeFlags aiChanges, bool abForceAdd);
    bool GetChange(TESForm * apForm, BGSChangeFlags aiChanges) const;
    bool GetOldChange(TESForm * apForm, BGSChangeFlags aiChanges) const;
    BGSChangeFlags GetChangeFlags(TESForm * apForm) const;
    bool ShouldRemoveChanges(TESForm * apForm) const;
    void RemoveChange(TESForm * apForm, BGSChangeFlags aiChanges);
    void RemoveChanges(TESForm * apForm);
    void ClearChanges(unsigned int aiFormID);
    bool HasChanges(unsigned int aiFormID) const;
    void RevertAllChanges();
    void CleanupExpiredData();
    void QueueSubBuffer(QUEUED_SUB_BUFFER_TYPE aeType, BGSLoadFormBuffer * apLoadFormBuffer, TESForm * apParentForm);
    void ClearForm(TESForm * apForm);
    void ClearFormID(unsigned int aiFormID);
    void DeleteForm(TESForm * apForm);
    void AddChangedFormID(unsigned int aiOldFormID, unsigned int aiNewFormID);
    unsigned int GetChangedFormID(unsigned int aiOldFormID) const;
    bool HasLoadFormBuffer(unsigned int aiFormID) const;
    bool IsFormIDInUse(unsigned int aiFormID) const;
    bool IsFormUnloaded(unsigned int aiFormID) const;
    void SaveGameWarningFunction(const char * apText, char * aList);
    void DisplayReferenceDebugText(TESObjectREFR * apSelectedReference, IDebugText * apDebugText);
    void DisplayCellDebugText(TESObjectREFR * apSelectedReference, IDebugText * apDebugText);
    BGSSaveLoadFormIDMap * GetFormIDMap();
    const BGSSaveLoadFormIDMap * GetFormIDMap() const;
    BGSSaveLoadFormIDMap * GetWorldspaceFormIDMap();
    const BGSSaveLoadFormIDMap * GetWorldspaceFormIDMap() const;
    BGSSaveLoadHistory * GetHistory();
    const BGSSaveLoadHistory * GetHistory() const;
    BGSReconstructFormsInAllFilesMap * GetReconstructFormsMap();
    const BGSReconstructFormsInAllFilesMap * GetReconstructFormsMap() const;
    unsigned int GetConvertedFormID(unsigned int aFormID) const;
    unsigned char GetCurrentMinorVersion();
    bool SetGlobalAllowChanges(bool abValue);
    bool GetGlobalAllowChanges() const;
    void SetDeferInitForms(bool abValue);
    bool GetDeferInitForms() const;
    void SetSaveGameLoading(bool abValue);
    bool GetSaveGameLoading() const;
    void SetSaveGameSaving(bool abValue);
    bool GetSaveGameSaving() const;
    void SetInitingForms(bool abValue);
    bool GetInitingForms() const;
    void SetPositioningPlayerCharacter(bool abValue);
    bool GetPositioningPlayerCharacter() const;
    void SetPlayerLocationInvalid(bool abValue);
    bool GetPlayerLocationInvalid() const;
    bool SetThreadAllowChanges(bool abValue);
    bool GetThreadAllowChanges() const;
    void SetLoadingMovedRefs(bool abValue);
    bool GetLoadingMovedRefs() const;
    void SetReconstructingForms(bool abValue);
    bool GetReconstructingForms() const;
    bool SetLoadingSaveData(bool abValue);
    bool GetLoadingSaveData() const;
    bool GetAllowChanges() const;
    void ClearSubBuffersForForm(TESForm * apForm);
    void QueueMoveToEditorLocation(TESObjectREFR & arRef);
protected:
    void SaveGame(BGSSaveLoadFile * apFile, bool aCompress);
    bool LoadGame(BGSSaveLoadFile * apFile, bool abIgnoreMissingContent, BSScrapArray<BSFixedString> & arMissingFilesA);
    void SavePluginList(BGSSaveLoadFile * apFile);
    bool LoadPluginList(BGSSaveLoadFile * apFile, BSScrapArray<BSFixedString> & arMissingFilesA);
    unsigned int CheckInitialData(BGSSaveLoadFile * apFile, BGSLoadFormData * apLoadFormData, BGSSaveLoadFormIDMap * apOldFormIDMap);
    bool HandleUnrevertibleChanges(TESForm *& arpForm, BGSChangeFlags aiUnrevertibleChanges, bool abRevertOnly);
    void QueueInitPackageLocations(Actor * apActor);
    void CancelInitPackageLocations(Actor * apActor);
    void PerformQueuedInitPackageLocations();
    void PerformQueuedMoveToEditorLocations();
    void PageUnloadedFormBuffers() const;
    BGSSaveLoadChangesMap * GetChangesMap() const;
    static unsigned int iThreadSpecificFlags;
    TESFileCollection SavedFiles;  // 0x0
    BGSSaveLoadFormIDMap WorldspaceFormIDMap;  // 0x30
    BSTHashMap<unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTDefaultScatterTable> QueuedInitPackageLocationsActorMap;  // 0x98
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> QueuedMoveToEditorLocationArray;  // 0xc8
    BGSSaveLoadReferencesMap ReferencesMap;  // 0xe0
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> ChangedFormIDMap;  // 0x178
    BGSReconstructFormsInAllFilesMap ReconstructForms;  // 0x1a8
    BGSSaveLoadQueuedSubBufferMap QueuedSubBuffersMap;  // 0x228
    BGSSaveLoadFormIDMap FormIDMap;  // 0x2b8
    BGSSaveLoadHistory History;  // 0x320
    BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator> FormDataArray;  // 0x338
    BGSSaveLoadChangesMap * pChangesMap;  // 0x350
    BGSSaveLoadChangesMap * pOldChangesMap;  // 0x358
    unsigned int iGlobalFlags;  // 0x360
    unsigned char cCurrentMinorVersion;  // 0x364
    BSFixedString SavedGameVersion;  // 0x368
};
