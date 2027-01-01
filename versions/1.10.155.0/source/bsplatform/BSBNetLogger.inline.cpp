// The inline functions and templates of headers that the original's compiler wrote out for BSBNetLogger.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace bnet { class __declspec(dllexport) AccountAuthenticationStatus; }
namespace BSPlatform { class __declspec(dllexport) BSBNetEnvironment; }

#include "bsplatform/bsbnetenvironment.h"
#include "bsplatform/bsplatformenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/account/accountauthenticationstatus.h"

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
