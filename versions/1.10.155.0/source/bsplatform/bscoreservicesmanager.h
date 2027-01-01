#pragma once
#include <functional>
#include "bscore/bsstring.h"
#include "bsplatform/bsplatformenums.h"
#include "game/gameenums.h"

template <class T, int U> class DynamicMemoryManagementPol;
namespace BSPlatform { class BSBethesdaPlatform; struct BSExternalServerStatusInfo; }
namespace bnet { class HttpResponseInfo; template <class T> class UniquePtr; }
namespace bnet { namespace CMS { class Message; }}
namespace bnet { namespace Status { class ExtServerStatusResult; }}
namespace bnet { namespace _impl { template <class T, int U, int V, class W> class FixedVector; template <class T> class StdAllocator; }}

namespace BSPlatform {

class BSCoreServicesManager {
public:
    BSCoreServicesManager(BSPlatform::BSBethesdaPlatform * apParent);
    ~BSCoreServicesManager();
    void Initialize(int aiMotdProductId);
    void Shutdown();
    void Update();
    bool IsPlatformInitialized() const;
    BSPlatform::BNetResult GetMOTD(BSStringT<char, -1, DynamicMemoryManagementPol> & arMessageOut);
    unsigned __int64 GetMOTDAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)> aCallback);
    BSPlatform::BNetResult GetMOTDCached(BSStringT<char, -1, DynamicMemoryManagementPol> & arMessageOut) const;
    BSPlatform::BNetResult GetExternalServerStatus(BSPlatform::BSExternalServerStatusInfo & arStatusInfoOut);
    unsigned __int64 GetExternalServerStatusAsync(std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &)> aCallback);
    void InitFakeSteamPurchase(BSPlatform::Steam::Dev::CcPackType aCcPackType);
    void FinalizeFakeSteamPurchase();
private:
    void OnGetMOTD(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message> > > && aupResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    void OnGetExternalServerStatus(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::Status::ExtServerStatusResult> && aupResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & arHttpResponseInfo);
    BSPlatform::BSBethesdaPlatform * pParent;  // 0x0
    int iMotdProductId;  // 0x8
    BSStringT<char, -1, DynamicMemoryManagementPol> sCachedMotdMessage;  // 0x10
};

}  // namespace BSPlatform
