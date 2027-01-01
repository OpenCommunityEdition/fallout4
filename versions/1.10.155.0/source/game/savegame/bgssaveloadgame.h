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
    void RevertCurrentChanges(BGSSaveLoadChangesMap *apNewChangesMap, BGSSaveLoadFormIDMap *apOldFormIDMap);
    void InitForms(bool abLoadModels);
    bool LoadForm(TESForm *apForm, BGSLoadFormBuffer &arBuffer);
    bool LoadForm(TESForm *apForm);
    void LoadCreatedReference(unsigned int auiRefID);
    void UnloadForm(TESForm *apForm, bool abUnloadWhileLoadingSaveGame);
    bool ShouldUnloadForm(TESForm *apForm);
    void LoadCell(TESObjectCELL *apCell, BGSLoadFormBuffer &arBuffer);
    bool HasReferenceChangedCells(unsigned int aiFormID);
    bool ShouldAddChanges(TESForm *apForm, bool abForceAdd);
    bool AddChange(TESForm *apForm, BGSChangeFlags aiChanges, bool abForceAdd);
    bool GetChange(TESForm *apForm, BGSChangeFlags aiChanges) const;
    bool GetOldChange(TESForm *apForm, BGSChangeFlags aiChanges) const;
    BGSChangeFlags GetChangeFlags(TESForm *apForm) const;
    bool ShouldRemoveChanges(TESForm *apForm) const;
    void RemoveChange(TESForm *apForm, BGSChangeFlags aiChanges);
    void RemoveChanges(TESForm *apForm);
    void ClearChanges(unsigned int aiFormID);
    bool HasChanges(unsigned int aiFormID) const;
    void RevertAllChanges();
    void CleanupExpiredData();
    void QueueSubBuffer(QUEUED_SUB_BUFFER_TYPE aeType, BGSLoadFormBuffer *apLoadFormBuffer, TESForm *apParentForm);
    void ClearForm(TESForm *apForm);
    void ClearFormID(unsigned int aiFormID);
    void DeleteForm(TESForm *apForm);
    void AddChangedFormID(unsigned int aiOldFormID, unsigned int aiNewFormID);
    unsigned int GetChangedFormID(unsigned int aiOldFormID) const;
    bool HasLoadFormBuffer(unsigned int aiFormID) const;
    bool IsFormIDInUse(unsigned int aiFormID) const;
    bool IsFormUnloaded(unsigned int aiFormID) const;
    void SaveGameWarningFunction(const char *apText, char *aList);
    void DisplayReferenceDebugText(TESObjectREFR *apSelectedReference, IDebugText *apDebugText);
    void DisplayCellDebugText(TESObjectREFR *apSelectedReference, IDebugText *apDebugText);
    BGSSaveLoadFormIDMap *GetFormIDMap() { return &FormIDMap; }
    const BGSSaveLoadFormIDMap *GetFormIDMap() const { return &FormIDMap; }
    BGSSaveLoadFormIDMap *GetWorldspaceFormIDMap() { return &WorldspaceFormIDMap; }
    const BGSSaveLoadFormIDMap *GetWorldspaceFormIDMap() const { return &WorldspaceFormIDMap; }
    BGSSaveLoadHistory *GetHistory() { return &History; }
    const BGSSaveLoadHistory *GetHistory() const { return &History; }
    BGSReconstructFormsInAllFilesMap *GetReconstructFormsMap() { return &ReconstructForms; }
    const BGSReconstructFormsInAllFilesMap *GetReconstructFormsMap() const { return &ReconstructForms; }
    unsigned int GetConvertedFormID(unsigned int aFormID) const;
    unsigned char GetCurrentMinorVersion();

    bool SetGlobalAllowChanges(bool abValue) {
        bool bPrevious = (iGlobalFlags & GLOBAL_DISALLOW_CHANGES) ? false : true;
        if (!abValue)
            iGlobalFlags |= GLOBAL_DISALLOW_CHANGES;
        else
            iGlobalFlags &= ~GLOBAL_DISALLOW_CHANGES;
        return bPrevious;
    }

    bool GetGlobalAllowChanges() const { return (iGlobalFlags & GLOBAL_DISALLOW_CHANGES) ? false : true; }

    void SetDeferInitForms(bool abValue) {
        if (abValue)
            iGlobalFlags |= GLOBAL_DEFER_INIT_FORMS;
        else
            iGlobalFlags &= ~GLOBAL_DEFER_INIT_FORMS;
    }

    bool GetDeferInitForms() const { return (iGlobalFlags & GLOBAL_DEFER_INIT_FORMS) ? true : false; }

    void SetSaveGameLoading(bool abValue) {
        if (abValue)
            iGlobalFlags |= GLOBAL_SAVEGAME_LOADING;
        else
            iGlobalFlags &= ~GLOBAL_SAVEGAME_LOADING;
    }

    bool GetSaveGameLoading() const { return (iGlobalFlags & GLOBAL_SAVEGAME_LOADING) ? true : false; }

    void SetSaveGameSaving(bool abValue) {
        if (abValue)
            iGlobalFlags |= GLOBAL_SAVEGAME_SAVING;
        else
            iGlobalFlags &= ~GLOBAL_SAVEGAME_SAVING;
    }

    bool GetSaveGameSaving() const { return (iGlobalFlags & GLOBAL_SAVEGAME_SAVING) ? true : false; }

    void SetInitingForms(bool abValue) {
        if (abValue)
            iGlobalFlags |= GLOBAL_INITING_FORMS;
        else
            iGlobalFlags &= ~GLOBAL_INITING_FORMS;
    }

    bool GetInitingForms() const { return (iGlobalFlags & GLOBAL_INITING_FORMS) ? true : false; }

    void SetPositioningPlayerCharacter(bool abValue) {
        if (abValue)
            iGlobalFlags |= GLOBAL_POSITIONING_PLAYER;
        else
            iGlobalFlags &= ~GLOBAL_POSITIONING_PLAYER;
    }

    bool GetPositioningPlayerCharacter() const { return (iGlobalFlags & GLOBAL_POSITIONING_PLAYER) ? true : false; }

    void SetPlayerLocationInvalid(bool abValue) {
        if (abValue)
            iGlobalFlags |= GLOBAL_PLAYER_LOCATION_INVALID;
        else
            iGlobalFlags &= ~GLOBAL_PLAYER_LOCATION_INVALID;
    }

    bool GetPlayerLocationInvalid() const { return (iGlobalFlags & GLOBAL_PLAYER_LOCATION_INVALID) ? true : false; }

    bool SetThreadAllowChanges(bool abValue) {
        bool bPrevious = (iThreadSpecificFlags & THREAD_SPECIFIC_DISALLOW_CHANGES) ? false : true;
        if (!abValue)
            iThreadSpecificFlags |= THREAD_SPECIFIC_DISALLOW_CHANGES;
        else
            iThreadSpecificFlags &= ~THREAD_SPECIFIC_DISALLOW_CHANGES;
        return bPrevious;
    }

    bool GetThreadAllowChanges() const { return (iThreadSpecificFlags & THREAD_SPECIFIC_DISALLOW_CHANGES) ? false : true; }

    void SetLoadingMovedRefs(bool abValue) {
        if (abValue)
            iThreadSpecificFlags |= THREAD_SPECIFIC_LOADING_MOVED_REFS;
        else
            iThreadSpecificFlags &= ~THREAD_SPECIFIC_LOADING_MOVED_REFS;
    }

    bool GetLoadingMovedRefs() const { return (iThreadSpecificFlags & THREAD_SPECIFIC_LOADING_MOVED_REFS) ? true : false; }

    void SetReconstructingForms(bool abValue) {
        if (abValue)
            iThreadSpecificFlags |= THREAD_SPECIFIC_RECONSTRUCTING_FORMS;
        else
            iThreadSpecificFlags &= ~THREAD_SPECIFIC_RECONSTRUCTING_FORMS;
    }

    bool GetReconstructingForms() const { return (iThreadSpecificFlags & THREAD_SPECIFIC_RECONSTRUCTING_FORMS) ? true : false; }

    bool SetLoadingSaveData(bool abValue) {
        bool bPrevious = (iThreadSpecificFlags & THREAD_SPECIFIC_LOADING_SAVE_DATA) ? true : false;
        if (abValue)
            iThreadSpecificFlags |= THREAD_SPECIFIC_LOADING_SAVE_DATA;
        else
            iThreadSpecificFlags &= ~THREAD_SPECIFIC_LOADING_SAVE_DATA;
        return bPrevious;
    }

    bool GetLoadingSaveData() const { return (iThreadSpecificFlags & THREAD_SPECIFIC_LOADING_SAVE_DATA) ? true : false; }
    bool GetAllowChanges() const { return GetThreadAllowChanges() && GetGlobalAllowChanges(); }
    void ClearSubBuffersForForm(TESForm *apForm);
    void QueueMoveToEditorLocation(TESObjectREFR &arRef);
protected:
    void SaveGame(BGSSaveLoadFile *apFile, bool aCompress);
    bool LoadGame(BGSSaveLoadFile *apFile, bool abIgnoreMissingContent, BSScrapArray<BSFixedString> &arMissingFilesA);
    void SavePluginList(BGSSaveLoadFile *apFile);
    bool LoadPluginList(BGSSaveLoadFile *apFile, BSScrapArray<BSFixedString> &arMissingFilesA);
    unsigned int CheckInitialData(BGSSaveLoadFile *apFile, BGSLoadFormData *apLoadFormData, BGSSaveLoadFormIDMap *apOldFormIDMap);
    bool HandleUnrevertibleChanges(TESForm *&arpForm, BGSChangeFlags aiUnrevertibleChanges, bool abRevertOnly);
    void QueueInitPackageLocations(Actor *apActor);
    void CancelInitPackageLocations(Actor *apActor);
    void PerformQueuedInitPackageLocations();
    void PerformQueuedMoveToEditorLocations();
    void PageUnloadedFormBuffers() const;
    BGSSaveLoadChangesMap *GetChangesMap() const { return pChangesMap; }
    static __declspec(thread) unsigned int iThreadSpecificFlags;
    TESFileCollection SavedFiles;
    BGSSaveLoadFormIDMap WorldspaceFormIDMap;
    BSTHashMap<unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTDefaultScatterTable> QueuedInitPackageLocationsActorMap;
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> QueuedMoveToEditorLocationArray;
    BGSSaveLoadReferencesMap ReferencesMap;
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> ChangedFormIDMap;
    BGSReconstructFormsInAllFilesMap ReconstructForms;
    BGSSaveLoadQueuedSubBufferMap QueuedSubBuffersMap;
    BGSSaveLoadFormIDMap FormIDMap;
    BGSSaveLoadHistory History;
    BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator> FormDataArray;
    BGSSaveLoadChangesMap *pChangesMap;
    BGSSaveLoadChangesMap *pOldChangesMap;
    unsigned int iGlobalFlags;
    unsigned char cCurrentMinorVersion;
    BSFixedString SavedGameVersion;
};
