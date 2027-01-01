// The inline functions and templates of headers that the original's compiler wrote out for BSCoreServicesManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSPlatform { struct __declspec(dllexport) BSExternalServerStatusInfo; }
namespace bnet { namespace CMS { class __declspec(dllexport) Message; } }
#ifdef BETAVERSION
namespace bnet { namespace CustomData { class __declspec(dllexport) Value; } }
namespace bnet { namespace CustomData { class __declspec(dllexport) ObjectValue; } }
namespace bnet { class __declspec(dllexport) Query; }
namespace bnet { class __declspec(dllexport) Url; }
#endif

#include <functional>
#include <vector>
#include <xmemory0>
#include <xtr1common>
#include "bscore/bscoremath.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bsplatform/bsasyncrequest.h"
#include "bsplatform/bscoreservicesmanager.h"
#include "bsplatform/bsplatformdefs.h"
#include "bsplatform/bsplatformenums.h"
#include "game/gameenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/arrayview.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/asyncoperationproxy.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/basecallback.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/callbackbind.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/callbackfactory.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/cms/cmsmessage.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/iterator.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/memory.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/stdallocator.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/uniqueptrfactory.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/network/httpresponseinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/status/extserverstatusresult.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"
#ifdef BETAVERSION
#include <xutility>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/customdata/customdatavalue.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/network/query.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/network/url.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bnet::UniquePtr<bnet::BaseCallback>::UniquePtr(bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>> &&, void **);
template bnet::UniquePtr<bnet::BaseCallback>::UniquePtr(bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>> &&, void **);
template void * bnet::_impl::Memory::AllocateInstance<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>();
template void * bnet::_impl::Memory::AllocateInstance<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>();
template bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>> bnet::_impl::UniquePtrFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> *);
template bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>> bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>, bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> const &>(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> const &);
template bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>> bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>, bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> &&);
template bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>> bnet::_impl::UniquePtrFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> *);
template bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>> bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>, bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> const &>(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> const &);
template bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>> bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>, bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> &&);
template void bnet::_impl::Memory::DeallocateInstance<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>>(bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo> *);
template void bnet::_impl::Memory::DeallocateInstance<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>>(bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo> *);
template void bnet::_impl::Memory::DeallocateInstance<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> *);
template void bnet::_impl::Memory::DeallocateInstance<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> *);
template void bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>::DefaultData<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>>();
template void bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>::DefaultData<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>>();
template void bnet::_impl::Memory::Delete<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>>(bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo> *);
template void bnet::_impl::Memory::Delete<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>>(bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo> *);
template void bnet::_impl::Memory::Delete<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> *);
template void bnet::_impl::Memory::Delete<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> *);
template void bnet::_impl::Memory::Deleter<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>>(bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo> *);
template void bnet::_impl::Memory::Deleter<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>>(bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo> *);
template void bnet::_impl::Memory::Deleter<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> *);
template void bnet::_impl::Memory::Deleter<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> *);
template bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> * bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>, bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> const &>(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> const &);
template bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> * bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>, bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> &&);
template bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> * bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>, bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> const &>(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> const &);
template bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> * bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>, bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> &&);
template bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>> bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>::StaticCast<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>(bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>> &&, void (*)(bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo> *));
template bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>> bnet::_impl::UniquePtrFactory::StaticCast<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>(bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>> &&);
template bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>> bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>::StaticCast<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>(bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>> &&, void (*)(bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo> *));
template bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>> bnet::_impl::UniquePtrFactory::StaticCast<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>(bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>> &&);
template bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> const & std::forward<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> const &>(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> const &);
template bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> const & std::forward<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> const &>(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> const &);
template bnet::_impl::FixedVector<bnet::Status::ExtServerStatusResult::StatusEntry, 4, 1, bnet::_impl::StdAllocator<bnet::Status::ExtServerStatusResult::StatusEntry>> const & std::forward<bnet::_impl::FixedVector<bnet::Status::ExtServerStatusResult::StatusEntry, 4, 1, bnet::_impl::StdAllocator<bnet::Status::ExtServerStatusResult::StatusEntry>> const &>(bnet::_impl::FixedVector<bnet::Status::ExtServerStatusResult::StatusEntry, 4, 1, bnet::_impl::StdAllocator<bnet::Status::ExtServerStatusResult::StatusEntry>> const &);
template bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> && std::forward<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> &);
template bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> && std::forward<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> &);
template std::function<void (BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSExternalServerStatusInfo const &)> && std::forward<std::function<void (BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSExternalServerStatusInfo const &)>>(std::function<void (BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSExternalServerStatusInfo const &)> &);
template bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo> && std::move<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo> &>(bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo> &);
template bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo> && std::move<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo> &>(bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo> &);
template bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> && std::move<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> &>(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> &);
template bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> && std::move<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> &>(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> &);
template bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>> && std::move<bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>> &>(bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>> &);
template bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>> && std::move<bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>> &>(bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>> &);
template bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>> && std::move<bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>> &>(bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>> &);
template bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>> && std::move<bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>> &>(bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>> &);
template bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>> && std::move<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>> &>(bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>> &);
template bnet::UniquePtr<bnet::Status::ExtServerStatusResult> && std::move<bnet::UniquePtr<bnet::Status::ExtServerStatusResult> &>(bnet::UniquePtr<bnet::Status::ExtServerStatusResult> &);
template std::function<void (BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSExternalServerStatusInfo const &)> && std::move<std::function<void (BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSExternalServerStatusInfo const &)> &>(std::function<void (BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSExternalServerStatusInfo const &)> &);
template unsigned __int64 bnet::_impl::size<bnet::_impl::FixedVector<bnet::Status::ExtServerStatusResult::StatusEntry, 4, 1, bnet::_impl::StdAllocator<bnet::Status::ExtServerStatusResult::StatusEntry>> const &>(bnet::_impl::FixedVector<bnet::Status::ExtServerStatusResult::StatusEntry, 4, 1, bnet::_impl::StdAllocator<bnet::Status::ExtServerStatusResult::StatusEntry>> const &);
template bnet::ArrayView<bnet::Status::ExtServerStatusResult::StatusEntry>::ArrayView(bnet::Status::ExtServerStatusResult::StatusEntry const *, unsigned __int64);
template BSPlatform::BSAsyncRequest<std::function<void (BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSExternalServerStatusInfo const &)>>::BSAsyncRequest(bnet::AsyncOperationProxy &&, std::function<void (BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSExternalServerStatusInfo const &)> &&);
template bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>::Callback(bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo> &&);
template bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>::Callback(bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo> const &);
template bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>::Callback();
template bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>::Callback(bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo> &&);
template bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>::Callback(bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo> const &);
template bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>::Callback();
template bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>::CallbackBind(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> &&);
template bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>::CallbackBind(BSPlatform::BSCoreServicesManager &, void (BSPlatform::BSCoreServicesManager::*)(unsigned __int64, bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>> &&, bnet::BNetError, bnet::HttpResponseInfo const &));
template bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>::CallbackBind(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> const &);
template bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>::CallbackBind(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> &&);
template bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>::CallbackBind(BSPlatform::BSCoreServicesManager &, void (BSPlatform::BSCoreServicesManager::*)(unsigned __int64, bnet::UniquePtr<bnet::Status::ExtServerStatusResult> &&, bnet::BNetError, bnet::HttpResponseInfo const &));
template bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>::CallbackBind(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> const &);
template bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>>::UniquePtr(bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>> &&);
template bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>>::UniquePtr();
template bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>>::UniquePtr(bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>> &&);
template bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>>::UniquePtr();
template bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>::UniquePtr(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> *, void (*)(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> *));
template bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>::UniquePtr(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> *, void (*)(bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager> *));
template bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>::UniquePtr(bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>> &&);
template bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>::UniquePtr();
template bnet::UniquePtr<bnet::Status::ExtServerStatusResult>::UniquePtr(bnet::UniquePtr<bnet::Status::ExtServerStatusResult> &&);
template bnet::UniquePtr<bnet::Status::ExtServerStatusResult>::UniquePtr();
template std::allocator<std::_Func_class<void, BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSExternalServerStatusInfo const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator(std::allocator<std::_Func_class<void, BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSExternalServerStatusInfo const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template std::allocator<std::_Func_class<void, BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSExternalServerStatusInfo const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator();
template std::function<void (BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSExternalServerStatusInfo const &)>::function(std::function<void (BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSExternalServerStatusInfo const &)> &&);
template BSPlatform::BSAsyncRequest<std::function<void (BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSExternalServerStatusInfo const &)>>::~BSAsyncRequest();
template bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>::~Callback();
template bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>::~Callback();
template bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>::~CallbackBind();
template bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>::~CallbackBind();
template bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>>::~UniquePtr();
template bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>>::~UniquePtr();
template bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>::~UniquePtr();
template bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>::~UniquePtr();
template bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>::~UniquePtr();
template bnet::UniquePtr<bnet::Status::ExtServerStatusResult>::~UniquePtr();
template std::_Func_base<void, BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSExternalServerStatusInfo const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>> & bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>::operator=(bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>> &&);
template bnet::UniquePtr<bnet::Status::ExtServerStatusResult> & bnet::UniquePtr<bnet::Status::ExtServerStatusResult>::operator=(bnet::UniquePtr<bnet::Status::ExtServerStatusResult> &&);
template bool bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>::operator!=(void const *) const;
template bool bnet::UniquePtr<bnet::Status::ExtServerStatusResult>::operator!=(void const *) const;
template bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>> * bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>::operator->() const;
template bnet::Status::ExtServerStatusResult * bnet::UniquePtr<bnet::Status::ExtServerStatusResult>::operator->() const;
template void std::_Func_class<void, BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSExternalServerStatusInfo const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSExternalServerStatusInfo const &) const;
template bnet::UniquePtr<bnet::BaseCallback> bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>::BaseClone() const;
template bnet::UniquePtr<bnet::BaseCallback> bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>::BaseClone() const;
template void bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>::Call();
template void bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>::Call();
template bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>> bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>::Clone() const;
template bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>> bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>::Clone() const;
template bnet::BNetError bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>::GetError() const;
template bnet::BNetError bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>::GetError() const;
template struct Emit<const char * (bnet::Status::ExtServerStatusResult::StatusEntry::*)() const, &bnet::Status::ExtServerStatusResult::StatusEntry::GetName>;
template unsigned __int64 bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>::GetOperationId() const;
template unsigned __int64 bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>::GetOperationId() const;
template std::vector<bnet::CMS::Message, bnet::_impl::StdAllocator<bnet::CMS::Message>> & bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>::GetRefDynamicBuffer();
template std::vector<bnet::CMS::Message, bnet::_impl::StdAllocator<bnet::CMS::Message>> const & bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>::GetRefDynamicBuffer() const;
template std::vector<bnet::Status::ExtServerStatusResult::StatusEntry, bnet::_impl::StdAllocator<bnet::Status::ExtServerStatusResult::StatusEntry>> const & bnet::_impl::FixedVector<bnet::Status::ExtServerStatusResult::StatusEntry, 4, 1, bnet::_impl::StdAllocator<bnet::Status::ExtServerStatusResult::StatusEntry>>::GetRefDynamicBuffer() const;
template bnet::HttpResponseInfo & bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>::GetStatus();
template bnet::HttpResponseInfo & bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>::GetStatus();
template struct Emit<bnet::ArrayView<bnet::Status::ExtServerStatusResult::StatusEntry> (bnet::Status::ExtServerStatusResult::*)() const, &bnet::Status::ExtServerStatusResult::GetStatuses>;
template struct Emit<bnet::Status::ExtServerStatusResult::StatusEntry::Value (bnet::Status::ExtServerStatusResult::StatusEntry::*)() const, &bnet::Status::ExtServerStatusResult::StatusEntry::GetValue>;
template bool bnet::_impl::_detail::FixedString<char, 500, 1, 1, bnet::_impl::StdAllocator<char>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::FixedVector<bnet::Status::ExtServerStatusResult::StatusEntry, 4, 1, bnet::_impl::StdAllocator<bnet::Status::ExtServerStatusResult::StatusEntry>>::IsUsingDynamicBuffer() const;
template bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>> bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>::MakePtr();
template bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>> bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>::MakePtr();
template bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>> bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>::MakePtr();
template bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>> bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>::MakePtr();
template bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>> && bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>::MoveData();
template bnet::UniquePtr<bnet::Status::ExtServerStatusResult> && bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>::MoveData();
template bnet::CMS::Message * bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>::StaticBuffer(unsigned __int64);
template bool std::_Func_class<void, BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSExternalServerStatusInfo const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Empty() const;
template void std::_Func_class<void, BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSExternalServerStatusInfo const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Resetm(std::_Func_class<void, BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSExternalServerStatusInfo const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> &&);
template bnet::Status::ExtServerStatusResult::StatusEntry const * bnet::ArrayView<bnet::Status::ExtServerStatusResult::StatusEntry>::begin() const;
template char const * bnet::_impl::_detail::FixedString<char, 500, 1, 1, bnet::_impl::StdAllocator<char>>::c_str() const;
template char const * bnet::_impl::_detail::FixedString<char, 50, 1, 1, bnet::_impl::StdAllocator<char>>::c_str() const;
template bnet::Status::ExtServerStatusResult::StatusEntry const * bnet::_impl::FixedVector<bnet::Status::ExtServerStatusResult::StatusEntry, 4, 1, bnet::_impl::StdAllocator<bnet::Status::ExtServerStatusResult::StatusEntry>>::data() const;
template bnet::CMS::Message * std::vector<bnet::CMS::Message, bnet::_impl::StdAllocator<bnet::CMS::Message>>::data();
template bnet::Status::ExtServerStatusResult::StatusEntry const * std::vector<bnet::Status::ExtServerStatusResult::StatusEntry, bnet::_impl::StdAllocator<bnet::Status::ExtServerStatusResult::StatusEntry>>::data() const;
template bool std::vector<bnet::CMS::Message, bnet::_impl::StdAllocator<bnet::CMS::Message>>::empty() const;
template bool std::vector<bnet::Status::ExtServerStatusResult::StatusEntry, bnet::_impl::StdAllocator<bnet::Status::ExtServerStatusResult::StatusEntry>>::empty() const;
template bnet::Status::ExtServerStatusResult::StatusEntry const * bnet::ArrayView<bnet::Status::ExtServerStatusResult::StatusEntry>::end() const;
template bnet::CMS::Message & bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>::front();
template bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>> * bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>::get() const;
template bnet::Status::ExtServerStatusResult * bnet::UniquePtr<bnet::Status::ExtServerStatusResult>::get() const;
template void bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>>::reset();
template void bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>>::reset();
template void bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>::reset();
template void bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>, BSPlatform::BSCoreServicesManager>>::reset();
template void bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>::reset();
template void bnet::UniquePtr<bnet::Status::ExtServerStatusResult>::reset();
template unsigned __int64 bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>::size() const;
template unsigned __int64 bnet::_impl::FixedVector<bnet::Status::ExtServerStatusResult::StatusEntry, 4, 1, bnet::_impl::StdAllocator<bnet::Status::ExtServerStatusResult::StatusEntry>>::size() const;
template void bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>>::swap(bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message>>> &);
template void bnet::UniquePtr<bnet::Status::ExtServerStatusResult>::swap(bnet::UniquePtr<bnet::Status::ExtServerStatusResult> &);

#ifdef BETAVERSION
template bnet::UniquePtr<bnet::BaseCallback>::UniquePtr(bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo>> &&, void **);
template bnet::UniquePtr<bnet::CustomData::Value>::UniquePtr(bnet::UniquePtr<bnet::CustomData::ElementalValue<3>> &&, void **);
template bnet::UniquePtr<bnet::CustomData::Value>::UniquePtr(bnet::UniquePtr<bnet::CustomData::FixedStringValue<128>> &&, void **);
template bnet::UniquePtr<bnet::CustomData::Value>::UniquePtr(bnet::UniquePtr<bnet::CustomData::NumericValue<3>> &&, void **);
template bool std::operator==<bnet::_impl::StdAllocator<wchar_t>, bnet::_impl::StdAllocator<wchar_t>>(std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t>> const &, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t>> const &);
template bool std::operator==<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>(std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>> const &, std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>> const &);
template bool std::operator!=<bnet::_impl::StdAllocator<wchar_t>, bnet::_impl::StdAllocator<wchar_t>>(std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t>> const &, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t>> const &);
template bool std::operator!=<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>, std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>(std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>> const &, std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>> const &);
template bnet::CustomData::ObjectValue & bnet::CustomData::ObjectValue::AddMember<int>(char const *);
template void * bnet::_impl::Memory::AllocateInstance<bnet::CustomData::ElementalValue<3>>();
template void * bnet::_impl::Memory::AllocateInstance<bnet::CustomData::FixedStringValue<128>>();
template void * bnet::_impl::Memory::AllocateInstance<bnet::CustomData::NumericValue<3>>();
template bnet::UniquePtr<bnet::CustomData::ElementalValue<3>> bnet::_impl::UniquePtrFactory::Create<bnet::CustomData::ElementalValue<3>>(bnet::CustomData::ElementalValue<3> *);
template bnet::UniquePtr<bnet::CustomData::FixedStringValue<128>> bnet::_impl::UniquePtrFactory::Create<bnet::CustomData::FixedStringValue<128>>(bnet::CustomData::FixedStringValue<128> *);
template bnet::UniquePtr<bnet::CustomData::NumericValue<3>> bnet::_impl::UniquePtrFactory::Create<bnet::CustomData::NumericValue<3>>(bnet::CustomData::NumericValue<3> *);
template void bnet::_impl::Memory::DeallocateInstance<bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo>>(bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo> *);
template void bnet::_impl::Memory::DeallocateInstance<bnet::CustomData::ElementalValue<3>>(bnet::CustomData::ElementalValue<3> *);
template void bnet::_impl::Memory::DeallocateInstance<bnet::CustomData::FixedStringValue<128>>(bnet::CustomData::FixedStringValue<128> *);
template void bnet::_impl::Memory::DeallocateInstance<bnet::CustomData::NumericValue<3>>(bnet::CustomData::NumericValue<3> *);
template void bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo>::DefaultData<bnet::UniquePtr<bnet::CustomData::Value>>();
template void bnet::_impl::Memory::Delete<bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo>>(bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo> *);
template void bnet::_impl::Memory::Delete<bnet::CustomData::ElementalValue<3>>(bnet::CustomData::ElementalValue<3> *);
template void bnet::_impl::Memory::Delete<bnet::CustomData::FixedStringValue<128>>(bnet::CustomData::FixedStringValue<128> *);
template void bnet::_impl::Memory::Delete<bnet::CustomData::NumericValue<3>>(bnet::CustomData::NumericValue<3> *);
template void bnet::_impl::Memory::Deleter<bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo>>(bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo> *);
template void bnet::_impl::Memory::Deleter<bnet::CustomData::ElementalValue<3>>(bnet::CustomData::ElementalValue<3> *);
template void bnet::_impl::Memory::Deleter<bnet::CustomData::FixedStringValue<128>>(bnet::CustomData::FixedStringValue<128> *);
template void bnet::_impl::Memory::Deleter<bnet::CustomData::NumericValue<3>>(bnet::CustomData::NumericValue<3> *);
template bnet::CustomData::ElementalValue<3> * bnet::_impl::Memory::New<bnet::CustomData::ElementalValue<3>, bnet::CustomData::ElementalValue<3> const &>(bnet::CustomData::ElementalValue<3> const &);
template bnet::CustomData::ElementalValue<3> * bnet::_impl::Memory::New<bnet::CustomData::ElementalValue<3>, bnet::CustomData::ElementalValue<3>>(bnet::CustomData::ElementalValue<3> &&);
template bnet::CustomData::FixedStringValue<128> * bnet::_impl::Memory::New<bnet::CustomData::FixedStringValue<128>, bnet::CustomData::FixedStringValue<128> const &>(bnet::CustomData::FixedStringValue<128> const &);
template bnet::CustomData::FixedStringValue<128> * bnet::_impl::Memory::New<bnet::CustomData::FixedStringValue<128>, bnet::CustomData::FixedStringValue<128>>(bnet::CustomData::FixedStringValue<128> &&);
template bnet::CustomData::NumericValue<3> * bnet::_impl::Memory::New<bnet::CustomData::NumericValue<3>, bnet::CustomData::NumericValue<3> const &>(bnet::CustomData::NumericValue<3> const &);
template bnet::CustomData::NumericValue<3> * bnet::_impl::Memory::New<bnet::CustomData::NumericValue<3>, bnet::CustomData::NumericValue<3>>(bnet::CustomData::NumericValue<3> &&);
template void bnet::_impl::Memory::PlacementDelete<wchar_t>(wchar_t *);
template bnet::CustomData::ElementalValue<3> * bnet::_impl::Memory::PlacementNew<bnet::CustomData::ElementalValue<3>, bnet::CustomData::ElementalValue<3> const &>(void *, bnet::CustomData::ElementalValue<3> const &);
template bnet::CustomData::FixedStringValue<128> * bnet::_impl::Memory::PlacementNew<bnet::CustomData::FixedStringValue<128>, bnet::CustomData::FixedStringValue<128> const &>(void *, bnet::CustomData::FixedStringValue<128> const &);
#ifndef BETAVERSION
template bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> * bnet::_impl::Memory::PlacementNew<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>(void *, bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> &&);
#endif
template bnet::CustomData::NumericValue<3> * bnet::_impl::Memory::PlacementNew<bnet::CustomData::NumericValue<3>, bnet::CustomData::NumericValue<3> const &>(void *, bnet::CustomData::NumericValue<3> const &);
template wchar_t * bnet::_impl::Memory::PlacementNew<wchar_t, wchar_t>(void *, wchar_t &&);
template bnet::CustomData::FixedStringValue<128> * bnet::CustomData::ValueCast<bnet::CustomData::FixedStringValue<128> *>(bnet::CustomData::Value *);
template bnet::CustomData::NumericValue<3> * bnet::CustomData::ValueCast<bnet::CustomData::NumericValue<3> *>(bnet::CustomData::Value *);
template bnet::CustomData::ObjectValue * bnet::CustomData::ValueCast<bnet::CustomData::ObjectValue *>(bnet::CustomData::Value *);
template bool bnet::CustomData::detail::ValueTypeCheck<bnet::CustomData::FixedStringValue<128> *>(bnet::CustomData::Value const *);
template bool bnet::CustomData::detail::ValueTypeCheck<bnet::CustomData::NumericValue<3> *>(bnet::CustomData::Value const *);
template bool bnet::CustomData::detail::ValueTypeCheck<bnet::CustomData::ObjectValue *>(bnet::CustomData::Value const *);
template void std::_Advance<wchar_t *, __int64>(wchar_t *&, __int64, std::random_access_iterator_tag);
#ifndef BETAVERSION
template void std::_Destroy_range<std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>>(bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> *, bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> *, std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>> &);
#endif
template void std::_Destroy_range<std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::CustomData::ObjectValue::Member>>>(bnet::CustomData::ObjectValue::Member *, bnet::CustomData::ObjectValue::Member *, std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::CustomData::ObjectValue::Member>> &);
template __int64 * std::_Dist_type<wchar_t *>(wchar_t *);
template void std::_Distance2<wchar_t *, __int64>(wchar_t *, wchar_t *, __int64 &, std::random_access_iterator_tag);
template void std::_Distance2<std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>, unsigned __int64>(std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>, std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>, unsigned __int64 &, std::random_access_iterator_tag);
template void std::_Distance<std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>, unsigned __int64>(std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>, std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>, unsigned __int64 &);
template bool std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>::_Equal<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>(std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>> const &) const;
#ifndef BETAVERSION
template struct Emit<unsigned __int64 (*)(int, const bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1> > > &), &std::_Alloc_max_size::_Fn<class bnet::_impl::StdAllocator<class bnet::HttpHeader<class bnet::NetString<48, 1, 1>, class bnet::NetString<4048, 1, 1>>>>>;
#endif
#ifndef BETAVERSION
template struct Emit<unsigned __int64 (*)(int, const bnet::_impl::StdAllocator<wchar_t> &), &std::_Alloc_max_size::_Fn<class bnet::_impl::StdAllocator<wchar_t>>>;
#endif
template void std::_Alloc_construct::_Fn<bnet::_impl::StdAllocator<wchar_t>, wchar_t>(std::_Wrap_int, bnet::_impl::StdAllocator<wchar_t> &, wchar_t *);
template struct Emit<void (*)(int, bnet::_impl::StdAllocator<wchar_t> &, wchar_t *), &std::_Alloc_destroy::_Fn<class bnet::_impl::StdAllocator<wchar_t>, wchar_t>>;
template std::random_access_iterator_tag std::_Iter_cat<wchar_t *>(wchar_t *const &);
template std::random_access_iterator_tag std::_Iter_cat<std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>>(std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>> const &);
template wchar_t && std::_Move<wchar_t &>(wchar_t &);
template wchar_t * std::_Move<wchar_t *, wchar_t *>(wchar_t *, wchar_t *, wchar_t *);
template wchar_t * std::_Move<wchar_t *, wchar_t *>(wchar_t *, wchar_t *, wchar_t *, std::_Scalar_ptr_iterator_tag);
#ifndef BETAVERSION
template std::_Nonscalar_ptr_iterator_tag std::_Ptr_cat<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>(bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> *, bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> *);
#endif
template std::_Nonscalar_ptr_iterator_tag std::_Ptr_cat<std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>, wchar_t *>(std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>> &, wchar_t *&);
template std::_Nonscalar_ptr_iterator_tag std::_Ptr_cat<bnet::CustomData::ObjectValue::Member, bnet::CustomData::ObjectValue::Member>(bnet::CustomData::ObjectValue::Member *, bnet::CustomData::ObjectValue::Member *);
template void std::_Rotate<wchar_t *>(wchar_t *, wchar_t *, wchar_t *, std::random_access_iterator_tag);
template void std::_Rotate<wchar_t *, __int64, wchar_t>(wchar_t *, wchar_t *, wchar_t *, __int64 *, wchar_t *);
template wchar_t * std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t>>::_Ucopy<std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>>(std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>, std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>, wchar_t *);
#ifndef BETAVERSION
template bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> * std::vector<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::_Umove<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> *>(bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> *, bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> *, bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> *);
#endif
template wchar_t * std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t>>::_Umove<wchar_t *>(wchar_t *, wchar_t *, wchar_t *);
template wchar_t * std::_Uninit_copy<std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>, wchar_t *, bnet::_impl::StdAllocator<wchar_t>>(std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>, std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>, wchar_t *, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t>> &, std::_Nonscalar_ptr_iterator_tag);
template void std::_Uninit_def_fill_n<wchar_t *, unsigned __int64, bnet::_impl::StdAllocator<wchar_t>, wchar_t>(wchar_t *, unsigned __int64, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t>> &, wchar_t *, std::_Nonscalar_ptr_iterator_tag);
template void std::_Uninit_def_fill_n<wchar_t *, unsigned __int64, bnet::_impl::StdAllocator<wchar_t>, wchar_t>(wchar_t *, unsigned __int64, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t>> &, wchar_t *, std::_Scalar_ptr_iterator_tag);
template wchar_t * std::_Uninit_move<wchar_t *, wchar_t *, bnet::_impl::StdAllocator<wchar_t>, wchar_t>(wchar_t *, wchar_t *, wchar_t *, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t>> &, wchar_t *, std::_Nonscalar_ptr_iterator_tag);
template wchar_t * std::_Uninit_move<wchar_t *, wchar_t *, bnet::_impl::StdAllocator<wchar_t>, wchar_t>(wchar_t *, wchar_t *, wchar_t *, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t>> &, wchar_t *, std::_Scalar_ptr_iterator_tag);
template wchar_t * std::_Uninitialized_copy<std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>, wchar_t *, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t>>>(std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>, std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>, wchar_t *, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t>> &);
template void std::_Uninitialized_default_fill_n<wchar_t *, unsigned __int64, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t>>>(wchar_t *, unsigned __int64, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t>> &);
#ifndef BETAVERSION
template bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> * std::_Uninitialized_move<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> *, bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> *, std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>>(bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> *, bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> *, bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> *, std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>> &);
#endif
template wchar_t * std::_Uninitialized_move<wchar_t *, wchar_t *, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t>>>(wchar_t *, wchar_t *, wchar_t *, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t>> &);
#ifndef BETAVERSION
template bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> * std::_Val_type<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> *>(bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> *);
#endif
template wchar_t * std::_Val_type<wchar_t *>(wchar_t *);
#ifndef BETAVERSION
template bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> * std::addressof<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>(bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> &);
#endif
template void std::advance<wchar_t *, __int64>(wchar_t *&, __int64);
#ifndef BETAVERSION
template void std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::construct<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>(bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> *, bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> &&);
#endif
#ifndef BETAVERSION
template void std::allocator_traits<bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::construct<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>(bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>> &, bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> *, bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> &&);
#endif
template void std::allocator_traits<bnet::_impl::StdAllocator<wchar_t>>::construct<wchar_t>(bnet::_impl::StdAllocator<wchar_t> &, wchar_t *);
template void std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t>>::construct<wchar_t, wchar_t>(wchar_t *, wchar_t &&);
template void std::allocator_traits<bnet::_impl::StdAllocator<wchar_t>>::construct<wchar_t, wchar_t>(bnet::_impl::StdAllocator<wchar_t> &, wchar_t *, wchar_t &&);
template void std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t>>::destroy<wchar_t>(wchar_t *);
template void std::allocator_traits<bnet::_impl::StdAllocator<wchar_t>>::destroy<wchar_t>(bnet::_impl::StdAllocator<wchar_t> &, wchar_t *);
template __int64 std::distance<wchar_t *>(wchar_t *, wchar_t *);
template bnet::CustomData::ElementalValue<3> const & std::forward<bnet::CustomData::ElementalValue<3> const &>(bnet::CustomData::ElementalValue<3> const &);
template bnet::CustomData::FixedStringValue<128> const & std::forward<bnet::CustomData::FixedStringValue<128> const &>(bnet::CustomData::FixedStringValue<128> const &);
template bnet::CustomData::NumericValue<3> const & std::forward<bnet::CustomData::NumericValue<3> const &>(bnet::CustomData::NumericValue<3> const &);
template bnet::CustomData::ElementalValue<3> && std::forward<bnet::CustomData::ElementalValue<3>>(bnet::CustomData::ElementalValue<3> &);
template bnet::CustomData::FixedStringValue<128> && std::forward<bnet::CustomData::FixedStringValue<128>>(bnet::CustomData::FixedStringValue<128> &);
#ifndef BETAVERSION
template bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> && std::forward<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>(bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> &);
#endif
template bnet::CustomData::NumericValue<3> && std::forward<bnet::CustomData::NumericValue<3>>(bnet::CustomData::NumericValue<3> &);
template std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t>> && std::forward<std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t>>>(std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t>> &);
template wchar_t && std::forward<wchar_t>(wchar_t &);
template std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>> std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t>>::insert<std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>>(std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>, std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>, std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>);
template void std::iter_swap<wchar_t *, wchar_t *>(wchar_t *, wchar_t *);
template std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>> std::make_move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>(std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>);
template bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo> && std::move<bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo> &>(bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo> &);
template bnet::CustomData::ElementalValue<3> && std::move<bnet::CustomData::ElementalValue<3> &>(bnet::CustomData::ElementalValue<3> &);
template bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char>> && std::move<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char>> &>(bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char>> &);
template bnet::CustomData::FixedStringValue<128> && std::move<bnet::CustomData::FixedStringValue<128> &>(bnet::CustomData::FixedStringValue<128> &);
template bnet::_impl::FixedWString<48, 1, 1, bnet::_impl::StdAllocator<wchar_t>> && std::move<bnet::_impl::FixedWString<48, 1, 1, bnet::_impl::StdAllocator<wchar_t>> &>(bnet::_impl::FixedWString<48, 1, 1, bnet::_impl::StdAllocator<wchar_t>> &);
template bnet::_impl::FixedWString<4048, 1, 1, bnet::_impl::StdAllocator<wchar_t>> && std::move<bnet::_impl::FixedWString<4048, 1, 1, bnet::_impl::StdAllocator<wchar_t>> &>(bnet::_impl::FixedWString<4048, 1, 1, bnet::_impl::StdAllocator<wchar_t>> &);
#ifndef BETAVERSION
template bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> && std::move<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> &>(bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> &);
#endif
#ifndef BETAVERSION
template bnet::NetString<48, 1, 1> && std::move<bnet::NetString<48, 1, 1> &>(bnet::NetString<48, 1, 1> &);
#endif
#ifndef BETAVERSION
template bnet::NetString<4048, 1, 1> && std::move<bnet::NetString<4048, 1, 1> &>(bnet::NetString<4048, 1, 1> &);
#endif
template bnet::CustomData::NumericValue<3> && std::move<bnet::CustomData::NumericValue<3> &>(bnet::CustomData::NumericValue<3> &);
template bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo>> && std::move<bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo>> &>(bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo>> &);
template bnet::UniquePtr<bnet::CustomData::Value> && std::move<bnet::UniquePtr<bnet::CustomData::Value> &>(bnet::UniquePtr<bnet::CustomData::Value> &);
template std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t>> && std::move<std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t>> &>(std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t>> &);
template bnet::CustomData::ObjectValue && std::move<bnet::CustomData::ObjectValue &>(bnet::CustomData::ObjectValue &);
template wchar_t && std::move<wchar_t &>(wchar_t &);
template wchar_t * std::rotate<wchar_t *>(wchar_t *, wchar_t *, wchar_t *);
template void std::swap<wchar_t>(wchar_t &, wchar_t &);
template bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo>::Callback(bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo> &&);
template bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo>::Callback(bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo> const &);
template bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo>::Callback();
template bnet::CustomData::ElementalValue<3>::ElementalValue(bnet::CustomData::ElementalValue<3> const &);
template bnet::CustomData::ElementalValue<3>::ElementalValue();
template bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char>>::FixedString(bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char>> &&);
template bnet::CustomData::FixedStringValue<128>::FixedStringValue(bnet::CustomData::FixedStringValue<128> &&);
#ifndef BETAVERSION
template bnet::_impl::FixedVector<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, 16, 1, bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::FixedVector();
#endif
template bnet::_impl::FixedWString<48, 1, 1, bnet::_impl::StdAllocator<wchar_t>>::FixedWString(bnet::_impl::FixedWString<48, 1, 1, bnet::_impl::StdAllocator<wchar_t>> &&);
template bnet::_impl::FixedWString<4048, 1, 1, bnet::_impl::StdAllocator<wchar_t>>::FixedWString(bnet::_impl::FixedWString<4048, 1, 1, bnet::_impl::StdAllocator<wchar_t>> &&);
#ifndef BETAVERSION
template bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>::HttpHeader(bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> &&);
#endif
#ifndef BETAVERSION
template bnet::NetString<48, 1, 1>::NetString(bnet::NetString<48, 1, 1> &&);
#endif
#ifndef BETAVERSION
template bnet::NetString<4048, 1, 1>::NetString(bnet::NetString<4048, 1, 1> &&);
#endif
template bnet::CustomData::NumericValue<3>::NumericValue(bnet::CustomData::NumericValue<3> const &);
template bnet::CustomData::NumericValue<3>::NumericValue();
#ifndef BETAVERSION
template bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>::StdAllocator();
#endif
template bnet::_impl::StdAllocator<bnet::CustomData::ObjectValue::Member>::StdAllocator();
template bnet::_impl::StdAllocator<wchar_t>::StdAllocator(bnet::_impl::StdAllocator<wchar_t> const &);
template bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo>>::UniquePtr(bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo>> &&);
template bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo>>::UniquePtr();
template bnet::UniquePtr<bnet::CustomData::ElementalValue<3>>::UniquePtr(bnet::CustomData::ElementalValue<3> *, void (*)(bnet::CustomData::ElementalValue<3> *));
template bnet::UniquePtr<bnet::CustomData::FixedStringValue<128>>::UniquePtr(bnet::CustomData::FixedStringValue<128> *, void (*)(bnet::CustomData::FixedStringValue<128> *));
template bnet::UniquePtr<bnet::CustomData::NumericValue<3>>::UniquePtr(bnet::CustomData::NumericValue<3> *, void (*)(bnet::CustomData::NumericValue<3> *));
template bnet::UniquePtr<bnet::CustomData::Value>::UniquePtr(bnet::UniquePtr<bnet::CustomData::Value> &&);
template bnet::UniquePtr<bnet::CustomData::Value>::UniquePtr();
#ifndef BETAVERSION
template std::_Vector_alloc<0, std::_Vec_base_types<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>>::_Vector_alloc(bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>> const &);
#endif
template std::_Vector_alloc<0, std::_Vec_base_types<wchar_t, bnet::_impl::StdAllocator<wchar_t>>>::_Vector_alloc(bnet::_impl::StdAllocator<wchar_t> const &);
template std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>::_Vector_const_iterator(wchar_t *, std::_Container_base0 const *);
template std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>::_Vector_iterator(wchar_t *, std::_Container_base0 const *);
#ifndef BETAVERSION
template std::_Vector_val<std::_Simple_types<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::_Vector_val();
#endif
template std::_Vector_val<std::_Simple_types<wchar_t>>::_Vector_val();
#ifndef BETAVERSION
template std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::_Wrap_alloc();
#endif
template std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::CustomData::ObjectValue::Member>>::_Wrap_alloc();
template std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>::move_iterator(std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>);
#ifndef BETAVERSION
template std::vector<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::vector();
#endif
template std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t>>::vector();
template bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo>::~Callback();
template bnet::CustomData::ElementalValue<3>::~ElementalValue();
template bnet::CustomData::NumericValue<3>::~NumericValue();
template bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo>>::~UniquePtr();
template bnet::UniquePtr<bnet::CustomData::ElementalValue<3>>::~UniquePtr();
template bnet::UniquePtr<bnet::CustomData::FixedStringValue<128>>::~UniquePtr();
template bnet::UniquePtr<bnet::CustomData::NumericValue<3>>::~UniquePtr();
template bnet::UniquePtr<bnet::CustomData::Value>::~UniquePtr();
template bnet::_impl::FixedWString<48, 1, 1, bnet::_impl::StdAllocator<wchar_t>> & bnet::_impl::FixedWString<48, 1, 1, bnet::_impl::StdAllocator<wchar_t>>::operator=(char const *);
template bnet::_impl::FixedWString<4048, 1, 1, bnet::_impl::StdAllocator<wchar_t>> & bnet::_impl::FixedWString<4048, 1, 1, bnet::_impl::StdAllocator<wchar_t>>::operator=(char const *);
template bnet::UniquePtr<bnet::CustomData::Value> & bnet::UniquePtr<bnet::CustomData::Value>::operator=(bnet::UniquePtr<bnet::CustomData::Value> &&);
template bool bnet::_impl::StdAllocator<wchar_t>::operator==(bnet::_impl::StdAllocator<wchar_t> const &) const;
template bool std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>::operator==(std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>> const &) const;
template bool std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>::operator!=(std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>> const &) const;
template wchar_t const & std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>::operator*() const;
template wchar_t & std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>::operator*() const;
template wchar_t && std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>::operator*() const;
template std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>> & std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>::operator++();
template std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>> & std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>::operator++();
template std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>> & std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>::operator++();
template __int64 std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>::operator-(std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>> const &) const;
template __int64 std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>::operator-(std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>> const &) const;
template std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>> std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>::operator+(__int64) const;
template std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>> & std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>::operator+=(__int64);
template std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>> & std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>::operator+=(__int64);
template void bnet::_impl::_detail::FixedString<char, 16, 1, 0, bnet::_impl::StdAllocator<char>>::Append(char const *);
template void bnet::_impl::_detail::FixedString<char, 16, 1, 0, bnet::_impl::StdAllocator<char>>::Append(char const *, unsigned __int64);
template void bnet::_impl::_detail::FixedString<char, 48, 1, 1, bnet::_impl::StdAllocator<char>>::Append(char const *, unsigned __int64);
template void bnet::_impl::_detail::FixedString<char, 4048, 1, 1, bnet::_impl::StdAllocator<char>>::Append(char const *, unsigned __int64);
template void bnet::_impl::_detail::FixedString<wchar_t, 48, 1, 1, bnet::_impl::StdAllocator<wchar_t>>::Append(wchar_t const *, unsigned __int64);
template void bnet::_impl::_detail::FixedString<wchar_t, 4048, 1, 1, bnet::_impl::StdAllocator<wchar_t>>::Append(wchar_t const *, unsigned __int64);
template void bnet::_impl::_detail::FixedString<char, 16, 1, 0, bnet::_impl::StdAllocator<char>>::Assert(bool, char const *);
template void bnet::_impl::_detail::FixedString<char, 48, 1, 1, bnet::_impl::StdAllocator<char>>::Assert(bool, char const *);
template void bnet::_impl::_detail::FixedString<char, 4048, 1, 1, bnet::_impl::StdAllocator<char>>::Assert(bool, char const *);
template void bnet::_impl::_detail::FixedString<wchar_t, 48, 1, 1, bnet::_impl::StdAllocator<wchar_t>>::Assert(bool, char const *);
template void bnet::_impl::_detail::FixedString<wchar_t, 4048, 1, 1, bnet::_impl::StdAllocator<wchar_t>>::Assert(bool, char const *);
template bnet::UniquePtr<bnet::BaseCallback> bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo>::BaseClone() const;
template bnet::CustomData::Value * bnet::CustomData::ElementalValue<3>::Clone(unsigned char *, unsigned __int64) const;
template bnet::UniquePtr<bnet::CustomData::Value> bnet::CustomData::ElementalValue<3>::Clone() const;
template bnet::CustomData::Value * bnet::CustomData::FixedStringValue<128>::Clone(unsigned char *, unsigned __int64) const;
template bnet::UniquePtr<bnet::CustomData::Value> bnet::CustomData::FixedStringValue<128>::Clone() const;
template bnet::CustomData::Value * bnet::CustomData::NumericValue<3>::Clone(unsigned char *, unsigned __int64) const;
template bnet::UniquePtr<bnet::CustomData::Value> bnet::CustomData::NumericValue<3>::Clone() const;
template bnet::BNetError bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo>::GetError() const;
template unsigned __int64 bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo>::GetOperationId() const;
#ifndef BETAVERSION
template std::vector<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>> & bnet::_impl::FixedVector<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, 16, 1, bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::GetRefDynamicBuffer();
#endif
#ifndef BETAVERSION
template std::vector<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>> const & bnet::_impl::FixedVector<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, 16, 1, bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::GetRefDynamicBuffer() const;
#endif
template std::vector<bnet::CustomData::ObjectValue::Member, bnet::_impl::StdAllocator<bnet::CustomData::ObjectValue::Member>> & bnet::_impl::FixedVector<bnet::CustomData::ObjectValue::Member, 128, 1, bnet::_impl::StdAllocator<bnet::CustomData::ObjectValue::Member>>::GetRefDynamicBuffer();
template std::vector<bnet::CustomData::ObjectValue::Member, bnet::_impl::StdAllocator<bnet::CustomData::ObjectValue::Member>> const & bnet::_impl::FixedVector<bnet::CustomData::ObjectValue::Member, 128, 1, bnet::_impl::StdAllocator<bnet::CustomData::ObjectValue::Member>>::GetRefDynamicBuffer() const;
template unsigned __int64 bnet::CustomData::ElementalValue<3>::GetRequiredPlacementBufferSize() const;
template unsigned __int64 bnet::CustomData::FixedStringValue<128>::GetRequiredPlacementBufferSize() const;
template unsigned __int64 bnet::CustomData::NumericValue<3>::GetRequiredPlacementBufferSize() const;
template bnet::HttpResponseInfo & bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo>::GetStatus();
template int bnet::CustomData::ElementalValue<3>::GetValue() const;
template char const * bnet::CustomData::FixedStringValue<128>::GetValue() const;
template bool bnet::_impl::_detail::FixedString<wchar_t, 48, 1, 1, bnet::_impl::StdAllocator<wchar_t>>::IsOverflowEnabled();
template bool bnet::_impl::_detail::FixedString<wchar_t, 4048, 1, 1, bnet::_impl::StdAllocator<wchar_t>>::IsOverflowEnabled();
#ifndef BETAVERSION
template bool bnet::_impl::FixedVector<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, 16, 1, bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::IsOverflowEnabled();
#endif
template bool bnet::_impl::_detail::FixedString<char, 48, 1, 1, bnet::_impl::StdAllocator<char>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::_detail::FixedString<char, 4000, 1, 0, bnet::_impl::StdAllocator<char>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::_detail::FixedString<char, 4048, 1, 1, bnet::_impl::StdAllocator<char>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::_detail::FixedString<wchar_t, 48, 1, 1, bnet::_impl::StdAllocator<wchar_t>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::_detail::FixedString<wchar_t, 4048, 1, 1, bnet::_impl::StdAllocator<wchar_t>>::IsUsingDynamicBuffer() const;
#ifndef BETAVERSION
template bool bnet::_impl::FixedVector<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, 16, 1, bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::IsUsingDynamicBuffer() const;
#endif
template bool bnet::_impl::FixedVector<bnet::CustomData::ObjectValue::Member, 128, 1, bnet::_impl::StdAllocator<bnet::CustomData::ObjectValue::Member>>::IsUsingDynamicBuffer() const;
template bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo>> bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo>::MakePtr();
template bnet::UniquePtr<bnet::CustomData::Value> bnet::CustomData::ElementalValue<3>::MakePtr();
template bnet::UniquePtr<bnet::CustomData::Value> bnet::CustomData::FixedStringValue<128>::MakePtr();
template bnet::UniquePtr<bnet::CustomData::Value> bnet::CustomData::NumericValue<3>::MakePtr();
template bnet::UniquePtr<bnet::CustomData::Value> && bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo>::MoveData();
template void bnet::_impl::FixedWString<48, 1, 1, bnet::_impl::StdAllocator<wchar_t>>::Set(char const *);
template void bnet::_impl::FixedWString<4048, 1, 1, bnet::_impl::StdAllocator<wchar_t>>::Set(char const *);
#ifndef BETAVERSION
template bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> * bnet::_impl::FixedVector<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, 16, 1, bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::StaticBuffer(unsigned __int64);
#endif
template bnet::CustomData::ObjectValue::Member * bnet::_impl::FixedVector<bnet::CustomData::ObjectValue::Member, 128, 1, bnet::_impl::StdAllocator<bnet::CustomData::ObjectValue::Member>>::StaticBuffer(unsigned __int64);
template bnet::_impl::FixedString<16, 1, 0, bnet::_impl::StdAllocator<char>> bnet::CustomData::ElementalValue<3>::ToString() const;
template void std::_Vector_alloc<0, std::_Vec_base_types<wchar_t, bnet::_impl::StdAllocator<wchar_t>>>::_Change_alloc(std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t>> const &);
template void std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>::_Compat(std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>> const &) const;
#ifndef BETAVERSION
template std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>> std::_Vector_alloc<0, std::_Vec_base_types<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>>::_Getal() const;
#endif
template std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::CustomData::ObjectValue::Member>> std::_Vector_alloc<0, std::_Vec_base_types<bnet::CustomData::ObjectValue::Member, bnet::_impl::StdAllocator<bnet::CustomData::ObjectValue::Member>>>::_Getal() const;
#ifndef BETAVERSION
template unsigned __int64 std::vector<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::_Grow_to(unsigned __int64) const;
#endif
template unsigned __int64 std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t>>::_Grow_to(unsigned __int64) const;
#ifndef BETAVERSION
template bool std::vector<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::_Inside(bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> const *) const;
#endif
template std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>> std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t>>::_Make_iter(std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>) const;
#ifndef BETAVERSION
template void std::vector<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::_Orphan_range(bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> *, bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> *) const;
#endif
template void std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t>>::_Orphan_range(wchar_t *, wchar_t *) const;
#ifndef BETAVERSION
template void std::vector<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::_Reserve(unsigned __int64);
#endif
template void std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t>>::_Reserve(unsigned __int64);
#ifndef BETAVERSION
template unsigned __int64 std::vector<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::_Unused_capacity() const;
#endif
template unsigned __int64 std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t>>::_Unused_capacity() const;
#ifndef BETAVERSION
template void std::vector<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::_Xlen() const;
#endif
template void std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t>>::_Xlen() const;
#ifndef BETAVERSION
template bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> * bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>::allocate(unsigned __int64);
#endif
template wchar_t * bnet::_impl::StdAllocator<wchar_t>::allocate(unsigned __int64);
#ifndef BETAVERSION
template bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> * std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::allocate(unsigned __int64);
#endif
template wchar_t * std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t>>::allocate(unsigned __int64);
template bnet::_impl::_detail::FixedString<char, 128, 1, 1, bnet::_impl::StdAllocator<char>> & bnet::_impl::_detail::FixedString<char, 128, 1, 1, bnet::_impl::StdAllocator<char>>::append(char const *, unsigned __int64);
template std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>> std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>>>::base() const;
template std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>> std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t>>::begin();
template char const * bnet::_impl::_detail::FixedString<char, 48, 1, 1, bnet::_impl::StdAllocator<char>>::c_str() const;
template char const * bnet::_impl::_detail::FixedString<char, 4000, 1, 0, bnet::_impl::StdAllocator<char>>::c_str() const;
template char const * bnet::_impl::_detail::FixedString<char, 4048, 1, 1, bnet::_impl::StdAllocator<char>>::c_str() const;
template wchar_t const * bnet::_impl::_detail::FixedString<wchar_t, 48, 1, 1, bnet::_impl::StdAllocator<wchar_t>>::c_str() const;
template wchar_t const * bnet::_impl::_detail::FixedString<wchar_t, 4048, 1, 1, bnet::_impl::StdAllocator<wchar_t>>::c_str() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 16, 1, 0, bnet::_impl::StdAllocator<char>>::capacity() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 48, 1, 1, bnet::_impl::StdAllocator<char>>::capacity() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 4048, 1, 1, bnet::_impl::StdAllocator<char>>::capacity() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<wchar_t, 48, 1, 1, bnet::_impl::StdAllocator<wchar_t>>::capacity() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<wchar_t, 4048, 1, 1, bnet::_impl::StdAllocator<wchar_t>>::capacity() const;
#ifndef BETAVERSION
template unsigned __int64 bnet::_impl::FixedVector<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, 16, 1, bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::capacity() const;
#endif
#ifndef BETAVERSION
template unsigned __int64 std::vector<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::capacity() const;
#endif
template unsigned __int64 std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t>>::capacity() const;
#ifndef BETAVERSION
template void bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>::construct(bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> *, bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> &&);
#endif
template void bnet::_impl::StdAllocator<wchar_t>::construct(wchar_t *, wchar_t &&);
template void std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t>>::construct(wchar_t *);
template wchar_t * bnet::_impl::_detail::FixedString<wchar_t, 48, 1, 1, bnet::_impl::StdAllocator<wchar_t>>::data();
template wchar_t * bnet::_impl::_detail::FixedString<wchar_t, 4048, 1, 1, bnet::_impl::StdAllocator<wchar_t>>::data();
template wchar_t * std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t>>::data();
template wchar_t const * std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t>>::data() const;
#ifndef BETAVERSION
template void bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>::deallocate(bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> *, unsigned __int64);
#endif
template void bnet::_impl::StdAllocator<bnet::CustomData::ObjectValue::Member>::deallocate(bnet::CustomData::ObjectValue::Member *, unsigned __int64);
#ifndef BETAVERSION
template void std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::deallocate(bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> *, unsigned __int64);
#endif
template void std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::CustomData::ObjectValue::Member>>::deallocate(bnet::CustomData::ObjectValue::Member *, unsigned __int64);
template void bnet::_impl::StdAllocator<wchar_t>::destroy(wchar_t *);
#ifndef BETAVERSION
template bool std::vector<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::empty() const;
#endif
template bool std::vector<bnet::CustomData::ObjectValue::Member, bnet::_impl::StdAllocator<bnet::CustomData::ObjectValue::Member>>::empty() const;
template std::_Vector_iterator<std::_Vector_val<std::_Simple_types<wchar_t>>> std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t>>::end();
template bnet::CustomData::Value * bnet::UniquePtr<bnet::CustomData::Value>::get() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 16, 1, 0, bnet::_impl::StdAllocator<char>>::length() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 48, 1, 1, bnet::_impl::StdAllocator<char>>::length() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 4000, 1, 0, bnet::_impl::StdAllocator<char>>::length() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 4048, 1, 1, bnet::_impl::StdAllocator<char>>::length() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<wchar_t, 48, 1, 1, bnet::_impl::StdAllocator<wchar_t>>::length() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<wchar_t, 4048, 1, 1, bnet::_impl::StdAllocator<wchar_t>>::length() const;
#ifndef BETAVERSION
template unsigned __int64 bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>::max_size() const;
#endif
template unsigned __int64 bnet::_impl::StdAllocator<wchar_t>::max_size() const;
#ifndef BETAVERSION
template unsigned __int64 std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::max_size() const;
#endif
template unsigned __int64 std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t>>::max_size() const;
#ifndef BETAVERSION
template unsigned __int64 std::allocator_traits<bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::max_size(bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>> const &);
#endif
template unsigned __int64 std::allocator_traits<bnet::_impl::StdAllocator<wchar_t>>::max_size(bnet::_impl::StdAllocator<wchar_t> const &);
#ifndef BETAVERSION
template unsigned __int64 std::vector<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::max_size() const;
#endif
template unsigned __int64 std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t>>::max_size() const;
#ifndef BETAVERSION
template void bnet::_impl::FixedVector<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, 16, 1, bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::push_back(bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> &&);
#endif
#ifndef BETAVERSION
template void std::vector<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::push_back(bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>> &&);
#endif
#ifndef BETAVERSION
template void std::vector<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::reserve(unsigned __int64);
#endif
template void bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::CustomData::Value>, bnet::HttpResponseInfo>>::reset();
template void bnet::UniquePtr<bnet::CustomData::ElementalValue<3>>::reset();
template void bnet::UniquePtr<bnet::CustomData::FixedStringValue<128>>::reset();
template void bnet::UniquePtr<bnet::CustomData::NumericValue<3>>::reset();
template void bnet::UniquePtr<bnet::CustomData::Value>::reset();
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 16, 1, 0, bnet::_impl::StdAllocator<char>>::size() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 48, 1, 1, bnet::_impl::StdAllocator<char>>::size() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 4000, 1, 0, bnet::_impl::StdAllocator<char>>::size() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 4048, 1, 1, bnet::_impl::StdAllocator<char>>::size() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<wchar_t, 48, 1, 1, bnet::_impl::StdAllocator<wchar_t>>::size() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<wchar_t, 4048, 1, 1, bnet::_impl::StdAllocator<wchar_t>>::size() const;
#ifndef BETAVERSION
template unsigned __int64 std::vector<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>, bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48, 1, 1>, bnet::NetString<4048, 1, 1>>>>::size() const;
#endif
template unsigned __int64 std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t>>::size() const;
template void bnet::UniquePtr<bnet::CustomData::Value>::swap(bnet::UniquePtr<bnet::CustomData::Value> &);
#endif
