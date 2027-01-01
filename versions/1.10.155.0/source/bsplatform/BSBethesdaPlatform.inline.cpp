// The inline functions and templates of headers that the original's compiler wrote out for BSBethesdaPlatform.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace bnet { class __declspec(dllexport) BNetErrorResult; }
namespace bnet { class __declspec(dllexport) BaseCallback; }
namespace bnet { class __declspec(dllexport) HttpResponseInfo; }
namespace bnet { class __declspec(dllexport) Product; }
namespace bnet { class __declspec(dllexport) Allocator; }
namespace bnet { namespace _impl { class __declspec(dllexport) Memory; } }
namespace bnet { class __declspec(dllexport) BdkMemoryLogT; }
namespace bnet { class __declspec(dllexport) Logger; }
namespace BSPlatform { class __declspec(dllexport) BSBNetEnvironment; }

#include <chrono>
#include <functional>
#include <memory>
#include <ratio>
#include <xstddef>
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsplatform/bsbethesdaplatform.h"
#include "bsplatform/bsbethesdaplatform.local.h"
#include "bsplatform/bsbnetenvironment.h"
#include "bsplatform/bsentitlement.h"
#include "bsplatform/bslegaldocument.h"
#include "bsplatform/bsplatformdefs.h"
#include "bsplatform/bsplatformenums.h"
#include "bsplatform/bsusercontent.h"
#include "bssystem/bsstorage.h"
#include "game/gameenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/allocator.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/basecallback.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/bneterrorcallback.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/callbackbind.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/callbackfactory.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/memory.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/stdallocator.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/uniqueptrfactory.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/logger/logger.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/network/httpresponseinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/optional.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/product.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/serverinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"

template void * bnet::_impl::Memory::AllocateInstance<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>>();
template void * bnet::_impl::Memory::AllocateInstance<BSPlatform::BSTerminatedCallback>();
template bnet::UniquePtr<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>> bnet::_impl::UniquePtrFactory::Create<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>>(bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)> *);
template bnet::UniquePtr<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>> bnet::CallbackFactory::Create<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>, bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)> const &>(bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)> const &);
template bnet::UniquePtr<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>> bnet::CallbackFactory::Create<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>, bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>>(bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)> &&);
template bnet::UniquePtr<BSPlatform::BSTerminatedCallback> bnet::_impl::UniquePtrFactory::Create<BSPlatform::BSTerminatedCallback>(BSPlatform::BSTerminatedCallback *);
template void bnet::_impl::Memory::DeallocateInstance<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>>(bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus> *);
template void bnet::_impl::Memory::DeallocateInstance<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>>(bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)> *);
template void bnet::_impl::Memory::DeallocateInstance<BSPlatform::BSTerminatedCallback>(BSPlatform::BSTerminatedCallback *);
template void bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>::DefaultData<bnet::BNetErrorResult>();
template void bnet::_impl::Memory::Delete<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>>(bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus> *);
template void bnet::_impl::Memory::Delete<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>>(bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)> *);
template void bnet::_impl::Memory::Delete<BSPlatform::BSTerminatedCallback>(BSPlatform::BSTerminatedCallback *);
template void bnet::_impl::Memory::Deleter<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>>(bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus> *);
template void bnet::_impl::Memory::Deleter<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>>(bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)> *);
template void bnet::_impl::Memory::Deleter<BSPlatform::BSTerminatedCallback>(BSPlatform::BSTerminatedCallback *);
template void bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::LoggerSeverity, char const *, ...);
template bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)> bnet::MakeCallback<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (&)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>(void (&)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &));
template bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)> * bnet::_impl::Memory::New<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>, bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)> const &>(bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)> const &);
template bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)> * bnet::_impl::Memory::New<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>, bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>>(bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)> &&);
template bnet::UniquePtr<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>> bnet::UniquePtr<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>>::StaticCast<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>>(bnet::UniquePtr<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>> &&, void (*)(bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus> *));
template bnet::UniquePtr<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>> bnet::_impl::UniquePtrFactory::StaticCast<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>>(bnet::UniquePtr<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>> &&);
template BSPlatform::BSBethesdaPlatform *const & std::forward<BSPlatform::BSBethesdaPlatform *const &>(BSPlatform::BSBethesdaPlatform *const &);
template bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)> const & std::forward<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)> const &>(bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)> const &);
template std::default_delete<BSStorage> && std::forward<std::default_delete<BSStorage>>(std::default_delete<BSStorage> &);
template bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)> && std::forward<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>>(bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)> &);
template bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char>> && std::forward<bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char>>>(bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char>> &);
template bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus> && std::move<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus> &>(bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus> &);
template bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)> && std::move<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)> &>(bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)> &);
template bnet::_impl::FixedString<256, 0, 0, bnet::_impl::StdAllocator<char>> && std::move<bnet::_impl::FixedString<256, 0, 0, bnet::_impl::StdAllocator<char>> &>(bnet::_impl::FixedString<256, 0, 0, bnet::_impl::StdAllocator<char>> &);
template bnet::UniquePtr<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>> && std::move<bnet::UniquePtr<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>> &>(bnet::UniquePtr<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>> &);
template bnet::UniquePtr<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>> && std::move<bnet::UniquePtr<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>> &>(bnet::UniquePtr<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>> &);
template std::unique_ptr<BSStorage, std::default_delete<BSStorage>> && std::move<std::unique_ptr<BSStorage, std::default_delete<BSStorage>> &>(std::unique_ptr<BSStorage, std::default_delete<BSStorage>> &);
template bnet::BNetErrorResult && std::move<bnet::BNetErrorResult &>(bnet::BNetErrorResult &);
template bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char>>::FakeVector && std::move<bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char>>::FakeVector &>(bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char>>::FakeVector &);
template BSStaticStringT<40>::BSStaticStringT<40>();
template BSStringT<char, 40, FixedLengthMemoryManagementPol>::BSStringT<char, 40, FixedLengthMemoryManagementPol>();
template BSTSingletonSDM<BSPlatform::BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSPlatform::BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSPlatform::BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>>>::BSTSingletonSDMBase<BSTSDMTraits<BSPlatform::BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>>>();
template BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>::BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>();
template bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>::Callback(bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus> &&);
template bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>::Callback(bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus> const &);
template bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>();
template bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo>::Callback<bnet::BNetError, bnet::HttpResponseInfo>();
template bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>(bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)> &&);
template bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>(void (*const &)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &));
template bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>(bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)> const &);
template FixedLengthMemoryManagementPol<char, 40>::FixedLengthMemoryManagementPol<char, 40>();
template bnet::_impl::FixedString<256, 0, 1, bnet::_impl::StdAllocator<char>>::FixedString(char const *);
template bnet::_impl::FixedString<256, 0, 1, bnet::_impl::StdAllocator<char>>::FixedString<256, 0, 1, bnet::_impl::StdAllocator<char>>();
template bnet::_impl::FixedString<256, 0, 0, bnet::_impl::StdAllocator<char>>::FixedString(bnet::_impl::FixedString<256, 0, 0, bnet::_impl::StdAllocator<char>> &&);
template bnet::_impl::FixedString<256, 0, 0, bnet::_impl::StdAllocator<char>>::FixedString<256, 0, 0, bnet::_impl::StdAllocator<char>>();
template bnet::_impl::FixedString<512, 0, 0, bnet::_impl::StdAllocator<char>>::FixedString<512, 0, 0, bnet::_impl::StdAllocator<char>>();
template bnet::_impl::FixedString<33, 0, 1, bnet::_impl::StdAllocator<char>>::FixedString(char const *);
template bnet::_impl::FixedString<37, 0, 1, bnet::_impl::StdAllocator<char>>::FixedString<37, 0, 1, bnet::_impl::StdAllocator<char>>();
template bnet::_impl::FixedString<129, 0, 1, bnet::_impl::StdAllocator<char>>::FixedString<129, 0, 1, bnet::_impl::StdAllocator<char>>();
template bnet::_impl::_detail::FixedString<char, 256, 0, 1, bnet::_impl::StdAllocator<char>>::FixedString(char const *);
template bnet::_impl::_detail::FixedString<char, 256, 0, 1, bnet::_impl::StdAllocator<char>>::FixedString<char, 256, 0, 1, bnet::_impl::StdAllocator<char>>();
template bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char>>::FixedString(bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char>> &&);
template bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char>>::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char>>();
template bnet::_impl::_detail::FixedString<char, 512, 0, 0, bnet::_impl::StdAllocator<char>>::FixedString<char, 512, 0, 0, bnet::_impl::StdAllocator<char>>();
template bnet::_impl::_detail::FixedString<char, 33, 0, 1, bnet::_impl::StdAllocator<char>>::FixedString(char const *);
template bnet::_impl::_detail::FixedString<char, 37, 0, 1, bnet::_impl::StdAllocator<char>>::FixedString<char, 37, 0, 1, bnet::_impl::StdAllocator<char>>();
template bnet::_impl::_detail::FixedString<char, 129, 0, 1, bnet::_impl::StdAllocator<char>>::FixedString<char, 129, 0, 1, bnet::_impl::StdAllocator<char>>();
template bnet::UniquePtr<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>>::UniquePtr(bnet::UniquePtr<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>> &&);
template bnet::UniquePtr<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>>::UniquePtr<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>>();
template bnet::UniquePtr<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>>::UniquePtr<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>>(bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)> *, void (*)(bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)> *));
template bnet::UniquePtr<BSPlatform::BSTerminatedCallback>::UniquePtr(BSPlatform::BSTerminatedCallback *, void (*)(BSPlatform::BSTerminatedCallback *));
template std::_Unique_ptr_base<BSStorage, std::default_delete<BSStorage>, 1>::_Unique_ptr_base(BSStorage *, std::default_delete<BSStorage>);
template std::function<void (BSPlatform::BNetResult, unsigned __int64)>::function<void (BSPlatform::BNetResult, unsigned __int64)>(std::function<void (BSPlatform::BNetResult, unsigned __int64)> &);
template std::function<void (BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSExternalServerStatusInfo const &)>::function<void (BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSExternalServerStatusInfo const &)>(std::function<void (BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSExternalServerStatusInfo const &)> &);
template std::function<void (BSPlatform::BNetResult, unsigned __int64, BSTArray<unsigned int, BSTArrayHeapAllocator> const &)>::function<void (BSPlatform::BNetResult, unsigned __int64, BSTArray<unsigned int, BSTArrayHeapAllocator> const &)>(std::function<void (BSPlatform::BNetResult, unsigned __int64, BSTArray<unsigned int, BSTArrayHeapAllocator> const &)> &);
template std::function<void (BSPlatform::BNetResult, unsigned __int64, BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> const &)>::function<void (BSPlatform::BNetResult, unsigned __int64, BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> const &)>(std::function<void (BSPlatform::BNetResult, unsigned __int64, BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> const &)> &);
template std::function<void (BSPlatform::BNetResult, unsigned __int64, BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> const &)>::function<void (BSPlatform::BNetResult, unsigned __int64, BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> const &)>(std::function<void (BSPlatform::BNetResult, unsigned __int64, BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> const &)> &);
template std::function<void (BSPlatform::BNetResult, unsigned __int64, BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator> const &)>::function<void (BSPlatform::BNetResult, unsigned __int64, BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator> const &)>(std::function<void (BSPlatform::BNetResult, unsigned __int64, BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator> const &)> &);
template std::function<void (BSPlatform::BNetResult, unsigned __int64, BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator> const &)>::function<void (BSPlatform::BNetResult, unsigned __int64, BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator> const &)>(std::function<void (BSPlatform::BNetResult, unsigned __int64, BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator> const &)> &);
template std::function<void (BSPlatform::BNetResult, unsigned __int64, BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> const &)>::function<void (BSPlatform::BNetResult, unsigned __int64, BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> const &)>(std::function<void (BSPlatform::BNetResult, unsigned __int64, BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> const &)> &);
template std::function<void (BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSCreation const &)>::function<void (BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSCreation const &)>(std::function<void (BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSCreation const &)> &);
template std::function<void (BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSUserContent const &)>::function<void (BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSUserContent const &)>(std::function<void (BSPlatform::BNetResult, unsigned __int64, BSPlatform::BSUserContent const &)> &);
template std::function<void (BSPlatform::BNetResult, unsigned __int64, int)>::function<void (BSPlatform::BNetResult, unsigned __int64, int)>(std::function<void (BSPlatform::BNetResult, unsigned __int64, int)> &);
template std::function<void (BSPlatform::BNetResult, unsigned __int64, char const *)>::function<void (BSPlatform::BNetResult, unsigned __int64, char const *)>(std::function<void (BSPlatform::BNetResult, unsigned __int64, char const *)> &);
template std::unique_ptr<BSStorage, std::default_delete<BSStorage>>::unique_ptr(std::unique_ptr<BSStorage, std::default_delete<BSStorage>> &&);
template BSStaticStringT<40>::~BSStaticStringT<40>();
template BSStringT<char, 40, FixedLengthMemoryManagementPol>::~BSStringT<char, 40, FixedLengthMemoryManagementPol>();
template BSTSingletonSDM<BSPlatform::BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSPlatform::BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSPlatform::BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSPlatform::BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>>>();
template BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>::~BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>();
template bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>::~Callback<bnet::BNetErrorResult, bnet::EmptyStatus>();
template bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo>::~Callback<bnet::BNetError, bnet::HttpResponseInfo>();
template bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>::~CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>();
template FixedLengthMemoryManagementPol<char, 40>::~FixedLengthMemoryManagementPol<char, 40>();
template bnet::_impl::FixedVector<int, 32, 0, bnet::_impl::StdAllocator<int>>::~FixedVector<int, 32, 0, bnet::_impl::StdAllocator<int>>();
template bnet::_impl::FixedVector<unsigned __int64, 32, 0, bnet::_impl::StdAllocator<unsigned __int64>>::~FixedVector<unsigned __int64, 32, 0, bnet::_impl::StdAllocator<unsigned __int64>>();
template bnet::detail::Optional<std::chrono::duration<__int64, std::ratio<1, 1000>>>::~Optional<std::chrono::duration<__int64, std::ratio<1, 1000>>>();
template bnet::detail::Optional<bnet::ServerInfo::Protocol>::~Optional<bnet::ServerInfo::Protocol>();
template bnet::UniquePtr<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>>::~UniquePtr<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>>();
template bnet::UniquePtr<bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo>>::~UniquePtr<bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo>>();
template bnet::UniquePtr<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>>::~UniquePtr<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>>();
template bnet::UniquePtr<BSPlatform::BSTerminatedCallback>::~UniquePtr<BSPlatform::BSTerminatedCallback>();
template bnet::UniquePtr<bnet::BaseCallback>::~UniquePtr<bnet::BaseCallback>();
template std::function<void (BSPlatform::BNetResult, unsigned __int64, BSTArray<unsigned int, BSTArrayHeapAllocator> const &)>::~function<void (BSPlatform::BNetResult, unsigned __int64, BSTArray<unsigned int, BSTArrayHeapAllocator> const &)>();
template std::function<void (BSPlatform::BNetResult, unsigned __int64, BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator> const &)>::~function<void (BSPlatform::BNetResult, unsigned __int64, BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator> const &)>();
template std::unique_ptr<BSStorage, std::default_delete<BSStorage>>::~unique_ptr<BSStorage, std::default_delete<BSStorage>>();
template bnet::_impl::FixedString<256, 0, 1, bnet::_impl::StdAllocator<char>> & bnet::_impl::FixedString<256, 0, 1, bnet::_impl::StdAllocator<char>>::operator=(char const *);
template bnet::_impl::FixedString<256, 0, 0, bnet::_impl::StdAllocator<char>> & bnet::_impl::FixedString<256, 0, 0, bnet::_impl::StdAllocator<char>>::operator=(bnet::_impl::FixedString<256, 0, 0, bnet::_impl::StdAllocator<char>> &&);
template bnet::_impl::FixedString<129, 0, 1, bnet::_impl::StdAllocator<char>> & bnet::_impl::FixedString<129, 0, 1, bnet::_impl::StdAllocator<char>>::operator=(char const *);
template bnet::_impl::_detail::FixedString<char, 256, 0, 1, bnet::_impl::StdAllocator<char>> & bnet::_impl::_detail::FixedString<char, 256, 0, 1, bnet::_impl::StdAllocator<char>>::operator=(char const *);
template bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char>> & bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char>>::operator=(bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char>> &&);
template bnet::_impl::_detail::FixedString<char, 129, 0, 1, bnet::_impl::StdAllocator<char>> & bnet::_impl::_detail::FixedString<char, 129, 0, 1, bnet::_impl::StdAllocator<char>>::operator=(char const *);
template void std::default_delete<BSStorage>::operator()(BSStorage *) const;
template bool std::less<unsigned __int64>::operator()(unsigned __int64 const &, unsigned __int64 const &) const;
template void bnet::_impl::_detail::FixedString<char, 256, 0, 1, bnet::_impl::StdAllocator<char>>::Append(char const *);
template void bnet::_impl::_detail::FixedString<char, 256, 0, 1, bnet::_impl::StdAllocator<char>>::Append(char const *, unsigned __int64);
template void bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char>>::Append(char const *, unsigned __int64);
template void bnet::_impl::_detail::FixedString<char, 33, 0, 1, bnet::_impl::StdAllocator<char>>::Append(char const *);
template void bnet::_impl::_detail::FixedString<char, 33, 0, 1, bnet::_impl::StdAllocator<char>>::Append(char const *, unsigned __int64);
template void bnet::_impl::_detail::FixedString<char, 129, 0, 1, bnet::_impl::StdAllocator<char>>::Append(char const *);
template void bnet::_impl::_detail::FixedString<char, 129, 0, 1, bnet::_impl::StdAllocator<char>>::Append(char const *, unsigned __int64);
template void bnet::_impl::_detail::FixedString<char, 256, 0, 1, bnet::_impl::StdAllocator<char>>::Assert(bool, char const *);
template void bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char>>::Assert(bool, char const *);
template void bnet::_impl::_detail::FixedString<char, 33, 0, 1, bnet::_impl::StdAllocator<char>>::Assert(bool, char const *);
template void bnet::_impl::_detail::FixedString<char, 129, 0, 1, bnet::_impl::StdAllocator<char>>::Assert(bool, char const *);
template bnet::UniquePtr<bnet::BaseCallback> bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>::BaseClone() const;
template bnet::UniquePtr<bnet::BaseCallback> bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo>::BaseClone() const;
template void bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>::Call();
template void bnet::_impl::FixedVector<int, 32, 0, bnet::_impl::StdAllocator<int>>::ClearStaticBuffer();
template void bnet::_impl::FixedVector<unsigned __int64, 32, 0, bnet::_impl::StdAllocator<unsigned __int64>>::ClearStaticBuffer();
template bnet::UniquePtr<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>> bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>::Clone() const;
template BSPlatform::BSBethesdaPlatform * BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>::Create();
template void FixedLengthMemoryManagementPol<char, 40>::Deallocate(char *&);
template void BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>::Destroy(BSPlatform::BSBethesdaPlatform *);
template void bnet::detail::Optional<std::chrono::duration<__int64, std::ratio<1, 1000>>>::DestroyData();
template void bnet::detail::Optional<bnet::ServerInfo::Protocol>::DestroyData();
template bnet::BNetError bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>::GetError() const;
template bnet::BNetError bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo>::GetError() const;
template unsigned __int64 bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>::GetOperationId() const;
template std::chrono::duration<__int64, std::ratio<1, 1000>> & bnet::detail::Optional<std::chrono::duration<__int64, std::ratio<1, 1000>>>::GetRefData();
template std::chrono::duration<__int64, std::ratio<1, 1000>> const & bnet::detail::Optional<std::chrono::duration<__int64, std::ratio<1, 1000>>>::GetRefData() const;
template bnet::ServerInfo::Protocol & bnet::detail::Optional<bnet::ServerInfo::Protocol>::GetRefData();
template bnet::ServerInfo::Protocol const & bnet::detail::Optional<bnet::ServerInfo::Protocol>::GetRefData() const;
template bnet::_impl::FixedVectorTraits<int, 32, 0, bnet::_impl::StdAllocator<int>>::FakeVector & bnet::_impl::FixedVector<int, 32, 0, bnet::_impl::StdAllocator<int>>::GetRefDynamicBuffer();
template bnet::_impl::FixedVectorTraits<int, 32, 0, bnet::_impl::StdAllocator<int>>::FakeVector const & bnet::_impl::FixedVector<int, 32, 0, bnet::_impl::StdAllocator<int>>::GetRefDynamicBuffer() const;
template bnet::_impl::FixedVectorTraits<unsigned __int64, 32, 0, bnet::_impl::StdAllocator<unsigned __int64>>::FakeVector & bnet::_impl::FixedVector<unsigned __int64, 32, 0, bnet::_impl::StdAllocator<unsigned __int64>>::GetRefDynamicBuffer();
template bnet::_impl::FixedVectorTraits<unsigned __int64, 32, 0, bnet::_impl::StdAllocator<unsigned __int64>>::FakeVector const & bnet::_impl::FixedVector<unsigned __int64, 32, 0, bnet::_impl::StdAllocator<unsigned __int64>>::GetRefDynamicBuffer() const;
template bnet::EmptyStatus & bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>::GetStatus();
template bool bnet::detail::Optional<std::chrono::duration<__int64, std::ratio<1, 1000>>>::HasData() const;
template bool bnet::detail::Optional<bnet::ServerInfo::Protocol>::HasData() const;
template void BSStringT<char, 40, FixedLengthMemoryManagementPol>::Init();
template void BSTSingletonSDM<BSPlatform::BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSPlatform::BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>>>::InitSDM();
template bool bnet::_impl::_detail::FixedString<char, 256, 0, 1, bnet::_impl::StdAllocator<char>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::_detail::FixedString<char, 33, 0, 1, bnet::_impl::StdAllocator<char>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::_detail::FixedString<char, 129, 0, 1, bnet::_impl::StdAllocator<char>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::FixedVector<int, 32, 0, bnet::_impl::StdAllocator<int>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::FixedVector<unsigned __int64, 32, 0, bnet::_impl::StdAllocator<unsigned __int64>>::IsUsingDynamicBuffer() const;
template void BSTSingletonSDM<BSPlatform::BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSPlatform::BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>>>::KillSDM();
template void BSStringT<char, -1, DynamicMemoryManagementPol>::MakeLower();
template bnet::UniquePtr<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>> bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>::MakePtr();
template bnet::UniquePtr<bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo>> bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo>::MakePtr();
template bnet::UniquePtr<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>> bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>::MakePtr();
template void BSStringT<char, -1, DynamicMemoryManagementPol>::MakeUpper();
template void * BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>::QBuffer();
template void bnet::_impl::_detail::FixedString<char, 256, 0, 1, bnet::_impl::StdAllocator<char>>::Reset();
template void bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char>>::Reset();
template void bnet::_impl::_detail::FixedString<char, 512, 0, 0, bnet::_impl::StdAllocator<char>>::Reset();
template void bnet::_impl::_detail::FixedString<char, 33, 0, 1, bnet::_impl::StdAllocator<char>>::Reset();
template void bnet::_impl::_detail::FixedString<char, 37, 0, 1, bnet::_impl::StdAllocator<char>>::Reset();
template void bnet::_impl::_detail::FixedString<char, 129, 0, 1, bnet::_impl::StdAllocator<char>>::Reset();
template void BSStringT<char, 40, FixedLengthMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<char, 40, FixedLengthMemoryManagementPol>::SetMaxLength(unsigned __int64);
template int * bnet::_impl::FixedVector<int, 32, 0, bnet::_impl::StdAllocator<int>>::StaticBuffer(unsigned __int64);
template unsigned __int64 * bnet::_impl::FixedVector<unsigned __int64, 32, 0, bnet::_impl::StdAllocator<unsigned __int64>>::StaticBuffer(unsigned __int64);
template void std::unique_ptr<BSStorage, std::default_delete<BSStorage>>::_Delete();
template char const * bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char>>::c_str() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 256, 0, 1, bnet::_impl::StdAllocator<char>>::capacity() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char>>::capacity() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 33, 0, 1, bnet::_impl::StdAllocator<char>>::capacity() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 129, 0, 1, bnet::_impl::StdAllocator<char>>::capacity() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 256, 0, 1, bnet::_impl::StdAllocator<char>>::FakeVector::capacity() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char>>::FakeVector::capacity() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 33, 0, 1, bnet::_impl::StdAllocator<char>>::FakeVector::capacity() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 129, 0, 1, bnet::_impl::StdAllocator<char>>::FakeVector::capacity() const;
template void bnet::_impl::FixedVector<int, 32, 0, bnet::_impl::StdAllocator<int>>::clear();
template void bnet::_impl::FixedVector<unsigned __int64, 32, 0, bnet::_impl::StdAllocator<unsigned __int64>>::clear();
template void bnet::_impl::_detail::FixedString<char, 256, 0, 1, bnet::_impl::StdAllocator<char>>::FakeVector::clear();
template void bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char>>::FakeVector::clear();
template void bnet::_impl::_detail::FixedString<char, 512, 0, 0, bnet::_impl::StdAllocator<char>>::FakeVector::clear();
template void bnet::_impl::_detail::FixedString<char, 33, 0, 1, bnet::_impl::StdAllocator<char>>::FakeVector::clear();
template void bnet::_impl::_detail::FixedString<char, 37, 0, 1, bnet::_impl::StdAllocator<char>>::FakeVector::clear();
template void bnet::_impl::_detail::FixedString<char, 129, 0, 1, bnet::_impl::StdAllocator<char>>::FakeVector::clear();
template void bnet::_impl::FixedVectorTraits<int, 32, 0, bnet::_impl::StdAllocator<int>>::FakeVector::clear();
template void bnet::_impl::FixedVectorTraits<unsigned __int64, 32, 0, bnet::_impl::StdAllocator<unsigned __int64>>::FakeVector::clear();
template char * bnet::_impl::_detail::FixedString<char, 256, 0, 1, bnet::_impl::StdAllocator<char>>::FakeVector::data();
template char * bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char>>::FakeVector::data();
template char const * bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char>>::FakeVector::data() const;
template char * bnet::_impl::_detail::FixedString<char, 33, 0, 1, bnet::_impl::StdAllocator<char>>::FakeVector::data();
template char * bnet::_impl::_detail::FixedString<char, 129, 0, 1, bnet::_impl::StdAllocator<char>>::FakeVector::data();
template bool bnet::_impl::FixedVectorTraits<int, 32, 0, bnet::_impl::StdAllocator<int>>::FakeVector::empty() const;
template bool bnet::_impl::FixedVectorTraits<unsigned __int64, 32, 0, bnet::_impl::StdAllocator<unsigned __int64>>::FakeVector::empty() const;
template std::default_delete<BSStorage> & std::_Unique_ptr_base<BSStorage, std::default_delete<BSStorage>, 1>::get_deleter();
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 256, 0, 1, bnet::_impl::StdAllocator<char>>::length() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char>>::length() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 33, 0, 1, bnet::_impl::StdAllocator<char>>::length() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 129, 0, 1, bnet::_impl::StdAllocator<char>>::length() const;
template BSStorage * std::unique_ptr<BSStorage, std::default_delete<BSStorage>>::release();
template void bnet::UniquePtr<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>>::reset();
template void bnet::UniquePtr<bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo>>::reset();
template void bnet::UniquePtr<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, void (*)(unsigned __int64, bnet::BNetErrorResult &&, bnet::BNetError, bnet::EmptyStatus const &)>>::reset();
template void bnet::UniquePtr<BSPlatform::BSTerminatedCallback>::reset();
template void bnet::UniquePtr<bnet::BaseCallback>::reset();
template void bnet::_impl::_detail::FixedString<char, 256, 0, 1, bnet::_impl::StdAllocator<char>>::FakeVector::resize(unsigned __int64, char);
template void bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char>>::FakeVector::resize(unsigned __int64, char);
template void bnet::_impl::_detail::FixedString<char, 33, 0, 1, bnet::_impl::StdAllocator<char>>::FakeVector::resize(unsigned __int64, char);
template void bnet::_impl::_detail::FixedString<char, 129, 0, 1, bnet::_impl::StdAllocator<char>>::FakeVector::resize(unsigned __int64, char);
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 256, 0, 1, bnet::_impl::StdAllocator<char>>::size() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char>>::size() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 33, 0, 1, bnet::_impl::StdAllocator<char>>::size() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 129, 0, 1, bnet::_impl::StdAllocator<char>>::size() const;
