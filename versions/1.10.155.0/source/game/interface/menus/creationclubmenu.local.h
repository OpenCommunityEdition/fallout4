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
namespace BSPlatform { class BSCreation; }
namespace CreationClub { class DownloadedTextureData; }

namespace CreationClub {

struct DownloadCreationData {
    DownloadCreationData(Scaleform::GFx::Value & creation);
    Scaleform::GFx::Value Creation;  // 0x0
};

enum INIT_STATE : unsigned int {
    IS_NONE,
    IS_LOADING,
    IS_COMPLETE,
};

enum CUSTOM_CATEGORIES : unsigned int {
    CC_FEATURED,
    CC_NEED_UPDATES,
    CC_PURCHASED,
    CC_CUSTOM_COUNT,
};

enum IMAGE_LOAD_STATE : unsigned int {
    ILS_NOT_LOADED,
    ILS_DOWNLOADING,
    ILS_DOWNLOADED,
    ILS_DISPLAYED,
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
    CreationClub::DownloadedTextureData::USAGE GetUsage() const;
    unsigned int GetAge();
    void SetTexture(NiTexture * apNewTexture);
    static CreationClub::DownloadedTextureData * GetBestDataToUse(CreationClub::DownloadedTextureData * apData1, CreationClub::DownloadedTextureData * apData2);
    bool IsTextureNameMatch(const char * astrTextureName);
    static void ClearAgeCounter();
private:
    static unsigned int _AgeCounter_S;
    BSScaleformExternalTexture _SFTexture;  // 0x0
    CreationClub::DownloadedTextureData::USAGE _Usage;  // 0x18
    unsigned int _UserCount;  // 0x1c
    unsigned int _CurrAge;  // 0x20
};

struct AsyncModRequest {
    virtual ~AsyncModRequest();
    AsyncModRequest(CreationClub::ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char * aAffectedContent);
    unsigned __int64 _ID;  // 0x8
    CreationClub::ASYNC_REQUEST_TYPE _Type;  // 0x10
    BSPlatform::BNetResult _Result;  // 0x14
    const char * _AffectedContentID;  // 0x18
};

struct CreationListRequest : public CreationClub::AsyncModRequest {
    CreationListRequest(CreationClub::ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char * aAffectedContent);
    virtual ~CreationListRequest();
    BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> _ReturnedContentList;  // 0x20
};

struct BundleChildrenRequest : public CreationClub::CreationListRequest {
    BundleChildrenRequest(CreationClub::ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char * aAffectedContent);
    virtual ~BundleChildrenRequest();
    BSPlatform::BSCreation _Owner;  // 0x38
};

struct CategorySearchRequest : public CreationClub::CreationListRequest {
    CategorySearchRequest(CreationClub::ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char * aAffectedContent);
    virtual ~CategorySearchRequest();
    unsigned int _QueriedCategory;  // 0x38
};

struct GetCreationRequest : public CreationClub::AsyncModRequest {
    GetCreationRequest(CreationClub::ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char * aAffectedContent);
    virtual ~GetCreationRequest();
    BSStringT<char, -1, DynamicMemoryManagementPol> _CreationID;  // 0x20
    BSPlatform::BSCreation _Creation;  // 0x30
    int _CurrentVersion;  // 0x138
};

struct GetIntRequest : public CreationClub::AsyncModRequest {
    GetIntRequest(CreationClub::ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char * aAffectedContent);
    virtual ~GetIntRequest();
    int _Value;  // 0x20
};

struct DownloadImageRequest : public CreationClub::AsyncModRequest {
    enum TEXTURE_LOAD_STATE : unsigned int {
        TLS_NOT_LOADED,
        TLS_LOADING,
        TLS_LOADED,
        TLS_LOAD_FAIL,
        TLS_CANCELLED,
    };
    DownloadImageRequest(CreationClub::ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char * aAffectedContent);
    virtual ~DownloadImageRequest();
    BSStringT<char, -1, DynamicMemoryManagementPol> _ImageURL;  // 0x20
    unsigned char * _ImageBuffer;  // 0x30
    unsigned int _ImageSize;  // 0x38
    CreationClub::DownloadImageRequest::TEXTURE_LOAD_STATE _LoadState;  // 0x3c
};

struct StringStringRequest : public CreationClub::AsyncModRequest {
    StringStringRequest(CreationClub::ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char * aAffectedContent);
    virtual ~StringStringRequest();
    BSStringT<char, -1, DynamicMemoryManagementPol> _Value1;  // 0x20
    BSStringT<char, -1, DynamicMemoryManagementPol> _Value2;  // 0x30
};

struct SavedGFxValueRequest : public CreationClub::AsyncModRequest {
    SavedGFxValueRequest(CreationClub::ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, Scaleform::GFx::Value value, const char * aAffectedContent);
    virtual ~SavedGFxValueRequest();
    Scaleform::GFx::Value _Value;  // 0x20
};

struct DownloadCreationRequest : public CreationClub::AsyncModRequest {
    DownloadCreationRequest(CreationClub::ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char * aAffectedContent);
    virtual ~DownloadCreationRequest();
    BSStringT<char, -1, DynamicMemoryManagementPol> _DownloadedFilepath;  // 0x20
};

struct CreationChanged_ConfirmResetCallback : public IMessageBoxCallback {
    CreationChanged_ConfirmResetCallback();
    virtual void operator()(char acButtonPressed);
};

}  // namespace CreationClub

struct PurchaseCredits_ConfirmCallback : public IMessageBoxCallback {
    PurchaseCredits_ConfirmCallback();
    virtual void operator()(char);
};
