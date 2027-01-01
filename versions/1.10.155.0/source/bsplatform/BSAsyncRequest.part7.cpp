#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stdint.h>
#include <functional>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <bitset>

// @f4 0x1425e6430
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> >::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> >   bsasyncrequest.h:175
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425e6440 {
// Move constructor of an async request that carries a std::function completion callback:
// moves the request base (sub-object, id, name, flag) then the callback.
// src: names from shared map: BSPlatform::BSAsyncRequest<std::function<void(BNetResult,unsigned __int64)>> move ctor, BSAsyncRequestBase vtable,
// BSFixedString move ctor, std::function; reasoned: Sub_FUN_1425ada40 (unnamed copy ctor), member names
#define _VARIADIC_MAX 10
struct Sub_FUN_1425ada40 {
    __int64 data[4];
    Sub_FUN_1425ada40(const Sub_FUN_1425ada40& o);
    ~Sub_FUN_1425ada40();
};
class BSFixedString {
public:
    BSFixedString(BSFixedString&& o);
    void* pStr;
};
namespace BSPlatform {
enum BNetResult { BNetResult_None };
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    BSAsyncRequestBase(BSAsyncRequestBase&& o) : sub(o.sub), id(o.id), name(static_cast<BSFixedString&&>(o.name)), flag(o.flag) {}
protected:
    Sub_FUN_1425ada40 sub;
    __int64 id;
    BSFixedString name;
    int flag;
};
template <class F> class BSAsyncRequest : public BSAsyncRequestBase {
public:
    BSAsyncRequest(BSAsyncRequest&& o);
    F callback;
};
template <class F> BSAsyncRequest<F>::BSAsyncRequest(BSAsyncRequest<F>&& o)
    : BSAsyncRequestBase(static_cast<BSAsyncRequestBase&&>(o)), callback(static_cast<F&&>(o.callback)) {}
template class BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)> >;
}
}   // namespace f4m_1425e6440
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425e64b0
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)> >::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __in   bsasyncrequest.h:175
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425e64c0 {
// Move constructor of an async request that carries a std::function completion callback:
// moves the request base (sub-object, id, name, flag) then the callback.
// src: names from shared map: BSPlatform::BSAsyncRequest<std::function<void(BNetResult,unsigned __int64)>> move ctor, BSAsyncRequestBase vtable,
// BSFixedString move ctor, std::function; reasoned: Sub_FUN_1425ada40 (unnamed copy ctor), member names
#define _VARIADIC_MAX 10
struct Sub_FUN_1425ada40 {
    __int64 data[4];
    Sub_FUN_1425ada40(const Sub_FUN_1425ada40& o);
    ~Sub_FUN_1425ada40();
};
class BSFixedString {
public:
    BSFixedString(BSFixedString&& o);
    void* pStr;
};
namespace BSPlatform {
enum BNetResult { BNetResult_None };
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    BSAsyncRequestBase(BSAsyncRequestBase&& o) : sub(o.sub), id(o.id), name(static_cast<BSFixedString&&>(o.name)), flag(o.flag) {}
protected:
    Sub_FUN_1425ada40 sub;
    __int64 id;
    BSFixedString name;
    int flag;
};
template <class F> class BSAsyncRequest : public BSAsyncRequestBase {
public:
    BSAsyncRequest(BSAsyncRequest&& o);
    F callback;
};
template <class F> BSAsyncRequest<F>::BSAsyncRequest(BSAsyncRequest<F>&& o)
    : BSAsyncRequestBase(static_cast<BSAsyncRequestBase&&>(o)), callback(static_cast<F&&>(o.callback)) {}
template class BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const char*)> >;
}
}   // namespace f4m_1425e64c0
#pragma pop_macro("_VARIADIC_MAX")
