#include "f4_common.h"
#include <intrin.h>

// @f4 0x1425dfcc0
// ?Logout@InternalUser@bnet@@QEAAXAEBVUser@2@@Z
namespace f4m_1425dfcd0 {
// src: PC_PDB_2019 0x1425dfcd0
// Target: bnet::InternalUser::Logout(class bnet::User const &)  [bnet_InternalUser_Logout]

namespace bnet_std { struct void_t; }

namespace bnet {

class HttpResponseInfo;
class User;
enum BNetError {};

template <typename T1, typename T2> class Callback {
public:
    virtual ~Callback() {}
    char _pad[0x8];
};

template <typename C, typename F> class CallbackWrapper : public C {
public:
    char _pad[0x440];
};

namespace _impl {
class AsyncOperation;
template <typename A, typename E> class Observable { char _pad[0x20]; };
template <typename O> class Observer {
public:
    ~Observer() { Release(); }
    void Release();
    void* _pad[4];
};
}

class AsyncOperationProxy : public _impl::Observer< _impl::Observable<_impl::AsyncOperation, BNetError> > {
public:
    AsyncOperationProxy() {}
    AsyncOperationProxy(const AsyncOperationProxy& r) : _impl::Observer< _impl::Observable<_impl::AsyncOperation, BNetError> >(r) {}
};

class InternalUser {
public:
    AsyncOperationProxy bnet_InternalUser_Logout_2(const User& user, const Callback<bnet_std::void_t, HttpResponseInfo>& callback);
};

}

struct LogoutFunctor {
    LogoutFunctor() {}
};
bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, LogoutFunctor> bnet_MakeCallback(LogoutFunctor&& functor);

void __cdecl bnet_InternalUser_Logout(bnet::InternalUser* pthis, const bnet::User& user)
{
    pthis->bnet_InternalUser_Logout_2(user, bnet_MakeCallback(LogoutFunctor()));
}
}   // namespace f4m_1425dfcd0

// @f4 0x1425dfd80
// ?Logout@User@bnet@@QEAAXXZ
namespace f4m_1425dfd90 {
extern uint8_t* bnet_g_bnet;
extern uint64_t impl_StringUtil_CodePointLength(const char*);

// The text the request is made from. Its destructor has nothing to do.
struct RequestText
{
    virtual ~RequestText() {}

    uint8_t data[1096];
};

extern RequestText bnet_MakeCallback_2(void*);

struct Request;
extern void impl_Observer_Release(Request*);

// Sent as soon as it is made.
struct Request
{
    Request(int64_t* a1, int kind, const RequestText& text);
    ~Request() { impl_Observer_Release(this); }

    uint8_t data[32];
};

extern void bnet_InternalUser_Logout(void*, void*);

void bnet_User_Logout(int64_t* a1)
{
    uint64_t s498;
    long n = _InterlockedOr((long*)((uint8_t*)(uintptr_t)a1[0] + 0x15d0), 0);
    if (n == 0 &&
        bnet_g_bnet != 0 &&
        *(char*)(bnet_g_bnet + 0x1b11c) != 0 &&
        impl_StringUtil_CodePointLength((const char*)(bnet_g_bnet + 0x1b090)) != 0)
    {
        Request(a1, 0, bnet_MakeCallback_2(&s498));
    }
    bnet_InternalUser_Logout((void*)(uintptr_t)a1[0], (void*)a1);
}
}   // namespace f4m_1425dfd90
