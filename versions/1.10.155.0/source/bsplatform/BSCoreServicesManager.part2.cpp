#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stdint.h>
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <xmemory>
#include <xutility>
#include <chrono>
#include <functional>
#include <utility>

// @f4 0x1425db840
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<st   functional:516
namespace f4m_1425db850 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143049698;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143049698;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425db850

// @f4 0x1425db8c0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_   functional:516
namespace f4m_1425db8d0 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_1430496d8;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_2(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_1430496d8;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425db8d0

// @f4 0x1425db940
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset<<lambda_b868380e375d6   functional:516
namespace f4m_1425db950 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143049698;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143049698;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425db950

// @f4 0x1425db9c0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_   functional:516
namespace f4m_1425db9d0 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_1430496d8;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_2(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_1430496d8;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425db9d0

// @f4 0x1425dba40
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_b868380   functional:516
namespace f4m_1425dba50 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143049698;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143049698;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425dba50

// @f4 0x1425dbac0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_   functional:516
namespace f4m_1425dbad0 {
// src: PDB 1.10.155
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const & __ptr64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_d63480f72a49d2082d1e27bc3155bb9a>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const & __ptr64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> > >

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern const unsigned char DAT_1430496d8[];

extern void *MemoryManager_Allocate(void *manager, unsigned int size, unsigned int alignment, unsigned int zeroed); // src: PDB 1.10.155 MemoryManager::Allocate
extern void MemoryManager_UpdateInitState(void *cbuffer, unsigned int *fence); // src: PDB 1.10.155 MemoryManager::UpdateInitState

namespace std {
	__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct FuncImpl {
	const void *vtable;
	void *field08;
	void *field10;
};

struct FuncClass {
	char pad[0x18];
	FuncImpl *impl;
};

struct LambdaVal {
	void *eresult;
	void *arStatusInfoOut;
};

void std_Func_class_Reset_alloc_2(FuncClass *func, LambdaVal *val, void *allocator) // src: PDB 1.10.155
{
	FuncImpl *impl;

	if (DAT_1438cce00 != 2) {
		MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
	}

	impl = (FuncImpl *)MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, 0);
	if (impl == nullptr) {
		std::_Xbad_alloc();
		__debugbreak();
	}

	impl->vtable = DAT_1430496d8;
	impl->field08 = val->eresult;
	impl->field10 = val->arStatusInfoOut;
	func->impl = impl;
}
}   // namespace f4m_1425dbad0

// @f4 0x1425dbd40
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &)> >::BSAsyncRequest<std::function<void __cdecl(enum BS   bsasyncrequest.h:167
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425dbd50 {
#define _VARIADIC_MAX 10

template<class T, class Allocator> class BSTArray;
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(BSFixedString&&);
    ~BSFixedString();
private:
    const char* data;
};
namespace bnet {
class AsyncOperationProxy {
public:
    AsyncOperationProxy(AsyncOperationProxy&& other) { bnet_AsyncOperationProxy_ctor(other); }
    ~AsyncOperationProxy();
private:
    void bnet_AsyncOperationProxy_ctor(AsyncOperationProxy& other);
    unsigned char observer[24];
    unsigned long long m_operationId;
};
}
namespace BSPlatform {
enum BNetResult : int;
class BSCreation;
struct BSExternalServerStatusInfo;
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
protected:
    BSAsyncRequestBase(bnet::AsyncOperationProxy&& aAsyncProxy)
        : proxy(std::move(aAsyncProxy)), startTime(0), state(0)
    {
        startTime = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
    }
    BSAsyncRequestBase(BSAsyncRequestBase&& other)
        : proxy(std::move(other.proxy)), startTime(other.startTime),
          name(std::move(other.name)), state(other.state) {}
private:
    bnet::AsyncOperationProxy proxy;
    long long startTime;
    BSFixedString name;
    unsigned state;
};
template<class Callback>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, Callback&& aCallback);
    BSAsyncRequest(BSAsyncRequest&& other);
private:
    Callback callback;
};
typedef std::function<void (BNetResult, unsigned long long, const BSExternalServerStatusInfo&)> RequestCallback;
// src: PC_PDB_2019 0x1425dbd50
template<> BSAsyncRequest<RequestCallback>::BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, RequestCallback&& aCallback)
    : BSAsyncRequestBase(std::move(aAsyncProxy)), callback(std::move(aCallback)) {}
}
}   // namespace f4m_1425dbd50
#pragma pop_macro("_VARIADIC_MAX")
