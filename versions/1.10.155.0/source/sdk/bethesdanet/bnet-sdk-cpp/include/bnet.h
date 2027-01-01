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
    static BNet::ErrorCode Initialize(const Product &, Language, const ServerInfo &, const Callback<BNetError, HttpResponseInfo> &,
        const Callback<BNetErrorResult, EmptyStatus> &, const BNetOption &, const BNetServerOption &);
    static BNet::ErrorCode Initialize(const Product &, Language, const char *, unsigned short);
    static BNet::ErrorCode Initialize(const Product &, Language, const ServerInfo &, const Allocator &,
        const Callback<BNetError, HttpResponseInfo> &, const Callback<BNetErrorResult, EmptyStatus> *, void (*)(LoggerSeverity,
        LoggerChannel, const char *), bool (*)(const char *, const char *, const char *, int), unsigned int, bool);
    static BNet::ErrorCode Initialize(const Product &, Language, const ServerInfo &, const Allocator &,
        const Callback<BNetError, HttpResponseInfo> &, const Callback<BNetErrorResult, EmptyStatus> &, void (*)(LoggerSeverity,
        LoggerChannel, const char *), bool (*)(const char *, const char *, const char *, int), unsigned int, bool);
    static BNet::ErrorCode Initialize(const Product &, Language, const ServerInfo &, const Callback<BNetError, HttpResponseInfo> &,
        const Callback<BNetErrorResult, EmptyStatus> *, const BNetOption &);
    static BNet::ErrorCode Initialize(const Product &, Language, const ServerInfo &, const Callback<BNetError, HttpResponseInfo> &,
        const Callback<BNetErrorResult, EmptyStatus> &, const BNetOption &);
    static bool IsInitialized();
    static void SetConfiguration(const char *, const char *);
    static void SetConfiguration(const char *, bool);
    static void SetConfiguration(const char *, float);
    static void SetConfiguration(const char *, __int64);
    static void SetConfiguration(const char *, int);
    static Language GetLanguage();
    static void SetLanguage(Language);
    static bool IsSystemEnabled(BNetServer);
    static void Terminate();
    static void Pump();
    static AsyncOperationProxy Suspend(const Callback<bnet_std::void_t, HttpResponseInfo> &);
    static AsyncOperationProxy Resume(const Callback<bnet_std::void_t, HttpResponseInfo> &);
private:
    BNet();
    static void Log(const char *);
    static void InitializeCryptLibrary();
    static void TerminateCryptLibrary();
    static BNet::ErrorCode DoInitialize(const Product &, Language, const ServerInfo &, const Callback<BNetError, HttpResponseInfo> &,
        const Callback<BNetErrorResult, EmptyStatus> *, const BNetOption &, const BNetServerOption &);
protected:
    static bool s_initialized;
};

}  // namespace bnet
