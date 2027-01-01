#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSTArray.h"
#include <chrono>
#include <new>
#include <type_traits>

// @f4 0x1425b57a0
// BSPlatform::BSBNetAccountManager::GetLegalDocumentsListAsync   bsbnetaccountmanager.cpp:1619
namespace f4m_1425b57b0 {
template <class T, class Allocator>
class BSTArray;

extern const char DAT_143045e50[];
extern const char DAT_142c4bb83;
extern void (*DAT_1465a34c0)(void*);
// src: import for std::_Container_base0::_Orphan_all
extern "C" __declspec(dllimport) void DAT_142c176f8(void* container);

size_t impl_StringUtil_CodePointLength(const char* text);
unsigned bnet_CountryStringToEnum(const char* language);
unsigned bnet_LanguageStringToEnum(const char* country);

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* c_str() const { return data ? data : &DAT_142c4bb83; }

    const char* data;
};

// src: PC_PDB_2019 0x141b0efd0
class MemoryManager {
public:
    static MemoryManager* GetSingleton();
    void* Allocate(size_t size, unsigned alignment, bool aligned);
    void Deallocate(void* block, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned* fence);
};

extern char DAT_1438cc980;
extern unsigned DAT_1438cce00;

inline MemoryManager* MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
}

namespace bnet {
class LegalDocument;
class User;
// src: RTTI
enum BNetError : int;
class AsyncOperationProxy;

void bnet_AsyncOperationProxy_ctor(AsyncOperationProxy* target, AsyncOperationProxy& source);
void impl_Observer_Release(AsyncOperationProxy* proxy);

namespace _impl {
template <class T>
class StdAllocator;
template <class T, int Capacity, bool CanGrow, class Allocator>
class FixedVector;

namespace _detail {
// src: reasoned ownership of the fixed string character range
template <class T>
class StringStorage {
protected:
    StringStorage() : first(nullptr), last(nullptr), limit(nullptr) {}

    ~StringStorage()
    {
        if (first) {
            DAT_142c176f8(this);
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }

    T* first;
    T* last;
    T* limit;
};

// src: PC_PDB_2019 0x1425bc390
template <class T, int BlockSize, bool CanGrow, bool NullTerminate, class Allocator>
class FixedString : private StringStorage<T> {
public:
    explicit FixedString(const T* text) : allocation(nullptr)
    {
        inlineBuffer[0] = 0;
        DAT_142c176f8(this);
        this->last = this->first;
        Append(text, impl_StringUtil_CodePointLength(text));
    }

private:
    void Append(const T* text, size_t length);

    T* allocation;
    T inlineBuffer[BlockSize];
};
}

typedef _detail::FixedString<char, 32, true, true, StdAllocator<char>> LegalDocumentFilter;

// src: reasoned temporary owner for a filter constructed in place
class LegalDocumentFilterStorage {
public:
    explicit LegalDocumentFilterStorage(const char* text) : filter(text) {}
    operator const LegalDocumentFilter&() const { return filter; }

private:
    LegalDocumentFilter filter;
};
}

// src: RTTI
template <class T>
class UniquePtr {
public:
    UniquePtr() : object(nullptr), destroy(nullptr) {}

    ~UniquePtr()
    {
        if (destroy)
            destroy(object);
        object = nullptr;
    }

private:
    T* object;
    void (*destroy)(T*);
};

typedef UniquePtr<_impl::FixedVector<LegalDocument, 5, true, _impl::StdAllocator<LegalDocument>>>
    LegalDocuments;

// src: reasoned layout for the two inline HTTP text fields
struct HttpText {
    HttpText() : length(0) { text[0] = '\0'; }

    size_t capacity;
    size_t length;
    char text[512];
};

// src: RTTI
class HttpResponseInfo {
public:
    HttpResponseInfo() : response(nullptr), error(static_cast<BNetError>(-1)), status(-1) {}

private:
    const char* response;
    BNetError error;
    int status;
    HttpText headers;
    HttpText body;
};

// src: RTTI
class BaseCallback {
public:
    BaseCallback() : requestId(UINT64_MAX), ready(false) {}
    virtual ~BaseCallback() {}
    virtual void Call() = 0;
    virtual UniquePtr<BaseCallback> BaseClone() const = 0;

protected:
    uint64_t requestId;
    bool ready;
};

// src: RTTI
template <class Data, class Response>
class Callback : public BaseCallback {
public:
    Callback() {}
    virtual ~Callback() {}
    virtual UniquePtr<BaseCallback> BaseClone() const;
    virtual UniquePtr<Callback> Clone() const = 0;
    virtual UniquePtr<Callback> MakePtr() = 0;

private:
    Data data;
    Response response;
};

// src: RTTI
template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    typedef void (Owner::*Handler)(uint64_t, LegalDocuments&&, BNetError, const HttpResponseInfo&);

    CallbackBind(Owner* owner, Handler handler) : owner(owner), handler(handler) {}
    virtual void Call();
    virtual UniquePtr<CallbackType> Clone() const;
    virtual UniquePtr<CallbackType> MakePtr();

private:
    Owner* owner;
    Handler handler;
};

typedef Callback<LegalDocuments, HttpResponseInfo> LegalDocumentsCallback;
void bnet_Legal_ListLegalDocuments(AsyncOperationProxy* proxy, unsigned country,
                   const _impl::LegalDocumentFilter& filter, unsigned language,
                   bool downloadContent, const LegalDocumentsCallback& callback);

// src: PC_PDB_2019 0x1425917c0
class AsyncOperationProxy {
public:
    AsyncOperationProxy(bool downloadContent, const char* country, const char* language,
                        const LegalDocumentsCallback& callback,
                        const _impl::LegalDocumentFilter& filter)
    {
        bnet_Legal_ListLegalDocuments(this, bnet_LanguageStringToEnum(country), filter,
                      bnet_CountryStringToEnum(language), downloadContent, callback);
    }

    AsyncOperationProxy(AsyncOperationProxy&& other) { bnet_AsyncOperationProxy_ctor(this, other); }
    ~AsyncOperationProxy() { impl_Observer_Release(this); }

    uint64_t GetRequestID() const { return requestId; }

private:
    void* observable;
    void* observer;
    void* subscription;
    uint64_t requestId;
};
}

namespace BSPlatform {
enum BNetResult : int;
class BSLegalDocument;
class BSAsyncRequestBase;

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSLegalDocument, BSTArrayHeapAllocator>&)>
    LegalDocumentsCallback;

// src: PC_PDB_2019 0x142576fb0
class BSBethesdaPlatform {
public:
    virtual ~BSBethesdaPlatform();

private:
    friend class BSBNetAccountManager;

    bool AddRequest(uint64_t requestId, BSAsyncRequestBase* request);

    // src: reasoned partial layout of the platform state and locale fields
    bool initialized;
    bool suspended;
    bool online;
    unsigned productId;
    void* platformState;
    void* accountManager;
    void* sessionManager;
    void* modsManager;
    void* creationClubManager;
    void* loggingManager;
    void* requestMap;
    void* requestsToCancel;
    void* requestsToComplete;
    void* eventQueue;
    void* taskQueue;
    void* platformConfiguration;
    void* titleConfiguration;
    void* languageConfiguration;
    BSFixedString languageCode;
    BSFixedString defaultLanguageCode;
    BSFixedString countryCode;
};

// src: PC_PDB_2019 0x1425c31e0
class BSBNetLogger {
public:
    static void SubmitRequestForLogging(uint64_t requestId, const char* name);
};

// src: PC_PDB_2019 0x14258fb70
class BSAsyncRequestBase {
public:
    explicit BSAsyncRequestBase(bnet::AsyncOperationProxy&& proxy)
        : operation(std::move(proxy)), startTime(0), progress(0)
    {
        startTime = std::chrono::duration_cast<std::chrono::milliseconds>(
                        std::chrono::system_clock::now().time_since_epoch())
                        .count();
    }

    virtual ~BSAsyncRequestBase();

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton()->Allocate(size, 0, false);
    }

    static void operator delete(void* block)
    {
        MemoryManager::GetSingleton()->Deallocate(block, false);
    }

private:
    bnet::AsyncOperationProxy operation;
    int64_t startTime;
    BSFixedString name;
    unsigned progress;
};

typedef std::_Func_class<void, BNetResult, uint64_t,
                         const BSTArray<BSLegalDocument, BSTArrayHeapAllocator>&,
                         std::_Nil, std::_Nil, std::_Nil, std::_Nil>
    LegalDocumentsCallbackBase;

void std_Func_class_Resetm(LegalDocumentsCallbackBase* destination, LegalDocumentsCallback&& source);

// src: RTTI
template <class Callback>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    BSAsyncRequest(bnet::AsyncOperationProxy&& operation, Callback&& callback)
        : BSAsyncRequestBase(std::move(operation)), callbackStorage(std::move(callback))
    {}

    virtual ~BSAsyncRequest();

private:
    // src: reasoned storage for the callback moved by the request's callable implementation
    class CallbackStorage : private LegalDocumentsCallbackBase {
    public:
        explicit CallbackStorage(Callback&& callback)
        {
            std_Func_class_Resetm(this, std::move(callback));
        }
    };

    CallbackStorage callbackStorage;
};

// src: PC_PDB_2019 0x1425b57b0
class BSBNetAccountManager {
public:
    uint64_t GetLegalDocumentsListAsync(bool abDownloadContent, LegalDocumentsCallback aCallback);

private:
    void OnListLegalDocuments(uint64_t requestId, bnet::LegalDocuments&& documents,
                              bnet::BNetError error, const bnet::HttpResponseInfo& response);

    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;
};

// src: PC_PDB_2019 0x1425b57b0
uint64_t BSBNetAccountManager::GetLegalDocumentsListAsync(bool abDownloadContent,
                                                         LegalDocumentsCallback aCallback)
{
    uint64_t requestId = UINT64_MAX;
    if (pParent && pParent->online) {
        bnet::AsyncOperationProxy asyncProxy(
            abDownloadContent,
            pParent->countryCode.c_str(),
            pParent->languageCode.c_str(),
            bnet::CallbackBind<bnet::LegalDocumentsCallback, BSBNetAccountManager>(
                this, &BSBNetAccountManager::OnListLegalDocuments),
            bnet::_impl::LegalDocumentFilterStorage(DAT_143045e50));
        requestId = asyncProxy.GetRequestID();
        if (requestId != UINT64_MAX) {
            BSAsyncRequestBase* request = new BSAsyncRequest<LegalDocumentsCallback>(
                std::move(asyncProxy), std::move(aCallback));
            pParent->AddRequest(requestId, request);
            BSBNetLogger::SubmitRequestForLogging(requestId, "bnet::Legal::ListLegalDocuments");
        }
    }
    return requestId;
}
}
}   // namespace f4m_1425b57b0
