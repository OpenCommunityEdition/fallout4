#include "f4_common.h"


// @f4 0x14265d4d0
// ?ApplyResponse@VerifyLinkRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_14265d4e0 {
extern const char DAT_142c4bb83[];
extern const char DAT_14305c698[]; // "account.authentications."
extern const char DAT_14305c6b8[]; // ".service_account_id"
extern const char DAT_14305c60c[]; // "ps4"
extern const char DAT_14305c608[]; // "xb1"
extern const char DAT_14305c600[]; // "steam"
extern const char DAT_14305c610[]; // "google"
extern void (*DAT_1465a34c0)(void*);
size_t impl_StringUtil_CodePointLength(const char* text);

namespace bnet
{
class HttpResponse
{
public:
    uint32_t transportStatus;
    uint32_t status;

    uint32_t bnet_HttpResponse_GetCode();
    bool bnet_HttpResponse_HasError();
    void* bnet_HttpResponse_GetData();
};

struct BaseCallback
{
    char reserved[0x10];
    bool hasLinkResult;
    bool isLinked;
    void* error;

    void SetLinkResult(bool linked)
    {
        hasLinkResult = true;
        isLinked = linked;
    }
};

template <class T>
class UniquePtr
{
public:
    UniquePtr(UniquePtr&& other) : object(other.object), deleter(other.deleter)
    {
        other.object = 0;
        other.deleter = 0;
    }

    ~UniquePtr();

    T* object;
    void (*deleter)(T*);
};

namespace _impl
{
template <class C> class StdAllocator;

namespace _detail
{
template <class C>
struct StringBuffer
{
    C* begin;
    C* end;
    C* capacityEnd;

    StringBuffer() : begin(0), capacityEnd(0) {}
    ~StringBuffer()
    {
        if (begin)
            DAT_1465a34c0(begin);
    }
};

template <class C, size_t Capacity, bool Grow, bool Terminated, class Allocator>
class FixedString
{
public:
    explicit FixedString(const C* text)
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_heap.end = 0; // Q14: Finish initializing the heap range after the inline string.
        append(text);
    }

    __declspec(nothrow) ~FixedString() {} // Q14: The heap buffer cleanup is nonthrowing.

    void append(const C* text)
    {
        size_t len = impl_StringUtil_CodePointLength(text);
        Append(text, len);
    }

    const C* c_str() const
    {
        return m_heap.capacityEnd - m_heap.begin ? m_heap.begin : m_buffer;
    }

private:
    void Append(const C* text, size_t length);

    StringBuffer<C> m_heap;
    size_t m_length;
    C m_buffer[Capacity];
};
}
}

class VerifyLinkRequest
{
public:
    virtual void RequestSlot0();
    virtual void RequestSlot1();
    virtual void RequestSlot2();
    virtual UniquePtr<BaseCallback> ApplyResponse(HttpResponse&& response);
    virtual UniquePtr<BaseCallback> Fail(void* error);

private:
    char requestStorage[0x22640];
    UniquePtr<BaseCallback> m_callback;
    char linkStorage[0x10];
    int m_provider;
};

struct JsonString
{
    const char* data;
    size_t length;

    bool read(void* json, const char* key);
};
}

void bnet_HttpRequest_SetResponseInfo(bnet::VerifyLinkRequest* request, bnet::HttpResponse* response);
void* bnet_StatusCodeToUslError(uint32_t status, uint32_t error);
int bnet_ElementNode_GetString(void* json, const char* key, bnet::JsonString* result);

namespace bnet
{
inline bool JsonString::read(void* json, const char* key)
{
    return bnet_ElementNode_GetString(json, key, this) == 0;
}

// src: PDB 1.10.155 0x14265d4e0
UniquePtr<BaseCallback> VerifyLinkRequest::ApplyResponse(HttpResponse&& response)
{
    bnet_HttpRequest_SetResponseInfo(this, &response);
    const uint32_t status = response.status;
    void* error = bnet_StatusCodeToUslError(status, response.bnet_HttpResponse_GetCode());
    if (response.bnet_HttpResponse_HasError())
    {
        m_callback.object->SetLinkResult(false);
        return Fail(error);
    }

    _impl::_detail::FixedString<char, 64, true, true, _impl::StdAllocator<char> > key(DAT_14305c698);
    const char* provider;
    switch (m_provider)
    {
    case 0: provider = DAT_14305c608; break;
    case 1: provider = DAT_14305c60c; break;
    case 2: provider = DAT_14305c600; break;
    case 3: provider = DAT_14305c610; break;
    default: provider = DAT_142c4bb83; break;
    }
    key.append(provider);
    key.append(DAT_14305c6b8);

    JsonString accountId = { 0, 0 };
    const char* path = key.c_str();
    const bool found = bnet_ElementNode_GetString(response.bnet_HttpResponse_GetData(), path, &accountId) == 0;
    if (found && accountId.length > 0)
    {
        m_callback.object->SetLinkResult(true);
    }
    else
    {
        m_callback.object->SetLinkResult(false);
    }
    m_callback.object->error = error;
    return static_cast<UniquePtr<BaseCallback>&&>(m_callback);
}
}
}   // namespace f4m_14265d4e0
