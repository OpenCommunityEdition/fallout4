#pragma once
#include "bscore/bstsingleton.h"
#include "bsmenu/bsscaleformexternaltexture.h"
#include "game/savegame/bgssaveloaddefines.h"
#include "scaleform/gfx/gfx_player.h"

class BGSSaveLoadFileEntry;
class UISaveLoadManager;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace Scaleform { namespace GFx { class Movie; }}

class UISaveLoadManager : public BSTSingletonSDM<UISaveLoadManager, BSTSingletonSDMOpStaticBuffer> {
public:
    enum UI_SAVE_DEVICE_ERROR {
        UISD_SUCCESS,
        UISD_CANT_ACCESS,
        UISD_DEVICE_FULL,
    };
    virtual ~UISaveLoadManager();
    UISaveLoadManager();
    void Initialize();
    void Shutdown();
    void ResetSaveList();
    bool PerformSaveValidityChecks(void (*apWinCallback)(), void (*apFailCallback)());
    bool IsSaveValid(int aiSaveIndex);
    UISaveLoadManager::UI_SAVE_DEVICE_ERROR CanSaveOnCurrentDevice();
    void SetSaveLoadListParams(const Scaleform::GFx::Value & arEntryList, unsigned char abyBatchSize);
    void StartSaveLoadListLoading(Scaleform::GFx::Movie * apMovie, Scaleform::GFx::Value & arPanelObj, bool aSetRecentCharacter);
    void UpdateSaveLoadListLoading(Scaleform::GFx::Movie &, Scaleform::GFx::Value &, bool);
    bool QLoadingSaveList() const;
    void FillCharacterList(Scaleform::GFx::Movie & arMovie, Scaleform::GFx::Value & arEntryList);
    void RemoveCharacterID(unsigned __int64 aID);
    void SetCurrentCharacter(unsigned __int64 aCurrentID);
    unsigned __int64 GetContinueCharacter() const;
    void SaveNewGame();
    void OverwriteSave(unsigned int auiSaveIndex);
    void LoadSavedGame(unsigned int auiSaveIndex);
    bool ContinueLastSavedGame();
    void DeleteSave(int aiSaveIndex);
    bool PrepSaveGameScreenshot(int aiSaveIndex, Scaleform::GFx::Value & arSaveEntry, UI_SCREENSHOT_TYPE aShotType);
    void SetPlayWithoutSaving(bool val);
protected:
    bool ParseDateString(BGSSaveLoadFileEntry * apSaveEntry, BSStringT<char, -1, DynamicMemoryManagementPol> & arOutString) const;
    void QueueLoadGame(BGSSaveLoadFileEntry * apSaveEntry);
    BSScaleformExternalTexture ScreenshotTexture[1];  // 0x10
    Scaleform::GFx::Value SaveLoadEntryList;  // 0x28
    unsigned int uiCurrIndex;  // 0x48
    unsigned __int64 uiLastBatchUpdateTime;  // 0x50
    unsigned char byBatchSize;  // 0x58
    bool bLoadingSaves;  // 0x59
    bool bPlayWithoutSaving;  // 0x5a
    bool bSaveLoadEntryListInitialized;  // 0x5b
};
