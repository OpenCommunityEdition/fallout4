// The inline functions and templates of headers that the original's compiler wrote out for BSBNetLogger.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSPlatform { struct __declspec(dllexport) BSErrorLogInfo; }
namespace BSPlatform { class __declspec(dllexport) BSAsyncRequestBase; }
namespace bnet { class __declspec(dllexport) AccountAuthenticationStatus; }
namespace BSPlatform { class __declspec(dllexport) BSBNetEnvironment; }

#include "bscore/bscoremath.h"
#include "bsplatform/bsasyncrequest.h"
#include "bsplatform/bsbnetenvironment.h"
#include "bsplatform/bsbnetlogger.h"
#include "bsplatform/bsplatformenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/account/accountauthenticationstatus.h"
#ifdef BETAVERSION
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/stdallocator.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<bnet::BNetError (bnet::AccountAuthenticationStatus::System::*)() const, &bnet::AccountAuthenticationStatus::System::GetError>;
template struct Emit<int (bnet::AccountAuthenticationStatus::System::*)() const, &bnet::AccountAuthenticationStatus::System::GetHttpCode>;
template struct Emit<int (bnet::AccountAuthenticationStatus::System::*)() const, &bnet::AccountAuthenticationStatus::System::GetHttpStatus>;
template struct Emit<bnet::AccountAuthenticationStatus::System::Status (bnet::AccountAuthenticationStatus::System::*)() const, &bnet::AccountAuthenticationStatus::System::GetSystemStatus>;

#ifdef BETAVERSION
template bool bnet::_impl::_detail::FixedString<char, 512, 0, 0, bnet::_impl::StdAllocator<char>>::IsUsingDynamicBuffer() const;
template char const * bnet::_impl::_detail::FixedString<char, 512, 0, 0, bnet::_impl::StdAllocator<char>>::c_str() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 512, 0, 0, bnet::_impl::StdAllocator<char>>::FakeVector::capacity() const;
template char const * bnet::_impl::_detail::FixedString<char, 512, 0, 0, bnet::_impl::StdAllocator<char>>::FakeVector::data() const;
#endif
