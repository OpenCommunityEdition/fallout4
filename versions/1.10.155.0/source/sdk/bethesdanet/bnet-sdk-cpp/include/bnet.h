#pragma once
#include "bsplatform/bsplatformenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/language.h"
#include "sdk/sdkenums.h"

namespace bnet { class Allocator; class AsyncOperationProxy; class BNetErrorResult; class BNetOption; class BNetServerOption; class HttpResponseInfo; class Product; class ServerInfo; struct EmptyStatus; template <class T, class U> class Callback; }
namespace bnet_std { struct void_t; }

namespace bnet {

class BNet {
public:
    enum ErrorCode {
        Success,
        ErrorAlreadyInitialized,
        ErrorNoServersActivated,
    };
    static bnet::BNet::ErrorCode Initialize(const bnet::Product &, bnet::Language, const bnet::ServerInfo &, const bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo> &, const bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus> &, const bnet::BNetOption &, const bnet::BNetServerOption &);
    static bnet::BNet::ErrorCode Initialize(const bnet::Product &, bnet::Language, const char *, unsigned short);
    static bnet::BNet::ErrorCode Initialize(const bnet::Product &, bnet::Language, const bnet::ServerInfo &, const bnet::Allocator &, const bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo> &, const bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus> *, void (*)(bnet::LoggerSeverity, bnet::LoggerChannel, const char *), bool (*)(const char *, const char *, const char *, int), unsigned int, bool);
    static bnet::BNet::ErrorCode Initialize(const bnet::Product &, bnet::Language, const bnet::ServerInfo &, const bnet::Allocator &, const bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo> &, const bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus> &, void (*)(bnet::LoggerSeverity, bnet::LoggerChannel, const char *), bool (*)(const char *, const char *, const char *, int), unsigned int, bool);
    static bnet::BNet::ErrorCode Initialize(const bnet::Product &, bnet::Language, const bnet::ServerInfo &, const bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo> &, const bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus> *, const bnet::BNetOption &);
    static bnet::BNet::ErrorCode Initialize(const bnet::Product &, bnet::Language, const bnet::ServerInfo &, const bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo> &, const bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus> &, const bnet::BNetOption &);
    static bool IsInitialized();
    static void SetConfiguration(const char *, const char *);
    static void SetConfiguration(const char *, bool);
    static void SetConfiguration(const char *, float);
    static void SetConfiguration(const char *, __int64);
    static void SetConfiguration(const char *, int);
    static bnet::Language GetLanguage();
    static void SetLanguage(bnet::Language);
    static bool IsSystemEnabled(bnet::BNetServer);
    static void Terminate();
    static void Pump();
    static bnet::AsyncOperationProxy Suspend(const bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> &);
    static bnet::AsyncOperationProxy Resume(const bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> &);
private:
    BNet();
    static void Log(const char *);
    static void InitializeCryptLibrary();
    static void TerminateCryptLibrary();
    static bnet::BNet::ErrorCode DoInitialize(const bnet::Product &, bnet::Language, const bnet::ServerInfo &, const bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo> &, const bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus> *, const bnet::BNetOption &, const bnet::BNetServerOption &);
protected:
    static bool s_initialized;
};

}  // namespace bnet
