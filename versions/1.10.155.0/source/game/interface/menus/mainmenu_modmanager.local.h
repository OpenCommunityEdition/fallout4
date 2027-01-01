#pragma once
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bsmenu/bsscaleformexternaltexture.h"
#include "bsplatform/bsusercontent.h"
#include "game/gameenums.h"
#include "game/interface/uimessagedata.h"
#include "scaleform/gfx/gfx_player.h"

class BSTArrayHeapAllocator;
class NiTexture;
template <class T, int U> class DynamicMemoryManagementPol;
namespace BSPlatform { class BSUserContent; }
namespace ModManager { class DownloadedTextureData; }

namespace ModManager {

enum INIT_STATE : unsigned int {
    IS_NONE,
    IS_LOADING,
    IS_COMPLETE,
};

enum CUSTOM_CATEGORIES : unsigned int {
    CC_FEATURED,
    CC_SEARCH_RESULTS,
    CC_NEED_UPDATES,
    CC_SUBSCRIBED,
    CC_FAVORITES,
    CC_AUTHORED,
    CC_MOST_POP_TODAY,
    CC_MOST_POP_WEEK,
    CC_MOST_POP_MONTH,
    CC_MOST_POP_ALL,
    CC_HIGHEST_RATED_TODAY,
    CC_HIGHEST_RATED_WEEK,
    CC_HIGHEST_RATED_MONTH,
    CC_HIGHEST_RATED_ALL,
    CC_MOST_FAVORITES_TODAY,
    CC_MOST_FAVORITES_WEEK,
    CC_MOST_FAVORITES_MONTH,
    CC_MOST_FAVORITES_ALL,
    CC_LATEST,
    CC_CUSTOM_COUNT,
};

enum IMAGE_LOAD_STATE : unsigned int {
    ILS_NOT_LOADED,
    ILS_DOWNLOADING,
    ILS_DOWNLOADED,
};

class DownloadedTextureData {
public:
    enum USAGE : unsigned int {
        U_IN_USE,
        U_LOADING,
        U_CACHED,
        U_NOT_IN_USE,
    };
    DownloadedTextureData();
    void RegisterUse();
    void UnregisterUse();
    void PrepareToUse();
    void FreeTexture();
    ModManager::DownloadedTextureData::USAGE GetUsage() const;
    unsigned int GetAge();
    void SetTexture(NiTexture * apNewTexture);
    static ModManager::DownloadedTextureData * GetBestDataToUse(ModManager::DownloadedTextureData * apData1, ModManager::DownloadedTextureData * apData2);
    bool IsTextureNameMatch(const char * astrTextureName);
    static void ClearAgeCounter();
private:
    static unsigned int _AgeCounter_S;
    BSScaleformExternalTexture _SFTexture;  // 0x0
    ModManager::DownloadedTextureData::USAGE _Usage;  // 0x18
    unsigned int _UserCount;  // 0x1c
    unsigned int _CurrAge;  // 0x20
};

struct AsyncModRequest {
    virtual ~AsyncModRequest();
    AsyncModRequest(ModManager::ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char * aAffectedContent);
    unsigned __int64 _ID;  // 0x8
    ModManager::ASYNC_REQUEST_TYPE _Type;  // 0x10
    BSPlatform::BNetResult _Result;  // 0x14
    const char * _AffectedContentID;  // 0x18
};

struct DownloadModRequest : public ModManager::AsyncModRequest {
    DownloadModRequest(ModManager::ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char * aAffectedContent);
    virtual ~DownloadModRequest();
    BSStringT<char, -1, DynamicMemoryManagementPol> _DownloadedFilepath;  // 0x20
};

struct CategorySearchRequest : public ModManager::AsyncModRequest {
    CategorySearchRequest(ModManager::ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char * aAffectedContent);
    virtual ~CategorySearchRequest();
    unsigned int _QueriedCategory;  // 0x20
    BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> _ReturnedContentList;  // 0x28
};

struct GetDetailsRequest : public ModManager::AsyncModRequest {
    GetDetailsRequest(ModManager::ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char * aAffectedContent);
    virtual ~GetDetailsRequest();
    BSPlatform::BSUserContent _ContentUGC;  // 0x20
    int _CurrentVersion;  // 0x178
};

struct GetDependencyRequest : public ModManager::GetDetailsRequest {
    GetDependencyRequest(ModManager::ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, BSPlatform::BSUserContent dependentMod, const char * aAffectedContent);
    virtual ~GetDependencyRequest();
    BSPlatform::BSUserContent _DependentMod;  // 0x180
};

struct DownloadImageRequest : public ModManager::AsyncModRequest {
    enum TEXTURE_LOAD_STATE : unsigned int {
        TLS_NOT_LOADED,
        TLS_LOADING,
        TLS_LOADED,
        TLS_LOAD_FAIL,
        TLS_CANCELLED,
    };
    DownloadImageRequest(ModManager::ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char * aAffectedContent);
    virtual ~DownloadImageRequest();
    BSStringT<char, -1, DynamicMemoryManagementPol> _ImageURL;  // 0x20
    unsigned char * _ImageBuffer;  // 0x30
    unsigned int _ImageSize;  // 0x38
    ModManager::DownloadImageRequest::TEXTURE_LOAD_STATE _LoadState;  // 0x3c
};

struct SavedGFxValueRequest : public ModManager::AsyncModRequest {
    SavedGFxValueRequest(ModManager::ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, Scaleform::GFx::Value value, const char * aAffectedContent);
    virtual ~SavedGFxValueRequest();
    Scaleform::GFx::Value _Value;  // 0x20
};

struct GetIntRequest : public ModManager::AsyncModRequest {
    GetIntRequest(ModManager::ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char * aAffectedContent);
    virtual ~GetIntRequest();
    int _Value;  // 0x20
};

struct StringStringRequest : public ModManager::AsyncModRequest {
    StringStringRequest(ModManager::ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char * aAffectedContent);
    virtual ~StringStringRequest();
    BSStringT<char, -1, DynamicMemoryManagementPol> _Value1;  // 0x20
    BSStringT<char, -1, DynamicMemoryManagementPol> _Value2;  // 0x30
};

struct ModsChanged_ConfirmResetCallback : public IMessageBoxCallback {
    ModsChanged_ConfirmResetCallback();
    virtual void operator()(char acButtonPressed);
};

struct ReportMod_CategoryCallback : public IMessageBoxCallback {
    ReportMod_CategoryCallback(Scaleform::GFx::Value & aReportMod);
    virtual void operator()(char acButtonPressed);
    Scaleform::GFx::Value reportMod;  // 0x10
};

struct ReportMod_ConfirmCallback : public IMessageBoxCallback {
    ReportMod_ConfirmCallback(Scaleform::GFx::Value & aReportMod);
    virtual void operator()(char acButtonPressed);
    Scaleform::GFx::Value reportMod;  // 0x10
};

struct DeleteMod_ConfirmCallback : public IMessageBoxCallback {
    DeleteMod_ConfirmCallback(Scaleform::GFx::Value & aDeleteMod);
    virtual void operator()(char acButtonPressed);
    Scaleform::GFx::Value deleteMod;  // 0x10
};

struct DeleteLibraryMod_ConfirmCallback : public IMessageBoxCallback {
    DeleteLibraryMod_ConfirmCallback(Scaleform::GFx::Value & aDeleteMod);
    virtual void operator()(char acButtonPressed);
    Scaleform::GFx::Value deleteMod;  // 0x10
};

struct DeleteAllMods_ConfirmCallback : public IMessageBoxCallback {
    DeleteAllMods_ConfirmCallback();
    virtual void operator()(char acButtonPressed);
};

struct CloseModManager_ConfirmCallback : public IMessageBoxCallback {
    CloseModManager_ConfirmCallback();
    virtual void operator()(char acButtonPressed);
};

}  // namespace ModManager

namespace `anonymous-namespace' {

enum SWF_CODE_FUNCS {
    SCF_INIT_CREAION_CLUB,
    SCF_CONFIRM_CLOSE,
    SCF_ATTEMPT_CLOSE,
    SCF_START_EDIT_TEXT,
    SCF_END_EDIT_TEXT,
    SCF_ON_LOGIN_OPEN,
    SCF_ON_LOGIN_CLOSE,
    SCF_ATTEMPT_LOGIN,
    SCF_POPULATE_EULA,
    SCF_ACCEPT_LEGAL_DOC,
    SCF_CREATE_QUICK_ACCT,
    SCF_ENTER_DETAILS_SCREEN,
    SCF_ENTER_CREDITS_SCREEN,
    SCF_PURCHASE_MOD,
    SCF_PLAY_CANCEL_SOUND,
    SCF_PLAY_OK_SOUND,
    SCF_PLAY_FOCUS_SOUND,
    SCF_PLAY_TAB_LEFT_SOUND,
    SCF_PLAY_TAB_RIGHT_SOUND,
    SCF_PLAY_POPUP_SOUND,
    SCF_LOAD_THUMBNAIL,
    SCF_UNREGISTER_IMAGE,
    SCF_ON_DISPLAY_IMAGE,
    SCF_DOWNLOAD_CREATION,
};

}  // namespace `anonymous-namespace'
