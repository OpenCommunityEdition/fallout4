#include "f4_common.h"
#include "MemoryManager.h"
#include <vector>
#include "BSTArray.h"
#include <cstdint>
#include <cstddef>
#include <functional>
#include <memory>
#include "BSFixedString.h"
#include <chrono>
#include <new>
#include <cstring>
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <utility>
#include <string.h>
#include <algorithm>
#include <type_traits>
#include <atomic>
#include <xutility>
#include <stdexcept>
#include <stdarg.h>
#include <string>
#include <wchar.h>
#include <stdio.h>
#include <assert.h>
#include <ctype.h>
#include <windows.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x14257cbb0
// BSPlatform::BSModsManager::BSModsManager   bsmodsmanager.cpp:54
namespace f4m_14257cbc0 {
namespace BSPlatform {

class BSBethesdaPlatform;
class BSBNetAccountManager;

void BSTArrayBase_ctor(void* apArray);
void BSTArrayHeapAllocator_ctor(void* apAllocator);

struct Alloc14257cbc0
{
    void* data;
    unsigned int capacity;

    Alloc14257cbc0() { BSTArrayHeapAllocator_ctor(this); }
    ~Alloc14257cbc0();
};

struct Count14257cbc0
{
    unsigned int size;

    Count14257cbc0() { BSTArrayBase_ctor(this); }
    ~Count14257cbc0();
};

struct Array14257cbc0
{
    Alloc14257cbc0 allocator;
    Count14257cbc0 count;
};

class BSModsManager
{
public:
    // src: PC_PDB_2019 0x14257cbc0
    BSModsManager(BSBethesdaPlatform* apParent, BSBNetAccountManager* apAccountManager);

    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
    unsigned __int64 uiUploadBufferSize;
    unsigned __int64 uiDownloadBufferSize;
    Array14257cbc0 CachedCategories;
};

BSModsManager::BSModsManager(BSBethesdaPlatform* apParent, BSBNetAccountManager* apAccountManager)
    : pParent(apParent)
    , pAccountManager(apAccountManager)
    , uiUploadBufferSize(0x3200000)
    , uiDownloadBufferSize(0x100000)
{
}

}
}   // namespace f4m_14257cbc0

// @f4 0x14257cc10
// BSPlatform::BSModsManager::~BSModsManager   bsmodsmanager.cpp:61
namespace f4m_14257cc20 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void* BSTArray_dtor(void*);

void BSPlatform_BSModsManager_dtor(Object* apArg1)
{
    BSTArray_dtor(&apArg1->m20);
}
}   // namespace f4m_14257cc20

// @f4 0x14257cc20
// BSPlatform::BSModsManager::Initialize   bsmodsmanager.cpp:69
namespace f4m_14257cc30 {
extern uint32_t DAT_1438add60;
extern uint32_t DAT_1438add78;

// Reasoned: applies the configured overrides when set.
struct FUN_14257cc30_Settings
{
    void BSPlatform_BSModsManager_Initialize();

    uint8_t  unk00[0x10];
    uint64_t first;  // 0x10
    uint64_t second; // 0x18
};

void FUN_14257cc30_Settings::BSPlatform_BSModsManager_Initialize()
{
    uint64_t value = DAT_1438add60;
    if (value)
        first = value;
    value = DAT_1438add78;
    if (value)
        second = value;
}
}   // namespace f4m_14257cc30

// @f4 0x14257cc50
// BSPlatform::BSModsManager::Shutdown   bsmodsmanager.cpp:87
namespace f4m_14257cc60 {
// Does nothing (an empty override or callback).
void BSPlatform_BSModsManager_Shutdown()
{
}
}   // namespace f4m_14257cc60

// @f4 0x14257cc60
// BSPlatform::BSModsManager::Update   bsmodsmanager.cpp:95
namespace f4m_14257cc70 {
// Does nothing (an empty override or callback).
void BSPlatform_BSModsManager_Update()
{
}
}   // namespace f4m_14257cc70

// @f4 0x14257cc70
// BSPlatform::BSModsManager::IsPlatformInitialized   bsmodsmanager.cpp:104
namespace f4m_14257cc80 {
struct TargetObject
{
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
};

extern "C" bool BSPlatform_BSModsManager_IsPlatformInitialized(TargetObject* self)
{
    TargetObject* target = (TargetObject*)self->unk00;
    if (target != nullptr && target->unk0a != 0)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_14257cc80

// @f4 0x14257cc90
// BSPlatform::BSModsManager::IsLoggedIn   bsmodsmanager.cpp:113
namespace f4m_14257cca0 {
extern "C" bool BSPlatform_BSBNetAccountManager_IsLoggedIn(void* self, uint8_t flag);

struct FUN_14257cca0_Struct {
    uint8_t* unk00;
    void* unk08;
};

extern "C" bool BSPlatform_BSModsManager_IsLoggedIn(FUN_14257cca0_Struct* self)
{
    uint8_t* p = self->unk00;
    if (p != nullptr && p[0xA] != 0) {
        void* q = self->unk08;
        if (q != nullptr && BSPlatform_BSBNetAccountManager_IsLoggedIn(q, 1)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14257cca0

// @f4 0x14257d6f0
// BSPlatform::BSModsManager::UpdateUGC   bsmodsmanager.cpp:270
namespace f4m_14257d700 {
#define _VARIADIC_MAX 10

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern const char DAT_142c4bb83[];
}
extern void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern void* MemoryManager_Allocate(char* mgr, size_t sz, unsigned int align, bool aligned);

__forceinline void* __cdecl operator new(size_t sz) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
}
void __cdecl operator delete(void* p) throw();


class BSStorage {
public:
    virtual ~BSStorage();
};

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc>
class BSStringT {
public:
    bool Set(const char* apStr, size_t aLen);
    void Clear() { Set(DAT_142c4bb83, 0); }
};

template <class T, class Alloc>
class BSTArray : public Alloc {
public:
    uint32_t size;
    uint32_t padSize;
    void Clear() {
        T* p = static_cast<T*>(this->data);
        if (p) {
            uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i) {
                p[i].~T();
            }
            this->Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSSearchParams;
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    uint8_t data[0x158];
    ~BSUserContent();
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t)> Fn_14257d700;
} // namespace BSPlatform

typedef BSPlatform::Fn_14257d700 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSModsManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
public:
    bool IsLoggedIn(bool abCheck) const;
};

class BSModsManager {
    void BSPlatform_BSModsManager_UpdateUGCSyncCallback(BNetResult aeRes, uint64_t auiReqId, BNetResult* apOutRes);
    bool IsReady() const { return pPlatform && pPlatform->bInitialized && pAccountMgr && pAccountMgr->IsLoggedIn(true); }
public:
    BSBethesdaPlatform* pPlatform;
    BSBNetAccountManager* pAccountMgr;

    uint64_t UpdateUGCAsync(const BSUserContent& arContent, Fn_t aCb);
    BNetResult UpdateUGC(const BSUserContent& arContent);
};

// Dispatches UpdateUGC synchronously via UpdateUGCAsync and flushes the platform request.
// src: PC_PDB_2019 0x14257d700
BNetResult BSModsManager::UpdateUGC(const BSUserContent& arContent) {
    BNetResult eRes = static_cast<BNetResult>(4);
    if (IsReady()) {
        uint64_t reqId = UpdateUGCAsync(arContent, std::bind(&BSModsManager::BSPlatform_BSModsManager_UpdateUGCSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eRes));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(7);
}

} // namespace BSPlatform
}   // namespace f4m_14257d700

// @f4 0x14257e270
// BSPlatform::BSModsManager::DeleteUGC   bsmodsmanager.cpp:524
namespace f4m_14257e280 {
#define _VARIADIC_MAX 10

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern const char DAT_142c4bb83[];
}
extern void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern void* MemoryManager_Allocate(char* mgr, size_t sz, unsigned int align, bool aligned);

__forceinline void* __cdecl operator new(size_t sz) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
}
void __cdecl operator delete(void* p) throw();


class BSStorage {
public:
    virtual ~BSStorage();
};

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc>
class BSStringT {
public:
    bool Set(const char* apStr, size_t aLen);
    void Clear() { Set(DAT_142c4bb83, 0); }
};

template <class T, class Alloc>
class BSTArray : public Alloc {
public:
    uint32_t size;
    uint32_t padSize;
    void Clear() {
        T* p = static_cast<T*>(this->data);
        if (p) {
            uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i) {
                p[i].~T();
            }
            this->Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSSearchParams;
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    uint8_t data[0x158];
    ~BSUserContent();
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t)> Fn_14257e280;
} // namespace BSPlatform

typedef BSPlatform::Fn_14257e280 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSModsManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
public:
    bool IsLoggedIn(bool abCheck) const;
};

class BSModsManager {
    void BSPlatform_BSModsManager_DeleteUGCSyncCallback(BNetResult aeRes, uint64_t auiReqId, BNetResult* apOutRes);
    bool IsReady() const { return pPlatform && pPlatform->bInitialized && pAccountMgr && pAccountMgr->IsLoggedIn(true); }
public:
    BSBethesdaPlatform* pPlatform;
    BSBNetAccountManager* pAccountMgr;

    uint64_t DeleteUGCAsync(const char* apId, Fn_t aCb);
    BNetResult DeleteUGC(const char* apId);
};

// Dispatches DeleteUGC synchronously via DeleteUGCAsync and flushes the platform request.
// src: PC_PDB_2019 0x14257e280
BNetResult BSModsManager::DeleteUGC(const char* apId) {
    BNetResult eRes = static_cast<BNetResult>(4);
    if (IsReady()) {
        uint64_t reqId = DeleteUGCAsync(apId, std::bind(&BSModsManager::BSPlatform_BSModsManager_DeleteUGCSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eRes));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(7);
}

} // namespace BSPlatform
}   // namespace f4m_14257e280

// @f4 0x14257e5a0
// BSPlatform::BSModsManager::UploadBinaryData   bsmodsmanager.cpp:624
namespace f4m_14257e5b0 {
#define _VARIADIC_MAX 10

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern const char DAT_142c4bb83[];
}
extern void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern void* MemoryManager_Allocate(char* mgr, size_t sz, unsigned int align, bool aligned);

__forceinline void* __cdecl operator new(size_t sz) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
}
void __cdecl operator delete(void* p) throw();


class BSStorage {
public:
    virtual ~BSStorage();
};

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc>
class BSStringT {
public:
    bool Set(const char* apStr, size_t aLen);
    void Clear() { Set(DAT_142c4bb83, 0); }
};

template <class T, class Alloc>
class BSTArray : public Alloc {
public:
    uint32_t size;
    uint32_t padSize;
    void Clear() {
        T* p = static_cast<T*>(this->data);
        if (p) {
            uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i) {
                p[i].~T();
            }
            this->Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSSearchParams;
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    uint8_t data[0x158];
    ~BSUserContent();
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t)> Fn_14257e5b0;
} // namespace BSPlatform

typedef BSPlatform::Fn_14257e5b0 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSModsManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
public:
    bool IsLoggedIn(bool abCheck) const;
};

class BSModsManager {
    void BSPlatform_BSModsManager_UploadBinaryDataSyncCallback(BNetResult aeRes, uint64_t auiReqId, BNetResult* apOutRes);
    bool IsReady() const { return pPlatform && pPlatform->bInitialized && pAccountMgr && pAccountMgr->IsLoggedIn(true); }
public:
    BSBethesdaPlatform* pPlatform;
    BSBNetAccountManager* pAccountMgr;

    uint64_t UploadBinaryDataAsync(const char* apId, std::unique_ptr<BSStorage> aStorage, Fn_t aCb);
    BNetResult UploadBinaryData(const char* apId, std::unique_ptr<BSStorage> aStorage);
};

// Dispatches UploadBinaryData synchronously via UploadBinaryDataAsync and flushes the platform request.
// src: PC_PDB_2019 0x14257e5b0
BNetResult BSModsManager::UploadBinaryData(const char* apId, std::unique_ptr<BSStorage> aStorage) {
    BNetResult eRes = static_cast<BNetResult>(4);
    if (IsReady()) {
        uint64_t reqId = UploadBinaryDataAsync(apId, std::move(aStorage), std::bind(&BSModsManager::BSPlatform_BSModsManager_UploadBinaryDataSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eRes));
        pPlatform->FlushRequest(reqId);
    } else {
        eRes = static_cast<BNetResult>(7);
    }
    return eRes;
}

} // namespace BSPlatform
}   // namespace f4m_14257e5b0

// @f4 0x14257e6d0
// BSPlatform::BSModsManager::UploadBinaryDataAsync   bsmodsmanager.cpp:648
namespace f4m_14257e6e0 {
// src: PC_PDB_2019 0x14257e6e0
#define _VARIADIC_MAX 10

inline void operator delete[](void* apMemory) {
  MemoryManager::Instance().Deallocate(apMemory, false);
}

namespace bnet_std {
struct void_t {};
}

namespace bnet {

enum BNetError : unsigned long long { BNET_OK = 0 };

namespace _impl {

class AsyncOperation;

template <class T, class E>
class Observable {};

template <class T>
class Observer {
public:
  ~Observer() { Release(); }
  void Release();
};

}

template <size_t N>
class FixedString {
public:
  FixedString() : uiSize(0) { cData[0] = 0; }

  size_t uiSize;
  char cData[N];
};

class BaseCallback {
public:
  BaseCallback() : iHandle(-1), bFlag(false) {}
  virtual ~BaseCallback() {}

  long long iHandle;  // 0x08
  bool bFlag;         // 0x10
};

class HttpResponseInfo {
public:
  HttpResponseInfo() : pData(0), iStatus(-1), iCode(-1) {}

  void* pData;                 // 0x00
  int iStatus;                 // 0x08
  int iCode;                   // 0x0C
  void* pUnk10;                // 0x10
  FixedString<0x208> strUrl;   // 0x18
  FixedString<0x200> strBody;  // 0x228
};

template <class T>
class UniquePtr {
public:
  UniquePtr() : pPtr(0), pDeleter(0) {}
  ~UniquePtr() {
    if (pDeleter)
      pDeleter(pPtr);
    pPtr = 0;
  }

  T* pPtr;
  void (*pDeleter)(T*);
};

template <class T, class R>
class Callback : public BaseCallback {
public:
  typedef T Result;

  virtual ~Callback() {}

  T result;  // 0x18
  R info;
};

class UgcChunkUploadResult;

template <class TCallback, class T>
class CallbackBind : public TCallback {
public:
  typedef void (T::*Function)(uint64_t, typename TCallback::Result&&, BNetError, const HttpResponseInfo&);

  CallbackBind(T* apObject, Function apFunction) : pObject(apObject), pFunction(apFunction) {}
  virtual void Call();

  T* pObject;
  Function pFunction;
};

}

class AsyncProxy_FUN_1425ada40
    : public bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > {
public:
  AsyncProxy_FUN_1425ada40(const AsyncProxy_FUN_1425ada40& aOther);

  char pad00[0x18];
  uint64_t uiId;
};

AsyncProxy_FUN_1425ada40 bnet_Ugc_UploadContentByChunks(void* apAccount, const char* apContentId, const char* apFileName,
                                       uint64_t auiChunkCount, uint8_t* apBuffer, uint64_t auiChunkSize,
                                       uint64_t auiSize, bnet::BaseCallback& aCallback);

class BSStorage {
public:
  virtual ~BSStorage();
  virtual uint64_t GetSize() const;
  virtual void v2();
  virtual void v3();
  virtual int Read(uint64_t auiBytes, void* apBuffer);
};

namespace BSPlatform {

enum BNetResult { BNETRESULT_OK = 0 };

class BSAsyncRequestBase {
public:
  BSAsyncRequestBase(const AsyncProxy_FUN_1425ada40& aOperation) : operation(aOperation), iTimeSent(0), uiUnk38(0) {
    iTimeSent = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch())
                    .count();
  }
  virtual ~BSAsyncRequestBase();

  static __forceinline void* operator new(size_t aSize) {
    return MemoryManager::Instance().Allocate(aSize, 0, false);
  }
  static void operator delete(void* apMemory);

  AsyncProxy_FUN_1425ada40 operation;  // 0x08
  long long iTimeSent;      // 0x28
  BSFixedString strName;    // 0x30
  uint32_t uiUnk38;         // 0x38
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  BSAsyncRequest(const AsyncProxy_FUN_1425ada40& aOperation, T&& aCallback)
      : BSAsyncRequestBase(aOperation), callback(std::move(aCallback)) {}
  virtual ~BSAsyncRequest() {}

  T callback;  // 0x40
};

class BSBethesdaPlatform {
public:
  char pad00[0xa];
  bool bInitialized;  // 0x0A

private:
  friend class BSModsManager;
  bool AddRequest(uint64_t auiId, BSAsyncRequestBase* apRequest);
};

class BSBNetLogger {
public:
  static void SubmitRequestForLogging(uint64_t auiId, const char* apName);
};

class BSBNetAccountManager {
public:
  bool IsLoggedIn(bool abRefresh) const;
  void* GetAccount() const { return pAccount; }

  void* pUnk00;    // 0x00
  void* pUnk08;    // 0x08
  void* pAccount;  // 0x10
};

typedef std::function<void(BNetResult, uint64_t)> UploadCallback;

class BSUploadRequest_FUN_1425e5e70 : public BSAsyncRequestBase {
public:
  BSUploadRequest_FUN_1425e5e70(const AsyncProxy_FUN_1425ada40& aOperation, UploadCallback& aCallback);

  static void* operator new(size_t aSize) { return ::operator new(aSize); }

  char pad40[0x20];                       // 0x40
  std::unique_ptr<BSStorage> upSource;    // 0x60
  uint64_t uiSize;                        // 0x68
  std::unique_ptr<uint8_t[]> upBuffer;    // 0x70
  uint64_t uiChunkSize;                   // 0x78
  uint64_t uiChunkCount;                  // 0x80
  char pad88[0x10];                       // 0x88
};

class BSModsManager {
public:
  typedef bnet::UniquePtr<bnet::UgcChunkUploadResult> ResultPtr;

  uint64_t UploadBinaryDataAsync(const char* apContentId, std::unique_ptr<BSStorage> aupSource,
                                 UploadCallback aCallback);

  BSBethesdaPlatform* pPlatform;         // 0x00
  BSBNetAccountManager* pAccountManager; // 0x08
  uint64_t uiChunkSize;                  // 0x10

private:
  void OnUploadBinaryData(uint64_t auiId, ResultPtr&& aResult, bnet::BNetError aeError,
                          const bnet::HttpResponseInfo& aResponse);
};

uint64_t BSModsManager::UploadBinaryDataAsync(const char* apContentId, std::unique_ptr<BSStorage> aupSource,
                                              UploadCallback aCallback) {
  uint64_t uiRequest = static_cast<uint64_t>(-1);
  if (pPlatform && pPlatform->bInitialized && pAccountManager && pAccountManager->IsLoggedIn(true) && apContentId &&
      *apContentId && aupSource.get() && aupSource->GetSize()) {
    uint64_t uiSize = aupSource->GetSize();
    uint64_t uiChunk = uiChunkSize;
    uint64_t uiChunkCount = (uiChunk - 1 + uiSize) / uiChunk;
    if (uiChunkCount == 1)
      uiChunk = uiSize;

    std::unique_ptr<uint8_t[]> upBuffer(new uint8_t[uiChunk]);
    aupSource->Read(uiChunk, upBuffer.get());

    AsyncProxy_FUN_1425ada40 asyncProxy = bnet_Ugc_UploadContentByChunks(
        pAccountManager->GetAccount(), apContentId, "Mod.ckm", uiChunkCount, upBuffer.get(), uiChunk, uiSize,
        bnet::CallbackBind<bnet::Callback<ResultPtr, bnet::HttpResponseInfo>, BSModsManager>(
            this, &BSModsManager::OnUploadBinaryData));
    uiRequest = asyncProxy.uiId;
    if (uiRequest != static_cast<uint64_t>(-1)) {
      std::unique_ptr<BSUploadRequest_FUN_1425e5e70> upRequest(
          new BSUploadRequest_FUN_1425e5e70(asyncProxy, aCallback));
      upRequest->upSource = std::move(aupSource);
      upRequest->uiSize = uiSize;
      upRequest->upBuffer = std::move(upBuffer);
      upRequest->uiChunkSize = uiChunk;
      upRequest->uiChunkCount = uiChunkCount;
      pPlatform->AddRequest(uiRequest, upRequest.release());
      BSBNetLogger::SubmitRequestForLogging(uiRequest, "bnet::Ugc::UploadContentByChunks");
    }
  }
  return uiRequest;
}

}
}   // namespace f4m_14257e6e0

// @f4 0x14257e9d0
// BSPlatform::BSModsManager::DownloadBinaryData   bsmodsmanager.cpp:804
namespace f4m_14257e9e0 {
#define _VARIADIC_MAX 10

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern const char DAT_142c4bb83[];
}
extern void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern void* MemoryManager_Allocate(char* mgr, size_t sz, unsigned int align, bool aligned);

__forceinline void* __cdecl operator new(size_t sz) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
}
void __cdecl operator delete(void* p) throw();


class BSStorage {
public:
    virtual ~BSStorage();
};

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc>
class BSStringT {
public:
    bool Set(const char* apStr, size_t aLen);
    void Clear() { Set(DAT_142c4bb83, 0); }
};

template <class T, class Alloc>
class BSTArray : public Alloc {
public:
    uint32_t size;
    uint32_t padSize;
    void Clear() {
        T* p = static_cast<T*>(this->data);
        if (p) {
            uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i) {
                p[i].~T();
            }
            this->Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSSearchParams;
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    uint8_t data[0x158];
    ~BSUserContent();
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t, const char*)> Fn_14257e9e0;
} // namespace BSPlatform

typedef BSPlatform::Fn_14257e9e0 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSModsManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
public:
    bool IsLoggedIn(bool abCheck) const;
};

class BSModsManager {
    void BSPlatform_BSModsManager_DownloadBinaryDataSyncCallback(BNetResult aeRes, uint64_t auiReqId, const char* apStr, BNetResult* apOutRes);
    bool IsReady() const { return pPlatform && pPlatform->bInitialized && pAccountMgr && pAccountMgr->IsLoggedIn(true); }
public:
    BSBethesdaPlatform* pPlatform;
    BSBNetAccountManager* pAccountMgr;

    uint64_t DownloadBinaryDataAsync(const char* apId, int aiA, int aiB, const char* apPath, size_t aSize, Fn_t aCb);
    BNetResult DownloadBinaryData(const char* apId, int aiA, int aiB, const char* apPath, size_t aSize);
};

// Dispatches DownloadBinaryData synchronously via DownloadBinaryDataAsync and flushes the platform request.
// src: PC_PDB_2019 0x14257e9e0
BNetResult BSModsManager::DownloadBinaryData(const char* apId, int aiA, int aiB, const char* apPath, size_t aSize) {
    BNetResult eRes = static_cast<BNetResult>(4);
    if (IsReady()) {
        uint64_t reqId = DownloadBinaryDataAsync(apId, aiA, aiB, apPath, aSize, std::bind(&BSModsManager::BSPlatform_BSModsManager_DownloadBinaryDataSyncCallback, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, &eRes));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(7);
}

} // namespace BSPlatform
}   // namespace f4m_14257e9e0

// @f4 0x14257ee80
// BSPlatform::BSModsManager::DownloadImage   bsmodsmanager.cpp:961
namespace f4m_14257ee90 {
#define _VARIADIC_MAX 10

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern const char DAT_142c4bb83[];
}
extern void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern void* MemoryManager_Allocate(char* mgr, size_t sz, unsigned int align, bool aligned);

__forceinline void* __cdecl operator new(size_t sz) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
}
void __cdecl operator delete(void* p) throw();


class BSStorage {
public:
    virtual ~BSStorage();
};

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc>
class BSStringT {
public:
    bool Set(const char* apStr, size_t aLen);
    void Clear() { Set(DAT_142c4bb83, 0); }
};

template <class T, class Alloc>
class BSTArray : public Alloc {
public:
    uint32_t size;
    uint32_t padSize;
    void Clear() {
        T* p = static_cast<T*>(this->data);
        if (p) {
            uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i) {
                p[i].~T();
            }
            this->Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSSearchParams;
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    uint8_t data[0x158];
    ~BSUserContent();
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t)> Fn_14257ee90;
} // namespace BSPlatform

typedef BSPlatform::Fn_14257ee90 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSModsManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
public:
    bool IsLoggedIn(bool abCheck) const;
};

class BSModsManager {
    void BSPlatform_BSModsManager_DownloadImageSyncCallback(BNetResult aeRes, uint64_t auiReqId, BNetResult* apOutRes);
    bool IsReady() const { return pPlatform && pPlatform->bInitialized && pAccountMgr && pAccountMgr->IsLoggedIn(true); }
public:
    BSBethesdaPlatform* pPlatform;
    BSBNetAccountManager* pAccountMgr;

    uint64_t DownloadImageAsync(const char* apUrl, uint8_t* apBuf, size_t aBufSize, Fn_t aCb);
    BNetResult DownloadImage(const char* apUrl, uint8_t* apBuf, size_t aBufSize);
};

// Dispatches DownloadImage synchronously via DownloadImageAsync and flushes the platform request.
// src: PC_PDB_2019 0x14257ee90
BNetResult BSModsManager::DownloadImage(const char* apUrl, uint8_t* apBuf, size_t aBufSize) {
    BNetResult eRes = static_cast<BNetResult>(4);
    if (IsReady()) {
        uint64_t reqId = DownloadImageAsync(apUrl, apBuf, aBufSize, std::bind(&BSModsManager::BSPlatform_BSModsManager_DownloadImageSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eRes));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(7);
}

} // namespace BSPlatform
}   // namespace f4m_14257ee90

// @f4 0x14257f210
// BSPlatform::BSModsManager::Subscribe   bsmodsmanager.cpp:1088
namespace f4m_14257f220 {
#define _VARIADIC_MAX 10

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern const char DAT_142c4bb83[];
}
extern void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern void* MemoryManager_Allocate(char* mgr, size_t sz, unsigned int align, bool aligned);

__forceinline void* __cdecl operator new(size_t sz) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
}
void __cdecl operator delete(void* p) throw();


class BSStorage {
public:
    virtual ~BSStorage();
};

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc>
class BSStringT {
public:
    bool Set(const char* apStr, size_t aLen);
    void Clear() { Set(DAT_142c4bb83, 0); }
};

template <class T, class Alloc>
class BSTArray : public Alloc {
public:
    uint32_t size;
    uint32_t padSize;
    void Clear() {
        T* p = static_cast<T*>(this->data);
        if (p) {
            uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i) {
                p[i].~T();
            }
            this->Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSSearchParams;
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    uint8_t data[0x158];
    ~BSUserContent();
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t)> Fn_14257f220;
} // namespace BSPlatform

typedef BSPlatform::Fn_14257f220 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSModsManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
public:
    bool IsLoggedIn(bool abCheck) const;
};

class BSModsManager {
    void BSPlatform_BSModsManager_SubscribeSyncCallback(BNetResult aeRes, uint64_t auiReqId, BNetResult* apOutRes);
    bool IsReady() const { return pPlatform && pPlatform->bInitialized && pAccountMgr && pAccountMgr->IsLoggedIn(true); }
public:
    BSBethesdaPlatform* pPlatform;
    BSBNetAccountManager* pAccountMgr;

    uint64_t SubscribeAsync(const char* apId, Fn_t aCb);
    BNetResult Subscribe(const char* apId);
};

// Dispatches Subscribe synchronously via SubscribeAsync and flushes the platform request.
// src: PC_PDB_2019 0x14257f220
BNetResult BSModsManager::Subscribe(const char* apId) {
    BNetResult eRes = static_cast<BNetResult>(4);
    if (IsReady()) {
        uint64_t reqId = SubscribeAsync(apId, std::bind(&BSModsManager::BSPlatform_BSModsManager_SubscribeSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eRes));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(7);
}

} // namespace BSPlatform
}   // namespace f4m_14257f220

// @f4 0x14257f540
// BSPlatform::BSModsManager::Unsubscribe   bsmodsmanager.cpp:1196
namespace f4m_14257f550 {
#define _VARIADIC_MAX 10

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern const char DAT_142c4bb83[];
}
extern void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern void* MemoryManager_Allocate(char* mgr, size_t sz, unsigned int align, bool aligned);

__forceinline void* __cdecl operator new(size_t sz) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
}
void __cdecl operator delete(void* p) throw();


class BSStorage {
public:
    virtual ~BSStorage();
};

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc>
class BSStringT {
public:
    bool Set(const char* apStr, size_t aLen);
    void Clear() { Set(DAT_142c4bb83, 0); }
};

template <class T, class Alloc>
class BSTArray : public Alloc {
public:
    uint32_t size;
    uint32_t padSize;
    void Clear() {
        T* p = static_cast<T*>(this->data);
        if (p) {
            uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i) {
                p[i].~T();
            }
            this->Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSSearchParams;
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    uint8_t data[0x158];
    ~BSUserContent();
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t)> Fn_14257f550;
} // namespace BSPlatform

typedef BSPlatform::Fn_14257f550 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSModsManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
public:
    bool IsLoggedIn(bool abCheck) const;
};

class BSModsManager {
    void BSPlatform_BSModsManager_UnsubscribeSyncCallback(BNetResult aeRes, uint64_t auiReqId, BNetResult* apOutRes);
    bool IsReady() const { return pPlatform && pPlatform->bInitialized && pAccountMgr && pAccountMgr->IsLoggedIn(true); }
public:
    BSBethesdaPlatform* pPlatform;
    BSBNetAccountManager* pAccountMgr;

    uint64_t UnsubscribeAsync(const char* apId, Fn_t aCb);
    BNetResult Unsubscribe(const char* apId);
};

// Dispatches Unsubscribe synchronously via UnsubscribeAsync and flushes the platform request.
// src: PC_PDB_2019 0x14257f550
BNetResult BSModsManager::Unsubscribe(const char* apId) {
    BNetResult eRes = static_cast<BNetResult>(4);
    if (IsReady()) {
        uint64_t reqId = UnsubscribeAsync(apId, std::bind(&BSModsManager::BSPlatform_BSModsManager_UnsubscribeSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eRes));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(7);
}

} // namespace BSPlatform
}   // namespace f4m_14257f550

// @f4 0x14257f870
// BSPlatform::BSModsManager::Follow   bsmodsmanager.cpp:1304
namespace f4m_14257f880 {
#define _VARIADIC_MAX 10

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern const char DAT_142c4bb83[];
}
extern void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern void* MemoryManager_Allocate(char* mgr, size_t sz, unsigned int align, bool aligned);

__forceinline void* __cdecl operator new(size_t sz) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
}
void __cdecl operator delete(void* p) throw();


class BSStorage {
public:
    virtual ~BSStorage();
};

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc>
class BSStringT {
public:
    bool Set(const char* apStr, size_t aLen);
    void Clear() { Set(DAT_142c4bb83, 0); }
};

template <class T, class Alloc>
class BSTArray : public Alloc {
public:
    uint32_t size;
    uint32_t padSize;
    void Clear() {
        T* p = static_cast<T*>(this->data);
        if (p) {
            uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i) {
                p[i].~T();
            }
            this->Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSSearchParams;
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    uint8_t data[0x158];
    ~BSUserContent();
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t)> Fn_14257f880;
} // namespace BSPlatform

typedef BSPlatform::Fn_14257f880 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSModsManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
public:
    bool IsLoggedIn(bool abCheck) const;
};

class BSModsManager {
    void BSPlatform_BSModsManager_FollowSyncCallback(BNetResult aeRes, uint64_t auiReqId, BNetResult* apOutRes);
    bool IsReady() const { return pPlatform && pPlatform->bInitialized && pAccountMgr && pAccountMgr->IsLoggedIn(true); }
public:
    BSBethesdaPlatform* pPlatform;
    BSBNetAccountManager* pAccountMgr;

    uint64_t FollowAsync(const char* apId, Fn_t aCb);
    BNetResult Follow(const char* apId);
};

// Dispatches Follow synchronously via FollowAsync and flushes the platform request.
// src: PC_PDB_2019 0x14257f880
BNetResult BSModsManager::Follow(const char* apId) {
    BNetResult eRes = static_cast<BNetResult>(4);
    if (IsReady()) {
        uint64_t reqId = FollowAsync(apId, std::bind(&BSModsManager::BSPlatform_BSModsManager_FollowSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eRes));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(7);
}

} // namespace BSPlatform
}   // namespace f4m_14257f880

// @f4 0x14257fba0
// BSPlatform::BSModsManager::Unfollow   bsmodsmanager.cpp:1412
namespace f4m_14257fbb0 {
#define _VARIADIC_MAX 10

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern const char DAT_142c4bb83[];
}
extern void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern void* MemoryManager_Allocate(char* mgr, size_t sz, unsigned int align, bool aligned);

__forceinline void* __cdecl operator new(size_t sz) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
}
void __cdecl operator delete(void* p) throw();


class BSStorage {
public:
    virtual ~BSStorage();
};

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc>
class BSStringT {
public:
    bool Set(const char* apStr, size_t aLen);
    void Clear() { Set(DAT_142c4bb83, 0); }
};

template <class T, class Alloc>
class BSTArray : public Alloc {
public:
    uint32_t size;
    uint32_t padSize;
    void Clear() {
        T* p = static_cast<T*>(this->data);
        if (p) {
            uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i) {
                p[i].~T();
            }
            this->Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSSearchParams;
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    uint8_t data[0x158];
    ~BSUserContent();
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t)> Fn_14257fbb0;
} // namespace BSPlatform

typedef BSPlatform::Fn_14257fbb0 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSModsManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
public:
    bool IsLoggedIn(bool abCheck) const;
};

class BSModsManager {
    void BSPlatform_BSModsManager_UnfollowSyncCallback(BNetResult aeRes, uint64_t auiReqId, BNetResult* apOutRes);
    bool IsReady() const { return pPlatform && pPlatform->bInitialized && pAccountMgr && pAccountMgr->IsLoggedIn(true); }
public:
    BSBethesdaPlatform* pPlatform;
    BSBNetAccountManager* pAccountMgr;

    uint64_t UnfollowAsync(const char* apId, Fn_t aCb);
    BNetResult Unfollow(const char* apId);
};

// Dispatches Unfollow synchronously via UnfollowAsync and flushes the platform request.
// src: PC_PDB_2019 0x14257fbb0
BNetResult BSModsManager::Unfollow(const char* apId) {
    BNetResult eRes = static_cast<BNetResult>(4);
    if (IsReady()) {
        uint64_t reqId = UnfollowAsync(apId, std::bind(&BSModsManager::BSPlatform_BSModsManager_UnfollowSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eRes));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(7);
}

} // namespace BSPlatform
}   // namespace f4m_14257fbb0

// @f4 0x14257fed0
// BSPlatform::BSModsManager::RateContent   bsmodsmanager.cpp:1521
namespace f4m_14257fee0 {
#define _VARIADIC_MAX 10

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern const char DAT_142c4bb83[];
}
extern void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern void* MemoryManager_Allocate(char* mgr, size_t sz, unsigned int align, bool aligned);

__forceinline void* __cdecl operator new(size_t sz) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
}
void __cdecl operator delete(void* p) throw();


class BSStorage {
public:
    virtual ~BSStorage();
};

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc>
class BSStringT {
public:
    bool Set(const char* apStr, size_t aLen);
    void Clear() { Set(DAT_142c4bb83, 0); }
};

template <class T, class Alloc>
class BSTArray : public Alloc {
public:
    uint32_t size;
    uint32_t padSize;
    void Clear() {
        T* p = static_cast<T*>(this->data);
        if (p) {
            uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i) {
                p[i].~T();
            }
            this->Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSSearchParams;
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    uint8_t data[0x158];
    ~BSUserContent();
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t)> Fn_14257fee0;
} // namespace BSPlatform

typedef BSPlatform::Fn_14257fee0 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSModsManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
public:
    bool IsLoggedIn(bool abCheck) const;
};

class BSModsManager {
    void BSPlatform_BSModsManager_RateContentSyncCallback(BNetResult aeRes, uint64_t auiReqId, BNetResult* apOutRes);
    bool IsReady() const { return pPlatform && pPlatform->bInitialized && pAccountMgr && pAccountMgr->IsLoggedIn(true); }
public:
    BSBethesdaPlatform* pPlatform;
    BSBNetAccountManager* pAccountMgr;

    uint64_t RateContentAsync(const char* apId, int aiRating, Fn_t aCb);
    BNetResult RateContent(const char* apId, int aiRating);
};

// Dispatches RateContent synchronously via RateContentAsync and flushes the platform request.
// src: PC_PDB_2019 0x14257fee0
BNetResult BSModsManager::RateContent(const char* apId, int aiRating) {
    BNetResult eRes = static_cast<BNetResult>(4);
    if (IsReady()) {
        uint64_t reqId = RateContentAsync(apId, aiRating, std::bind(&BSModsManager::BSPlatform_BSModsManager_RateContentSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eRes));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(7);
}

} // namespace BSPlatform
}   // namespace f4m_14257fee0

// @f4 0x142580230
// BSPlatform::BSModsManager::FlagContent   bsmodsmanager.cpp:1625
namespace f4m_142580240 {
#define _VARIADIC_MAX 10

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern const char DAT_142c4bb83[];
}
extern void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern void* MemoryManager_Allocate(char* mgr, size_t sz, unsigned int align, bool aligned);

__forceinline void* __cdecl operator new(size_t sz) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
}
void __cdecl operator delete(void* p) throw();


class BSStorage {
public:
    virtual ~BSStorage();
};

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc>
class BSStringT {
public:
    bool Set(const char* apStr, size_t aLen);
    void Clear() { Set(DAT_142c4bb83, 0); }
};

template <class T, class Alloc>
class BSTArray : public Alloc {
public:
    uint32_t size;
    uint32_t padSize;
    void Clear() {
        T* p = static_cast<T*>(this->data);
        if (p) {
            uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i) {
                p[i].~T();
            }
            this->Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSSearchParams;
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    uint8_t data[0x158];
    ~BSUserContent();
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t)> Fn_142580240;
} // namespace BSPlatform

typedef BSPlatform::Fn_142580240 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSModsManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
public:
    bool IsLoggedIn(bool abCheck) const;
};

class BSModsManager {
    void BSPlatform_BSModsManager_FlagContentSyncCallback(BNetResult aeRes, uint64_t auiReqId, BNetResult* apOutRes);
    bool IsReady() const { return pPlatform && pPlatform->bInitialized && pAccountMgr && pAccountMgr->IsLoggedIn(true); }
public:
    BSBethesdaPlatform* pPlatform;
    BSBNetAccountManager* pAccountMgr;

    uint64_t FlagContentAsync(const char* apId, BSUserContent::AbuseType aeType, const char* apReason, Fn_t aCb);
    BNetResult FlagContent(const char* apId, BSUserContent::AbuseType aeType, const char* apReason);
};

// Dispatches FlagContent synchronously via FlagContentAsync and flushes the platform request.
// src: PC_PDB_2019 0x142580240
BNetResult BSModsManager::FlagContent(const char* apId, BSUserContent::AbuseType aeType, const char* apReason) {
    BNetResult eRes = static_cast<BNetResult>(4);
    if (IsReady()) {
        uint64_t reqId = FlagContentAsync(apId, aeType, apReason, std::bind(&BSModsManager::BSPlatform_BSModsManager_FlagContentSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eRes));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(7);
}

} // namespace BSPlatform
}   // namespace f4m_142580240

// @f4 0x142584490
// BSPlatform::BSModsManager::OnGetCategories   bsmodsmanager.cpp:2461
namespace f4m_1425844a0 {
// BSModsManager::OnGetCategories
// src: PC_PDB_2019 0x1425844a0

class DynamicMemoryManagementPol {};

template <class CharT, int MaxLen, class Policy>
class BSStringT {
public:
    CharT* data;
    uint16_t size;
    uint16_t maxSize;
};

template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    void Clear(bool freeMemory);
    bool SetAllocSize(uint32_t newSize);
    template <class U>
    uint32_t Add(U val);
};

namespace bnet {

enum BNetError : uint64_t {
    BNET_ERROR_NONE = 0
};

class HttpResponseInfo {
public:
    uint64_t pad;
};

class UgcCategory {
public:
    std::vector<char> vec; // +0x00..+0x17
    uint64_t len;          // +0x18
    char inlineBuf[0x40];  // +0x20..+0x5F
    const char* c_str() const {
        return vec.capacity() ? vec.data() : inlineBuf;
    }
};

class UgcListCategoriesResult {
public:
    std::vector<UgcCategory> vec; // +0x00..+0x17
    uint32_t count;               // +0x18
    uint32_t pad1c;               // +0x1c
    UgcCategory inlineBuf[1];     // +0x20

    const UgcCategory* Begin() const {
        return vec.empty() ? inlineBuf : vec.data();
    }
};

template <class T>
class UniquePtr {
public:
    T* ptr;
};

} // namespace bnet

namespace BSPlatform {

enum BNetResult : int32_t {
    BNET_RESULT_OK = 0
};

BNetResult GetBNetResult(bnet::BNetError error);

class BSBNetLogger {
public:
    static void SubmitResponseForLogging(uint64_t requestId,
                                         bnet::BNetError error,
                                         const bnet::HttpResponseInfo& responseInfo);
};

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    uint8_t pad[0x38];
};

template <class CallbackT>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    CallbackT callback;
};

class BSModsManager;

class BSBethesdaPlatform {
    friend class BSModsManager;
    BSAsyncRequestBase* GetRequest(uint64_t requestId) const;
public:
    bool DeleteRequest(uint64_t requestId);
};

class BSModsManager {
    BSBethesdaPlatform* platform; // +0x00
    uint64_t pad08;               // +0x08
    uint64_t pad10;               // +0x10
    uint64_t pad18;               // +0x18
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> categories; // +0x20

    void OnGetCategories(uint64_t requestId,
                         bnet::UniquePtr<bnet::UgcListCategoriesResult>&& result,
                         bnet::BNetError error,
                         const bnet::HttpResponseInfo& responseInfo);
};

} // namespace BSPlatform

struct CategoryCompare {
};

extern "C" {
    bnet::UgcCategory* impl_FixedVector_cend(const bnet::UgcListCategoriesResult* resp);
    uint32_t ArrayPartitionRecursive_f(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>* arr,
                           const CategoryCompare& comp,
                           uint32_t low,
                           uint32_t high);
    void ArrayQuickSortRecursive_f(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>* arr,
                       const CategoryCompare& comp,
                       uint32_t low,
                       uint32_t high);
}

static inline void SortCategories(
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arr,
    const CategoryCompare& comp)
{
    if (arr.size > 1) {
        uint32_t high = arr.size - 1;
        if (high != 0) {
            uint32_t pivot = ArrayPartitionRecursive_f(&arr, comp, 0, high);
            if (pivot > 0) {
                ArrayQuickSortRecursive_f(&arr, comp, 0, pivot - 1);
            }
            if (pivot < arr.size - 1) {
                ArrayQuickSortRecursive_f(&arr, comp, pivot + 1, high);
            }
        }
    }
}

// Handles the GetCategories async response, updating and sorting cached categories.
// src: PC_PDB_2019 0x1425844a0
void BSPlatform::BSModsManager::OnGetCategories(
    uint64_t requestId,
    bnet::UniquePtr<bnet::UgcListCategoriesResult>&& result,
    bnet::BNetError error,
    const bnet::HttpResponseInfo& responseInfo)
{
    typedef BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> CategoryArray;
    typedef std::function<void(BNetResult, uint64_t, const CategoryArray&)> CallbackType;
    typedef BSAsyncRequest<CallbackType> RequestType;

    BSBNetLogger::SubmitResponseForLogging(requestId, error, responseInfo);

    BSAsyncRequestBase* baseReq = platform->GetRequest(requestId);
    if (!baseReq) {
        return;
    }

    RequestType* req = dynamic_cast<RequestType*>(baseReq);
    if (req) {
        BNetResult bnetResult = GetBNetResult(error);
        const bnet::UgcListCategoriesResult* resp = result.ptr;
        if (resp && bnetResult == BNET_RESULT_OK) {
            categories.Clear(true);
            categories.SetAllocSize(resp->count);

            for (const bnet::UgcCategory* it = resp->Begin(); it != impl_FixedVector_cend(resp); ++it) {
                categories.Add<const char*>(it->c_str());
            }

            SortCategories(categories, CategoryCompare());
        }

        if (req->callback) {
            req->callback(bnetResult, requestId, categories);
        }
    }

    platform->DeleteRequest(requestId);
}
}   // namespace f4m_1425844a0

// @f4 0x1425847f0
// BSPlatform::BSModsManager::CreateUGCSyncCallback   bsmodsmanager.cpp:247
namespace f4m_142584800 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142584800;

struct Object_142584800
{
    int m0; // +0x0
};

void* BSStringT_Set(void*, void*, int, void*);

void* BSPlatform_BSModsManager_CreateUGCSyncCallback(void* apArg1, int apArg2, void* apArg3, void* apArg4, Object_142584800* apArg5, void* apArg6)
{
    if (apArg5 != 0)
    {
        apArg5->m0 = apArg2;
    }
    if (apArg2 == 0 && apArg6 != 0)
    {
        return BSStringT_Set(apArg6, apArg4, 0, apArg4);
    }
    return apArg5;
}
}   // namespace f4m_142584800

// @f4 0x142584820
// BSPlatform::BSModsManager::UpdateUGCSyncCallback   bsmodsmanager.cpp:390
namespace f4m_142584830 {
namespace BSPlatform {

enum BNetResult
{
    kBNetResult_Success = 0
};

class BSModsManager
{
public:
    void BSPlatform_BSModsManager_UpdateUGCSyncCallback(BNetResult result, uint64_t requestId, BNetResult* resultOut);
};

// Completion callback bound by BSModsManager::UpdateUGC: hands the request's result to the waiting caller.
void BSModsManager::BSPlatform_BSModsManager_UpdateUGCSyncCallback(BNetResult result, uint64_t, BNetResult* resultOut)
{
    if (resultOut)
        *resultOut = result;
}

}
}   // namespace f4m_142584830

// @f4 0x142584830
// BSPlatform::BSModsManager::GetUGCSyncCallback   bsmodsmanager.cpp:504
namespace f4m_142584840 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142584840;

struct Object_142584840
{
    int m0; // +0x0
};

void* BSPlatform_BSUserContent_op_assign(void*, void*, void*, void*);

void* BSPlatform_BSModsManager_GetUGCSyncCallback(void* apArg1, int apArg2, void* apArg3, void* apArg4, Object_142584840* apArg5, void* apArg6)
{
    if (apArg5 != 0)
    {
        apArg5->m0 = apArg2;
    }
    if (apArg6 != 0 && apArg2 == 0)
    {
        return BSPlatform_BSUserContent_op_assign(apArg6, apArg4, apArg3, apArg4);
    }
    return apArg5;
}
}   // namespace f4m_142584840

// @f4 0x142584860
// BSPlatform::BSModsManager::DeleteUGCSyncCallback   bsmodsmanager.cpp:608
namespace f4m_142584870 {
void BSPlatform_BSModsManager_DeleteUGCSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_142584870

// @f4 0x142584870
// BSPlatform::BSModsManager::UploadBinaryDataSyncCallback   bsmodsmanager.cpp:785
namespace f4m_142584880 {
void BSPlatform_BSModsManager_UploadBinaryDataSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_142584880

// @f4 0x142584880
// BSPlatform::BSModsManager::DownloadBinaryDataSyncCallback   bsmodsmanager.cpp:943
namespace f4m_142584890 {
void BSPlatform_BSModsManager_DownloadBinaryDataSyncCallback(void*, unsigned value, void*, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_142584890

// @f4 0x1425848a0
// BSPlatform::BSModsManager::DownloadImageSyncCallback   bsmodsmanager.cpp:1073
namespace f4m_1425848b0 {
void BSPlatform_BSModsManager_DownloadImageSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425848b0

// @f4 0x1425848b0
// BSPlatform::BSModsManager::SubscribeSyncCallback   bsmodsmanager.cpp:1181
namespace f4m_1425848c0 {
void BSPlatform_BSModsManager_SubscribeSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425848c0

// @f4 0x1425848c0
// BSPlatform::BSModsManager::UnsubscribeSyncCallback   bsmodsmanager.cpp:1289
namespace f4m_1425848d0 {
void BSPlatform_BSModsManager_UnsubscribeSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425848d0

// @f4 0x1425848d0
// BSPlatform::BSModsManager::FollowSyncCallback   bsmodsmanager.cpp:1397
namespace f4m_1425848e0 {
void BSPlatform_BSModsManager_FollowSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425848e0

// @f4 0x1425848e0
// BSPlatform::BSModsManager::UnfollowSyncCallback   bsmodsmanager.cpp:1505
namespace f4m_1425848f0 {
void BSPlatform_BSModsManager_UnfollowSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425848f0

// @f4 0x1425848f0
// BSPlatform::BSModsManager::RateContentSyncCallback   bsmodsmanager.cpp:1608
namespace f4m_142584900 {
void BSPlatform_BSModsManager_RateContentSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_142584900

// @f4 0x142584900
// BSPlatform::BSModsManager::FlagContentSyncCallback   bsmodsmanager.cpp:1711
namespace f4m_142584910 {
void BSPlatform_BSModsManager_FlagContentSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_142584910

// @f4 0x142584910
// BSPlatform::BSModsManager::GetAuthoredContentListSyncCallback   bsmodsmanager.cpp:1835
namespace f4m_142584920 {
class BSTArrayHeapAllocator;
template <class T, class Allocator>
class BSTArray
{
public:
    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& destination) const;
};

namespace BSPlatform {

enum BNetResult
{
    kBNetResult_Success = 0
};

class BSUserContent;
typedef BSTArray<BSUserContent, BSTArrayHeapAllocator> ContentArray;

class BSModsManager
{
public:
    void BSPlatform_BSModsManager_GetAuthoredContentListSyncCallback(BNetResult result, uint64_t requestId, const ContentArray& contents,
                       BNetResult* resultOut, ContentArray* contentsOut);
};

// Completion callback bound by BSModsManager::GetAuthoredContentList: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSModsManager::BSPlatform_BSModsManager_GetAuthoredContentListSyncCallback(BNetResult result, uint64_t, const ContentArray& contents,
                                     BNetResult* resultOut, ContentArray* contentsOut)
{
    if (resultOut)
        *resultOut = result;
    if (contentsOut && result == kBNetResult_Success)
        contents.CopyTo(*contentsOut);
}

}
}   // namespace f4m_142584920

// @f4 0x142584940
// BSPlatform::BSModsManager::GetSubscribedContentListSyncCallback   bsmodsmanager.cpp:1972
namespace f4m_142584950 {
class BSTArrayHeapAllocator;
template <class T, class Allocator>
class BSTArray
{
public:
    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& destination) const;
};

namespace BSPlatform {

enum BNetResult
{
    kBNetResult_Success = 0
};

class BSUserContent;
typedef BSTArray<BSUserContent, BSTArrayHeapAllocator> ContentArray;

class BSModsManager
{
public:
    void BSPlatform_BSModsManager_GetSubscribedContentListSyncCallback(BNetResult result, uint64_t requestId, const ContentArray& contents,
                       BNetResult* resultOut, ContentArray* contentsOut);
};

// Completion callback bound by BSModsManager::GetSubscribedContentList: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSModsManager::BSPlatform_BSModsManager_GetSubscribedContentListSyncCallback(BNetResult result, uint64_t, const ContentArray& contents,
                                     BNetResult* resultOut, ContentArray* contentsOut)
{
    if (resultOut)
        *resultOut = result;
    if (contentsOut && result == kBNetResult_Success)
        contents.CopyTo(*contentsOut);
}

}
}   // namespace f4m_142584950

// @f4 0x142584970
// BSPlatform::BSModsManager::GetFollowedContentListSyncCallback   bsmodsmanager.cpp:2109
namespace f4m_142584980 {
class BSTArrayHeapAllocator;
template <class T, class Allocator>
class BSTArray
{
public:
    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& destination) const;
};

namespace BSPlatform {

enum BNetResult
{
    kBNetResult_Success = 0
};

class BSUserContent;
typedef BSTArray<BSUserContent, BSTArrayHeapAllocator> ContentArray;

class BSModsManager
{
public:
    void BSPlatform_BSModsManager_GetFollowedContentListSyncCallback(BNetResult result, uint64_t requestId, const ContentArray& contents,
                       BNetResult* resultOut, ContentArray* contentsOut);
};

// Completion callback bound by BSModsManager::GetFollowedContentList: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSModsManager::BSPlatform_BSModsManager_GetFollowedContentListSyncCallback(BNetResult result, uint64_t, const ContentArray& contents,
                                     BNetResult* resultOut, ContentArray* contentsOut)
{
    if (resultOut)
        *resultOut = result;
    if (contentsOut && result == kBNetResult_Success)
        contents.CopyTo(*contentsOut);
}

}
}   // namespace f4m_142584980

// @f4 0x1425849a0
// BSPlatform::BSModsManager::GetFeaturedContentListSyncCallback   bsmodsmanager.cpp:2229
namespace f4m_1425849b0 {
class BSTArrayHeapAllocator;
template <class T, class Allocator>
class BSTArray
{
public:
    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& destination) const;
};

namespace BSPlatform {

enum BNetResult
{
    kBNetResult_Success = 0
};

class BSUserContent;
typedef BSTArray<BSUserContent, BSTArrayHeapAllocator> ContentArray;

class BSModsManager
{
public:
    void BSPlatform_BSModsManager_GetFeaturedContentListSyncCallback(BNetResult result, uint64_t requestId, const ContentArray& contents,
                       BNetResult* resultOut, ContentArray* contentsOut);
};

// Completion callback bound by BSModsManager::GetFeaturedContentList: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSModsManager::BSPlatform_BSModsManager_GetFeaturedContentListSyncCallback(BNetResult result, uint64_t, const ContentArray& contents,
                                     BNetResult* resultOut, ContentArray* contentsOut)
{
    if (resultOut)
        *resultOut = result;
    if (contentsOut && result == kBNetResult_Success)
        contents.CopyTo(*contentsOut);
}

}
}   // namespace f4m_1425849b0

// @f4 0x1425849d0
// BSPlatform::BSModsManager::SearchContentSyncCallback   bsmodsmanager.cpp:2383
namespace f4m_1425849e0 {
class BSTArrayHeapAllocator;
template <class T, class Allocator>
class BSTArray
{
public:
    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& destination) const;
};

namespace BSPlatform {

enum BNetResult
{
    kBNetResult_Success = 0
};

class BSUserContent;
typedef BSTArray<BSUserContent, BSTArrayHeapAllocator> ContentArray;

class BSModsManager
{
public:
    void BSPlatform_BSModsManager_SearchContentSyncCallback(BNetResult result, uint64_t requestId, const ContentArray& contents,
                       BNetResult* resultOut, ContentArray* contentsOut);
};

// Completion callback bound by BSModsManager::SearchContent: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSModsManager::BSPlatform_BSModsManager_SearchContentSyncCallback(BNetResult result, uint64_t, const ContentArray& contents,
                                     BNetResult* resultOut, ContentArray* contentsOut)
{
    if (resultOut)
        *resultOut = result;
    if (contentsOut && result == kBNetResult_Success)
        contents.CopyTo(*contentsOut);
}

}
}   // namespace f4m_1425849e0

// @f4 0x142584a00
// BSPlatform::BSModsManager::GetCategoriesListSyncCallback   bsmodsmanager.cpp:2516
namespace f4m_142584a10 {
class BSTArrayHeapAllocator;
template <class T, class Allocator>
class BSTArray
{
public:
    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& destination) const;
};

class DynamicMemoryManagementPol;
template <class CharType, int FixedLength, class MemoryPolicy>
class BSStringT;
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform {

enum BNetResult
{
    kBNetResult_Success = 0
};

typedef BSTArray<BSString, BSTArrayHeapAllocator> NameArray;

class BSModsManager
{
public:
    void BSPlatform_BSModsManager_GetCategoriesListSyncCallback(BNetResult result, uint64_t requestId, const NameArray& categories,
                       BNetResult* resultOut, NameArray* categoriesOut);
};

// Completion callback bound by BSModsManager::GetCategoriesList: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSModsManager::BSPlatform_BSModsManager_GetCategoriesListSyncCallback(BNetResult result, uint64_t, const NameArray& categories,
                                     BNetResult* resultOut, NameArray* categoriesOut)
{
    if (resultOut)
        *resultOut = result;
    if (categoriesOut && result == kBNetResult_Success)
        categories.CopyTo(*categoriesOut);
}

}
}   // namespace f4m_142584a10

// @f4 0x142584a30
// BSPlatform::BSModsManager::GetBlacklistSyncCallback   bsmodsmanager.cpp:2661
namespace f4m_142584a40 {
class BSTArrayHeapAllocator;
template <class T, class Allocator>
class BSTArray
{
public:
    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& destination) const;
};

class DynamicMemoryManagementPol;
template <class CharType, int FixedLength, class MemoryPolicy>
class BSStringT;
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform {

enum BNetResult
{
    kBNetResult_Success = 0
};

typedef BSTArray<BSString, BSTArrayHeapAllocator> NameArray;

class BSModsManager
{
public:
    void BSPlatform_BSModsManager_GetBlacklistSyncCallback(BNetResult result, uint64_t requestId, const NameArray& blacklist,
                       BNetResult* resultOut, NameArray* blacklistOut);
};

// Completion callback bound by BSModsManager::GetBlacklist: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSModsManager::BSPlatform_BSModsManager_GetBlacklistSyncCallback(BNetResult result, uint64_t, const NameArray& blacklist,
                                     BNetResult* resultOut, NameArray* blacklistOut)
{
    if (resultOut)
        *resultOut = result;
    if (blacklistOut && result == kBNetResult_Success)
        blacklist.CopyTo(*blacklistOut);
}

}
}   // namespace f4m_142584a40

// @f4 0x142584c20
// bnet::UgcCreationInfo::UgcCreationInfo<bnet::_impl::FixedVector<enum bnet::Platform,10,1,bnet::_impl::StdAllocator<enum bnet::Platform> > &>   ugccreationinfo.h:173
namespace f4m_142584c30 {
void detail_FixedString_Append(void* pString, const char* text);
void detail_FixedString_Append_2(void* pString, const char* text);
void detail_FixedString_Append_3(void* pString, const char* text);
const char* bnet_LanguageEnumToString(int language);
void impl_FixedVector_assign(void* pVector, void* first, void* last);

namespace std {

// src: PDB 1.10.155
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};

}  // namespace std

namespace bnet {
namespace _impl {

// src: PDB 1.10.155
class StdAllocator
{
};

// src: PDB 1.10.155
// The heap block of a string or list, freed when anything after it fails.
template <class T>
class HeapBlock : public std::_Container_base0
{
public:
    void* _Myfirst;
    void* _Mylast;
    void* _Myend;

    HeapBlock() : _Myfirst(nullptr), _Mylast(nullptr), _Myend(nullptr) {}
    ~HeapBlock();
};

template <unsigned int Size, unsigned int FlagA, unsigned int FlagB, class Allocator,
          void(__cdecl* AppendFn)(void*, const char*)>
class FixedString
{
public:
    HeapBlock<char> m_block;
    unsigned __int64 m_length;
    unsigned char m_buffer[Size];

    FixedString() : m_length(0)
    {
        m_buffer[0] = 0;
        m_block._Orphan_all();
        m_block._Mylast = m_block._Myfirst;
    }
    FixedString(const char* text) : m_length(0)
    {
        m_buffer[0] = 0;
        m_block._Orphan_all();
        m_block._Mylast = m_block._Myfirst;
        AppendFn(this, text);
    }
    ~FixedString();
};

// src: PDB 1.10.155
struct PlatformRange
{
    void* first;
    void* last;
};

// src: PDB 1.10.155
template <class T, unsigned int Capacity, unsigned int FlagA, class Allocator>
class FixedVector
{
public:
    HeapBlock<T> m_block;
    unsigned __int64 m_size;
    unsigned char m_buffer[Capacity * sizeof(T)];

    FixedVector() : m_size(0) {}
    FixedVector(PlatformRange range) : m_size(0)
    {
        impl_FixedVector_assign(this, range.first, range.last);
    }
    ~FixedVector();
};

}  // namespace _impl

// src: PDB 1.10.155
enum Platform
{
};

}  // namespace bnet

typedef bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator, detail_FixedString_Append> TitleString;
typedef bnet::_impl::FixedString<512, 1, 0, bnet::_impl::StdAllocator, detail_FixedString_Append_2> DescriptionString;
typedef bnet::_impl::FixedString<256, 1, 1, bnet::_impl::StdAllocator, nullptr> NotesString;
typedef bnet::_impl::FixedString<50, 1, 1, bnet::_impl::StdAllocator, detail_FixedString_Append_3> LanguageString;
typedef bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator, nullptr> ProductNameString;
typedef bnet::_impl::FixedString<96, 1, 1, bnet::_impl::StdAllocator, nullptr> AuthorEmailString;
typedef bnet::_impl::FixedVector<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator, nullptr>, 40, 1, bnet::_impl::StdAllocator> CategoryVector;
typedef bnet::_impl::FixedVector<bnet::Platform, 10, 1, bnet::_impl::StdAllocator> PlatformVector;
typedef bnet::_impl::FixedVector<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator, nullptr>, 16, 1, bnet::_impl::StdAllocator> RequiredModVector;
typedef bnet::_impl::FixedVector<bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator, nullptr>, 16, 1, bnet::_impl::StdAllocator> RequiredDlcVector;

namespace bnet {

// src: PDB 1.10.155
template <class T, int N>
class Optional
{
public:
    unsigned char m_unused;
    bool m_hasData;

    Optional() : m_hasData(false)
    {
    }
    ~Optional();
};

// src: PDB 1.10.155
class UgcCreationInfo
{
public:
    TitleString m_title;
    DescriptionString m_description;
    bool m_notesSet;
    NotesString m_notes;
    CategoryVector m_categories;
    bool m_langSet;
    LanguageString m_lang;
    bool m_productNameSet;
    ProductNameString m_productName;
    PlatformVector m_platforms;
    RequiredModVector m_requiredMods;
    RequiredDlcVector m_requiredDlcs;
    Optional<bool, 1> m_wip;
    Optional<bool, 1> m_cc_isCreationClubContent;
    Optional<bool, 1> m_isBundle;
    AuthorEmailString m_cc_authorEmail;

    UgcCreationInfo(const char* title, const char* description, PlatformVector& platforms);  // src: PC_PDB_2019 0x142584c30
};

// src: PDB 1.10.155
inline _impl::PlatformRange GetPlatformRange(PlatformVector& platforms)
{
    Platform* first = (Platform*)platforms.m_block._Myfirst;
    Platform* last = (Platform*)platforms.m_block._Mylast;
    Platform* end;
    if (first != last)
    {
        end = &first[platforms.m_size];
    }
    else
    {
        end = (Platform*)&platforms.m_buffer[4 * platforms.m_size];
    }
    if (first == last)
    {
        first = (Platform*)platforms.m_buffer;
    }
    _impl::PlatformRange range = { first, end };
    return range;
}

UgcCreationInfo::UgcCreationInfo(const char* title, const char* description, PlatformVector& platforms)
    : m_title(title),
      m_description(description),
      m_notesSet(false),
      m_categories(),
      m_langSet(false),
      m_lang(bnet_LanguageEnumToString(2)),
      m_productNameSet(false),
      m_platforms(GetPlatformRange(platforms)),
      m_requiredMods(),
      m_requiredDlcs(),
      m_wip(),
      m_cc_isCreationClubContent(),
      m_isBundle(),
      m_cc_authorEmail()
{
}

}  // namespace bnet
}   // namespace f4m_142584c30

// @f4 0x142585360
// bnet::_impl::FixedVector<enum bnet::Platform,10,1,bnet::_impl::StdAllocator<enum bnet::Platform> >::FixedVector<enum bnet::Platform,10,1,bnet::_impl::StdAllocator<enum bnet::Platform> ><enum bnet::Pla   fixedvector.h:123
namespace f4m_142585370 {
// src: PC_PDB_2019 0x142585370
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl(void* apFirst, void* apLast);
};

void impl_FixedVector_assign(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl::FixedVectorImpl(void* apFirst, void* apLast)
{
	m_p3 = 0;
	impl_FixedVector_assign(this, apFirst, apLast);
}
}   // namespace f4m_142585370

// @f4 0x142585850
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &)>::function<void __cdecl(enum BSPlatform::   functional:673
namespace f4m_142585860 {
// src: PC_PDB_2019 0x142585860

extern "C" {
    extern unsigned int DAT_1438cce00;
    extern char DAT_1438cc980[];
    extern char DAT_14303bb38[];
    void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);
    void* MemoryManager_Allocate(void* cbuffer, unsigned long long size, unsigned int align, bool flag);
}
namespace std { __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(); }

// Bound callable: observable qwords at 0, 8, 0x10 and 0x30.
struct BindObj {
    void* f0;
    void* f8;
    void* f10;
    char pad[0x18];
    void* f30;
};

// Heap _Func_impl: vptr at 0, callable copy at +8, +0x10, +0x18 and +0x38.
struct FuncImpl {
    const void* vtbl;
    void* f0;
    void* f8;
    void* f10;
    char pad[0x18];
    void* f30;
};

// std::function stores its impl pointer at +0x18.
struct FuncClass {
    char pad[0x18];
    FuncImpl* impl;
};

FuncClass* std_function_ctor(FuncClass* self, BindObj* src) {
    FuncImpl* impl;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    impl = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x48, 0, false);
    if (!impl) std::_Xbad_alloc();
    impl->vtbl = &DAT_14303bb38;
    impl->f0 = src->f0;
    impl->f8 = src->f8;
    impl->f10 = src->f10;
    impl->f30 = src->f30;
    try { self->impl = impl; } catch (...) { self->pad[0] = 0; throw; }
    return self;
}
}   // namespace f4m_142585860

// @f4 0x142585950
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned    functional:673
namespace f4m_142585960 {
// src: PC_PDB_2019 0x142585960

extern "C" {
    extern unsigned int DAT_1438cce00;
    extern char DAT_1438cc980[];
    extern const void* DAT_14303baf8;
    void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);
    void* MemoryManager_Allocate(void* cbuffer, unsigned long long size, unsigned int align, bool flag);
}
namespace std { __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(); }

// Bound callable: observable qwords at 0, 8, 0x10 and 0x30.
struct BindObj {
    void* f0;
    void* f8;
    void* f10;
    char pad[0x18];
    void* f30;
};

// Heap _Func_impl: vptr at 0, callable copy at +8, +0x10, +0x18 and +0x38.
struct FuncImpl {
    const void* vtbl;
    void* f0;
    void* f8;
    void* f10;
    char pad[0x18];
    void* f30;
};

// std::function stores its impl pointer at +0x18.
struct FuncClass {
    char pad[0x18];
    FuncImpl* impl;
};

FuncClass* std_function_ctor_2(FuncClass* self, BindObj* src) {
    FuncImpl* impl;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    impl = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x48, 0, false);
    if (!impl) std::_Xbad_alloc();
    impl->vtbl = &DAT_14303baf8;
    impl->f0 = src->f0;
    impl->f8 = src->f8;
    impl->f10 = src->f10;
    impl->f30 = src->f30;
    try { self->impl = impl; } catch (...) { self->pad[0] = 0; throw; }
    return self;
}
}   // namespace f4m_142585960

// @f4 0x142585d10
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)><std::_Bind<1,void,std::_Pmf_wr   functional:673
namespace f4m_142585d20 {
// src: PC_PDB_2019 0x142585d20

extern "C" {
    extern unsigned int DAT_1438cce00;
    extern char DAT_1438cc980[];
    extern const void* DAT_14303b9f8;
    void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);
    void* MemoryManager_Allocate(void* cbuffer, unsigned long long size, unsigned int align, bool flag);
}

struct BindObj {
    void* f0;
    void* f8;
    void* f10;
    char pad[0x18];
    void* f30;
};
struct FuncImpl {
    const void* vtbl;
    void* f0;
    void* f8;
    void* f10;
    char pad[0x18];
    void* f30;
};
struct FuncClass { char pad[0x18]; FuncImpl* impl; };

FuncClass* std_function_ctor_3(FuncClass* self, BindObj* src) {
    FuncImpl* impl;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    impl = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x48, 0, false);
    if (!impl) std::_Xbad_alloc();
    impl->vtbl = &DAT_14303b9f8;
    impl->f0 = src->f0;
    impl->f8 = src->f8;
    impl->f10 = src->f10;
    impl->f30 = src->f30;
    try { self->impl = impl; } catch (...) { self->pad[0] = 0; throw; }
    return self;
}
}   // namespace f4m_142585d20

// @f4 0x142585e60
// std::unique_ptr<BSStorage,std::default_delete<BSStorage> >::operator=<BSSystemFileStorage,std::default_delete<BSSystemFileStorage> >   memory:1369
namespace f4m_142585e70 {
struct FUN_140b298e0_Struct {
    void* unk00;
};

extern "C" FUN_140b298e0_Struct* std_unique_ptr_op_assign(FUN_140b298e0_Struct* self, void** other)
{
    void* incoming = *other;
    *other = nullptr;
    void* current = self->unk00;
    if (incoming != current) {
        if (current != nullptr) {
            void** vtable = *reinterpret_cast<void***>(current);
            typedef void (*ReleaseFunc)(void*, int);
            ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtable[0]);
            release(current, 1);
        }
        self->unk00 = incoming;
    }
    return self;
}
}   // namespace f4m_142585e70

// @f4 0x142585f10
// std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator>    functional:1152
namespace f4m_142585f20 {
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void std_Bind_op_call(void** apThis, int* apB, void** apC, void* apD)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *apB, *apC, apD, apThis[2], apThis[1]);
}
}   // namespace f4m_142585f20

// @f4 0x142585f40
// std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &,enum BSPlatf   functional:1152
namespace f4m_142585f50 {
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void std_Bind_op_call_2(void** apThis, int* apB, void** apC, void* apD)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *apB, *apC, apD, apThis[2], apThis[1]);
}
}   // namespace f4m_142585f50

// @f4 0x142585f70
// std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &,enum BSPlatform::BNetResult *,BSPlatform::BS   functional:1152
namespace f4m_142585f80 {
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void std_Bind_op_call_3(void** apThis, int* apB, void** apC, void* apD)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *apB, *apC, apD, apThis[2], apThis[1]);
}
}   // namespace f4m_142585f80

// @f4 0x142585fa0
// std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,char const *,enum BSPlatform::BNetResult *),void,BSPlatform::BSModsManager,enu   functional:1152
namespace f4m_142585fb0 {
struct Object {
    void (*unknown000)(void* target, uint32_t value, void* source, void* context, uint64_t extra);
    uint64_t unknown008;
    uint8_t unknown010[0x18];
    void* unknown028;
};

void std_Bind_op_call_4(Object* object, const uint32_t& value, void* const& source, void* const& context)
{
    object->unknown000(object->unknown028, value, source, context, object->unknown008);
}
}   // namespace f4m_142585fb0

// @f4 0x142585fd0
// std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,char const *,enum BSPlatform::BNetResult *,BSStringT<char,-1,DynamicMemoryMana   functional:1152
namespace f4m_142585fe0 {
struct CallbackObject {
    void (*unknown000)(void* listener, uint32_t value, void* source, void* context, void* firstData, void* secondData);
    void* unknown008;
    void* unknown010;
    uint8_t unknown018[0x18];
    void* unknown030;
};

void std_Bind_op_call_5(CallbackObject* object, const uint32_t& value, void* const& source, void* const& context)
{
    object->unknown000(object->unknown030, value, source, context, object->unknown010, object->unknown008);
}
}   // namespace f4m_142585fe0

// @f4 0x142586090
// ArrayPartitionRecursive<BSStringT<char,-1,DynamicMemoryManagementPol>,<lambda_dee51a7f855107061f5de63867f693de>,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_1425860a0 {
struct BSString {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    uint32_t pad;

    const char* c_str() const {
        return pString ? pString : "";
    }
};

namespace BSTArrayInternal {
void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t auiSize);
}

template <typename T, typename Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) {
        return static_cast<T*>(this->data)[index];
    }

    void Swap(uint32_t a, uint32_t b) {
        char temp[sizeof(T)];
        BSTArrayInternal::SwapElements(&(*this)[a], &(*this)[b], temp, sizeof(T));
    }
};

struct CompareStrings {
    bool operator()(const BSString& a, const BSString& b) const {
        return std::strcmp(a.c_str(), b.c_str()) > 0;
    }
};

uint32_t ArrayPartitionRecursive_f(BSTArray<BSString>& arArray, const CompareStrings& arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex) {
    uint32_t iLeft = aiLowIndex;
    uint32_t iRight = aiHighIndex;
    BSString* pPivot = &arArray[aiLowIndex];
    while (iLeft < iRight) {
        while (iLeft < iRight && arFunctor(arArray[iRight], *pPivot)) {
            --iRight;
        }
        while (iLeft < iRight && !arFunctor(arArray[iLeft], *pPivot)) {
            ++iLeft;
        }
        if (iLeft < iRight) {
            arArray.Swap(iLeft, iRight);
        }
    }
    arArray.Swap(aiLowIndex, iRight);
    return iRight;
}
}   // namespace f4m_1425860a0

// @f4 0x1425861f0
// ArrayQuickSortRecursive<BSStringT<char,-1,DynamicMemoryManagementPol>,<lambda_dee51a7f855107061f5de63867f693de>,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_142586200 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_f(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_f(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_142586200

// @f4 0x142586280
// bnet::_impl::UniquePtrFactory::Create<bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >   uniqueptrfactory.h:66
namespace f4m_142586290 {
extern "C" {
    void impl_Memory_Deleter(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_142586290 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_142586290(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_142586290();
};

UniquePtr_142586290 impl_UniquePtrFactory_Create(void* ptr) {
    return UniquePtr_142586290(ptr, &impl_Memory_Deleter);
}
}   // namespace f4m_142586290

// @f4 0x1425862e0
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpRespons   callbackfactory.h:112
namespace f4m_1425862f0 {
// bnet callback helpers: copy a bound callback into bnet's heap (and wrap it in an owning pointer).

// bnet's allocation function.
extern void* (*impl_Memory_s_allocator)(size_t size);

namespace bnet_std {
struct void_t
{
};
}

namespace bnet {

class HttpResponseInfo;

// A completion callback for a request returning R with details A.
template <class R, class A>
class Callback
{
public:
    typedef R ResultType;
    typedef A InfoType;

    Callback(const Callback& other);
    virtual ~Callback();
    virtual void Invoke(ResultType& result, const InfoType& info);

    unsigned char unk008[0x440];
};

// A callback bound to a member function of an object.
template <class CB, class T>
class CallbackBind : public CB
{
public:
    virtual void Invoke(typename CB::ResultType& result, const typename CB::InfoType& info);

    T* object;
    void* method;
};

// Owning pointer that deletes through bnet's allocator.
template <class T>
class UniquePtr
{
public:
    ~UniquePtr();

    T* ptr;
};

namespace _impl {
class Memory
{
public:
    template <class T, class A1>
    static __forceinline T* New(A1 a1) { return new (impl_Memory_s_allocator(sizeof(T))) T(a1); }
};

class UniquePtrFactory
{
public:
    template <class T>
    static UniquePtr<T> Create(T* p);
};
}

class CallbackFactory
{
public:
    template <class T, class A1>
    static UniquePtr<T> Create(A1 a1);
};

}

namespace bnet { class HttpResponseInfo; }
namespace BSPlatform { class BSModsManager; }

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, BSPlatform::BSModsManager> Bind;

// src: PC_PDB_2019 0x1425862f0
template <>
bnet::UniquePtr<Bind> bnet::CallbackFactory::Create<Bind, const Bind&>(const Bind& a1)
{
    return _impl::UniquePtrFactory::Create(_impl::Memory::New<Bind, const Bind&>(a1));
}
}   // namespace f4m_1425862f0

// @f4 0x142586380
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpRespons   callbackfactory.h:112
namespace f4m_142586390 {
struct Src {
    uint8_t pad0[0x8];
    uint64_t a;
    uint8_t b;
    uint8_t pad11[0x7];
    uint64_t c;
    uint8_t pad20[0x428];
    uint64_t d;
    uint64_t e;
};

extern "C" void* DAT_14303b2f8;
extern "C" void* DAT_14303b330;
extern "C" void* (*impl_Memory_s_allocator)(uint64_t size);
extern "C" void* impl_UniquePtrFactory_Create(void* self, void* obj);

struct Obj {
    void* volatile vtable;
    uint64_t a;
    uint8_t b;
    uint8_t pad11[0x7];
    volatile uint64_t c;
    volatile int64_t d;
    uint8_t pad28[0x8];
    volatile uint64_t e;
    volatile uint8_t f;
    uint8_t pad39[0x207];
    volatile uint64_t g;
    volatile uint8_t h;
    uint8_t pad249[0x1ff];
    uint64_t i;
    uint64_t j;

    Obj(Src* src)
    {
        vtable = &DAT_14303b2f8;
        a = src->a;
        b = src->b;
        c = src->c;
        d = -1;
        e = 0;
        f = 0;
        g = 0;
        h = 0;
        vtable = &DAT_14303b330;
        i = src->d;
        j = src->e;
    }
};

struct Guard {
    volatile uint32_t v;
    uint32_t pad;
    uint64_t q;
};

void* bnet_CallbackFactory_Create(void* self, Src* src)
{
    Guard guard;
    guard.v = 0;
    void* mem = impl_Memory_s_allocator(0x458);
    Obj* obj = mem ? new (mem) Obj(src) : 0;
    impl_UniquePtrFactory_Create(self, obj);
    return self;
}
}   // namespace f4m_142586390

// @f4 0x142586440
// bnet::_impl::UniquePtrFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::Std   uniqueptrfactory.h:66
namespace f4m_142586450 {
extern "C" {
    void impl_Memory_Deleter_2(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_142586450 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_142586450(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_142586450();
};

UniquePtr_142586450 impl_UniquePtrFactory_Create_2(void* ptr) {
    return UniquePtr_142586450(ptr, &impl_Memory_Deleter_2);
}
}   // namespace f4m_142586450

// @f4 0x1425864a0
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocato   callbackfactory.h:112
namespace f4m_1425864b0 {
// src: PC_PDB_2019 0x1425864b0
// Change from candidate_retval: split allocation and construction (class operator new +
// placement new) so each step can keep its own EH slot for the pointer (note next idea;
// L0429: <new> forces a cleanup scope).
extern void *(*impl_Memory_s_allocator)(unsigned int size);
extern void *DAT_14303b858;
void bnet_Callback_ctor(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return impl_Memory_s_allocator((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor(this, &source);
		vtable = &DAT_14303b858;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr impl_UniquePtrFactory_Create_2(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_2(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return impl_UniquePtrFactory_Create_2(object);
}
}   // namespace f4m_1425864b0

// @f4 0x142586540
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocato   callbackfactory.h:112
namespace f4m_142586550 {
void* impl_Memory_New(void* source, void* reference, void* context, void* userData, int flags);
void impl_UniquePtrFactory_Create_2(void* object, void* value);

void* bnet_CallbackFactory_Create_3(void* object, void* source, void* context, void* userData)
{
    void* value = impl_Memory_New(source, source, context, userData, 0);
    impl_UniquePtrFactory_Create_2(object, value);
    return object;
}
}   // namespace f4m_142586550

// @f4 0x142586570
// bnet::_impl::UniquePtrFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpRespons   uniqueptrfactory.h:66
namespace f4m_142586580 {
extern "C" {
    void impl_Memory_Deleter_3(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_142586580 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_142586580(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_142586580();
};

UniquePtr_142586580 impl_UniquePtrFactory_Create_3(void* ptr) {
    return UniquePtr_142586580(ptr, &impl_Memory_Deleter_3);
}
}   // namespace f4m_142586580

// @f4 0x1425865d0
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>,B   callbackfactory.h:112
namespace f4m_1425865e0 {
// src: PC_PDB_2019 0x1425865e0
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*impl_Memory_s_allocator)(unsigned int size);
extern void *DAT_14303b718;
void bnet_Callback_ctor_2(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return impl_Memory_s_allocator((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_2(this, &source);
		vtable = &DAT_14303b718;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr impl_UniquePtrFactory_Create_3(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_4(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return impl_UniquePtrFactory_Create_3(object);
}
}   // namespace f4m_1425865e0

// @f4 0x142586670
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>,B   callbackfactory.h:112
namespace f4m_142586680 {
void* impl_Memory_New_2(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_3(void* self, void* value);

void* bnet_CallbackFactory_Create_5(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_2(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_3(self, value);
    return self;
}
}   // namespace f4m_142586680

// @f4 0x1425866a0
// bnet::_impl::UniquePtrFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >   uniqueptrfactory.h:66
namespace f4m_1425866b0 {
extern "C" {
    void impl_Memory_Deleter_4(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425866b0 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425866b0(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425866b0();
};

UniquePtr_1425866b0 impl_UniquePtrFactory_Create_4(void* ptr) {
    return UniquePtr_1425866b0(ptr, &impl_Memory_Deleter_4);
}
}   // namespace f4m_1425866b0

// @f4 0x142586700
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bn   callbackfactory.h:112
namespace f4m_142586710 {
// src: PC_PDB_2019 0x142586710
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*impl_Memory_s_allocator)(unsigned int size);
extern void *DAT_14303b510;
void bnet_Callback_ctor_3(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return impl_Memory_s_allocator((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_3(this, &source);
		vtable = &DAT_14303b510;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr impl_UniquePtrFactory_Create_4(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_6(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return impl_UniquePtrFactory_Create_4(object);
}
}   // namespace f4m_142586710

// @f4 0x1425867a0
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bn   callbackfactory.h:112
namespace f4m_1425867b0 {
void* impl_Memory_New_3(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_4(void* self, void* value);

void* bnet_CallbackFactory_Create_7(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_3(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_4(self, value);
    return self;
}
}   // namespace f4m_1425867b0

// @f4 0x1425867d0
// bnet::_impl::UniquePtrFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >   uniqueptrfactory.h:66
namespace f4m_1425867e0 {
extern "C" {
    void impl_Memory_Deleter_5(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425867e0 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425867e0(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425867e0();
};

UniquePtr_1425867e0 impl_UniquePtrFactory_Create_5(void* ptr) {
    return UniquePtr_1425867e0(ptr, &impl_Memory_Deleter_5);
}
}   // namespace f4m_1425867e0

// @f4 0x142586830
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bnet::U   callbackfactory.h:112
namespace f4m_142586840 {
// src: PC_PDB_2019 0x142586840 (bnet::CallbackFactory::Create<CallbackBind<...>, const CallbackBind<...>&>, BSModsManager.cpp)

namespace BSPlatform
{
	class BSModsManager;
}

namespace bnet
{
	extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);
	class UgcChunkUploadResult;

	class HttpResponseInfo
	{
	public:
		__int64 m_statusCode;
		__int64 m_contentLength;
		__int64 m_bytesReceived;
		unsigned __int64 m_headersLength;
		char m_headers[0x208];
		unsigned __int64 m_bodyLength;
		char m_body[0x200];
	};

	template <class T>
	class UniquePtr
	{
	public:
		~UniquePtr()
		{
			if (m_ptr)
				m_deleter(m_ptr);
		}

		T* m_ptr;
		void (*m_deleter)(T*);
	};

	template <class R, class I>
	class Callback
	{
	public:
		Callback(const Callback& other);
		virtual ~Callback();

		void* m_context;
		bool m_dataSet;
		R m_result;
		I m_info;
	};

	template <class C, class L>
	class CallbackBind : public C
	{
	public:
		L* m_listener;
		void (*m_fct)(L*);
	};

	namespace _impl
	{
		class UniquePtrFactory
		{
		public:
			template <class T>
			static UniquePtr<T> Create(T* ptr);
		};
	}

	class CallbackFactory
	{
	public:
		template <class T, class A>
		static UniquePtr<T> Create(A arg1);
	};

	template <class T, class A>
	UniquePtr<T> CallbackFactory::Create(A arg1)
	{
		return _impl::UniquePtrFactory::Create<T>(new (impl_Memory_s_allocator(sizeof(T))) T(arg1));
	}

	typedef CallbackBind<Callback<UniquePtr<UgcChunkUploadResult>, HttpResponseInfo>, BSPlatform::BSModsManager> UgcChunkUploadBind;
	template UniquePtr<UgcChunkUploadBind> CallbackFactory::Create<UgcChunkUploadBind, const UgcChunkUploadBind&>(const UgcChunkUploadBind& arg1);
}
}   // namespace f4m_142586840

// @f4 0x1425868d0
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bnet::U   callbackfactory.h:112
namespace f4m_1425868e0 {
void* impl_Memory_New_4(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_5(void* self, void* value);

void* bnet_CallbackFactory_Create_8(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_4(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_5(self, value);
    return self;
}
}   // namespace f4m_1425868e0

// @f4 0x142586900
// bnet::_impl::UniquePtrFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >   uniqueptrfactory.h:66
namespace f4m_142586910 {
extern "C" {
    void impl_Memory_Deleter_6(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_142586910 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_142586910(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_142586910();
};

UniquePtr_142586910 impl_UniquePtrFactory_Create_6(void* ptr) {
    return UniquePtr_142586910(ptr, &impl_Memory_Deleter_6);
}
}   // namespace f4m_142586910

// @f4 0x142586960
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<b   callbackfactory.h:112
namespace f4m_142586970 {
// src: PC_PDB_2019 0x142586970
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*impl_Memory_s_allocator)(unsigned int size);
extern void *DAT_14303b3b8;
void bnet_Callback_ctor_4(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return impl_Memory_s_allocator((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_4(this, &source);
		vtable = &DAT_14303b3b8;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr impl_UniquePtrFactory_Create_6(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_9(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return impl_UniquePtrFactory_Create_6(object);
}
}   // namespace f4m_142586970

// @f4 0x142586a00
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<b   callbackfactory.h:112
namespace f4m_142586a10 {
void* impl_Memory_New_5(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_6(void* self, void* value);

void* bnet_CallbackFactory_Create_10(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_5(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_6(self, value);
    return self;
}
}   // namespace f4m_142586a10

// @f4 0x142586a30
// bnet::_impl::UniquePtrFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >   uniqueptrfactory.h:66
namespace f4m_142586a40 {
extern "C" {
    void impl_Memory_Deleter_7(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_142586a40 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_142586a40(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_142586a40();
};

UniquePtr_142586a40 impl_UniquePtrFactory_Create_7(void* ptr) {
    return UniquePtr_142586a40(ptr, &impl_Memory_Deleter_7);
}
}   // namespace f4m_142586a40

// @f4 0x142586a90
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bnet::Uniq   callbackfactory.h:112
namespace f4m_142586aa0 {
// src: PC_PDB_2019 0x142586aa0
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*impl_Memory_s_allocator)(unsigned int size);
extern void *DAT_14303b2a8;
void bnet_Callback_ctor_5(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return impl_Memory_s_allocator((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_5(this, &source);
		vtable = &DAT_14303b2a8;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr impl_UniquePtrFactory_Create_7(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_11(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return impl_UniquePtrFactory_Create_7(object);
}
}   // namespace f4m_142586aa0

// @f4 0x142586b30
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bnet::Uniq   callbackfactory.h:112
namespace f4m_142586b40 {
void* impl_Memory_New_6(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_7(void* self, void* value);

void* bnet_CallbackFactory_Create_12(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_6(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_7(self, value);
    return self;
}
}   // namespace f4m_142586b40

// @f4 0x142586b60
// bnet::_impl::UniquePtrFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >   uniqueptrfactory.h:66
namespace f4m_142586b70 {
extern "C" {
    void impl_Memory_Deleter_8(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_142586b70 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_142586b70(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_142586b70();
};

UniquePtr_142586b70 impl_UniquePtrFactory_Create_8(void* ptr) {
    return UniquePtr_142586b70(ptr, &impl_Memory_Deleter_8);
}
}   // namespace f4m_142586b70

// @f4 0x142586bc0
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bnet   callbackfactory.h:112
namespace f4m_142586bd0 {
// src: PC_PDB_2019 0x142586bd0
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*impl_Memory_s_allocator)(unsigned int size);
extern void *DAT_14303b7b8;
void bnet_Callback_ctor_6(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return impl_Memory_s_allocator((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_6(this, &source);
		vtable = &DAT_14303b7b8;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr impl_UniquePtrFactory_Create_8(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_13(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return impl_UniquePtrFactory_Create_8(object);
}
}   // namespace f4m_142586bd0

// @f4 0x142586c60
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bnet   callbackfactory.h:112
namespace f4m_142586c70 {
void* impl_Memory_New_7(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_8(void* self, void* value);

void* bnet_CallbackFactory_Create_14(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_7(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_8(self, value);
    return self;
}
}   // namespace f4m_142586c70

// @f4 0x142586c90
// bnet::_impl::UniquePtrFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >   uniqueptrfactory.h:66
namespace f4m_142586ca0 {
// The function that releases the owned pointer.  src: traced callee
extern "C" void impl_Memory_Deleter_9(void* object);

// Reports a failed assert and asks the caller to break.  src: reasoned name
extern "C" bool bnet_impl_OnAssertFail(const char* expression, const char* message,
                              const char* file, uint32_t line);

// The owning pointer: the target and the function that releases it.
// src: RTTI (bnet UniquePtrFactory.h)
struct UniquePtr {
    void* m_ptr;                    // 0x00
    void (*m_deleter)(void*);       // 0x08
};

// The factory's scratch word, published while the pointer is installed.
// src: reasoned name
struct FactoryState {
    volatile int32_t state;         // 0x00
    char pad[0x0c];
};

// The leaker diagnostic and the source location it is raised from.
// src: string in the executable
static const char* const kExpression = "m_ptr == nullptr || m_deleter != nullptr";
static const char* const kMessage = "Expected no deleter with null pointer";
static const char* const kFile =
    "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\impl/memory/UniquePtrFactory.h";

// Takes ownership of the pointer with the factory's deleter and rejects a null
// pointer that would otherwise carry a deleter.  src: reasoned name
UniquePtr* impl_UniquePtrFactory_Create_9(UniquePtr* self, void* ptr)
{
    FactoryState state = { 0 };

    self->m_ptr = ptr;
    self->m_deleter = impl_Memory_Deleter_9;

    if (ptr != NULL && self->m_deleter == NULL)
    {
        if (bnet_impl_OnAssertFail(kExpression, kMessage, kFile, 0x5a))
            __debugbreak();
    }

    return self;
}
}   // namespace f4m_142586ca0

// @f4 0x142586cf0
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bn   callbackfactory.h:112
namespace f4m_142586d00 {
// src: PC_PDB_2019 0x142586d00
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*impl_Memory_s_allocator)(unsigned int size);
extern void *DAT_14303b640;
void bnet_Callback_ctor_7(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return impl_Memory_s_allocator((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_7(this, &source);
		vtable = &DAT_14303b640;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr impl_UniquePtrFactory_Create_9(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_15(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return impl_UniquePtrFactory_Create_9(object);
}
}   // namespace f4m_142586d00

// @f4 0x142586d90
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bn   callbackfactory.h:112
namespace f4m_142586da0 {
void* impl_Memory_New_8(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_9(void* self, void* value);

void* bnet_CallbackFactory_Create_16(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_8(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_9(self, value);
    return self;
}
}   // namespace f4m_142586da0

// @f4 0x142586f00
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::St   callback.h:198
namespace f4m_142586f10 {
// src: PC_PDB_2019 0x142586f10
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void bnet_Callback_DefaultData(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_142586f10

// @f4 0x142586f50
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>::DefaultData<bnet::UniquePtr<bnet::_impl::FixedVec   callback.h:198
namespace f4m_142586f60 {
// src: PC_PDB_2019 0x142586f60
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void bnet_Callback_DefaultData_2(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_142586f60

// @f4 0x142586fa0
// bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>::DefaultData<bnet::UniquePtr<bnet::FileChunk> >   callback.h:198
namespace f4m_142586fb0 {
namespace bnet {

class FileChunk;
class HttpResponseInfo;
enum BNetError { BNetError_None };

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    UniquePtr() throw() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void reset()
    {
        if (deleter)
            deleter(ptr);
        ptr = 0;
    }
    ~UniquePtr()
    {
        if (deleter)
            deleter(ptr);
    }

    T* ptr;             // 0x00
    Deleter deleter;    // 0x08
};

class BaseCallback
{
public:
    virtual ~BaseCallback() throw() {}
    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    R m_data;                   // 0x18
    BNetError m_error;          // 0x28
    char m_status[0x400];       // 0x30

private:
    template <class T> void DefaultData();
};

// src: PC_PDB_2019 0x142586fb0
template <class R, class A>
template <class T>
void Callback<R, A>::DefaultData()
{
    T old;
    old.Take(m_data);
    old.reset();
}

template void Callback<UniquePtr<FileChunk>, HttpResponseInfo>::DefaultData<UniquePtr<FileChunk> >();

}
}   // namespace f4m_142586fb0

// @f4 0x142586ff0
// bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>::DefaultData<bnet::UniquePtr<bnet::UgcChunkUploadResult> >   callback.h:198
namespace f4m_142587000 {
// src: PC_PDB_2019 0x142587000
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void bnet_Callback_DefaultData_3(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_142587000

// @f4 0x142587040
// bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>::DefaultData<bnet::UniquePtr<bnet::UgcContent> >   callback.h:198
namespace f4m_142587050 {
// src: PC_PDB_2019 0x142587050
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void bnet_Callback_DefaultData_4(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_142587050

// @f4 0x142587090
// bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>::DefaultData<bnet::UniquePtr<bnet::UgcCreationResult> >   callback.h:198
namespace f4m_1425870a0 {
// src: PC_PDB_2019 0x1425870a0
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void bnet_Callback_DefaultData_5(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_1425870a0

// @f4 0x1425870e0
// bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>::DefaultData<bnet::UniquePtr<bnet::UgcListCategoriesResult> >   callback.h:198
namespace f4m_1425870f0 {
// src: PC_PDB_2019 0x1425870f0
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void bnet_Callback_DefaultData_6(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_1425870f0

// @f4 0x142587130
// bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>::DefaultData<bnet::UniquePtr<bnet::UgcPagedContentListResult> >   callback.h:198
namespace f4m_142587140 {
// src: PC_PDB_2019 0x142587140
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void bnet_Callback_DefaultData_7(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_142587140

// @f4 0x142587180
// bnet::_impl::Memory::Delete<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo> >   memory.h:734
namespace f4m_142587190 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587190

// @f4 0x1425871b0
// bnet::_impl::Memory::Delete<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedS   memory.h:734
namespace f4m_1425871c0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_2(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425871c0

// @f4 0x1425871e0
// bnet::_impl::Memory::Delete<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo> >   memory.h:734
namespace f4m_1425871f0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_3(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425871f0

// @f4 0x142587210
// bnet::_impl::Memory::Delete<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo> >   memory.h:734
namespace f4m_142587220 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_4(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587220

// @f4 0x142587240
// bnet::_impl::Memory::Delete<bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo> >   memory.h:734
namespace f4m_142587250 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_5(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587250

// @f4 0x142587270
// bnet::_impl::Memory::Delete<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo> >   memory.h:734
namespace f4m_142587280 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_6(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587280

// @f4 0x1425872a0
// bnet::_impl::Memory::Delete<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo> >   memory.h:734
namespace f4m_1425872b0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_7(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425872b0

// @f4 0x1425872d0
// bnet::_impl::Memory::Delete<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo> >   memory.h:734
namespace f4m_1425872e0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_8(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425872e0

// @f4 0x142587300
// bnet::_impl::Memory::Delete<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo> >   memory.h:734
namespace f4m_142587310 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_9(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587310

// @f4 0x142587330
// bnet::_impl::Memory::Delete<bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >   memory.h:734
namespace f4m_142587340 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_10(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587340

// @f4 0x142587360
// bnet::_impl::Memory::Delete<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<   memory.h:734
namespace f4m_142587370 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_11(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587370

// @f4 0x142587390
// bnet::_impl::Memory::Delete<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>,BSP   memory.h:734
namespace f4m_1425873a0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_12(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425873a0

// @f4 0x1425873c0
// bnet::_impl::Memory::Delete<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >   memory.h:734
namespace f4m_1425873d0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_13(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425873d0

// @f4 0x1425873f0
// bnet::_impl::Memory::Delete<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >   memory.h:734
namespace f4m_142587400 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_14(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587400

// @f4 0x142587420
// bnet::_impl::Memory::Delete<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >   memory.h:734
namespace f4m_142587430 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_15(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587430

// @f4 0x142587450
// bnet::_impl::Memory::Delete<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >   memory.h:734
namespace f4m_142587460 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_16(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587460

// @f4 0x142587480
// bnet::_impl::Memory::Delete<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >   memory.h:734
namespace f4m_142587490 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_17(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587490

// @f4 0x1425874b0
// bnet::_impl::Memory::Delete<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >   memory.h:734
namespace f4m_1425874c0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_18(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425874c0

// @f4 0x1425874e0
// bnet::_impl::Memory::Delete<bnet::_impl::RefCount>   memory.h:734
namespace f4m_1425874f0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_19(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425874f0

// @f4 0x142587510
// bnet::_impl::Memory::Deleter<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo> >   memory.h:522
namespace f4m_142587520 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_10(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587520

// @f4 0x142587540
// bnet::_impl::Memory::Deleter<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::Fixed   memory.h:522
namespace f4m_142587550 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_11(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587550

// @f4 0x142587570
// bnet::_impl::Memory::Deleter<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo> >   memory.h:522
namespace f4m_142587580 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_12(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587580

// @f4 0x1425875a0
// bnet::_impl::Memory::Deleter<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo> >   memory.h:522
namespace f4m_1425875b0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_13(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425875b0

// @f4 0x1425875d0
// bnet::_impl::Memory::Deleter<bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo> >   memory.h:522
namespace f4m_1425875e0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_14(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425875e0

// @f4 0x142587600
// bnet::_impl::Memory::Deleter<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo> >   memory.h:522
namespace f4m_142587610 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_15(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587610

// @f4 0x142587630
// bnet::_impl::Memory::Deleter<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo> >   memory.h:522
namespace f4m_142587640 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_16(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587640

// @f4 0x142587660
// bnet::_impl::Memory::Deleter<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo> >   memory.h:522
namespace f4m_142587670 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_17(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587670

// @f4 0x142587690
// bnet::_impl::Memory::Deleter<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo> >   memory.h:522
namespace f4m_1425876a0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_18(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425876a0

// @f4 0x1425876c0
// bnet::_impl::Memory::Deleter<bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >   memory.h:522
namespace f4m_1425876d0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425876d0

// @f4 0x1425876f0
// bnet::_impl::Memory::Deleter<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator   memory.h:522
namespace f4m_142587700 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_2(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587700

// @f4 0x142587720
// bnet::_impl::Memory::Deleter<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>,BS   memory.h:522
namespace f4m_142587730 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_3(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587730

// @f4 0x142587750
// bnet::_impl::Memory::Deleter<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >   memory.h:522
namespace f4m_142587760 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_4(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587760

// @f4 0x142587780
// bnet::_impl::Memory::Deleter<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >   memory.h:522
namespace f4m_142587790 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_5(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587790

// @f4 0x1425877b0
// bnet::_impl::Memory::Deleter<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >   memory.h:522
namespace f4m_1425877c0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_6(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425877c0

// @f4 0x1425877e0
// bnet::_impl::Memory::Deleter<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >   memory.h:522
namespace f4m_1425877f0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_7(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425877f0

// @f4 0x142587810
// bnet::_impl::Memory::Deleter<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >   memory.h:522
namespace f4m_142587820 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_8(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587820

// @f4 0x142587840
// bnet::_impl::Memory::Deleter<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >   memory.h:522
namespace f4m_142587850 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_9(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142587850

// @f4 0x142587870
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo   memory.h:571
namespace f4m_142587880 {
// bnet callback helpers: copy a bound callback into bnet's heap (and wrap it in an owning pointer).

// bnet's allocation function.
extern void* (*impl_Memory_s_allocator)(size_t size);

namespace bnet_std {
struct void_t
{
};
}

namespace bnet {

class HttpResponseInfo;

// A completion callback for a request returning R with details A.
template <class R, class A>
class Callback
{
public:
    typedef R ResultType;
    typedef A InfoType;

    Callback(const Callback& other);
    virtual ~Callback();
    virtual void Invoke(ResultType& result, const InfoType& info);

    unsigned char unk008[0x440];
};

// A callback bound to a member function of an object.
template <class CB, class T>
class CallbackBind : public CB
{
public:
    virtual void Invoke(typename CB::ResultType& result, const typename CB::InfoType& info);

    T* object;
    void* method;
};

// Owning pointer that deletes through bnet's allocator.
template <class T>
class UniquePtr
{
public:
    ~UniquePtr();

    T* ptr;
};

namespace _impl {
class Memory
{
public:
    template <class T, class A1>
    static __forceinline T* New(A1 a1) { return new (impl_Memory_s_allocator(sizeof(T))) T(a1); }
};

class UniquePtrFactory
{
public:
    template <class T>
    static UniquePtr<T> Create(T* p);
};
}

class CallbackFactory
{
public:
    template <class T, class A1>
    static UniquePtr<T> Create(A1 a1);
};

}

namespace bnet { class HttpResponseInfo; }
namespace BSPlatform { class BSModsManager; }

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, BSPlatform::BSModsManager> Bind;

// src: PC_PDB_2019 0x142587880
template <>
Bind* bnet::_impl::Memory::New<Bind, const Bind&>(const Bind& a1)
{
    return new (impl_Memory_s_allocator(sizeof(Bind))) Bind(a1);
}
}   // namespace f4m_142587880

// @f4 0x1425878f0
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo   memory.h:571
namespace f4m_142587900 {
namespace BSPlatform
{
class BSModsManager;
}

extern void* (*impl_Memory_s_allocator)(size_t);

namespace bnet_std
{
struct void_t
{
};
}

namespace bnet
{
class BaseCallback
{
public:
    virtual ~BaseCallback();
};

enum BNetError : unsigned __int64
{
    kNoError = 0
};

namespace _impl
{
template <class T>
class StdAllocator
{
};

template <size_t N, size_t A, size_t B, class Alloc>
class FixedString
{
public:
    FixedString()
    {
        m_length = 0;
        m_buffer[0] = '\0';
    }

private:
    char m_dynamicBuffer[8];
    unsigned __int64 m_length;
    char m_buffer[N];
};
}

class HttpResponseInfo
{
public:
    HttpResponseInfo() : m_status(-1), m_code(-1) {}

private:
    int m_status;
    int m_code;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char>> m_serverMessage;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char>> m_additionalInformation;
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    Callback();
    Callback(Callback&& other)
        : m_operationId(other.m_operationId),
          m_dataSet(other.m_dataSet),
          m_data(static_cast<Data&&>(other.m_data)),
          m_error(other.m_error),
          m_status()
    {
    }
    virtual ~Callback();

private:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

template <class Base, class Listener>
class CallbackBind : public Base
{
public:
    CallbackBind(CallbackBind&& other)
        : Base(static_cast<Base&&>(other)), m_listener(other.m_listener), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackBind();

private:
    Listener* m_listener;
    void (*m_fct)();
};

typedef Callback<bnet_std::void_t, HttpResponseInfo> VoidCallback;
typedef CallbackBind<VoidCallback, BSPlatform::BSModsManager> BoundModsCallback;

namespace _impl
{
class Memory
{
public:
    template <class T, class Arg>
    static T* New(Arg&& arg1);
};

// src: PC_PDB_2019 0x142587900
template <>
BoundModsCallback* Memory::New<BoundModsCallback, BoundModsCallback>(BoundModsCallback&& arg1)
{
    void* ptr = impl_Memory_s_allocator(sizeof(BoundModsCallback));
    return ::new (ptr) BoundModsCallback(static_cast<BoundModsCallback&&>(arg1));
}
}
}
}   // namespace f4m_142587900

// @f4 0x142587990
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bne   memory.h:571
namespace f4m_1425879a0 {
// src: placeholder name impl_Memory_New_9 (the real member is a CallbackBind<...>::Clone of a large template)
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*impl_Memory_s_allocator)(unsigned int size);
extern void *DAT_14303b858;
void bnet_Callback_ctor(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor(this, &source);
		vtable = &DAT_14303b858;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *impl_Memory_New_9(const BoundCallback *source)
{
	void *memory = impl_Memory_s_allocator(0x468);
	return ::new (memory) BoundCallback(*source);
}
}   // namespace f4m_1425879a0

// @f4 0x142587a10
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bne   memory.h:571
namespace f4m_142587a20 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14303b820[];
    extern void* DAT_14303b858[];
}

struct _142587a20_MovePair {
    uint64_t p18;
    uint64_t p20;
    _142587a20_MovePair(_142587a20_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _142587a20_Sub1 {
    uint64_t m00;
    _142587a20_Sub1() : m00((uint64_t)-1) {}
};

struct _142587a20_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142587a20_Sub2() : m00(0), m08(0) {}
};

struct _142587a20_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142587a20_MovePair mp;
    uint64_t p28;
    _142587a20_Sub1 s1;
    uint8_t pad38[8];
    _142587a20_Sub2 s2;
    uint8_t pad50[0x200];
    _142587a20_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _142587a20_Base(_142587a20_Base& o)
        : vtbl(DAT_14303b820), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _142587a20_Tail {
    uint64_t q0;
    uint64_t q1;
};

struct _142587a20_CallbackWrapper : public _142587a20_Base {
    _142587a20_Tail tail;

    _142587a20_CallbackWrapper(_142587a20_CallbackWrapper& o)
        : _142587a20_Base(o)
    {
        vtbl = DAT_14303b858;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    _142587a20_CallbackWrapper* MoveClone();
};

_142587a20_CallbackWrapper* _142587a20_CallbackWrapper::MoveClone() {
    return new _142587a20_CallbackWrapper(*this);
}
}   // namespace f4m_142587a20

// @f4 0x142587ac0
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>,BSPlat   memory.h:571
namespace f4m_142587ad0 {
// src: PC_PDB_2019 0x142587ad0
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*impl_Memory_s_allocator)(unsigned int size);
extern void *DAT_14303b718;
void bnet_Callback_ctor_2(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_2(this, &source);
		vtable = &DAT_14303b718;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *impl_Memory_New_10(const BoundCallback *source)
{
	void *memory = impl_Memory_s_allocator(0x468);
	return ::new (memory) BoundCallback(*source);
}
}   // namespace f4m_142587ad0

// @f4 0x142587b40
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>,BSPlat   memory.h:571
namespace f4m_142587b50 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14303b6e0[];
    extern void* DAT_14303b718[];
}

struct _142587b50_MovePair {
    uint64_t p18;
    uint64_t p20;
    _142587b50_MovePair(_142587b50_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _142587b50_Sub1 {
    uint64_t m00;
    _142587b50_Sub1() : m00((uint64_t)-1) {}
};

struct _142587b50_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142587b50_Sub2() : m00(0), m08(0) {}
};

struct _142587b50_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142587b50_MovePair mp;
    uint64_t p28;
    _142587b50_Sub1 s1;
    uint8_t pad38[8];
    _142587b50_Sub2 s2;
    uint8_t pad50[0x200];
    _142587b50_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _142587b50_Base(_142587b50_Base& o)
        : vtbl(DAT_14303b6e0), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _142587b50_Tail {
    uint64_t q0;
    uint64_t q1;
};

struct _142587b50_CallbackWrapper : public _142587b50_Base {
    _142587b50_Tail tail;

    _142587b50_CallbackWrapper(_142587b50_CallbackWrapper& o)
        : _142587b50_Base(o)
    {
        vtbl = DAT_14303b718;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    _142587b50_CallbackWrapper* MoveClone();
};

_142587b50_CallbackWrapper* _142587b50_CallbackWrapper::MoveClone() {
    return new _142587b50_CallbackWrapper(*this);
}
}   // namespace f4m_142587b50

// @f4 0x142587bf0
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::F   memory.h:571
namespace f4m_142587c00 {
// src: PC_PDB_2019 0x142587c00
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*impl_Memory_s_allocator)(unsigned int size);
extern void *DAT_14303b510;
void bnet_Callback_ctor_3(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_3(this, &source);
		vtable = &DAT_14303b510;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *impl_Memory_New_11(const BoundCallback *source)
{
	void *memory = impl_Memory_s_allocator(0x468);
	return ::new (memory) BoundCallback(*source);
}
}   // namespace f4m_142587c00

// @f4 0x142587c70
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::F   memory.h:571
namespace f4m_142587c80 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14303b4d8[];
    extern void* DAT_14303b510[];
}

struct _142587c80_MovePair {
    uint64_t p18;
    uint64_t p20;
    _142587c80_MovePair(_142587c80_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _142587c80_Sub1 {
    uint64_t m00;
    _142587c80_Sub1() : m00((uint64_t)-1) {}
};

struct _142587c80_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142587c80_Sub2() : m00(0), m08(0) {}
};

struct _142587c80_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142587c80_MovePair mp;
    uint64_t p28;
    _142587c80_Sub1 s1;
    uint8_t pad38[8];
    _142587c80_Sub2 s2;
    uint8_t pad50[0x200];
    _142587c80_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _142587c80_Base(_142587c80_Base& o)
        : vtbl(DAT_14303b4d8), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _142587c80_Tail {
    uint64_t q0;
    uint64_t q1;
};

struct _142587c80_CallbackWrapper : public _142587c80_Base {
    _142587c80_Tail tail;

    _142587c80_CallbackWrapper(_142587c80_CallbackWrapper& o)
        : _142587c80_Base(o)
    {
        vtbl = DAT_14303b510;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    _142587c80_CallbackWrapper* MoveClone();
};

_142587c80_CallbackWrapper* _142587c80_CallbackWrapper::MoveClone() {
    return new _142587c80_CallbackWrapper(*this);
}
}   // namespace f4m_142587c80

// @f4 0x142587d20
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bnet::Unique   memory.h:571
namespace f4m_142587d30 {
// src: PC_PDB_2019 0x142587d30
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*impl_Memory_s_allocator)(unsigned int size);
extern void *DAT_14303b470;
void bnet_Callback_ctor_8(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_8(this, &source);
		vtable = &DAT_14303b470;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *impl_Memory_New_12(const BoundCallback *source)
{
	void *memory = impl_Memory_s_allocator(0x468);
	return ::new (memory) BoundCallback(*source);
}
}   // namespace f4m_142587d30

// @f4 0x142587da0
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bnet::Unique   memory.h:571
namespace f4m_142587db0 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14303b438[];
    extern void* DAT_14303b470[];
}

struct _142587db0_MovePair {
    uint64_t p18;
    uint64_t p20;
    _142587db0_MovePair(_142587db0_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _142587db0_Sub1 {
    uint64_t m00;
    _142587db0_Sub1() : m00((uint64_t)-1) {}
};

struct _142587db0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142587db0_Sub2() : m00(0), m08(0) {}
};

struct _142587db0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142587db0_MovePair mp;
    uint64_t p28;
    _142587db0_Sub1 s1;
    uint8_t pad38[8];
    _142587db0_Sub2 s2;
    uint8_t pad50[0x200];
    _142587db0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _142587db0_Base(_142587db0_Base& o)
        : vtbl(DAT_14303b438), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _142587db0_Tail {
    uint64_t q0;
    uint64_t q1;
};

struct _142587db0_CallbackWrapper : public _142587db0_Base {
    _142587db0_Tail tail;

    _142587db0_CallbackWrapper(_142587db0_CallbackWrapper& o)
        : _142587db0_Base(o)
    {
        vtbl = DAT_14303b470;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    _142587db0_CallbackWrapper* MoveClone();
};

_142587db0_CallbackWrapper* _142587db0_CallbackWrapper::MoveClone() {
    return new _142587db0_CallbackWrapper(*this);
}
}   // namespace f4m_142587db0

// @f4 0x142587e50
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::   memory.h:571
namespace f4m_142587e60 {
// src: PC_PDB_2019 0x142587e60
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*impl_Memory_s_allocator)(unsigned int size);
extern void *DAT_14303b3b8;
void bnet_Callback_ctor_4(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_4(this, &source);
		vtable = &DAT_14303b3b8;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *impl_Memory_New_13(const BoundCallback *source)
{
	void *memory = impl_Memory_s_allocator(0x468);
	return ::new (memory) BoundCallback(*source);
}
}   // namespace f4m_142587e60

// @f4 0x142587ed0
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::   memory.h:571
namespace f4m_142587ee0 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14303b380[];
    extern void* DAT_14303b3b8[];
}

struct _142587ee0_MovePair {
    uint64_t p18;
    uint64_t p20;
    _142587ee0_MovePair(_142587ee0_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _142587ee0_Sub1 {
    uint64_t m00;
    _142587ee0_Sub1() : m00((uint64_t)-1) {}
};

struct _142587ee0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142587ee0_Sub2() : m00(0), m08(0) {}
};

struct _142587ee0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142587ee0_MovePair mp;
    uint64_t p28;
    _142587ee0_Sub1 s1;
    uint8_t pad38[8];
    _142587ee0_Sub2 s2;
    uint8_t pad50[0x200];
    _142587ee0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _142587ee0_Base(_142587ee0_Base& o)
        : vtbl(DAT_14303b380), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _142587ee0_Tail {
    uint64_t q0;
    uint64_t q1;
};

struct _142587ee0_CallbackWrapper : public _142587ee0_Base {
    _142587ee0_Tail tail;

    _142587ee0_CallbackWrapper(_142587ee0_CallbackWrapper& o)
        : _142587ee0_Base(o)
    {
        vtbl = DAT_14303b3b8;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    _142587ee0_CallbackWrapper* MoveClone();
};

_142587ee0_CallbackWrapper* _142587ee0_CallbackWrapper::MoveClone() {
    return new _142587ee0_CallbackWrapper(*this);
}
}   // namespace f4m_142587ee0

// @f4 0x142587f80
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bnet::UniquePtr   memory.h:571
namespace f4m_142587f90 {
// src: PC_PDB_2019 0x142587f90
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*impl_Memory_s_allocator)(unsigned int size);
extern void *DAT_14303b2a8;
void bnet_Callback_ctor_5(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_5(this, &source);
		vtable = &DAT_14303b2a8;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *impl_Memory_New_14(const BoundCallback *source)
{
	void *memory = impl_Memory_s_allocator(0x468);
	return ::new (memory) BoundCallback(*source);
}
}   // namespace f4m_142587f90

// @f4 0x142588000
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bnet::UniquePtr   memory.h:571
namespace f4m_142588010 {
namespace BSPlatform {
class __single_inheritance BSModsManager;
}

namespace bnet {

class UgcCreationResult;
class HttpResponseInfo;
template <class Type>
class UniquePtr;

// A pair of pointers that changes hands when moved.
struct SharedHandle {
    SharedHandle(SharedHandle&& other) : object(other.object), control(other.control)
    {
        other.object = 0;
        other.control = 0;
    }

    void* object;
    void* control;
};

// A request id that starts out invalid.
struct RequestId {
    RequestId() : value(-1) {}

    int64_t value;
    uint64_t unk08;
};

// A length-counted text buffer that starts empty.
template <size_t Capacity>
struct TextBuffer {
    TextBuffer() : length(0) { text[0] = 0; }

    size_t length;
    char text[Capacity];
};

// A completion callback for a request.  src: RTTI
template <class Result, class Info>
class Callback {
public:
    Callback(Callback&& other)
        : unk08(other.unk08), unk10(other.unk10), handle(static_cast<SharedHandle&&>(other.handle)), unk28(other.unk28)
    {
    }

    virtual Callback* impl_Memory_New_6() = 0;

    void* unk08;
    bool unk10;
    SharedHandle handle;
    void* unk28;
    RequestId requestId;
    TextBuffer<0x208> firstText;
    TextBuffer<0x200> secondText;
};

// A callback bound to a member function of an object.  src: RTTI
template <class Base, class Target>
class CallbackBind : public Base {
public:
    CallbackBind(CallbackBind&& other)
        : Base(static_cast<Base&&>(other)), target(other.target), method(other.method)
    {
    }

    virtual Base* impl_Memory_New_6();

    Target* target;
    void (Target::*method)();
};

extern void* (*impl_Memory_s_allocator)(size_t size);

// Moves this callback into a newly allocated copy; returns null when the allocation fails.
template <class Base, class Target>
Base* CallbackBind<Base, Target>::impl_Memory_New_6()
{
    return new (impl_Memory_s_allocator(sizeof(CallbackBind))) CallbackBind(static_cast<CallbackBind&&>(*this));
}

template Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo>*
CallbackBind<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo>, BSPlatform::BSModsManager>::impl_Memory_New_6();

}
}   // namespace f4m_142588010

// @f4 0x1425880b0
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bnet::Uni   memory.h:571
namespace f4m_1425880c0 {
// src: PC_PDB_2019 0x1425880c0
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*impl_Memory_s_allocator)(unsigned int size);
extern void *DAT_14303b7b8;
void bnet_Callback_ctor_6(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_6(this, &source);
		vtable = &DAT_14303b7b8;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *impl_Memory_New_15(const BoundCallback *source)
{
	void *memory = impl_Memory_s_allocator(0x468);
	return ::new (memory) BoundCallback(*source);
}
}   // namespace f4m_1425880c0

// @f4 0x142588130
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bnet::Uni   memory.h:571
namespace f4m_142588140 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14303b780[];
    extern void* DAT_14303b7b8[];
}

struct _142588140_MovePair {
    uint64_t p18;
    uint64_t p20;
    _142588140_MovePair(_142588140_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _142588140_Sub1 {
    uint64_t m00;
    _142588140_Sub1() : m00((uint64_t)-1) {}
};

struct _142588140_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142588140_Sub2() : m00(0), m08(0) {}
};

struct _142588140_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142588140_MovePair mp;
    uint64_t p28;
    _142588140_Sub1 s1;
    uint8_t pad38[8];
    _142588140_Sub2 s2;
    uint8_t pad50[0x200];
    _142588140_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _142588140_Base(_142588140_Base& o)
        : vtbl(DAT_14303b780), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _142588140_Tail {
    uint64_t q0;
    uint64_t q1;
};

struct _142588140_CallbackWrapper : public _142588140_Base {
    _142588140_Tail tail;

    _142588140_CallbackWrapper(_142588140_CallbackWrapper& o)
        : _142588140_Base(o)
    {
        vtbl = DAT_14303b7b8;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    _142588140_CallbackWrapper* MoveClone();
};

_142588140_CallbackWrapper* _142588140_CallbackWrapper::MoveClone() {
    return new _142588140_CallbackWrapper(*this);
}
}   // namespace f4m_142588140

// @f4 0x1425881e0
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bnet::U   memory.h:571
namespace f4m_1425881f0 {
// src: PC_PDB_2019 0x1425881f0
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*impl_Memory_s_allocator)(unsigned int size);
extern void *DAT_14303b640;
void bnet_Callback_ctor_7(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_7(this, &source);
		vtable = &DAT_14303b640;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *impl_Memory_New_16(const BoundCallback *source)
{
	void *memory = impl_Memory_s_allocator(0x468);
	return ::new (memory) BoundCallback(*source);
}
}   // namespace f4m_1425881f0

// @f4 0x142588260
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>,bnet::CallbackBind<bnet::Callback<bnet::U   memory.h:571
namespace f4m_142588270 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14303b608[];
    extern void* DAT_14303b640[];
}

struct _142588270_MovePair {
    uint64_t p18;
    uint64_t p20;
    _142588270_MovePair(_142588270_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _142588270_Sub1 {
    uint64_t m00;
    _142588270_Sub1() : m00((uint64_t)-1) {}
};

struct _142588270_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142588270_Sub2() : m00(0), m08(0) {}
};

struct _142588270_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142588270_MovePair mp;
    uint64_t p28;
    _142588270_Sub1 s1;
    uint8_t pad38[8];
    _142588270_Sub2 s2;
    uint8_t pad50[0x200];
    _142588270_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _142588270_Base(_142588270_Base& o)
        : vtbl(DAT_14303b608), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _142588270_Tail {
    uint64_t q0;
    uint64_t q1;
};

struct _142588270_CallbackWrapper : public _142588270_Base {
    _142588270_Tail tail;

    _142588270_CallbackWrapper(_142588270_CallbackWrapper& o)
        : _142588270_Base(o)
    {
        vtbl = DAT_14303b640;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    _142588270_CallbackWrapper* MoveClone();
};

_142588270_CallbackWrapper* _142588270_CallbackWrapper::MoveClone() {
    return new _142588270_CallbackWrapper(*this);
}
}   // namespace f4m_142588270

// @f4 0x142588320
// bnet::_impl::Memory::PlacementDelete<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> > >   memory.h:742
namespace f4m_142588330 {
extern void (*DAT_1465a34c0)(void* block); // frees vector storage
struct Vector_142588330;
extern void (*DAT_142c176f8)(Vector_142588330* container); // import: std::_Container_base0::_Orphan_all

// A std::vector-shaped buffer (VS2012: empty container base, then first/last/end).
struct Vector_142588330
{
    void* first; // 0x00
    void* last;  // 0x08
    void* end;   // 0x10
};

// Frees the vector's storage and empties it.
void impl_Memory_PlacementDelete(Vector_142588330* vector)
{
    if (vector)
    {
        if (vector->first)
        {
            DAT_142c176f8(vector);
            DAT_1465a34c0(vector->first);
            vector->first = NULL;
            vector->last = NULL;
            vector->end = NULL;
        }
    }
}
}   // namespace f4m_142588330

// @f4 0x142588360
// bnet::_impl::Memory::PlacementDelete<bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> > >   memory.h:742
namespace f4m_142588370 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

extern "C" void impl_Memory_PlacementDelete_2(void* self)
{
    if (self == nullptr) {
        return;
    }
    if (*reinterpret_cast<void**>(self) != nullptr) {
        reinterpret_cast<void(__fastcall*)(void*)>(DAT_142c176f8)(self);
        reinterpret_cast<void(__fastcall*)(void*)>(DAT_1465a34c0)(*reinterpret_cast<void**>(self));
        *reinterpret_cast<void**>(self) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10) = nullptr;
    }
}
}   // namespace f4m_142588370

// @f4 0x1425883a0
// bnet::_impl::Memory::PlacementDelete<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > >   memory.h:742
namespace f4m_1425883b0 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

extern "C" void impl_Memory_PlacementDelete_3(void* self)
{
    if (self == nullptr) {
        return;
    }
    if (*reinterpret_cast<void**>(self) != nullptr) {
        reinterpret_cast<void(__fastcall*)(void*)>(DAT_142c176f8)(self);
        reinterpret_cast<void(__fastcall*)(void*)>(DAT_1465a34c0)(*reinterpret_cast<void**>(self));
        *reinterpret_cast<void**>(self) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10) = nullptr;
    }
}
}   // namespace f4m_1425883b0

// @f4 0x1425883e0
// bnet::_impl::Memory::PlacementDelete<bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> > >   memory.h:742
namespace f4m_1425883f0 {
// impl_Memory_PlacementDelete_4: 54 bytes.
extern void (*DAT_1465a34c0)(void*);

namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

struct VecHolder_1425883f0 : public std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

void impl_Memory_PlacementDelete_4(VecHolder_1425883f0* v)
{
    if (v) {
        if (v->first) {
            v->_Orphan_all();
            DAT_1465a34c0(v->first);
            v->first = 0;
            v->last = 0;
            v->end = 0;
        }
    }
}
}   // namespace f4m_1425883f0

// @f4 0x142588450
// bnet::_impl::Memory::PlacementNew<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > >   memory.h:685
namespace f4m_142588460 {
// src: PC_PDB_2019 0x142588460

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator
{
};

namespace _detail {

// The string with an inline buffer of N characters; its move constructor is out of line.
template <class C, unsigned int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(FixedString&& a_rhs);
};

}  // namespace _detail

template <unsigned int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
public:
    FixedString(FixedString&& a_rhs) :
        _detail::FixedString<char, N, A, B, Alloc>(std::move(a_rhs))
    {
    }
};

class Memory
{
public:
    // Constructs a T from arg1 in the memory at ptr (nothing when ptr is null).
    template <class T, class A1>
    static T* PlacementNew(void* ptr, A1&& arg1)
    {
        return new (ptr) T(std::forward<A1>(arg1));
    }
};

template FixedString<64, 1, 1, StdAllocator<char> >* Memory::PlacementNew<FixedString<64, 1, 1, StdAllocator<char> >, FixedString<64, 1, 1, StdAllocator<char> > >(void* ptr, FixedString<64, 1, 1, StdAllocator<char> >&& arg1);

}  // namespace _impl
}  // namespace bnet
}   // namespace f4m_142588460

// @f4 0x1425884c0
// QuickSort<BSStringT<char,-1,DynamicMemoryManagementPol>,<lambda_dee51a7f855107061f5de63867f693de>,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_1425884d0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_f(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_1425884d0

// @f4 0x142588540
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::StaticCast<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,bnet::Callba   uniqueptr.h:221
namespace f4m_142588550 {
// src: PC_PDB_2019 0x142588550 UniquePtr::StaticCast, pointer and deleter layout
// Release and Reset are inferred names for the ownership transfer.
namespace bnet_std { struct void_t; }
namespace BSPlatform { class BSModsManager; }
namespace bnet {
class HttpResponseInfo;
template<class P, class R> class Callback {};
template<class C, class T> class CallbackBind : public C {};
template<class T> class UniquePtr;
typedef Callback<bnet_std::void_t, HttpResponseInfo> ResponseCallback;
typedef CallbackBind<ResponseCallback, BSPlatform::BSModsManager> BoundCallback;

template<class T> class UniquePtr {
    T* m_ptr;
    void (*m_deleter)(T*);
public:
    UniquePtr() : m_ptr(nullptr), m_deleter(nullptr) {}
    UniquePtr(T* p, void (*d)(T*)) : m_ptr(p), m_deleter(d) {}
    UniquePtr(UniquePtr&& p) : m_ptr(p.m_ptr), m_deleter(p.m_deleter) { p.m_ptr = nullptr; }
    ~UniquePtr() {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = nullptr;
    }

    T* Release() {
        T* p = m_ptr;
        m_ptr = nullptr;
        m_deleter = nullptr;
        return p;
    }
    void Reset(T* p, void (*d)(T*)) {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = p;
        m_deleter = d;
    }
protected:
    template<class U, class V>
    static UniquePtr<U> StaticCast(UniquePtr<V>&& ptr, void (*newDeleter)(U*)) {
        UniquePtr<V> owner(static_cast<UniquePtr<V>&&>(ptr));
        return UniquePtr<U>(static_cast<U*>(owner.Release()), newDeleter);
    }
};
template UniquePtr<ResponseCallback> UniquePtr<BoundCallback>::StaticCast<ResponseCallback, BoundCallback>(
    UniquePtr<BoundCallback>&&, void (*)(ResponseCallback*));
}
}   // namespace f4m_142588550

// @f4 0x142588570
// bnet::_impl::UniquePtrFactory::StaticCast<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>    uniqueptrfactory.h:81
namespace f4m_142588580 {
extern const char impl_Memory_Deleter_19[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_19, key, 0);
    return self;
}
}   // namespace f4m_142588580

// @f4 0x1425885a0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl:   uniqueptr.h:221
namespace f4m_1425885b0 {
// src: PC_PDB_2019 0x1425885b0
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

namespace _impl {

template <class T>
class StdAllocator {};

template <int Capacity, int Param1, int Param2, class Allocator>
class FixedString {};

template <class T, int Capacity, int Param1, class Allocator>
class FixedVector {};

} // namespace _impl

class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef _impl::FixedString<10, 1, 1, _impl::StdAllocator<char> > ModIdString;
typedef _impl::FixedVector<ModIdString, 16, 1, _impl::StdAllocator<ModIdString> > ModIdVector;
typedef Callback<UniquePtr<const ModIdVector>, HttpResponseInfo> ModListCallback;
typedef CallbackBind<ModListCallback, BSPlatform::BSModsManager> ModListCallbackBind;

template UniquePtr<ModListCallback> UniquePtr<ModListCallbackBind>::StaticCast<ModListCallback, ModListCallbackBind>(
    UniquePtr<ModListCallbackBind>&& ptr,
    void (*newDeleter)(ModListCallback*));

} // namespace bnet
}   // namespace f4m_1425885b0

// @f4 0x1425885d0
// bnet::_impl::UniquePtrFactory::StaticCast<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet:   uniqueptrfactory.h:81
namespace f4m_1425885e0 {
extern const char impl_Memory_Deleter_20[];
void bnet_UniquePtr_StaticCast_2(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast_2(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_2(self, input, impl_Memory_Deleter_20, key, 0);
    return self;
}
}   // namespace f4m_1425885e0

// @f4 0x142588600
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>,BSPlatform::BSM   uniqueptr.h:221
namespace f4m_142588610 {
// src: PC_PDB_2019 0x142588610 UniquePtr::StaticCast, pointer and deleter layout
// Release and Reset are inferred names for the ownership transfer.
namespace BSPlatform { class BSModsManager; }
namespace bnet {
class HttpResponseInfo;
class UgcContent;
namespace _impl {
    template<class T> class StdAllocator;
    template<class T, unsigned N, bool B, class A> class FixedVector;
}
template<class P, class R> class Callback {};
template<class C, class T> class CallbackBind : public C {};
template<class T> class UniquePtr;
typedef Callback<UniquePtr<_impl::FixedVector<UgcContent, 25, 1, _impl::StdAllocator<UgcContent> > >, HttpResponseInfo> ResponseCallback;
typedef CallbackBind<ResponseCallback, BSPlatform::BSModsManager> BoundCallback;

template<class T> class UniquePtr {
    T* m_ptr;
    void (*m_deleter)(T*);
public:
    UniquePtr() : m_ptr(nullptr), m_deleter(nullptr) {}
    UniquePtr(T* p, void (*d)(T*)) : m_ptr(p), m_deleter(d) {}
    UniquePtr(UniquePtr&& p) : m_ptr(p.m_ptr), m_deleter(p.m_deleter) { p.m_ptr = nullptr; }
    ~UniquePtr() {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = nullptr;
    }

    T* Release() {
        T* p = m_ptr;
        m_ptr = nullptr;
        m_deleter = nullptr;
        return p;
    }
    void Reset(T* p, void (*d)(T*)) {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = p;
        m_deleter = d;
    }
protected:
    template<class U, class V>
    static UniquePtr<U> StaticCast(UniquePtr<V>&& ptr, void (*newDeleter)(U*)) {
        UniquePtr<V> owner(static_cast<UniquePtr<V>&&>(ptr));
        return UniquePtr<U>(static_cast<U*>(owner.Release()), newDeleter);
    }
};
template UniquePtr<ResponseCallback> UniquePtr<BoundCallback>::StaticCast<ResponseCallback, BoundCallback>(
    UniquePtr<BoundCallback>&&, void (*)(ResponseCallback*));
}
}   // namespace f4m_142588610

// @f4 0x142588630
// bnet::_impl::UniquePtrFactory::StaticCast<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>,bnet::Ca   uniqueptrfactory.h:81
namespace f4m_142588640 {
extern const char impl_Memory_Deleter_21[];
void bnet_UniquePtr_StaticCast_3(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast_3(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_3(self, input, impl_Memory_Deleter_21, key, 0);
    return self;
}
}   // namespace f4m_142588640

// @f4 0x142588660
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::StaticCast<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet   uniqueptr.h:221
namespace f4m_142588670 {
// src: PC_PDB_2019 0x142588670
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class FileChunk;
class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<FileChunk>, HttpResponseInfo> FileChunkCallback;
typedef CallbackBind<FileChunkCallback, BSPlatform::BSModsManager> FileChunkCallbackBind;

template UniquePtr<FileChunkCallback> UniquePtr<FileChunkCallbackBind>::StaticCast<FileChunkCallback, FileChunkCallbackBind>(
    UniquePtr<FileChunkCallbackBind>&& ptr,
    void (*newDeleter)(FileChunkCallback*));

} // namespace bnet
}   // namespace f4m_142588670

// @f4 0x142588690
// bnet::_impl::UniquePtrFactory::StaticCast<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>,bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseI   uniqueptrfactory.h:81
namespace f4m_1425886a0 {
extern const char impl_Memory_Deleter_22[];
void bnet_UniquePtr_StaticCast_4(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast_4(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_4(self, input, impl_Memory_Deleter_22, key, 0);
    return self;
}
}   // namespace f4m_1425886a0

// @f4 0x1425886c0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::StaticCast<bnet::Callback<bnet::UniquePtr<bnet::UgcC   uniqueptr.h:221
namespace f4m_1425886d0 {
// src: PC_PDB_2019 0x1425886d0
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class UgcChunkUploadResult;
class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<UgcChunkUploadResult>, HttpResponseInfo> UgcChunkUploadCallback;
typedef CallbackBind<UgcChunkUploadCallback, BSPlatform::BSModsManager> UgcChunkUploadCallbackBind;

template UniquePtr<UgcChunkUploadCallback> UniquePtr<UgcChunkUploadCallbackBind>::StaticCast<UgcChunkUploadCallback, UgcChunkUploadCallbackBind>(
    UniquePtr<UgcChunkUploadCallbackBind>&& ptr,
    void (*newDeleter)(UgcChunkUploadCallback*));

} // namespace bnet
}   // namespace f4m_1425886d0

// @f4 0x1425886f0
// bnet::_impl::UniquePtrFactory::StaticCast<bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>,bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResul   uniqueptrfactory.h:81
namespace f4m_142588700 {
struct Request142588700;
// The completion callback.
void impl_Memory_Deleter_14(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_5(Request142588700* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142588700 {
    Request142588700* impl_UniquePtrFactory_StaticCast_5(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_14 as its callback.
Request142588700* Request142588700::impl_UniquePtrFactory_StaticCast_5(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_5(this, name, impl_Memory_Deleter_14, context, 0);
    return this;
}
}   // namespace f4m_142588700

// @f4 0x142588720
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::StaticCast<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bn   uniqueptr.h:221
namespace f4m_142588730 {
// src: PC_PDB_2019 0x142588730
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class UgcContent;
class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<UgcContent>, HttpResponseInfo> UgcContentCallback;
typedef CallbackBind<UgcContentCallback, BSPlatform::BSModsManager> UgcContentCallbackBind;

template UniquePtr<UgcContentCallback> UniquePtr<UgcContentCallbackBind>::StaticCast<UgcContentCallback, UgcContentCallbackBind>(
    UniquePtr<UgcContentCallbackBind>&& ptr,
    void (*newDeleter)(UgcContentCallback*));

} // namespace bnet
}   // namespace f4m_142588730

// @f4 0x142588750
// bnet::_impl::UniquePtrFactory::StaticCast<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>,bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpRespons   uniqueptrfactory.h:81
namespace f4m_142588760 {
extern const char impl_Memory_Deleter_23[];
void bnet_UniquePtr_StaticCast_6(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast_6(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_6(self, input, impl_Memory_Deleter_23, key, 0);
    return self;
}
}   // namespace f4m_142588760

// @f4 0x142588780
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::StaticCast<bnet::Callback<bnet::UniquePtr<bnet::UgcCrea   uniqueptr.h:221
namespace f4m_142588790 {
// src: PC_PDB_2019 0x142588790
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class UgcCreationResult;
class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> UgcCreationCallback;
typedef CallbackBind<UgcCreationCallback, BSPlatform::BSModsManager> UgcCreationCallbackBind;

template UniquePtr<UgcCreationCallback> UniquePtr<UgcCreationCallbackBind>::StaticCast<UgcCreationCallback, UgcCreationCallbackBind>(
    UniquePtr<UgcCreationCallbackBind>&& ptr,
    void (*newDeleter)(UgcCreationCallback*));

} // namespace bnet
}   // namespace f4m_142588790

// @f4 0x1425887b0
// bnet::_impl::UniquePtrFactory::StaticCast<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bne   uniqueptrfactory.h:81
namespace f4m_1425887c0 {
extern const char impl_Memory_Deleter_24[];
void bnet_UniquePtr_StaticCast_7(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast_7(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_7(self, input, impl_Memory_Deleter_24, key, 0);
    return self;
}
}   // namespace f4m_1425887c0

// @f4 0x1425887e0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::StaticCast<bnet::Callback<bnet::UniquePtr<bnet::U   uniqueptr.h:221
namespace f4m_1425887f0 {
// src: PC_PDB_2019 0x1425887f0
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class UgcListCategoriesResult;
class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<UgcListCategoriesResult>, HttpResponseInfo> UgcListCategoriesCallback;
typedef CallbackBind<UgcListCategoriesCallback, BSPlatform::BSModsManager> UgcListCategoriesCallbackBind;

template UniquePtr<UgcListCategoriesCallback> UniquePtr<UgcListCategoriesCallbackBind>::StaticCast<UgcListCategoriesCallback, UgcListCategoriesCallbackBind>(
    UniquePtr<UgcListCategoriesCallbackBind>&& ptr,
    void (*newDeleter)(UgcListCategoriesCallback*));

} // namespace bnet
}   // namespace f4m_1425887f0

// @f4 0x142588810
// bnet::_impl::UniquePtrFactory::StaticCast<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>,bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategorie   uniqueptrfactory.h:81
namespace f4m_142588820 {
extern const char impl_Memory_Deleter_25[];
void bnet_UniquePtr_StaticCast_8(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast_8(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_8(self, input, impl_Memory_Deleter_25, key, 0);
    return self;
}
}   // namespace f4m_142588820

// @f4 0x142588840
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::StaticCast<bnet::Callback<bnet::UniquePtr<bnet:   uniqueptr.h:221
namespace f4m_142588850 {
// src: PC_PDB_2019 0x142588850
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class UgcPagedContentListResult;
class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<UgcPagedContentListResult>, HttpResponseInfo> UgcPagedContentListCallback;
typedef CallbackBind<UgcPagedContentListCallback, BSPlatform::BSModsManager> UgcPagedContentListCallbackBind;

template UniquePtr<UgcPagedContentListCallback> UniquePtr<UgcPagedContentListCallbackBind>::StaticCast<UgcPagedContentListCallback, UgcPagedContentListCallbackBind>(
    UniquePtr<UgcPagedContentListCallbackBind>&& ptr,
    void (*newDeleter)(UgcPagedContentListCallback*));

} // namespace bnet
}   // namespace f4m_142588850

// @f4 0x142588870
// bnet::_impl::UniquePtrFactory::StaticCast<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>,bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedConten   uniqueptrfactory.h:81
namespace f4m_142588880 {
struct Request142588880;
// The completion callback.
void impl_Memory_Deleter_18(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_9(Request142588880* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142588880 {
    Request142588880* impl_UniquePtrFactory_StaticCast_9(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_18 as its callback.
Request142588880* Request142588880::impl_UniquePtrFactory_StaticCast_9(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_9(this, name, impl_Memory_Deleter_18, context, 0);
    return this;
}
}   // namespace f4m_142588880

// @f4 0x1425888c0
// std::_Allocate<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,D   xmemory0:22
namespace f4m_1425888d0 {
// std_Allocate: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425888d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425888d0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425888d0* std_Allocate(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425888d0) < a_count ||
               (block = HeapAllocate_1425888d0(a_count * sizeof(Item_1425888d0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425888d0*>(block);
}
}   // namespace f4m_1425888d0

// @f4 0x142588930
// std::_Allocate<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserC   xmemory0:22
namespace f4m_142588940 {
// std_Allocate_2: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142588940 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142588940(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_142588940* std_Allocate_2(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142588940) < a_count ||
               (block = HeapAllocate_142588940(a_count * sizeof(Item_142588940))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142588940*>(block);
}
}   // namespace f4m_142588940

// @f4 0x1425889a0
// std::_Allocate<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent co   xmemory0:22
namespace f4m_1425889b0 {
// std_Allocate_3: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425889b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425889b0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425889b0* std_Allocate_3(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425889b0) < a_count ||
               (block = HeapAllocate_1425889b0(a_count * sizeof(Item_1425889b0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425889b0*>(block);
}
}   // namespace f4m_1425889b0

// @f4 0x142588a10
// std::_Allocate<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,enum BSPlatform::BNetResult    xmemory0:22
namespace f4m_142588a20 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// The engine's replacement for the global allocation function.
inline void* AllocateMemory(size_t size)
{
    return MemoryManager_Allocate(GetMemoryManager(), size, 0, false);
}

// A 0x38-byte element.
struct Element {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

// The standard library's allocation step for `count` elements: null for none, and a bad-allocation error when the
// byte count would overflow or the heap has no room.
Element* std_Allocate_4(size_t count)
{
    void* block = 0;
    if (count <= 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Element) < count
               || (block = AllocateMemory(count * sizeof(Element))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element*>(block);
}
}   // namespace f4m_142588a20

// @f4 0x142588a80
// std::_Allocate<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,char const *,enum BSPlatform   xmemory0:22
namespace f4m_142588a90 {
// std_Allocate_5: allocates room for a_count 64-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142588a90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142588a90(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_142588a90* std_Allocate_5(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142588a90) < a_count ||
               (block = HeapAllocate_142588a90(a_count * sizeof(Item_142588a90))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142588a90*>(block);
}
}   // namespace f4m_142588a90

// @f4 0x142588af0
// std::_Allocate<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,char const *,enum BSPlatform   xmemory0:22
namespace f4m_142588b00 {
// std_Allocate_6: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142588b00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142588b00(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_142588b00* std_Allocate_6(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142588b00) < a_count ||
               (block = HeapAllocate_142588b00(a_count * sizeof(Item_142588b00))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142588b00*>(block);
}
}   // namespace f4m_142588b00

// @f4 0x142588b80
// std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTA   xrefwrap:431
namespace f4m_142588b90 {
typedef void* (*Handler_142588b90)(void* context, uint32_t id, void* object, void* argument, void* extraB, void* extraA);

struct Callback_142588b90
{
    Handler_142588b90 handler;  // 0x00
    void* extraA;               // 0x08
    void* extraB;               // 0x10
    char pad18[0x18];
    void* context;              // 0x30
};

// Invokes the stored handler with its context, the dereferenced id and object, and the stored extras.
void* std_Callable_obj_ApplyX(Callback_142588b90* callback, const uint32_t* id, void** object, void* argument)
{
    return callback->handler(callback->context, *id, *object, argument, callback->extraB, callback->extraA);
}
}   // namespace f4m_142588b90

// @f4 0x142588bb0
// std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> c   xrefwrap:431
namespace f4m_142588bc0 {
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void std_Callable_obj_ApplyX_2(void** apThis, int* apB, void** apC, void* apD)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *apB, *apC, apD, apThis[2], apThis[1]);
}
}   // namespace f4m_142588bc0

// @f4 0x142588be0
// std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &,enum BSPlatform::BNetResu   xrefwrap:431
namespace f4m_142588bf0 {
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void std_Callable_obj_ApplyX_3(void** apThis, int* apB, void** apC, void* apD)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *apB, *apC, apD, apThis[2], apThis[1]);
}
}   // namespace f4m_142588bf0

// @f4 0x142588c10
// std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,char const *,enum BSPlatform::BNetResult *),void,BSPlatform   xrefwrap:431
namespace f4m_142588c20 {
struct Object {
    void (*unknown000)(void* target, uint32_t value, void* source, void* context, uint64_t extra);
    uint64_t unknown008;
    uint8_t unknown010[0x18];
    void* unknown028;
};

void std_Callable_obj_ApplyX_4(Object* object, const uint32_t& value, void* const& source, void* const& context)
{
    object->unknown000(object->unknown028, value, source, context, object->unknown008);
}
}   // namespace f4m_142588c20

// @f4 0x142588c40
// std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,char const *,enum BSPlatform::BNetResult *,BSStringT<char,-   xrefwrap:431
namespace f4m_142588c50 {
// Call thunk of a bound free function: forwards three call arguments together with the three bound values.

typedef void (*BoundFunction)(void* a_target, uint32_t a_code, void* a_first, void* a_second, void* a_extra1,
                              void* a_extra2);

struct BoundCall
{
	void std_Callable_obj_ApplyX_5(uint32_t& a_code, void*& a_first, void*& a_second);

	BoundFunction function;  // 00
	void* extra2;            // 08
	void* extra1;            // 10
	uint64_t unk18;          // 18
	uint64_t unk20;          // 20
	uint64_t unk28;          // 28
	void* target;            // 30
};

void BoundCall::std_Callable_obj_ApplyX_5(uint32_t& a_code, void*& a_first, void*& a_second)
{
	function(target, a_code, a_first, a_second, extra1, extra2);
}
}   // namespace f4m_142588c50

// @f4 0x142588c90
// std::_Destroy_range<std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> > > > >   xmemory0:79
namespace f4m_142588ca0 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Element_142588ca0 {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" void std_Destroy_range(Element_142588ca0* begin, Element_142588ca0* end)
{
    if (begin == end) {
        return;
    }

    Element_142588ca0* it = begin;
    do {
        if (it != nullptr && it->ptr != nullptr) {
            reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(it);
            reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(it->ptr);
            it->ptr = nullptr;
            it->unk08 = 0;
            it->unk10 = 0;
        }
        ++it;
    } while (it != end);
}
}   // namespace f4m_142588ca0

// @f4 0x142588d00
// std::_Destroy_range<std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> > > > >   xmemory0:87
namespace f4m_142588d10 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Element_142588ca0 {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" void std_Destroy_range_2(Element_142588ca0* begin, Element_142588ca0* end)
{
    if (begin == end) {
        return;
    }

    Element_142588ca0* it = begin;
    do {
        if (it != nullptr && it->ptr != nullptr) {
            reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(it);
            reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(it->ptr);
            it->ptr = nullptr;
            it->unk08 = 0;
            it->unk10 = 0;
        }
        ++it;
    } while (it != end);
}
}   // namespace f4m_142588d10

// @f4 0x142588d70
// std::_Destroy_range<std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> > > > >   xmemory0:79
namespace f4m_142588d80 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

// Free function of the library's allocator.
extern void (*DAT_1465a34c0)(void* block);

// std::vector-style array whose storage comes from the library allocator.
struct LibraryAllocVector : std::_Container_base0 {
    uint32_t* first;
    uint32_t* last;
    uint32_t* end;

    ~LibraryAllocVector()
    {
        if (first) {
            _Orphan_all();
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

// Element of the destroyed range: a vector followed by plain data.
struct LibraryAllocVectorRecord {
    LibraryAllocVector values;
    uint8_t data[0x28];
};

// src: reasoned name; std::_Destroy_range over records, destroying each record's vector.
void DestroyLibraryAllocVectorRecords(LibraryAllocVectorRecord* first, LibraryAllocVectorRecord* last)
{
    for (; first != last; ++first) {
        if (first) {
            first->~LibraryAllocVectorRecord();
        }
    }
}
}   // namespace f4m_142588d80

// @f4 0x142588de0
// std::_Destroy_range<std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> > > > >   xmemory0:87
namespace f4m_142588df0 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

// Free function of the library's allocator.
extern void (*DAT_1465a34c0)(void* block);

// std::vector-style array whose storage comes from the library allocator.
struct LibraryAllocVector : std::_Container_base0 {
    uint32_t* first;
    uint32_t* last;
    uint32_t* end;

    ~LibraryAllocVector()
    {
        if (first) {
            _Orphan_all();
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

// Element of the destroyed range: a vector followed by plain data.
struct LibraryAllocVectorRecord {
    LibraryAllocVector values;
    uint8_t data[0x28];
};

// src: reasoned name; std::_Destroy_range over records, destroying each record's vector.
void DestroyLibraryAllocVectorRecords_142588df0(LibraryAllocVectorRecord* first, LibraryAllocVectorRecord* last)
{
    for (; first != last; ++first) {
        if (first) {
            first->~LibraryAllocVectorRecord();
        }
    }
}
}   // namespace f4m_142588df0

// @f4 0x142588e50
// std::_Destroy_range<std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > > > >   xmemory0:79
namespace f4m_142588e60 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Cls_142588e60 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint8_t unk18[0x48];
};

extern "C" void std_Destroy_range_3(Cls_142588e60* self, Cls_142588e60* end)
{
    if (self == end) {
        return;
    }
    do {
        if (self != nullptr && self->unk00 != nullptr) {
            reinterpret_cast<void(__fastcall*)(void*)>(DAT_142c176f8)(self);
            reinterpret_cast<void(__fastcall*)(void*)>(DAT_1465a34c0)(self->unk00);
            self->unk00 = nullptr;
            self->unk08 = nullptr;
            self->unk10 = nullptr;
        }
        self = reinterpret_cast<Cls_142588e60*>(reinterpret_cast<uint8_t*>(self) + 0x60);
    } while (self != end);
}
}   // namespace f4m_142588e60

// @f4 0x142588ec0
// std::_Destroy_range<std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > > > >   xmemory0:87
namespace f4m_142588ed0 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Cls_142588e60 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint8_t unk18[0x48];
};

extern "C" void std_Destroy_range_4(Cls_142588e60* self, Cls_142588e60* end)
{
    if (self == end) {
        return;
    }
    do {
        if (self != nullptr && self->unk00 != nullptr) {
            reinterpret_cast<void(__fastcall*)(void*)>(DAT_142c176f8)(self);
            reinterpret_cast<void(__fastcall*)(void*)>(DAT_1465a34c0)(self->unk00);
            self->unk00 = nullptr;
            self->unk08 = nullptr;
            self->unk10 = nullptr;
        }
        self = reinterpret_cast<Cls_142588e60*>(reinterpret_cast<uint8_t*>(self) + 0x60);
    } while (self != end);
}
}   // namespace f4m_142588ed0

// @f4 0x142588f30
// std::_Destroy_range<std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> > > > >   xmemory0:79
namespace f4m_142588f40 {
extern "C" {
    extern void (*DAT_142c176f8)(void* p);
    extern void (*DAT_1465a34c0)(void* p);
}

struct Elem_142588f40 {
    void* buf;
    void* last;
    void* end;
    uint8_t pad18[0x88];

    void Destroy() {
        if (buf) {
            DAT_142c176f8(this);
            DAT_1465a34c0(buf);
            buf = NULL;
            last = NULL;
            end = NULL;
        }
    }
};


// src: reasoned name
void DestroyRange_142588f40(Elem_142588f40* cur, Elem_142588f40* end);


// Destroys and frees element buffers across [cur, end) with stride 0xa0.
void DestroyRange_142588f40(Elem_142588f40* cur, Elem_142588f40* end)
{
    for (; cur != end; ++cur) {
        if (cur) {
            cur->Destroy();
        }
    }
}
}   // namespace f4m_142588f40

// @f4 0x142588fa0
// std::_Destroy_range<std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> > > > >   xmemory0:87
namespace f4m_142588fb0 {
extern "C" {
    extern void (*DAT_142c176f8)(void* p);
    extern void (*DAT_1465a34c0)(void* p);
}

struct Elem_142588fb0 {
    void* buf;
    void* last;
    void* end;
    uint8_t pad18[0x88];

    void Destroy() {
        if (buf) {
            DAT_142c176f8(this);
            DAT_1465a34c0(buf);
            buf = NULL;
            last = NULL;
            end = NULL;
        }
    }
};


// src: reasoned name
void DestroyRange_142588fb0(Elem_142588fb0* cur, Elem_142588fb0* end);


// Destroys and frees element buffers across [cur, end) with stride 0xa0.
void DestroyRange_142588fb0(Elem_142588fb0* cur, Elem_142588fb0* end)
{
    for (; cur != end; ++cur) {
        if (cur) {
            cur->Destroy();
        }
    }
}
}   // namespace f4m_142588fb0

// @f4 0x1425890b0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_1425890c0 {
// Stand-ins for the game's globals and helpers.
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void MemoryManager_UpdateInitState(void* target, void* guard);
extern void* MemoryManager_Allocate(void* allocator, uint64_t size, int flags, int extra);
extern "C" __declspec(dllimport) __declspec(noreturn) void DAT_142c17848(void);
extern void* DAT_14303bb38;

// A heap-allocated callable wrapper: vtable pointer followed by the stored callable.
struct FuncImpl {
    void* vtable;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t f38;
};

// The callable object whose selected fields are copied into the wrapper.
struct Callable {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t f30;
};

struct CallbackOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    FuncImpl* callback;
};

void std_Func_class_Do_alloc(CallbackOwner* owner, Callable* callable)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    FuncImpl* impl = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x48, 0, 0);
    if (!impl)
        DAT_142c17848();

    impl->vtable = &DAT_14303bb38;
    impl->f08 = callable->f00;
    impl->f10 = callable->f08;
    impl->f18 = callable->f10;
    impl->f38 = callable->f30;

    owner->callback = impl;
}
}   // namespace f4m_1425890c0

// @f4 0x142589140
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_142589150 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* DAT_14303baf8[];
    void MemoryManager_UpdateInitState(void* a, void* b);
    void* MemoryManager_Allocate(void* a, int sz, int b, int c);
}
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Node {
    const void** vptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20[2];
    uint64_t unk30;
    uint64_t unk38;
};

struct Src {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18[2];
    uint64_t unk28;
    uint64_t unk30;
};

struct Host {
    uint64_t unk00[3];
    Node* node;
};

void std_Func_class_Do_alloc_2(Host* self, Src* src) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Node* n = (Node*)MemoryManager_Allocate(DAT_1438cc980, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = DAT_14303baf8;
    n->unk08 = src->unk00;
    n->unk10 = src->unk08;
    n->unk18 = src->unk10;
    n->unk38 = src->unk30;
    self->node = n;
}
}   // namespace f4m_142589150

// @f4 0x1425891d0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_all   functional:516
namespace f4m_1425891e0 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* DAT_14303ba78[];
    void MemoryManager_UpdateInitState(void* a, void* b);
    void* MemoryManager_Allocate(void* a, int sz, int b, int c);
}
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Node {
    const void** vptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20[2];
    uint64_t unk30;
    uint64_t unk38;
};

struct Src {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18[2];
    uint64_t unk28;
    uint64_t unk30;
};

struct Host {
    uint64_t unk00[3];
    Node* node;
};

void std_Func_class_Do_alloc_3(Host* self, Src* src) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Node* n = (Node*)MemoryManager_Allocate(DAT_1438cc980, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = DAT_14303ba78;
    n->unk08 = src->unk00;
    n->unk10 = src->unk08;
    n->unk18 = src->unk10;
    n->unk38 = src->unk30;
    self->node = n;
}
}   // namespace f4m_1425891e0

// @f4 0x142589260
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::   functional:516
namespace f4m_142589270 {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern const unsigned char DAT_14303ba38[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// MemoryManager::Allocate / MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(__int64, int, int, bool);
void MemoryManager_UpdateInitState(__int64, __int64);

// The bound member call arguments.  // src: PDB 1.10.155
struct BoundModCall
{
    __int64 pmfOffset;
    __int64 thisAdjust;
    __int64 pad10;
    __int64 pad18;
    __int64 callback;
    __int64 pad28;
};

// The heap copy of the bound call, behind the functor vftable.  // src: reasoned
struct ModFunctor
{
    void*   vftable;
    __int64 pmfOffset;
    __int64 thisAdjust;
    __int64 pad20;
    __int64 pad28;
    __int64 callback;
};

// The std::function object.  // src: reasoned
struct ModFunction
{
    char  storage[0x18];
    void* impl;
};

// Builds the callable object and stores it in the function object.
// std::_Func_class<...>::_Do_alloc  // src: PDB 1.10.155
void std_Func_class_Do_alloc_4(ModFunction* function, const BoundModCall* call)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState((__int64)(void*)DAT_1438cc980, (__int64)(void*)&DAT_1438cce00);

    ModFunctor* impl = (ModFunctor*)MemoryManager_Allocate((__int64)(void*)DAT_1438cc980, 0x38, 0, false);
    if (!impl)
    {
        std::_Xbad_alloc();
        __debugbreak();
    }

    impl->vftable = (void*)DAT_14303ba38;
    impl->pmfOffset = call->pmfOffset;
    impl->thisAdjust = call->thisAdjust;
    impl->callback = call->callback;
    function->impl = impl;
}
}   // namespace f4m_142589270

// @f4 0x1425892f0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<st   functional:516
namespace f4m_142589300 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern const void* const DAT_14303bab8;
void MemoryManager_UpdateInitState(void* heap, uint32_t* initFlag);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

class BSModsManager;

// std::bind(&BSModsManager::callback, manager, _1, _2, _3, result) as laid out in memory.
struct ModsManagerResultBind {
    void* memberFunction;
    BSModsManager* manager;
    void* placeholders[3];
    void* result;
    void* tail;
};

// The heap-allocated holder std::function keeps for that bind expression.
struct ModsManagerResultBindImpl {
    const void* vtable;
    ModsManagerResultBind bind;
};

struct ModsManagerResultFunction {
    char storage[0x18];
    ModsManagerResultBindImpl* impl;
};

// src: RTTI (std::function<void(BSPlatform::BNetResult, unsigned __int64, const char*)> holding a
// std::bind of a BSModsManager member): stores a heap copy of the bind expression in the function object.
void std_Func_class_Do_alloc_5(ModsManagerResultFunction* function, const ModsManagerResultBind* bind)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ModsManagerResultBindImpl* impl =
        static_cast<ModsManagerResultBindImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(ModsManagerResultBindImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_14303bab8;
    impl->bind.memberFunction = bind->memberFunction;
    impl->bind.manager = bind->manager;
    impl->bind.result = bind->result;
    function->impl = impl;
}
}   // namespace f4m_142589300

// @f4 0x142589380
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<st   functional:516
namespace f4m_142589390 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* DAT_14303b9f8[];
    void MemoryManager_UpdateInitState(void* a, void* b);
    void* MemoryManager_Allocate(void* a, int sz, int b, int c);
}
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Node {
    const void** vptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20[2];
    uint64_t unk30;
    uint64_t unk38;
};

struct Src {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18[2];
    uint64_t unk28;
    uint64_t unk30;
};

struct Host {
    uint64_t unk00[3];
    Node* node;
};

void std_Func_class_Do_alloc_6(Host* self, Src* src) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Node* n = (Node*)MemoryManager_Allocate(DAT_1438cc980, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = DAT_14303b9f8;
    n->unk08 = src->unk00;
    n->unk10 = src->unk08;
    n->unk18 = src->unk10;
    n->unk38 = src->unk30;
    self->node = n;
}
}   // namespace f4m_142589390

// @f4 0x142589670
// std::_Alloc_destroy::_Fn<bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> > >,bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> > >   xmemory0:361
namespace f4m_142589680 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Cls_142589680 {
    void* ptr00;
    void* ptr08;
    void* ptr10;
};

extern "C" void std_Alloc_destroy_Fn(void* a, void* b, Cls_142589680* self)
{
    if (self == nullptr) {
        return;
    }
    if (self->ptr00 != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(self);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->ptr00);
        self->ptr00 = nullptr;
        self->ptr08 = nullptr;
        self->ptr10 = nullptr;
    }
}
}   // namespace f4m_142589680

// @f4 0x1425896b0
// std::_Alloc_destroy::_Fn<bnet::_impl::StdAllocator<bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> > >,bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> > >   xmemory0:361
namespace f4m_1425896c0 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Cls_1425896c0 {
    void* ptr00;
    void* ptr08;
    void* ptr10;
};

extern "C" void std_Alloc_destroy_Fn_2(void* a, void* b, Cls_1425896c0* self)
{
    if (self == nullptr) {
        return;
    }
    if (self->ptr00 != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(self);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->ptr00);
        self->ptr00 = nullptr;
        self->ptr08 = nullptr;
        self->ptr10 = nullptr;
    }
}
}   // namespace f4m_1425896c0

// @f4 0x142589700
// std::_Alloc_destroy::_Fn<bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > >,bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > >   xmemory0:361
namespace f4m_142589710 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Cls_1425896c0 {
    void* ptr00;
    void* ptr08;
    void* ptr10;
};

extern "C" void std_Alloc_destroy_Fn_3(void* a, void* b, Cls_1425896c0* self)
{
    if (self == nullptr) {
        return;
    }
    if (self->ptr00 != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(self);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->ptr00);
        self->ptr00 = nullptr;
        self->ptr08 = nullptr;
        self->ptr10 = nullptr;
    }
}
}   // namespace f4m_142589710

// @f4 0x142589740
// std::_Alloc_construct::_Fn<bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > >,bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::   xmemory0:350
namespace f4m_142589750 {
// src: PC_PDB_2019 0x142589750

namespace bnet {
namespace _impl {

// The game's stateless allocator.
template <class T>
class StdAllocator
{
public:
    typedef T value_type;

    // Constructing through the allocator is a placement new of the value.
    template <class U, class V>
    static void construct(U *apPtr, V &&arValue)
    {
        ::new (static_cast<void *>(apPtr)) U(std::forward<V>(arValue));
    }
};

namespace _detail {

// The storage-and-algorithm part of the fixed-capacity string (96 bytes).
template <class T, int N, int A, int B, class TAlloc>
class FixedString
{
public:
    FixedString(FixedString &&arOther);

private:
    unsigned char mBytes[96];
};

} // namespace _detail

template <int N, int A, int B, class TAlloc>
class FixedString : public _detail::FixedString<char, N, A, B, TAlloc>
{
public:
    FixedString(FixedString &&arOther)
        : _detail::FixedString<char, N, A, B, TAlloc>(
              static_cast<_detail::FixedString<char, N, A, B, TAlloc> &&>(arOther))
    {
    }
};

} // namespace _impl
} // namespace bnet

typedef bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > FixedString64;
typedef bnet::_impl::StdAllocator<FixedString64> FixedString64Alloc;

// Constructs one value in place with the allocator's own construct.
template <class TAlloc, class T>
static void ConstructOne(int aiFormal, TAlloc &arAlloc, T *apPtr, T &&arValue)
{
    std::_Alloc_construct::_Fn(aiFormal, arAlloc, apPtr, std::forward<T>(arValue));
}

template void ConstructOne<FixedString64Alloc, FixedString64>(
    int, FixedString64Alloc &, FixedString64 *, FixedString64 &&);
}   // namespace f4m_142589750

// @f4 0x142589770
// std::_Alloc_destroy::_Fn<bnet::_impl::StdAllocator<bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> > >,bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> > >   xmemory0:361
namespace f4m_142589780 {
namespace std
{
    struct _Container_base0
    {
        __declspec(dllimport) void _Orphan_all();
    };
}

extern void (*DAT_1465a34c0)(void* storage);

struct BufferRange : std::_Container_base0
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* allocationEnd;

    void Release()
    {
        if (begin)
        {
            _Orphan_all();
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            allocationEnd = 0;
        }
    }
};

struct CallbackContext;
struct Event;

void std_Alloc_destroy_Fn_4(CallbackContext* context, const Event* event, BufferRange* buffer)
{
    if (buffer)
        buffer->Release();
}
}   // namespace f4m_142589780

// @f4 0x142589800
// std::vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >::_Insert<enum bnet::Platform *>   vector:1294
namespace f4m_142589810 {
// src: reasoned - VC11 std::vector<bnet::Platform, bnet::_impl::StdAllocator<bnet::Platform>>::_Insert(where, first, last, forward_iterator_tag)
enum Platform { };                        // src: reasoned (bnet::Platform, 4-byte enum)
struct PlatformAlloc { };                 // src: reasoned (stateless StdAllocator)
struct ScalarPtrTag { };                  // src: reasoned
inline ScalarPtrTag PtrCat(Platform*&, Platform*&) { ScalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
struct PlatformIter { Platform* ptr; };   // src: reasoned (vector iterator)
namespace std { struct _Container_base0 { __declspec(dllimport) void _Orphan_all(); }; __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }
struct PlatformVector : std::_Container_base0 { Platform* first; Platform* last; Platform* end; };
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);
Platform* std_Uninit_move(Platform* first, Platform* last, Platform* dest, PlatformAlloc& al, Platform* valType, ScalarPtrTag tag);
Platform* std_Uninit_copy(Platform* first, Platform* last, Platform* dest, PlatformAlloc& al, ScalarPtrTag tag);
void std_Rotate(Platform* first, Platform* mid, Platform* last, long long* dist, Platform* valType);
inline void Rotate(Platform* first, Platform* mid, Platform* last) { if (first != mid && mid != last) std_Rotate(first, mid, last, 0, 0); }  // src: reasoned (inlined std::rotate)

void std_vector_Insert(PlatformVector* self, PlatformIter where, Platform* first, Platform* last)
{
  size_t count = last - first;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x3fffffffffffffffull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t need = (size_t)(self->last - self->first) + count;
    size_t capacity = self->end - self->first;
    capacity = 0x3fffffffffffffffull - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < need)
      capacity = need;
    Platform* newvec = (Platform*)impl_Memory_s_allocator(capacity * sizeof(Platform));
    Platform* ptr = newvec;
    try
    {
      PlatformAlloc al;
      ptr = std_Uninit_move(self->first, where.ptr, newvec, al, 0, ScalarPtrTag());
      ptr = std_Uninit_copy(first, last, ptr, al, ScalarPtrTag());
      std_Uninit_move(where.ptr, self->last, ptr, al, 0, ScalarPtrTag());
    }
    catch (...)
    {
      DAT_1465a34c0(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
      DAT_1465a34c0(self->first);
    self->_Orphan_all();
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    PlatformAlloc al;
    std_Uninit_copy(first, last, self->last, al, ScalarPtrTag());
    Rotate(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace f4m_142589810

// @f4 0x142589bc0
// std::_Move<enum bnet::Platform *,enum bnet::Platform *>   xutility:2485
namespace f4m_142589bd0 {
// src: reasoned name - moves a range of 4-byte elements onto another buffer and returns the position after them.
unsigned int *std_Move(unsigned int *source, unsigned int *end, unsigned int *target)
{
    size_t count = (size_t)(end - source);
    memmove(target, source, count * sizeof(unsigned int));
    return target + count;
}
}   // namespace f4m_142589bd0

// @f4 0x142589c00
// std::_Move<enum bnet::Platform *,enum bnet::Platform *>   xutility:2474
namespace f4m_142589c10 {
// src: reasoned name - moves a range of 4-byte elements onto another buffer and returns the position after them.
unsigned int *std_Move_2(unsigned int *source, unsigned int *end, unsigned int *target)
{
    size_t count = (size_t)(end - source);
    memmove(target, source, count * sizeof(unsigned int));
    return target + count;
}
}   // namespace f4m_142589c10

// @f4 0x142589ca0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_142589cb0 {
// Global engine allocator state: guard word and the allocator instance.
extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

// The vtable of the bound _Func_impl for a BSModsManager callback. src: RTTI in the executable.
extern void* DAT_14303bb38;

// CRT allocator failure path. src: import table.
namespace std {
__declspec(dllimport) void _Xbad_alloc();
}

// Engine memory manager helpers. src: modding community.
extern "C" void MemoryManager_UpdateInitState(void* manager, void* guard);
extern "C" void* MemoryManager_Allocate(void* manager, uint32_t size, uint32_t alignment, uint32_t flags);

// A bound callable whose four used slots are copied into a new function object.
struct BoundCallable {
    void* slot00;   // +0x00
    void* slot08;   // +0x08
    void* slot10;   // +0x10
    void* slot18;   // +0x18
    void* slot20;   // +0x20
    void* slot28;   // +0x28
    void* slot30;   // +0x30
    void* slot38;   // +0x38
};

// A std::function-style closure: vtable then the stored callable.
struct ModsCallback {
    void* vtable;   // +0x00
    void* slot08;   // +0x08
    void* slot10;   // +0x10
    void* slot18;   // +0x18
    void* slot20;   // +0x20
    void* slot28;   // +0x28
    void* slot30;   // +0x30
    void* slot38;   // +0x38
    void* slot40;   // +0x40
};

struct ModsManager {
    void* field00;   // +0x00
    void* field08;   // +0x08
    void* field10;   // +0x10
    ModsCallback* callback;  // +0x18
};

// Installs a BSModsManager result callback built from the supplied bound callable.
// src: RTTI vtable of the stored _Func_impl (BSModsManager, BNetResult, BSTArray).
void std_Func_class_Reset(ModsManager* self, const BoundCallable* bound)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ModsCallback* closure = (ModsCallback*)MemoryManager_Allocate(&DAT_1438cc980, 0x48, 0, 0);
    if (!closure) {
        std::_Xbad_alloc();
        __assume(0);
    }

    closure->vtable = &DAT_14303bb38;
    closure->slot08 = bound->slot00;
    closure->slot10 = bound->slot08;
    closure->slot18 = bound->slot10;
    closure->slot38 = bound->slot30;
    self->callback = closure;
}
}   // namespace f4m_142589cb0

// @f4 0x142589d30
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_142589d40 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* DAT_14303baf8[];
    void MemoryManager_UpdateInitState(void* a, void* b);
    void* MemoryManager_Allocate(void* a, int sz, int b, int c);
}
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Node {
    const void** vptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20[2];
    uint64_t unk30;
    uint64_t unk38;
};

struct Src {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18[2];
    uint64_t unk28;
    uint64_t unk30;
};

struct Host {
    uint64_t unk00[3];
    Node* node;
};

void std_Func_class_Reset_2(Host* self, Src* src) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Node* n = (Node*)MemoryManager_Allocate(DAT_1438cc980, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = DAT_14303baf8;
    n->unk08 = src->unk00;
    n->unk10 = src->unk08;
    n->unk18 = src->unk10;
    n->unk38 = src->unk30;
    self->node = n;
}
}   // namespace f4m_142589d40

// @f4 0x142589dc0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset<   functional:516
namespace f4m_142589dd0 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* DAT_14303ba78[];
    void MemoryManager_UpdateInitState(void* a, void* b);
    void* MemoryManager_Allocate(void* a, int sz, int b, int c);
}
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Node {
    const void** vptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20[2];
    uint64_t unk30;
    uint64_t unk38;
};

struct Src {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18[2];
    uint64_t unk28;
    uint64_t unk30;
};

struct Host {
    uint64_t unk00[3];
    Node* node;
};

void std_Func_class_Reset_3(Host* self, Src* src) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Node* n = (Node*)MemoryManager_Allocate(DAT_1438cc980, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = DAT_14303ba78;
    n->unk08 = src->unk00;
    n->unk10 = src->unk08;
    n->unk18 = src->unk10;
    n->unk38 = src->unk30;
    self->node = n;
}
}   // namespace f4m_142589dd0

// @f4 0x142589e50
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset<std::_Bind<1,void,std::_   functional:516
namespace f4m_142589e60 {
// std_Func_class_Reset_4: builds the heap-allocated implementation object of a
// std::function<void(BNetResult, unsigned __int64, BNetResult*)> out of a
// bind object and stores it in the function object's _Impl slot.

extern int DAT_1438cce00;
extern int DAT_1438cc980;
extern void* DAT_14303ba38;

void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct BoundCall {
    void* function;    // +0x00
    void* object;      // +0x08
    void* reserved10;  // +0x10
    void* reserved18;  // +0x18
    void* argument;    // +0x20
};

struct CallImpl {
    void* vtable;      // +0x00
    void* function;    // +0x08
    void* object;      // +0x10
    void* reserved18;  // +0x18
    void* reserved20;  // +0x20
    void* argument;    // +0x28
    void* allocator;   // +0x30
};

struct FunctionObject {
    void* local00;     // +0x00
    void* local08;     // +0x08
    void* local10;     // +0x10
    void* impl;        // +0x18
};

void std_Func_class_Reset_4(FunctionObject* target, BoundCall* source)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallImpl* impl = (CallImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x38, 0, false);
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_14303ba38;
    impl->function = source->function;
    impl->object = source->object;
    impl->argument = source->argument;
    target->impl = impl;
}
}   // namespace f4m_142589e60

// @f4 0x142589ee0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset<std::_Bind<1,void,std   functional:516
namespace f4m_142589ef0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern const void* const DAT_14303bab8;
void MemoryManager_UpdateInitState(void* heap, uint32_t* initFlag);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

class BSModsManager;

// std::bind(&BSModsManager::callback, manager, _1, _2, _3, result) as laid out in memory.
struct ModsManagerResultBind {
    void* memberFunction;
    BSModsManager* manager;
    void* placeholders[3];
    void* result;
    void* tail;
};

// The heap-allocated holder std::function keeps for that bind expression.
struct ModsManagerResultBindImpl {
    const void* vtable;
    ModsManagerResultBind bind;
};

struct ModsManagerResultFunction {
    char storage[0x18];
    ModsManagerResultBindImpl* impl;
};

// src: RTTI (std::function<void(BSPlatform::BNetResult, unsigned __int64, const char*)> holding a
// std::bind of a BSModsManager member): stores a heap copy of the bind expression in the function object.
void std_Func_class_Reset_5(ModsManagerResultFunction* function, const ModsManagerResultBind* bind)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ModsManagerResultBindImpl* impl =
        static_cast<ModsManagerResultBindImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(ModsManagerResultBindImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_14303bab8;
    impl->bind.memberFunction = bind->memberFunction;
    impl->bind.manager = bind->manager;
    impl->bind.result = bind->result;
    function->impl = impl;
}
}   // namespace f4m_142589ef0

// @f4 0x142589f70
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset<std::_Bind<1,void,std   functional:516
namespace f4m_142589f80 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* DAT_14303b9f8[];
    void MemoryManager_UpdateInitState(void* a, void* b);
    void* MemoryManager_Allocate(void* a, int sz, int b, int c);
}
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Node {
    const void** vptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20[2];
    uint64_t unk30;
    uint64_t unk38;
};

struct Src {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18[2];
    uint64_t unk28;
    uint64_t unk30;
};

struct Host {
    uint64_t unk00[3];
    Node* node;
};

void std_Func_class_Reset_6(Host* self, Src* src) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Node* n = (Node*)MemoryManager_Allocate(DAT_1438cc980, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = DAT_14303b9f8;
    n->unk08 = src->unk00;
    n->unk10 = src->unk08;
    n->unk18 = src->unk10;
    n->unk38 = src->unk30;
    self->node = n;
}
}   // namespace f4m_142589f80

// @f4 0x14258a000
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_14258a010 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* DAT_14303bb38[];
    void MemoryManager_UpdateInitState(void* a, void* b);
    void* MemoryManager_Allocate(void* a, int sz, int b, int c);
}
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Node {
    const void** vptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20[2];
    uint64_t unk30;
    uint64_t unk38;
};

struct Src {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18[2];
    uint64_t unk28;
    uint64_t unk30;
};

struct Host {
    uint64_t unk00[3];
    Node* node;
};

void std_Func_class_Reset_alloc(Host* self, Src* src) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Node* n = (Node*)MemoryManager_Allocate(DAT_1438cc980, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = DAT_14303bb38;
    n->unk08 = src->unk00;
    n->unk10 = src->unk08;
    n->unk18 = src->unk10;
    n->unk38 = src->unk30;
    self->node = n;
}
}   // namespace f4m_14258a010

// @f4 0x14258a090
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_14258a0a0 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* DAT_14303baf8[];
    void MemoryManager_UpdateInitState(void* a, void* b);
    void* MemoryManager_Allocate(void* a, int sz, int b, int c);
}
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Node {
    const void** vptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20[2];
    uint64_t unk30;
    uint64_t unk38;
};

struct Src {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18[2];
    uint64_t unk28;
    uint64_t unk30;
};

struct Host {
    uint64_t unk00[3];
    Node* node;
};

void std_Func_class_Reset_alloc_2(Host* self, Src* src) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Node* n = (Node*)MemoryManager_Allocate(DAT_1438cc980, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = DAT_14303baf8;
    n->unk08 = src->unk00;
    n->unk10 = src->unk08;
    n->unk18 = src->unk10;
    n->unk38 = src->unk30;
    self->node = n;
}
}   // namespace f4m_14258a0a0

// @f4 0x14258a120
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_   functional:516
namespace f4m_14258a130 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* DAT_14303ba78[];
    void MemoryManager_UpdateInitState(void* a, void* b);
    void* MemoryManager_Allocate(void* a, int sz, int b, int c);
}
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Node {
    const void** vptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20[2];
    uint64_t unk30;
    uint64_t unk38;
};

struct Src {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18[2];
    uint64_t unk28;
    uint64_t unk30;
};

struct Host {
    uint64_t unk00[3];
    Node* node;
};

void std_Func_class_Reset_alloc_3(Host* self, Src* src) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Node* n = (Node*)MemoryManager_Allocate(DAT_1438cc980, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = DAT_14303ba78;
    n->unk08 = src->unk00;
    n->unk10 = src->unk08;
    n->unk18 = src->unk10;
    n->unk38 = src->unk30;
    self->node = n;
}
}   // namespace f4m_14258a130

// @f4 0x14258a1b0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<std::_Bind<1,void,   functional:516
namespace f4m_14258a1c0 {
// std_Func_class_Reset_alloc_4: builds the heap-allocated implementation object of a
// std::function<void(BNetResult, unsigned __int64, BNetResult*)> out of a
// bind object and stores it in the function object's _Impl slot.

extern int DAT_1438cce00;
extern int DAT_1438cc980;
extern void* DAT_14303ba38;

void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct BoundCall {
    void* function;    // +0x00
    void* object;      // +0x08
    void* reserved10;  // +0x10
    void* reserved18;  // +0x18
    void* argument;    // +0x20
};

struct CallImpl {
    void* vtable;      // +0x00
    void* function;    // +0x08
    void* object;      // +0x10
    void* reserved18;  // +0x18
    void* reserved20;  // +0x20
    void* argument;    // +0x28
    void* allocator;   // +0x30
};

struct FunctionObject {
    void* local00;     // +0x00
    void* local08;     // +0x08
    void* local10;     // +0x10
    void* impl;        // +0x18
};

void std_Func_class_Reset_alloc_4(FunctionObject* target, BoundCall* source)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallImpl* impl = (CallImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x38, 0, false);
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_14303ba38;
    impl->function = source->function;
    impl->object = source->object;
    impl->argument = source->argument;
    target->impl = impl;
}
}   // namespace f4m_14258a1c0

// @f4 0x14258a240
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<std::_Bind<1,vo   functional:516
namespace f4m_14258a250 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern const void* const DAT_14303bab8;
void MemoryManager_UpdateInitState(void* heap, uint32_t* initFlag);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

class BSModsManager;

// std::bind(&BSModsManager::callback, manager, _1, _2, _3, result) as laid out in memory.
struct ModsManagerResultBind {
    void* memberFunction;
    BSModsManager* manager;
    void* placeholders[3];
    void* result;
    void* tail;
};

// The heap-allocated holder std::function keeps for that bind expression.
struct ModsManagerResultBindImpl {
    const void* vtable;
    ModsManagerResultBind bind;
};

struct ModsManagerResultFunction {
    char storage[0x18];
    ModsManagerResultBindImpl* impl;
};

// src: RTTI (std::function<void(BSPlatform::BNetResult, unsigned __int64, const char*)> holding a
// std::bind of a BSModsManager member): stores a heap copy of the bind expression in the function object.
void std_Func_class_Reset_alloc_5(ModsManagerResultFunction* function, const ModsManagerResultBind* bind)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ModsManagerResultBindImpl* impl =
        static_cast<ModsManagerResultBindImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(ModsManagerResultBindImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_14303bab8;
    impl->bind.memberFunction = bind->memberFunction;
    impl->bind.manager = bind->manager;
    impl->bind.result = bind->result;
    function->impl = impl;
}
}   // namespace f4m_14258a250

// @f4 0x14258a2d0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<std::_Bind<1,vo   functional:516
namespace f4m_14258a2e0 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* DAT_14303b9f8[];
    void MemoryManager_UpdateInitState(void* a, void* b);
    void* MemoryManager_Allocate(void* a, int sz, int b, int c);
}
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Node {
    const void** vptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20[2];
    uint64_t unk30;
    uint64_t unk38;
};

struct Src {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18[2];
    uint64_t unk28;
    uint64_t unk30;
};

struct Host {
    uint64_t unk00[3];
    Node* node;
};

void std_Func_class_Reset_alloc_6(Host* self, Src* src) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Node* n = (Node*)MemoryManager_Allocate(DAT_1438cc980, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = DAT_14303b9f8;
    n->unk08 = src->unk00;
    n->unk10 = src->unk08;
    n->unk18 = src->unk10;
    n->unk38 = src->unk30;
    self->node = n;
}
}   // namespace f4m_14258a2e0

// @f4 0x14258a360
// std::_Rotate<char *>   xutility:3427
namespace f4m_14258a370 {
void std_Rotate_2(void* apA, void* apB, void* apC, int aiD, void* apE);

void std_Rotate_3(void* apA, void* apB, void* apC)
{
	std_Rotate_2(apA, apB, apC, 0, 0);
}
}   // namespace f4m_14258a370

// @f4 0x14258a380
// std::_Rotate<char *,__int64,char>   xutility:3395
namespace f4m_14258a390 {
// std::_Rotate<char*,__int64,char>  // src: modding community (Buffout 4 PDB)
template void std::_Rotate<char*, __int64, char>(char*, char*, char*, __int64*, char*);
}   // namespace f4m_14258a390

// @f4 0x14258a480
// std::_Rotate<enum bnet::Platform *>   xutility:3427
namespace f4m_14258a490 {
void std_Rotate(void* apA, void* apB, void* apC, int aiD, void* apE);

void std_Rotate_4(void* apA, void* apB, void* apC)
{
	std_Rotate(apA, apB, apC, 0, 0);
}
}   // namespace f4m_14258a490

// @f4 0x14258a4a0
// std::_Rotate<enum bnet::Platform *,__int64,enum bnet::Platform>   xutility:3395
namespace f4m_14258a4b0 {
namespace bnet { enum Platform { PLATFORM_NONE = 0 }; }

// src: PC_PDB_2019 0x14258a4b0
template void std::_Rotate<bnet::Platform*, __int64, bnet::Platform>(bnet::Platform*, bnet::Platform*, bnet::Platform*, __int64*, bnet::Platform*);
}   // namespace f4m_14258a4b0

// @f4 0x14258a560
// std::vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >::_Ucopy<enum bnet::Platform *>   vector:1549
namespace f4m_14258a570 {
// The result block the callee fills in; this caller does not read it.
struct Result8a570
{
	void* m_first;   // 00
	void* m_second;  // 08
};

// An empty tag passed by value.
struct Tag8a570
{
};

int std_Uninit_copy(void* a_first, void* a_second, void* a_third, Result8a570* a_result, Tag8a570 a_tag);

// Drops its first argument and calls std_Uninit_copy with the other three, a local result block and a tag.
int std_vector_Ucopy(void* a_context, void* a_first, void* a_second, void* a_third)
{
	Result8a570 result;
	return std_Uninit_copy(a_first, a_second, a_third, &result, Tag8a570());
}
}   // namespace f4m_14258a570

// @f4 0x14258a590
// std::vector<char,bnet::_impl::StdAllocator<char> >::_Ucopy<std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<char> > > > >   vector:1549
namespace f4m_14258a5a0 {
// A byte iterator passed by value (one pointer).
struct ByteIterator
{
	const char* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ByteAllocator
{
	ByteAllocator() {}
	ByteAllocator(const ByteAllocator&) {}
};

char* std_Uninit_copy_2(ByteIterator a_first, ByteIterator a_last, char* a_dest, ByteAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ByteIterator&, char*&)
{
	NonscalarTag tag;
	return tag;
}

inline char* UninitializedCopy(ByteIterator a_first, ByteIterator a_last, char* a_dest, ByteAllocator& a_allocator)
{
	return std_Uninit_copy_2(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A byte vector with a stateless allocator.
struct ByteVector
{
	ByteAllocator GetAllocator() const { return ByteAllocator(); }

	char* std_vector_Ucopy_2(ByteIterator a_first, ByteIterator a_last, char* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
char* ByteVector::std_vector_Ucopy_2(ByteIterator a_first, ByteIterator a_last, char* a_dest)
{
	ByteAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace f4m_14258a5a0

// @f4 0x14258a5d0
// std::vector<char,bnet::_impl::StdAllocator<char> >::_Umove<char *>   vector:1557
namespace f4m_14258a5e0 {
struct NonscalarPtrIteratorTag {};
struct WrappedAllocator {};

void* std_Uninit_move_2(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

// A std::vector instantiation (element type not recoverable from the copy).
class Vector_14258a5e0
{
public:
    void* Ucopy(void* first, void* last, void* dest);
};

// src: reasoned name (std::vector::_Ucopy: uninitialized copy of [first, last) to dest with the vector's allocator)
void* Vector_14258a5e0::Ucopy(void* first, void* last, void* dest)
{
    WrappedAllocator allocator;
    return std_Uninit_move_2(first, last, dest, &allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_14258a5e0

// @f4 0x14258a600
// std::vector<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > > >::_Umove<bnet::_impl::Fixed   vector:1557
namespace f4m_14258a610 {
struct Tag
{
};
void std_Uninit_move_3(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_3(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_14258a610

// @f4 0x14258a640
// std::vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >::_Umove<enum bnet::Platform *>   vector:1557
namespace f4m_14258a650 {
struct NonscalarPtrIteratorTag {};
struct WrappedAllocator {};

void* std_Uninit_move(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

// A std::vector instantiation (element type not recoverable from the copy).
class Vector_14258a650
{
public:
    void* Ucopy(void* first, void* last, void* dest);
};

// src: reasoned name (std::vector::_Ucopy: uninitialized copy of [first, last) to dest with the vector's allocator)
void* Vector_14258a650::Ucopy(void* first, void* last, void* dest)
{
    WrappedAllocator allocator;
    return std_Uninit_move(first, last, dest, &allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_14258a650

// @f4 0x14258a690
// std::_Uninit_copy<enum bnet::Platform *,enum bnet::Platform *,bnet::_impl::StdAllocator<enum bnet::Platform> >   xmemory:371
namespace f4m_14258a6a0 {
namespace bnet {
enum Platform { PLATFORM_NONE = 0 };
namespace _impl {
template<class T> struct StdAllocator {
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef unsigned __int64 size_type;
    typedef __int64 difference_type;
    template<class U> struct rebind { typedef StdAllocator<U> other; };
    StdAllocator() {}
    template<class U> StdAllocator(const StdAllocator<U>&) {}
    T* allocate(unsigned __int64 n) { return (T*)::operator new(n * sizeof(T)); }
    void deallocate(T* p, unsigned __int64) { ::operator delete(p); }
    template<class U, class V> void construct(U* p, const V& v) { ::new((void*)p) U(v); }
    template<class U> void destroy(U* p) { p->~U(); }
};
}
}
// src: PC_PDB_2019 0x14258a6a0
template bnet::Platform* std::_Uninit_copy<bnet::Platform*, bnet::Platform*, bnet::_impl::StdAllocator<bnet::Platform> >(bnet::Platform*, bnet::Platform*, bnet::Platform*, std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::Platform> >&, std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_14258a6a0

// @f4 0x14258a6d0
// std::_Uninit_copy<enum bnet::Platform *,enum bnet::Platform *,bnet::_impl::StdAllocator<enum bnet::Platform> >   xmemory:392
namespace f4m_14258a6e0 {
struct Tag
{
};
void std_Uninit_copy(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninit_copy_3(void* apA, void* apB, void* apC, void* apD)
{
	std_Uninit_copy(apA, apB, apC, apD, Tag());
}
}   // namespace f4m_14258a6e0

// @f4 0x14258a6f0
// std::_Uninit_copy<std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<char> > > >,char *,bnet::_impl::StdAllocator<char> >   xmemory:371
namespace f4m_14258a700 {
struct MoveIt_14258a700
{
    char* cur;
    char& operator*() const { return *cur; }
    MoveIt_14258a700& operator++() { ++cur; return *this; }
    bool operator!=(const MoveIt_14258a700& o) const { return cur != o.cur; }
};
struct Alloc_14258a700 { int unk; };

char* std_Uninit_copy_2(MoveIt_14258a700 first, MoveIt_14258a700 last, char* dest, Alloc_14258a700& al)
{
    char* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            if (dest)
                *dest = *first;
        }
    }
    catch (...)
    {
        for (; start != dest; ++start)
            ;
        throw;
    }
    return dest;
}
}   // namespace f4m_14258a700

// @f4 0x14258a730
// std::_Uninit_def_fill_n<char *,unsigned __int64,bnet::_impl::StdAllocator<char>,char>   xmemory:623
namespace f4m_14258a740 {
namespace bnet { namespace _impl {
template <class T> class StdAllocator { public: typedef T value_type; };
} }

namespace std {
struct _Nonscalar_ptr_iterator_tag {};
template <class A> struct _Wrap_alloc : public A {};

// src: PC_PDB_2019 0x14258a740
template <class _FwdIt, class _Diff, class _Alloc, class _Ty>
void _Uninit_def_fill_n(_FwdIt _First, _Diff _Count, _Wrap_alloc<_Alloc>& _Al, _Ty*, _Nonscalar_ptr_iterator_tag)
{
    _FwdIt _Next = _First;
    try {
        for (; 0 < _Count; --_Count, ++_First)
            ::new ((void*)&*_First) _Ty();
    } catch (...) {
        for (; _Next != _First; ++_Next)
            ;
        throw;
    }
}

template void _Uninit_def_fill_n<char*, unsigned __int64, bnet::_impl::StdAllocator<char>, char>(char*, unsigned __int64, _Wrap_alloc<bnet::_impl::StdAllocator<char> >&, char*, _Nonscalar_ptr_iterator_tag);
}
}   // namespace f4m_14258a740

// @f4 0x14258a760
// std::_Uninit_def_fill_n<char *,unsigned __int64,bnet::_impl::StdAllocator<char>,char>   xmemory:649
namespace f4m_14258a770 {
struct Tag
{
};
void std_Uninit_def_fill_n(void* apA, void* apB, void* apC, int aiD, Tag aTag);

void std_Uninit_def_fill_n_2(void* apA, void* apB, void* apC)
{
	std_Uninit_def_fill_n(apA, apB, apC, 0, Tag());
}
}   // namespace f4m_14258a770

// @f4 0x14258a7d0
// std::_Uninit_move<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > *,bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > *,bnet::_impl::StdAllocator<bnet::_impl::FixedSt   xmemory:426
namespace f4m_14258a7e0 {
// Destroys one element through the allocator.
void std_Wrap_alloc_destroy(void* allocator, void* element);

namespace bnet
{
	namespace _impl
	{
		template <class T> class StdAllocator
		{
		public:
			typedef T value_type;
			typedef T* pointer;
			typedef const T* const_pointer;
			typedef T& reference;
			typedef const T& const_reference;
			typedef size_t size_type;
			typedef ptrdiff_t difference_type;

			template <class U> struct rebind
			{
				typedef StdAllocator<U> other;
			};

			StdAllocator() {}
			template <class U> StdAllocator(const StdAllocator<U>&) {}

			T* allocate(size_t count);
			void deallocate(T* ptr, size_t count);
			template <class U> void destroy(U* ptr) { std_Wrap_alloc_destroy(this, ptr); }
		};

		namespace _detail
		{
			template <class C, int N, int A, int B, class Alloc> class FixedString
			{
			public:
				FixedString(FixedString&& other);
				~FixedString();

				char m_storage[0x60];
			};
		}

		template <int N, int A, int B, class Alloc> class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
		{
		public:
			FixedString(FixedString&& other) : _detail::FixedString<char, N, A, B, Alloc>(static_cast<_detail::FixedString<char, N, A, B, Alloc>&&>(other)) {}
		};
	}
}

typedef bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > BnetString64;

// src: Visual C++ 2012 <xmemory> (std::_Uninit_move), instantiated in BSModsManager.cpp
template BnetString64* std::_Uninit_move<BnetString64*, BnetString64*, bnet::_impl::StdAllocator<BnetString64>, BnetString64>(
	BnetString64* _First, BnetString64* _Last, BnetString64* _Dest, std::_Wrap_alloc<bnet::_impl::StdAllocator<BnetString64> >& _Al,
	BnetString64*, std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_14258a7e0

// @f4 0x14258a830
// std::_Uninit_move<enum bnet::Platform *,enum bnet::Platform *,bnet::_impl::StdAllocator<enum bnet::Platform>,enum bnet::Platform>   xmemory:426
namespace f4m_14258a840 {
// src: PC_PDB_2019 0x14258a840

namespace bnet
{
    enum Platform
    {
        Platform_None = 0
    };

    namespace _impl
    {
        template <class T>
        class StdAllocator
        {
        public:
            typedef T value_type;

            // Placement-constructs one element at the destination.
            template <class U>
            void construct(U* dest, const U& value)
            {
                if (dest)
                    ::new ((void*)dest) U(value);
            }

            // Trivial elements need no destruction.
            template <class U>
            void destroy(U* dest)
            {
                (void)dest;
            }
        };
    }

    template <class Alloc>
    class WrapAlloc : public Alloc
    {
    public:
        template <class U>
        void construct(U* dest, const U& value)
        {
            Alloc::construct(dest, value);
        }

        template <class U>
        void destroy(U* dest)
        {
            Alloc::destroy(dest);
        }
    };
}

namespace std
{
    struct _Nonscalar_ptr_iterator_tag
    {
    };
}

bnet::Platform* std_Uninit_move(bnet::Platform* first, bnet::Platform* last, bnet::Platform* dest,
                              bnet::WrapAlloc<bnet::_impl::StdAllocator<bnet::Platform> >& al,
                              bnet::Platform*, std::_Nonscalar_ptr_iterator_tag)
{
    bnet::Platform* next = dest;

    try
    {
        for (; first != last; ++dest, ++first)
            al.construct(dest, *first);
    }
    catch (...)
    {
        for (; next != dest; ++next)
            al.destroy(next);
        throw;
    }

    return dest;
}
}   // namespace f4m_14258a840

// @f4 0x14258a870
// std::_Uninit_move<enum bnet::Platform *,enum bnet::Platform *,bnet::_impl::StdAllocator<enum bnet::Platform>,enum bnet::Platform>   xmemory:448
namespace f4m_14258a880 {
struct NonscalarPtrIteratorTag {};

void* std_Uninit_move(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_14258a880(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_14258a880

// @f4 0x14258a890
// std::_Uninitialized_copy<enum bnet::Platform *,enum bnet::Platform *,std::_Wrap_alloc<bnet::_impl::StdAllocator<enum bnet::Platform> > >   xmemory:414
namespace f4m_14258a8a0 {
struct Tag
{
};
void std_Uninit_copy(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy(void* apA, void* apB, void* apC, void* apD)
{
	std_Uninit_copy(apA, apB, apC, apD, Tag());
}
}   // namespace f4m_14258a8a0

// @f4 0x14258a8b0
// std::_Uninitialized_copy<std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<char> > > >,char *,std::_Wrap_alloc<bnet::_impl::StdAllocator<char> > >   xmemory:414
namespace f4m_14258a8c0 {
struct Tag
{
};
void std_Uninit_copy_2(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_2(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_2(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_14258a8c0

// @f4 0x14258a8d0
// std::_Uninitialized_default_fill_n<char *,unsigned __int64,std::_Wrap_alloc<bnet::_impl::StdAllocator<char> > >   xmemory:668
namespace f4m_14258a8e0 {
struct Tag
{
};
void std_Uninit_def_fill_n(void* apA, void* apB, void* apC, int aiD, Tag aTag);

void std_Uninitialized_default_fill_n(void* apA, void* apB, void* apC)
{
	std_Uninit_def_fill_n(apA, apB, apC, 0, Tag());
}
}   // namespace f4m_14258a8e0

// @f4 0x14258a8f0
// std::_Uninitialized_move<char *,char *,std::_Wrap_alloc<bnet::_impl::StdAllocator<char> > >   xmemory:471
namespace f4m_14258a900 {
struct NonscalarPtrIteratorTag {};

void* std_Uninit_move_2(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_14258a900(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move_2(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_14258a900

// @f4 0x14258a910
// std::_Uninitialized_move<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > *,bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > *,std::_Wrap_alloc<bnet::_impl::StdAlloca   xmemory:471
namespace f4m_14258a920 {
// std_Uninitialized_move: passes its four arguments on to std_Uninit_move_3 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_14258a920 {
};

void std_Uninit_move_3(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_14258a920 a_tag);

void std_Uninitialized_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_14258a920 tag;
    std_Uninit_move_3(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_14258a920

// @f4 0x14258a930
// std::_Uninitialized_move<enum bnet::Platform *,enum bnet::Platform *,std::_Wrap_alloc<bnet::_impl::StdAllocator<enum bnet::Platform> > >   xmemory:471
namespace f4m_14258a940 {
struct NonscalarPtrIteratorTag {};

void* std_Uninit_move(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_14258a940(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_14258a940

// @f4 0x14258aa00
// bnet::_impl::FixedVector<enum bnet::Platform,10,1,bnet::_impl::StdAllocator<enum bnet::Platform> >::assign<enum bnet::Platform *>   fixedvector.h:187
namespace f4m_14258aa10 {
// MSVC 2012 std::_Container_base0 as the bnet code links it (dllimport _Orphan_all, as in work/0x14258ab40).
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {

enum Platform {};

// Stand-ins for the iterator tags (the real <xutility> cannot be included next to the dllimport
// _Container_base0).
struct InputTag_14258aa10 {};
struct ForwardTag_14258aa10 : InputTag_14258aa10 {};
struct BidiTag_14258aa10 : ForwardTag_14258aa10 {};
struct RandomTag_14258aa10 : BidiTag_14258aa10 {};

template <class It> struct IterTraits_14258aa10 { typedef RandomTag_14258aa10 iterator_category; };

template <class It>
inline typename IterTraits_14258aa10<It>::iterator_category IterCat_14258aa10(const It&)
{
    typename IterTraits_14258aa10<It>::iterator_category _Cat;
    return _Cat;
}

// Stand-in for std::vector<bnet::Platform, bnet::_impl::StdAllocator<bnet::Platform> > (24 bytes) with
// its VS2012 inline members; erase/_Insert named by address because the real std::vector cannot be used.
class PlatformVector_14258aa10 : public std::_Container_base0
{
public:
    class const_iterator
    {
    public:
        const_iterator(Platform* p) : _Ptr(p) {}
        Platform* _Ptr;
    };
    class iterator : public const_iterator
    {
    public:
        iterator(Platform* p) : const_iterator(p) {}
    };

    iterator std_vector_erase(const_iterator _First, const_iterator _Last);     // erase
    void std_vector_Insert(const_iterator _Where, Platform* _First, Platform* _Last, ForwardTag_14258aa10);  // _Insert

    iterator begin() { return iterator(_Myfirst); }
    iterator end() { return iterator(_Mylast); }
    bool empty() const { return _Myfirst == _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void clear()
    {
        this->_Orphan_all();
        this->_Mylast = this->_Myfirst;
    }

    iterator insert(const_iterator _Where, Platform* _First, Platform* _Last)
    {
        size_t _Off = _Where._Ptr - this->_Myfirst;
        std_vector_Insert(_Where, _First, _Last, IterCat_14258aa10(_First));
        return iterator(begin()._Ptr + _Off);
    }

    void assign(Platform* _First, Platform* _Last)
    {
        std_vector_erase(begin(), end());
        insert(begin(), _First, _Last);
    }

    Platform* _Myfirst;     // 0x00
    Platform* _Mylast;      // 0x08
    Platform* _Myend;       // 0x10
};

namespace _impl {

template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer allocate(size_type n);
    void deallocate(pointer p, size_type n);
    void construct(pointer p, const T& v) { ::new ((void*)p) T(v); }
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U> bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U> bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

template <class T, int N, int A, class Alloc>
class FixedVector : public PlatformVector_14258aa10
{
public:
    typedef PlatformVector_14258aa10 Base;

    void clear()
    {
        if (!Base::empty())
            Base::clear();
        m_size = 0;
    }

    size_t capacity() const { return !Base::empty() ? Base::capacity() : N; }

    template <class It>
    void assign(It first, It last)
    {
        clear();
        size_t n = last - first;
        if (n > capacity())
        {
            Base::assign(first, last);
        }
        else
        {
            for (size_t i = 0; i < n; ++i, ++first)
                ::new ((void*)&reinterpret_cast<T*>(m_buffer)[i]) T(*first);
        }
        m_size = n;
    }

    size_t m_size;                      // 0x18
    unsigned char m_buffer[N * sizeof(T)];  // 0x20
};

}

// src: PC_PDB_2019 0x14258aa10
template void _impl::FixedVector<Platform, 10, 1, _impl::StdAllocator<Platform> >::assign<Platform*>(Platform* first, Platform* last);

}
}   // namespace f4m_14258aa10

// @f4 0x14258aad0
// std::vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >::assign<enum bnet::Platform *>   vector:1231
namespace f4m_14258aae0 {
uint64_t std_vector_erase(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t std_vector_Insert(uint64_t, uint64_t, uint64_t, uint64_t, uint8_t);

uint64_t std_vector_assign(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint8_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    std_vector_erase(arg1, reinterpret_cast<uintptr_t>(&outputValue1), value2, value1);
    const uint8_t value4 = outputValue1;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult2 = std_vector_Insert(arg1, value5, arg2, arg3, static_cast<uint8_t>(static_cast<uint32_t>(value4)));
    return callResult2;
}
}   // namespace f4m_14258aae0

// @f4 0x14258ab30
// std::vector<char,bnet::_impl::StdAllocator<char> >::assign<std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<char> > > > >   vector:1231
namespace f4m_14258ab40 {
// MSVC 2012 std::_Container_base0 as the bnet code links it (dllimport _Orphan_all, as in work/0x1425dc310).
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

// Stand-ins for the iterator tags / std::move_iterator<vector<char>::iterator> (8 bytes, PDB layout
// {current}); the real <xutility> cannot be included next to the dllimport _Container_base0.
struct InputTag_14258ab40 {};
struct ForwardTag_14258ab40 : InputTag_14258ab40 {};
struct BidiTag_14258ab40 : ForwardTag_14258ab40 {};
struct RandomTag_14258ab40 : BidiTag_14258ab40 {};

struct MoveIter_14258ab40
{
    char* current;
};

template <class It> struct IterTraits_14258ab40 { typedef RandomTag_14258ab40 iterator_category; };

template <class It>
inline typename IterTraits_14258ab40<It>::iterator_category IterCat_14258ab40(const It&)
{
    typename IterTraits_14258ab40<It>::iterator_category _Cat;
    return _Cat;
}

// Stand-in for std::vector<char, bnet::_impl::StdAllocator<char> > (PDB: 24 bytes over _Vector_alloc);
// assign/_Insert named by address because the real std::vector cannot be used here.
class CharVector_14258ab40 : public std::_Container_base0
{
public:
    void std_vector_assign_2(MoveIter_14258ab40 _First, MoveIter_14258ab40 _Last);    // assign<move_iterator>
    void std_vector_Insert_2(char* _Where, MoveIter_14258ab40 _First, MoveIter_14258ab40 _Last, ForwardTag_14258ab40);  // _Insert

    void clear()
    {
        this->_Orphan_all();
        this->_Mylast = this->_Myfirst;
    }
    char* begin() { return _Myfirst; }
    char* insert(char* _Where, MoveIter_14258ab40 _First, MoveIter_14258ab40 _Last)
    {
        size_t _Off = _Where - this->_Myfirst;
        std_vector_Insert_2(_Where, _First, _Last, IterCat_14258ab40(_First));
        return begin() + _Off;
    }

    char* _Myfirst;     // 0x00
    char* _Mylast;      // 0x08
    char* _Myend;       // 0x10
};

void CharVector_14258ab40::std_vector_assign_2(MoveIter_14258ab40 _First, MoveIter_14258ab40 _Last)
{
    clear();
    insert(begin(), _First, _Last);
}
}   // namespace f4m_14258ab40

// @f4 0x14258aca0
// std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > > >::construct<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >,bnet::_imp   xmemory0:903
namespace f4m_14258acb0 {
// src: PC_PDB_2019 0x14258acb0
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void detail_FixedString_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { detail_FixedString_ctor(this, &other); }
};

void std_Wrap_alloc_construct(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_14258acb0

// @f4 0x14258acd0
// std::allocator_traits<bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > > >::construct<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >,bnet:   xmemory0:480
namespace f4m_14258ace0 {
// src: PC_PDB_2019 0x14258ace0
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void detail_FixedString_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { detail_FixedString_ctor(this, &other); }
};

void std_allocator_traits_construct(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_14258ace0

// @f4 0x14258ad80
// std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> > > >::destroy<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> > >   xmemory0:907
namespace f4m_14258ad90 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector14258ad90 : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*DAT_1465a34c0)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void std_Wrap_alloc_destroy_2(void* owner, PointerVector14258ad90* vector) {
    if (vector) {
        if (vector->first) {
            vector->_Orphan_all();
            DAT_1465a34c0(vector->first);
            vector->first = 0;
            vector->last = 0;
            vector->end = 0;
        }
    }
}
}   // namespace f4m_14258ad90

// @f4 0x14258adc0
// std::allocator_traits<bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> > > >::destroy<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> > >   xmemory0:484
namespace f4m_14258add0 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector14258add0 : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*DAT_1465a34c0)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void std_allocator_traits_destroy(void* owner, PointerVector14258add0* vector) {
    if (vector) {
        if (vector->first) {
            vector->_Orphan_all();
            DAT_1465a34c0(vector->first);
            vector->first = 0;
            vector->last = 0;
            vector->end = 0;
        }
    }
}
}   // namespace f4m_14258add0

// @f4 0x14258ae00
// std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> > > >::destroy<bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> > >   xmemory0:907
namespace f4m_14258ae10 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector14258ae10 : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*DAT_1465a34c0)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void std_Wrap_alloc_destroy_3(void* owner, PointerVector14258ae10* vector) {
    if (vector) {
        if (vector->first) {
            vector->_Orphan_all();
            DAT_1465a34c0(vector->first);
            vector->first = 0;
            vector->last = 0;
            vector->end = 0;
        }
    }
}
}   // namespace f4m_14258ae10

// @f4 0x14258ae40
// std::allocator_traits<bnet::_impl::StdAllocator<bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> > > >::destroy<bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> > >   xmemory0:484
namespace f4m_14258ae50 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector14258ae50 : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*DAT_1465a34c0)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void std_allocator_traits_destroy_2(void* owner, PointerVector14258ae50* vector) {
    if (vector) {
        if (vector->first) {
            vector->_Orphan_all();
            DAT_1465a34c0(vector->first);
            vector->first = 0;
            vector->last = 0;
            vector->end = 0;
        }
    }
}
}   // namespace f4m_14258ae50

// @f4 0x14258ae80
// std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > > >::destroy<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > >   xmemory0:907
namespace f4m_14258ae90 {
// Minimal declaration of the Standard Library container base: the orphan hook
// is imported from the CRT and invalidates iterators before storage is freed.
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

// The imported deallocation entry used by the container's allocator.
extern "C" __declspec(dllimport) void DAT_1465a34c0(void* block);

// A three-pointer Standard Library container: first, last and capacity.
struct ContainerStorage : std::_Container_base0 {
    void* first;
    void* last;
    void* capacity;
};

void std_Wrap_alloc_destroy(void* owner, ContainerStorage* storage)
{
    (void)owner;
    if (storage != nullptr && storage->first != nullptr) {
        storage->_Orphan_all();
        DAT_1465a34c0(storage->first);
        storage->first = nullptr;
        storage->last = nullptr;
        storage->capacity = nullptr;
    }
}
}   // namespace f4m_14258ae90

// @f4 0x14258aec0
// std::allocator_traits<bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > > >::destroy<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > >   xmemory0:484
namespace f4m_14258aed0 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector14258aed0 : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*DAT_1465a34c0)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void std_allocator_traits_destroy_3(void* owner, PointerVector14258aed0* vector) {
    if (vector) {
        if (vector->first) {
            vector->_Orphan_all();
            DAT_1465a34c0(vector->first);
            vector->first = 0;
            vector->last = 0;
            vector->end = 0;
        }
    }
}
}   // namespace f4m_14258aed0

// @f4 0x14258af00
// std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> > > >::destroy<bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> > >   xmemory0:907
namespace f4m_14258af10 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector14258af10 : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*DAT_1465a34c0)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void std_Wrap_alloc_destroy_4(void* owner, PointerVector14258af10* vector) {
    if (vector) {
        if (vector->first) {
            vector->_Orphan_all();
            DAT_1465a34c0(vector->first);
            vector->first = 0;
            vector->last = 0;
            vector->end = 0;
        }
    }
}
}   // namespace f4m_14258af10

// @f4 0x14258af40
// std::allocator_traits<bnet::_impl::StdAllocator<bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> > > >::destroy<bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> > >   xmemory0:484
namespace f4m_14258af50 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector14258af50 : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*DAT_1465a34c0)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void std_allocator_traits_destroy_4(void* owner, PointerVector14258af50* vector) {
    if (vector) {
        if (vector->first) {
            vector->_Orphan_all();
            DAT_1465a34c0(vector->first);
            vector->first = 0;
            vector->last = 0;
            vector->end = 0;
        }
    }
}
}   // namespace f4m_14258af50

// @f4 0x14258ba50
// std::vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >::insert<enum bnet::Platform *>   vector:1256
namespace f4m_14258ba60 {
struct forward_iterator_tag {
};

struct IntVector;
void std_vector_Insert(IntVector* vector, int32_t* where, const int32_t* first, const int32_t* last, forward_iterator_tag tag);

struct IntIterator {
    __forceinline IntIterator(int32_t* ptr) : ptr(ptr) {}

    int32_t* ptr;
};

struct IntVector {
    IntIterator std_vector_insert(IntIterator where, const int32_t* first, const int32_t* last);

    int32_t* begin;
    int32_t* end;
    int32_t* capacity;
};

// src: VS2012 <vector> (insert(where, first, last))
IntIterator IntVector::std_vector_insert(IntIterator where, const int32_t* first, const int32_t* last) {
    ptrdiff_t offset = where.ptr - begin;
    forward_iterator_tag tag;
    std_vector_Insert(this, where.ptr, first, last, tag);
    return IntIterator(begin + offset);
}
}   // namespace f4m_14258ba60

// @f4 0x14258bf40
// std::rotate<char *>   xutility:3433
namespace f4m_14258bf50 {
void std_Rotate_2(char* first, char* middle, char* last, ptrdiff_t* unused1, char* unused2);

// Rotates the byte range so that `middle` becomes its first element, and returns where the old first element ends up.
char* std_rotate(char* first, char* middle, char* last)
{
    if (first != middle && middle != last) {
        std_Rotate_2(first, middle, last, 0, 0);
    }
    return first + (last - middle);
}
}   // namespace f4m_14258bf50

// @f4 0x14258bf90
// std::rotate<enum bnet::Platform *>   xutility:3433
namespace f4m_14258bfa0 {
extern "C" void std_Rotate(void* dst, void* src, void* end, uint32_t flags, uint64_t extra);

extern "C" void* std_rotate_2(void* dst, void* src, void* end)
{
    if (dst != src && src != end) {
        std_Rotate(dst, src, end, 0, 0);
    }
    uint64_t count = (static_cast<uint8_t*>(end) - static_cast<uint8_t*>(src)) >> 2;
    return static_cast<uint8_t*>(dst) + count * 4;
}
}   // namespace f4m_14258bfa0

// @f4 0x14258c040
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> >::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> >   bsasyncrequest.h:167
namespace f4m_14258c050 {
// src: PC_PDB_2019 0x14258c050

extern "C" __declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};


struct Member08_14258c050;
void bnet_AsyncOperationProxy_ctor(Member08_14258c050* self);
struct Member08_14258c050 {
    uint8_t unk00[0x20];
    Member08_14258c050() { bnet_AsyncOperationProxy_ctor(this); }
    ~Member08_14258c050();
};

namespace BSPlatform {
enum BNetResult { kOk = 0 };

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    Member08_14258c050 m08;
    int64_t timestamp;
    BSFixedString name;
    uint32_t state;
    uint32_t unk3c;

    __forceinline BSAsyncRequestBase() : m08(), timestamp(0), name(), state(0) {
        timestamp = _Xtime_get_ticks() / 10000;
    }
};
}

namespace std {
struct _Nil {};
template <class Ret, class A1 = _Nil, class A2 = _Nil, class A3 = _Nil, class A4 = _Nil, class A5 = _Nil, class A6 = _Nil, class A7 = _Nil, class A8 = _Nil, class A9 = _Nil, class A10 = _Nil, class A11 = _Nil, class A12 = _Nil>
class _Func_class {
public:
    uint8_t storage[0x28];
    ~_Func_class();
protected:
    void _Resetm(_Func_class&& other);
};
template <class Sig> class function;
template <class Ret, class A1, class A2>
class function<Ret(A1, A2)> : public _Func_class<Ret, A1, A2> {
public:
    __forceinline function(function&& other) { this->_Resetm(static_cast<function&&>(other)); }
};
template <class Ret, class A1, class A2, class A3>
class function<Ret(A1, A2, A3)> : public _Func_class<Ret, A1, A2, A3> {
public:
    __forceinline function(function&& other) { this->_Resetm(static_cast<function&&>(other)); }
};
}

namespace BSPlatform {
template <class Fn>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    Fn callback;
    BSAsyncRequest(int, Fn&& cb);
};
}

template <>
BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, uint64_t)> >::BSAsyncRequest(
    int, std::function<void(BSPlatform::BNetResult, uint64_t)>&& cb)
    : BSAsyncRequestBase()
    , callback(static_cast<std::function<void(BSPlatform::BNetResult, uint64_t)>&&>(cb))
{
}
}   // namespace f4m_14258c050

// @f4 0x14258c0e0
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &)> >::BSAsyncReq   bsasyncrequest.h:167
namespace f4m_14258c0f0 {
// src: PC_PDB_2019 0x14258c0f0

extern "C" __declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

template <class T, class Alloc = BSTArrayHeapAllocator> class BSTArray {};
class DynamicMemoryManagementPol {};
template <class CharT, int N, class Pol> class BSStringT {};

struct Member08_14258c0f0;
void bnet_AsyncOperationProxy_ctor(Member08_14258c0f0* self);
struct Member08_14258c0f0 {
    uint8_t unk00[0x20];
    Member08_14258c0f0() { bnet_AsyncOperationProxy_ctor(this); }
    ~Member08_14258c0f0();
};

namespace BSPlatform {
enum BNetResult { kOk = 0 };

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    Member08_14258c0f0 m08;
    int64_t timestamp;
    BSFixedString name;
    uint32_t state;
    uint32_t unk3c;

    __forceinline BSAsyncRequestBase() : m08(), timestamp(0), name(), state(0) {
        timestamp = _Xtime_get_ticks() / 10000;
    }
};
}

namespace std {
struct _Nil {};
template <class Ret, class A1 = _Nil, class A2 = _Nil, class A3 = _Nil, class A4 = _Nil, class A5 = _Nil, class A6 = _Nil, class A7 = _Nil, class A8 = _Nil, class A9 = _Nil, class A10 = _Nil, class A11 = _Nil, class A12 = _Nil>
class _Func_class {
public:
    uint8_t storage[0x28];
    ~_Func_class();
protected:
    void _Resetm(_Func_class&& other);
};
template <class Sig> class function;
template <class Ret, class A1, class A2, class A3>
class function<Ret(A1, A2, A3)> : public _Func_class<Ret, A1, A2, A3> {
public:
    __forceinline function(function&& other) { this->_Resetm(static_cast<function&&>(other)); }
};
}

namespace BSPlatform {
template <class Fn>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    Fn callback;
    BSAsyncRequest(int, Fn&& cb);
};
}

template <>
BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>&)> >::BSAsyncRequest(
    int, std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>&)>&& cb)
    : BSAsyncRequestBase()
    , callback(static_cast<std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>&)>&&>(cb))
{
}
}   // namespace f4m_14258c0f0

// @f4 0x14258c180
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &)> >::BSAsyncRequest<std::function<v   bsasyncrequest.h:167
namespace f4m_14258c190 {
// src: PC_PDB_2019 0x14258c190

extern "C" __declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

template <class T, class Alloc = BSTArrayHeapAllocator> class BSTArray {};
class DynamicMemoryManagementPol {};
template <class CharT, int N, class Pol> class BSStringT {};

struct Member08_14258c190;
void bnet_AsyncOperationProxy_ctor(Member08_14258c190* self);
struct Member08_14258c190 {
    uint8_t unk00[0x20];
    Member08_14258c190() { bnet_AsyncOperationProxy_ctor(this); }
    ~Member08_14258c190();
};

namespace BSPlatform {
enum BNetResult { kOk = 0 };
class BSUserContent;
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    Member08_14258c190 m08;
    int64_t timestamp;
    BSFixedString name;
    uint32_t state;
    uint32_t unk3c;

    __forceinline BSAsyncRequestBase() : m08(), timestamp(0), name(), state(0) {
        timestamp = _Xtime_get_ticks() / 10000;
    }
};
}

namespace std {
struct _Nil {};
template <class Ret, class A1 = _Nil, class A2 = _Nil, class A3 = _Nil, class A4 = _Nil, class A5 = _Nil, class A6 = _Nil, class A7 = _Nil, class A8 = _Nil, class A9 = _Nil, class A10 = _Nil, class A11 = _Nil, class A12 = _Nil>
class _Func_class {
public:
    uint8_t storage[0x28];
    ~_Func_class();
protected:
    void _Resetm(_Func_class&& other);
};
template <class Sig> class function;
template <class Ret, class A1, class A2, class A3>
class function<Ret(A1, A2, A3)> : public _Func_class<Ret, A1, A2, A3> {
public:
    __forceinline function(function&& other) { this->_Resetm(static_cast<function&&>(other)); }
};
}

namespace BSPlatform {
template <class Fn>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    Fn callback;
    BSAsyncRequest(int, Fn&& cb);
};
}

template <>
BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>&)> >::BSAsyncRequest(
    int, std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>&)>&& cb)
    : BSAsyncRequestBase()
    , callback(static_cast<std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>&)>&&>(cb))
{
}
}   // namespace f4m_14258c190

// @f4 0x14258c220
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &)> >::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNe   bsasyncrequest.h:167
namespace f4m_14258c230 {
// src: PC_PDB_2019 0x14258c230

extern "C" __declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};


struct Member08_14258c230;
void bnet_AsyncOperationProxy_ctor(Member08_14258c230* self);
struct Member08_14258c230 {
    uint8_t unk00[0x20];
    Member08_14258c230() { bnet_AsyncOperationProxy_ctor(this); }
    ~Member08_14258c230();
};

namespace BSPlatform {
enum BNetResult { kOk = 0 };
class BSUserContent;
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    Member08_14258c230 m08;
    int64_t timestamp;
    BSFixedString name;
    uint32_t state;
    uint32_t unk3c;

    __forceinline BSAsyncRequestBase() : m08(), timestamp(0), name(), state(0) {
        timestamp = _Xtime_get_ticks() / 10000;
    }
};
}

namespace std {
struct _Nil {};
template <class Ret, class A1 = _Nil, class A2 = _Nil, class A3 = _Nil, class A4 = _Nil, class A5 = _Nil, class A6 = _Nil, class A7 = _Nil, class A8 = _Nil, class A9 = _Nil, class A10 = _Nil, class A11 = _Nil, class A12 = _Nil>
class _Func_class {
public:
    uint8_t storage[0x28];
    ~_Func_class();
protected:
    void _Resetm(_Func_class&& other);
};
template <class Sig> class function;
template <class Ret, class A1, class A2>
class function<Ret(A1, A2)> : public _Func_class<Ret, A1, A2> {
public:
    __forceinline function(function&& other) { this->_Resetm(static_cast<function&&>(other)); }
};
template <class Ret, class A1, class A2, class A3>
class function<Ret(A1, A2, A3)> : public _Func_class<Ret, A1, A2, A3> {
public:
    __forceinline function(function&& other) { this->_Resetm(static_cast<function&&>(other)); }
};
}

namespace BSPlatform {
template <class Fn>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    Fn callback;
    BSAsyncRequest(int, Fn&& cb);
};
}

template <>
BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, uint64_t, const BSPlatform::BSUserContent&)> >::BSAsyncRequest(
    int, std::function<void(BSPlatform::BNetResult, uint64_t, const BSPlatform::BSUserContent&)>&& cb)
    : BSAsyncRequestBase()
    , callback(static_cast<std::function<void(BSPlatform::BNetResult, uint64_t, const BSPlatform::BSUserContent&)>&&>(cb))
{
}
}   // namespace f4m_14258c230

// @f4 0x14258c2c0
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)> >::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __in   bsasyncrequest.h:167
namespace f4m_14258c2d0 {
// src: PC_PDB_2019 0x14258c2d0

extern "C" __declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};


struct Member08_14258c2d0;
void bnet_AsyncOperationProxy_ctor(Member08_14258c2d0* self);
struct Member08_14258c2d0 {
    uint8_t unk00[0x20];
    Member08_14258c2d0() { bnet_AsyncOperationProxy_ctor(this); }
    ~Member08_14258c2d0();
};

namespace BSPlatform {
enum BNetResult { kOk = 0 };

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    Member08_14258c2d0 m08;
    int64_t timestamp;
    BSFixedString name;
    uint32_t state;
    uint32_t unk3c;

    __forceinline BSAsyncRequestBase() : m08(), timestamp(0), name(), state(0) {
        timestamp = _Xtime_get_ticks() / 10000;
    }
};
}

namespace std {
struct _Nil {};
template <class Ret, class A1 = _Nil, class A2 = _Nil, class A3 = _Nil, class A4 = _Nil, class A5 = _Nil, class A6 = _Nil, class A7 = _Nil, class A8 = _Nil, class A9 = _Nil, class A10 = _Nil, class A11 = _Nil, class A12 = _Nil>
class _Func_class {
public:
    uint8_t storage[0x28];
    ~_Func_class();
protected:
    void _Resetm(_Func_class&& other);
};
template <class Sig> class function;
template <class Ret, class A1, class A2>
class function<Ret(A1, A2)> : public _Func_class<Ret, A1, A2> {
public:
    __forceinline function(function&& other) { this->_Resetm(static_cast<function&&>(other)); }
};
template <class Ret, class A1, class A2, class A3>
class function<Ret(A1, A2, A3)> : public _Func_class<Ret, A1, A2, A3> {
public:
    __forceinline function(function&& other) { this->_Resetm(static_cast<function&&>(other)); }
};
}

namespace BSPlatform {
template <class Fn>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    Fn callback;
    BSAsyncRequest(int, Fn&& cb);
};
}

template <>
BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, uint64_t, const char*)> >::BSAsyncRequest(
    int, std::function<void(BSPlatform::BNetResult, uint64_t, const char*)>&& cb)
    : BSAsyncRequestBase()
    , callback(static_cast<std::function<void(BSPlatform::BNetResult, uint64_t, const char*)>&&>(cb))
{
}
}   // namespace f4m_14258c2d0

// @f4 0x14258c3b0
// bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>::Callback<bnet_std::void_t,bnet::HttpResponseInfo>   callback.h:71
namespace f4m_14258c3c0 {
extern const char DAT_143038800[];
extern const char DAT_1430387b0[];
bool bnet_impl_OnAssertFail(const char* expression, const char* file, const char* function, unsigned int line);

namespace bnet_std {
struct void_t {};
}

namespace bnet {
class BaseCallback {
public:
    virtual ~BaseCallback();
};

enum BNetError : uint64_t { kNoError = 0 };

class ResponseText {
public:
    ResponseText() : allocation(nullptr) { inlineText[0] = '\0'; }

private:
    char* allocation;
    char inlineText[513];
};

class HttpResponseInfo {
public:
    HttpResponseInfo() : responseCode(-1) {}

private:
    int64_t responseCode;
    uint64_t bytesTransferred;
    ResponseText headers;
    ResponseText body;
};

template <class Data, class Status>
class Callback : public BaseCallback {
public:
    Callback(const Callback& other);
    virtual ~Callback();

private:
    uint64_t m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

// src: PC_PDB_2019 0x14258c3c0
template <>
Callback<bnet_std::void_t, HttpResponseInfo>::Callback(const Callback& other)
    : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet), m_error(kNoError) {
    const bool hasNoData = !m_dataSet;
    if (!hasNoData && bnet_impl_OnAssertFail("!m_dataSet", DAT_143038800, DAT_1430387b0, 0x48)) {
        __debugbreak();
    }
}
}
}   // namespace f4m_14258c3c0

// @f4 0x14258c4e0
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::St   callback.h:71
namespace f4m_14258c4f0 {
// src: PC_PDB_2019 0x14258c4f0
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Store m_dataSet through *& so the assert reloads from this and the zero
// block can xor eax.
bool bnet_impl_OnAssertFail(const char *expr, const char *a, const char *b, int line);

struct CallbackBase {
	CallbackBase() {}
	virtual ~CallbackBase();
};

struct OwnedData {
	OwnedData() : ptr(0), deleter(0) {}
	~OwnedData();

	void *ptr;
	void *deleter;
};

struct CallbackStub : CallbackBase {
	void *field_08;
	unsigned char m_dataSet;
	char pad_11[7];
	OwnedData owned;
	void *field_28;
	unsigned long long http_30;
	char pad_38[8];
	unsigned long long http_40;
	unsigned char http_48;
	char pad_49[0x207];
	unsigned long long http_250;
	unsigned char http_258;

	CallbackStub(const CallbackStub &other);
};

CallbackStub::CallbackStub(const CallbackStub &other)
	: field_08(other.field_08), m_dataSet(other.m_dataSet)
{
	field_28 = 0;
	http_30 = 0xffffffffffffffffull;
	http_40 = 0;
	http_48 = 0;
	http_250 = 0;
	http_258 = 0;
	const bool data_ok = !m_dataSet;
	if (!data_ok) {
		if (bnet_impl_OnAssertFail(
			    "!m_dataSet",
			    "In Callback copy constructor: Copy construction only valid before the data is set.",
			    "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/Callback.h",
			    0x48))
			__debugbreak();
	}
}
}   // namespace f4m_14258c4f0

// @f4 0x14258c630
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>::Callback<bnet::UniquePtr<bnet::_impl::FixedVector   callback.h:71
namespace f4m_14258c640 {
// src: PC_PDB_2019 0x14258c640
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Class name is unique per address (Q6).
extern void *DAT_14303b6e0;
bool bnet_impl_OnAssertFail(const char *expr, const char *a, const char *b, int line);

struct __declspec(novtable) CallbackBase_14258c640 {
	__forceinline CallbackBase_14258c640() {}
	virtual ~CallbackBase_14258c640();
};

struct OwnedPtr_14258c640 {
	void *ptr;
	void *deleter;
	OwnedPtr_14258c640() : ptr(0), deleter(0) {}
	~OwnedPtr_14258c640();
};

struct Http_14258c640 {
	unsigned long long http_30;
	char pad_38[8];
	unsigned long long http_40;
	unsigned char http_48;
	char pad_49[0x207];
	unsigned long long http_250;
	unsigned char http_258;

	Http_14258c640()
	{
		http_30 = 0xffffffffffffffffull;
		http_40 = 0;
		http_48 = 0;
		http_250 = 0;
		http_258 = 0;
	}
};

struct CallbackStub_14258c640 : CallbackBase_14258c640 {
	void *field_08;
	unsigned char m_dataSet;
	char pad_11[7];
	OwnedPtr_14258c640 owned;
	void *field_28;
	Http_14258c640 http;

	CallbackStub_14258c640(const CallbackStub_14258c640 &other);
};

CallbackStub_14258c640::CallbackStub_14258c640(const CallbackStub_14258c640 &other)
	: field_08(other.field_08), m_dataSet(other.m_dataSet), field_28(0)
{
	const bool data_ok = !m_dataSet;
	if (!data_ok) {
		if (bnet_impl_OnAssertFail(
			    "!m_dataSet",
			    "In Callback copy constructor: Copy construction only valid before the data is set.",
			    "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/Callback.h",
			    0x48))
			__debugbreak();
	}
}
}   // namespace f4m_14258c640

// @f4 0x14258c780
// bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>   callback.h:71
namespace f4m_14258c790 {
// src: PC_PDB_2019 0x14258c790
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Class name is unique per address (Q6).
extern void *DAT_14303b4d8;
bool bnet_impl_OnAssertFail(const char *expr, const char *a, const char *b, int line);

struct __declspec(novtable) CallbackBase_14258c790 {
	__forceinline CallbackBase_14258c790() {}
	virtual ~CallbackBase_14258c790();
};

struct OwnedPtr_14258c790 {
	void *ptr;
	void *deleter;
	OwnedPtr_14258c790() : ptr(0), deleter(0) {}
	~OwnedPtr_14258c790();
};

struct Http_14258c790 {
	unsigned long long http_30;
	char pad_38[8];
	unsigned long long http_40;
	unsigned char http_48;
	char pad_49[0x207];
	unsigned long long http_250;
	unsigned char http_258;

	Http_14258c790()
	{
		http_30 = 0xffffffffffffffffull;
		http_40 = 0;
		http_48 = 0;
		http_250 = 0;
		http_258 = 0;
	}
};

struct CallbackStub_14258c790 : CallbackBase_14258c790 {
	void *field_08;
	unsigned char m_dataSet;
	char pad_11[7];
	OwnedPtr_14258c790 owned;
	void *field_28;
	Http_14258c790 http;

	CallbackStub_14258c790(const CallbackStub_14258c790 &other);
};

CallbackStub_14258c790::CallbackStub_14258c790(const CallbackStub_14258c790 &other)
	: field_08(other.field_08), m_dataSet(other.m_dataSet), field_28(0)
{
	const bool data_ok = !m_dataSet;
	if (!data_ok) {
		if (bnet_impl_OnAssertFail(
			    "!m_dataSet",
			    "In Callback copy constructor: Copy construction only valid before the data is set.",
			    "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/Callback.h",
			    0x48))
			__debugbreak();
	}
}
}   // namespace f4m_14258c790

// @f4 0x14258c8d0
// bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>   callback.h:71
namespace f4m_14258c8e0 {
// The SDK's assert handler: returns true when the debugger should break.
bool bnet_impl_OnAssertFail(const char* condition, const char* message, const char* file, int line);

namespace bnet {

class UgcChunkUploadResult;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_deleter(0) {}
    ~UniquePtr();

    T* m_ptr;          // 00
    void* m_deleter;   // 08
};

class BNetError {
public:
    BNetError() : m_code(0) {}

    uint64_t m_code;
};

template <size_t N>
class FixedText {
public:
    FixedText() : m_length(0) { m_text[0] = 0; }

    uint64_t m_length;
    char m_text[N];
};

class HttpResponseInfo {
public:
    HttpResponseInfo() : m_statusCode(-1) {}

    int64_t m_statusCode;      // 000
    uint64_t m_contentLength;  // 008
    FixedText<0x208> m_url;    // 010
    FixedText<0x200> m_body;   // 220
};

class BaseCallback {
public:
    virtual ~BaseCallback();
};

template <class T, class Status>
class Callback : public BaseCallback {
public:
    Callback(const Callback& other);
    virtual ~Callback();

    unsigned __int64 m_operationId;  // 08
    bool m_dataSet;                  // 10
    T m_data;                        // 18
    BNetError m_error;               // 28
    Status m_status;                 // 30
};

// src: PC_PDB_2019 0x14258c8e0
template <>
Callback<UniquePtr<UgcChunkUploadResult>, HttpResponseInfo>::Callback(const Callback& other)
    : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet)
{
    bool valid = !m_dataSet;
    if (!valid && bnet_impl_OnAssertFail("!m_dataSet", "In Callback copy constructor: Copy construction only valid before the data is set.",
            "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/Callback.h", 72)) {
        __debugbreak();
    }
}

}
}   // namespace f4m_14258c8e0

// @f4 0x14258ca20
// bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>   callback.h:71
namespace f4m_14258ca30 {
// src: PC_PDB_2019 0x14258ca30
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Class name is unique per address (Q6).
extern void *DAT_14303b380;
bool bnet_impl_OnAssertFail(const char *expr, const char *a, const char *b, int line);

struct __declspec(novtable) CallbackBase_14258ca30 {
	__forceinline CallbackBase_14258ca30() {}
	virtual ~CallbackBase_14258ca30();
};

struct OwnedPtr_14258ca30 {
	void *ptr;
	void *deleter;
	OwnedPtr_14258ca30() : ptr(0), deleter(0) {}
	~OwnedPtr_14258ca30();
};

struct Http_14258ca30 {
	unsigned long long http_30;
	char pad_38[8];
	unsigned long long http_40;
	unsigned char http_48;
	char pad_49[0x207];
	unsigned long long http_250;
	unsigned char http_258;

	Http_14258ca30()
	{
		http_30 = 0xffffffffffffffffull;
		http_40 = 0;
		http_48 = 0;
		http_250 = 0;
		http_258 = 0;
	}
};

struct CallbackStub_14258ca30 : CallbackBase_14258ca30 {
	void *field_08;
	unsigned char m_dataSet;
	char pad_11[7];
	OwnedPtr_14258ca30 owned;
	void *field_28;
	Http_14258ca30 http;

	CallbackStub_14258ca30(const CallbackStub_14258ca30 &other);
};

CallbackStub_14258ca30::CallbackStub_14258ca30(const CallbackStub_14258ca30 &other)
	: field_08(other.field_08), m_dataSet(other.m_dataSet), field_28(0)
{
	const bool data_ok = !m_dataSet;
	if (!data_ok) {
		if (bnet_impl_OnAssertFail(
			    "!m_dataSet",
			    "In Callback copy constructor: Copy construction only valid before the data is set.",
			    "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/Callback.h",
			    0x48))
			__debugbreak();
	}
}
}   // namespace f4m_14258ca30

// @f4 0x14258cb70
// bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>   callback.h:71
namespace f4m_14258cb80 {
// src: PC_PDB_2019 0x14258cb80
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Class name is unique per address (Q6).
extern void *DAT_14303b270;
bool bnet_impl_OnAssertFail(const char *expr, const char *a, const char *b, int line);

struct __declspec(novtable) CallbackBase_14258cb80 {
	__forceinline CallbackBase_14258cb80() {}
	virtual ~CallbackBase_14258cb80();
};

struct OwnedPtr_14258cb80 {
	void *ptr;
	void *deleter;
	OwnedPtr_14258cb80() : ptr(0), deleter(0) {}
	~OwnedPtr_14258cb80();
};

struct Http_14258cb80 {
	unsigned long long http_30;
	char pad_38[8];
	unsigned long long http_40;
	unsigned char http_48;
	char pad_49[0x207];
	unsigned long long http_250;
	unsigned char http_258;

	Http_14258cb80()
	{
		http_30 = 0xffffffffffffffffull;
		http_40 = 0;
		http_48 = 0;
		http_250 = 0;
		http_258 = 0;
	}
};

struct CallbackStub_14258cb80 : CallbackBase_14258cb80 {
	void *field_08;
	unsigned char m_dataSet;
	char pad_11[7];
	OwnedPtr_14258cb80 owned;
	void *field_28;
	Http_14258cb80 http;

	CallbackStub_14258cb80(const CallbackStub_14258cb80 &other);
};

CallbackStub_14258cb80::CallbackStub_14258cb80(const CallbackStub_14258cb80 &other)
	: field_08(other.field_08), m_dataSet(other.m_dataSet), field_28(0)
{
	const bool data_ok = !m_dataSet;
	if (!data_ok) {
		if (bnet_impl_OnAssertFail(
			    "!m_dataSet",
			    "In Callback copy constructor: Copy construction only valid before the data is set.",
			    "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/Callback.h",
			    0x48))
			__debugbreak();
	}
}
}   // namespace f4m_14258cb80

// @f4 0x14258ccc0
// bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>   callback.h:71
namespace f4m_14258ccd0 {
extern const char DAT_143038800[];
extern const char DAT_1430387b0[];
bool bnet_impl_OnAssertFail(const char* expr, const char* file, const char* func, unsigned int line);

namespace bnet {

class UgcListCategoriesResult;

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    UniquePtr() throw() : ptr(0), deleter(0) {}
    ~UniquePtr();

    T* ptr;             // 0x00
    Deleter deleter;    // 0x08
};

class HttpResponseInfo
{
public:
    HttpResponseInfo() throw() : code(-1), reserved(0), flag(false), tailValue(0), tailFlag(false) {}

    int64_t code;               // 0x00
    int64_t pad08;
    int64_t reserved;           // 0x10
    bool flag;                  // 0x18
    char body[0x220 - 0x19];
    int64_t tailValue;          // 0x250
    bool tailFlag;
    char tail[0x428 - 0x229];
};

class BaseCallback
{
public:
    virtual ~BaseCallback();
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    Callback(const Callback& other);

    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
    R m_data;                   // 0x18
    int64_t m_error;            // 0x28
    A m_status;                 // 0x30
};

// src: PC_PDB_2019 0x14258ccd0
template <>
Callback<UniquePtr<UgcListCategoriesResult>, HttpResponseInfo>::Callback(const Callback& other)
    : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet), m_error(0)
{
    bool ok = !m_dataSet;
    if (!ok && bnet_impl_OnAssertFail("!m_dataSet", DAT_143038800, DAT_1430387b0, 0x48))
        __debugbreak();
}

}
}   // namespace f4m_14258ccd0

// @f4 0x14258ce10
// bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>   callback.h:71
namespace f4m_14258ce20 {
extern const char DAT_143038800[];
extern const char DAT_1430387b0[];
bool bnet_impl_OnAssertFail(const char* expr, const char* file, const char* func, unsigned int line);

namespace bnet {

class UgcPagedContentListResult;

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    UniquePtr() throw() : ptr(0), deleter(0) {}
    ~UniquePtr();

    T* ptr;             // 0x00
    Deleter deleter;    // 0x08
};

class HttpResponseInfo
{
public:
    HttpResponseInfo() throw() : code(-1), reserved(0), flag(false), tailValue(0), tailFlag(false) {}

    int64_t code;               // 0x00
    int64_t pad08;
    int64_t reserved;           // 0x10
    bool flag;                  // 0x18
    char body[0x220 - 0x19];
    int64_t tailValue;          // 0x250
    bool tailFlag;
    char tail[0x428 - 0x229];
};

class BaseCallback
{
public:
    virtual ~BaseCallback();
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    Callback(const Callback& other);

    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
    R m_data;                   // 0x18
    int64_t m_error;            // 0x28
    A m_status;                 // 0x30
};

// src: PC_PDB_2019 0x14258ce20
template <>
Callback<UniquePtr<UgcPagedContentListResult>, HttpResponseInfo>::Callback(const Callback& other)
    : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet), m_error(0)
{
    bool ok = !m_dataSet;
    if (!ok && bnet_impl_OnAssertFail("!m_dataSet", DAT_143038800, DAT_1430387b0, 0x48))
        __debugbreak();
}

}
}   // namespace f4m_14258ce20

// @f4 0x14258cfc0
// bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>   callbackbind.h:41
namespace f4m_14258cfd0 {
extern "C" void bnet_Callback_ctor_9(void* self);
extern "C" void* DAT_14303b330;

struct FUN_14258cfd0_Struct
{
    uint64_t unk00;
    uint64_t unk08[0x88];
    uint64_t unk448;
    uint64_t unk450;
};

extern "C" FUN_14258cfd0_Struct* bnet_CallbackBind_ctor(FUN_14258cfd0_Struct* self, FUN_14258cfd0_Struct* src)
{
    bnet_Callback_ctor_9(self);
    self->unk00 = (uint64_t)&DAT_14303b330;
    self->unk448 = src->unk448;
    self->unk450 = src->unk450;
    return self;
}
}   // namespace f4m_14258cfd0

// @f4 0x14258d100
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,   callbackbind.h:41
namespace f4m_14258d110 {
extern "C" extern const void* DAT_14303b858[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_2(Obj* self, Obj* other) {
    bnet_Callback_ctor(self, other);
    self->vptr = DAT_14303b858;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_14258d110

// @f4 0x14258d150
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::Cal   callbackbind.h:48
namespace f4m_14258d160 {
extern "C" {
extern const unsigned char DAT_14303b6e0[];
extern const unsigned char DAT_14303b718[];
}

// Move constructor of the mod-list callback bind.  // src: PDB 1.10.155
struct TransferredData {
    void* m_ptr;
    void* m_deleter;
};

struct PointerField {
    void* value;
};

struct CallbackBindObject {
    const unsigned char* vftable;          // 0x000
    uint64_t m_operationId;                // 0x008
    uint8_t m_dataSet;                     // 0x010
    char pad011[7];                        // 0x011
    void* m_dataPtr;                       // 0x018
    void* m_dataDeleter;                   // 0x020
    void* m_error;                         // 0x028
    int32_t m_status;                      // 0x030
    int32_t m_code;                        // 0x034
    char pad038[8];                        // 0x038
    uint64_t m_serverMessageLength;        // 0x040
    char m_serverMessageBuffer[1];         // 0x048
    char pad049[0x207];                    // 0x049
    uint64_t m_additionalInformationLength; // 0x250
    char m_additionalInformationBuffer[1];  // 0x258
    char pad259[0x1FF];                    // 0x259
    void* m_listener;                      // 0x458
    void* m_fct;                           // 0x460
};

CallbackBindObject* bnet_CallbackBind_ctor_3(CallbackBindObject* thisObject, CallbackBindObject* other)
{
    thisObject->vftable = DAT_14303b6e0;
    thisObject->m_operationId = other->m_operationId;
    thisObject->m_dataSet = other->m_dataSet;
    thisObject->m_dataPtr = other->m_dataPtr;
    thisObject->m_dataDeleter = other->m_dataDeleter;
    TransferredData* movedData = reinterpret_cast<TransferredData*>(&other->m_dataPtr);
    movedData->m_ptr = nullptr;
    movedData->m_deleter = nullptr;
    PointerField* errorDst = reinterpret_cast<PointerField*>(&thisObject->m_error);
    PointerField* errorSrc = reinterpret_cast<PointerField*>(&other->m_error);
    errorDst->value = errorSrc->value;
    thisObject->m_status = -1;
    thisObject->m_code = -1;
    thisObject->m_serverMessageLength = 0;
    thisObject->m_serverMessageBuffer[0] = 0;
    thisObject->m_additionalInformationLength = 0;
    thisObject->m_additionalInformationBuffer[0] = 0;
    thisObject->vftable = DAT_14303b718;
    thisObject->m_listener = other->m_listener;
    thisObject->m_fct = other->m_fct;
    return thisObject;
}
}   // namespace f4m_14258d160

// @f4 0x14258d1e0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::Cal   callbackbind.h:34
namespace f4m_14258d1f0 {
namespace BSPlatform {
    class BSModsManager {
    };
}

namespace bnet {

class UgcContent;
class HttpResponseInfo;

namespace _impl {
    template <class T>
    class StdAllocator {
    };

    template <class T, int N, bool Inline, class Alloc>
    class FixedVector {
    };
}

template <class T>
class UniquePtr {
};

// Request handle slot, invalid until a request is issued.
struct RequestHandle {
    RequestHandle() : value(-1) {}
    int64_t value;
};

// Pending HTTP result storage shared by every bound callback.
template <class Result, class Info>
class Callback {
public:
    Callback() : unk08(-1), unk10(false), unk18(0), unk20(0), unk28(0),
                 unk40(0), unk48(false), unk250(0), unk258(false) {}
    virtual void Invoke();

    int64_t unk08;
    bool unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    RequestHandle unk30;
    uint64_t unk38;
    uint64_t unk40;
    bool unk48;
    uint8_t unk49[0x250 - 0x49];
    uint64_t unk250;
    bool unk258;
    uint8_t unk259[0x458 - 0x259];
};

// Binds a Callback to an owner object and one of its member handlers.
template <class Base, class Owner>
class CallbackBind : public Base {
public:
    typedef void (Owner::*Handler)();

    CallbackBind(Owner* owner, Handler handler) : owner(owner), handler(handler) {}
    virtual void Invoke();

    Owner* owner;
    Handler handler;
};

} // namespace bnet

// src: RTTI
template bnet::CallbackBind<
    bnet::Callback<
        bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, true,
                                                 bnet::_impl::StdAllocator<bnet::UgcContent> > >,
        bnet::HttpResponseInfo>,
    BSPlatform::BSModsManager>::CallbackBind(BSPlatform::BSModsManager* owner,
                                             void (BSPlatform::BSModsManager::*handler)());
}   // namespace f4m_14258d1f0

// @f4 0x14258d240
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::Cal   callbackbind.h:41
namespace f4m_14258d250 {
extern "C" extern const void* DAT_14303b718[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor_2(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_4(Obj* self, Obj* other) {
    bnet_Callback_ctor_2(self, other);
    self->vptr = DAT_14303b718;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_14258d250

// @f4 0x14258d380
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseIn   callbackbind.h:41
namespace f4m_14258d390 {
extern "C" extern const void* DAT_14303b510[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor_3(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_5(Obj* self, Obj* other) {
    bnet_Callback_ctor_3(self, other);
    self->vptr = DAT_14303b510;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_14258d390

// @f4 0x14258d4c0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult   callbackbind.h:41
namespace f4m_14258d4d0 {
class BSPlatform_BSModsManager_dummy;
namespace BSPlatform { class BSModsManager; }

namespace bnet {

class UgcChunkUploadResult;
class HttpResponseInfo;
template <class T> class UniquePtr;
template <class R, class A> class Callback;

class CallbackBase_FUN_14258c8e0
{
public:
    CallbackBase_FUN_14258c8e0(const CallbackBase_FUN_14258c8e0& other) throw();
    virtual ~CallbackBase_FUN_14258c8e0();
};

template <class C, class T>
class CallbackBind : public CallbackBase_FUN_14258c8e0
{
public:
    CallbackBind(const CallbackBind& other) throw()
        : CallbackBase_FUN_14258c8e0(other), object(other.object), method(other.method)
    {
    }
    virtual ~CallbackBind() {}

    char pad[0x450];
    uint64_t object;     // 0x458 (approx)
    uint64_t method;
};

template class CallbackBind<Callback<UniquePtr<UgcChunkUploadResult>, HttpResponseInfo>, BSPlatform::BSModsManager>;

}
}   // namespace f4m_14258d4d0

// @f4 0x14258d600
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponse   callbackbind.h:41
namespace f4m_14258d610 {
extern "C" extern const void* DAT_14303b3b8[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor_4(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_6(Obj* self, Obj* other) {
    bnet_Callback_ctor_4(self, other);
    self->vptr = DAT_14303b3b8;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_14258d610

// @f4 0x14258d740
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet   callbackbind.h:41
namespace f4m_14258d750 {
// vtable of bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>, bnet::HttpResponseInfo>,
// BSPlatform::BSModsManager>
extern const void* const DAT_14303b2a8;

// bnet::CallbackBind<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo>, BSPlatform::BSModsManager>
struct UgcCreationModsManagerCallbackBind {
    const void* vtable;
    uint8_t callback[0x450];
    void* target;   // 458
    void* function; // 460
};

void bnet_Callback_ctor_5(UgcCreationModsManagerCallbackBind* bind, const UgcCreationModsManagerCallbackBind* other);

// src: RTTI (bnet::CallbackBind<..., BSPlatform::BSModsManager> copy constructor)
UgcCreationModsManagerCallbackBind* bnet_CallbackBind_ctor_7(UgcCreationModsManagerCallbackBind* bind,
                                                  const UgcCreationModsManagerCallbackBind* other)
{
    bnet_Callback_ctor_5(bind, other);
    bind->vtable = &DAT_14303b2a8;
    bind->target = other->target;
    bind->function = other->function;
    return bind;
}
}   // namespace f4m_14258d750

// @f4 0x14258d880
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategories   callbackbind.h:41
namespace f4m_14258d890 {
struct ModsManager {};
struct CategoryCallback;
typedef void (ModsManager::*CategoryHandler)();

struct CategoryCallbackDispatch;
extern const CategoryCallbackDispatch DAT_14303b7b8;

struct CategoryCallbackState
{
    const CategoryCallbackDispatch* dispatch;
    uint8_t requestAndResponseState[0x450];
};

struct CategoryCallback
{
    CategoryCallbackState state;
    ModsManager* manager;
    CategoryHandler handler;

    CategoryCallback* bnet_CallbackBind_ctor_8(const CategoryCallback& source);
};

void bnet_Callback_ctor_6(CategoryCallbackState* state, const CategoryCallbackState& source);

CategoryCallback* CategoryCallback::bnet_CallbackBind_ctor_8(const CategoryCallback& source)
{
    bnet_Callback_ctor_6(&state, source.state);
    state.dispatch = &DAT_14303b7b8;
    manager = source.manager;
    handler = source.handler;
    return this;
}
}   // namespace f4m_14258d890

// @f4 0x14258d9c0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContent   callbackbind.h:41
namespace f4m_14258d9d0 {
extern "C" extern const void* DAT_14303b640[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor_7(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_9(Obj* self, Obj* other) {
    bnet_Callback_ctor_7(self, other);
    self->vptr = DAT_14303b640;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_14258d9d0

// @f4 0x14258da10
// bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:43
namespace f4m_14258da20 {
// src: PC_PDB_2019 0x14258da20
// bnet::_impl::FixedString<256,1,1,StdAllocator<char>> default constructor.
namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
};

namespace _detail {

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString() {}

	unsigned long long fourth;
	unsigned char flag;
};

}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc> {
public:
	FixedString();
};

template <int N, int A, int B, class Alloc>
FixedString<N, A, B, Alloc>::FixedString()
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
}

template class FixedString<256, 1, 1, StdAllocator<char> >;

}
}
}   // namespace f4m_14258da20

// @f4 0x14258da50
// bnet::_impl::FixedString<256,1,1,bnet::_impl::StdAllocator<char> >::FixedString<256,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:43
namespace f4m_14258da60 {
// src: PC_PDB_2019 0x14258da60

namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}  // namespace std

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer : std::_Container_base0
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { _Orphan_all(); last = first; }

    char* first;
    char* last;
    char* end;
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

template <int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
    }

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[N];       // +0x20
};

template FixedString<256, 1, 1, StdAllocator<char>>::FixedString();
}  // namespace _impl
}  // namespace bnet

}   // namespace f4m_14258da60

// @f4 0x14258da90
// bnet::_impl::FixedString<512,1,0,bnet::_impl::StdAllocator<char> >::FixedString<512,1,0,bnet::_impl::StdAllocator<char> >   fixedstring.h:48
namespace f4m_14258daa0 {
// src: PC_PDB_2019 0x14258daa0

namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:

	unsigned long long fourth;
	unsigned char flag;
};

}

extern void detail_FixedString_Append_2(void *self, const char *s);

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc> {
public:
	FixedString(const char *ptr);
};

template <int N, int A, int B, class Alloc>
FixedString<N, A, B, Alloc>::FixedString(const char *ptr)
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
	detail_FixedString_Append_2(this, ptr);
}

template FixedString<512, 1, 0, StdAllocator<char> >::FixedString(const char *);

}
}
}   // namespace f4m_14258daa0

// @f4 0x14258daf0
// bnet::_impl::FixedString<512,1,0,bnet::_impl::StdAllocator<char> >::FixedString<512,1,0,bnet::_impl::StdAllocator<char> >   fixedstring.h:43
namespace f4m_14258db00 {
namespace std
{
	struct __declspec(dllimport) _Container_base0
	{
		void _Orphan_all();
	};
}

namespace bnet
{
	namespace _impl
	{
		template <class T> class StdAllocator {};

		// Stand-in for std::vector<T, Alloc> as built with this allocator.
		template <class T, class Alloc>
		class StdVector : public std::_Container_base0
		{
		public:
			StdVector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
			~StdVector();
			void clear()
			{
				this->_Orphan_all();
				_Mylast = _Myfirst;
			}

			T* _Myfirst;
			T* _Mylast;
			T* _Myend;
		};

		template <int N, int A, int B, class Alloc>
		class FixedString
		{
		public:
			FixedString();

			StdVector<char, Alloc> m_buffer;  // 00
			const char* m_external;             // 18
			bool m_flag;                        // 20
		};

		// src: PC_PDB_2019 0x14258db00
		template <>
		FixedString<512, 1, 0, StdAllocator<char> >::FixedString() : m_external(0), m_flag(false)
		{
			m_buffer.clear();
		}
	}
}
}   // namespace f4m_14258db00

// @f4 0x14258db30
// bnet::_impl::FixedString<50,1,1,bnet::_impl::StdAllocator<char> >::FixedString<50,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:48
namespace f4m_14258db40 {
// src: PC_PDB_2019 0x14258db40

namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:

	unsigned long long fourth;
	unsigned char flag;
};

}

extern void detail_FixedString_Append_3(void *self, const char *s);

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc> {
public:
	FixedString(const char *ptr);
};

template <int N, int A, int B, class Alloc>
FixedString<N, A, B, Alloc>::FixedString(const char *ptr)
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
	detail_FixedString_Append_3(this, ptr);
}

template FixedString<50, 1, 1, StdAllocator<char> >::FixedString(const char *);

}
}
}   // namespace f4m_14258db40

// @f4 0x14258db90
// bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:60
namespace f4m_14258dba0 {
void detail_FixedString_ctor(void* apThis);

void* impl_FixedString_ctor(void* apThis)
{
	detail_FixedString_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14258dba0

// @f4 0x14258dbb0
// bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:48
namespace f4m_14258dbc0 {
// src: PC_PDB_2019 0x14258dbc0

namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}  // namespace std

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer : std::_Container_base0
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { _Orphan_all(); last = first; }

    char* first;
    char* last;
    char* end;
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

template <int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const char* text) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(text);
    }
    void Append(const char* text);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[N];       // +0x20
};

template FixedString<64, 1, 1, StdAllocator<char>>::FixedString(const char*);
}  // namespace _impl
}  // namespace bnet

}   // namespace f4m_14258dbc0

// @f4 0x14258dc10
// bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:43
namespace f4m_14258dc20 {
// src: PC_PDB_2019 0x14258dc20
// bnet::_impl FixedString default constructor (N=96): clear the members, orphan any iterators
// through the CRT's container base, then point the second member at the first.
namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
};

namespace _detail {

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString() {}

	unsigned long long fourth;
	unsigned char flag;
};

}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc> {
public:
	FixedString();
};

template <int N, int A, int B, class Alloc>
FixedString<N, A, B, Alloc>::FixedString()
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
}

template class FixedString<96, 1, 1, StdAllocator<char> >;

}
}
}   // namespace f4m_14258dc20

// @f4 0x14258dc50
// bnet::_impl::FixedString<96,1,1,bnet::_impl::StdAllocator<char> >::FixedString<96,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:43
namespace f4m_14258dc60 {
// src: PC_PDB_2019 0x14258dc60
// bnet::_impl FixedString default constructor (N=96): clear the members, orphan any iterators
// through the CRT's container base, then point the second member at the first.
namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocatorB {
};

namespace _detail {

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString() {}

	unsigned long long fourth;
	unsigned char flag;
};

}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc> {
public:
	FixedString();
};

template <int N, int A, int B, class Alloc>
FixedString<N, A, B, Alloc>::FixedString()
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
}

template class FixedString<96, 1, 1, StdAllocatorB<char> >;

}
}
}   // namespace f4m_14258dc60

// @f4 0x14258dc90
// bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> >::FixedString<128,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:48
namespace f4m_14258dca0 {
// src: PC_PDB_2019 0x14258dca0

namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:

	unsigned long long fourth;
	unsigned char flag;
};

}

extern void detail_FixedString_Append(void *self, const char *s);

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc> {
public:
	FixedString(const char *ptr);
};

template <int N, int A, int B, class Alloc>
FixedString<N, A, B, Alloc>::FixedString(const char *ptr)
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
	detail_FixedString_Append(this, ptr);
}

template FixedString<128, 1, 1, StdAllocator<char> >::FixedString(const char *);

}
}
}   // namespace f4m_14258dca0

// @f4 0x14258dcf0
// bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> >::FixedString<128,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:43
namespace f4m_14258dd00 {

namespace std {
// src: PDB 1.10.155
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}  // namespace std

namespace bnet {
namespace _impl {

// The growing part of the string; it frees itself when the rest of the constructor fails.
struct StringBuffer : std::_Container_base0
{
    StringBuffer() : first(0), last(0), end(0) {}
    ~StringBuffer();

    char* first;
    char* last;
    char* end;
};

// src: PC_PDB_2019 0x14258dd00
class FixedString
{
public:
    StringBuffer m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[10];

    FixedString();
};

FixedString::FixedString() : m_length(0)
{
    m_buffer[0] = 0;
    m_dynamicBuffer._Orphan_all();
    m_dynamicBuffer.last = m_dynamicBuffer.first;
}

}  // namespace _impl
}  // namespace bnet

}   // namespace f4m_14258dd00

// @f4 0x14258dd30
// bnet::_impl::_detail::FixedString<char,10,1,1,bnet::_impl::StdAllocator<char> >::FixedString<char,10,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:70
namespace f4m_14258dd40 {

// src: PC_PDB_2019 0x14258dd40
// bnet::_impl::FixedString_14258dd40<256,1,1,StdAllocator<char>> default constructor.
namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}  // namespace std

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer : std::_Container_base0
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { _Orphan_all(); last = first; }

    char* first;
    char* last;
    char* end;
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

template <int N, int A, int B, class Alloc>
class FixedString_14258dd40
{
public:
    FixedString_14258dd40() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
    }

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[N];       // +0x20
};

template FixedString_14258dd40<256, 1, 1, StdAllocator<char>>::FixedString_14258dd40();
}  // namespace _impl
}  // namespace bnet

}   // namespace f4m_14258dd40

// @f4 0x14258dd70
// bnet::_impl::_detail::FixedString<char,256,1,1,bnet::_impl::StdAllocator<char> >::FixedString<char,256,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:70
namespace f4m_14258dd80 {
// src: PC_PDB_2019 0x14258dd80
// bnet::_impl FixedString default constructor (base class, N=256): clear the members, orphan any iterators
// through the CRT's container base, then point the second member at the first.
namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString();

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString()
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
}

template class FixedString<char, 256, 1, 1, StdAllocator<char> >;

}
}
}
}   // namespace f4m_14258dd80

// @f4 0x14258ddb0
// bnet::_impl::_detail::FixedString<char,512,1,0,bnet::_impl::StdAllocator<char> >::FixedString<char,512,1,0,bnet::_impl::StdAllocator<char> >   fixedstring.h:77
namespace f4m_14258ddc0 {
// src: PC_PDB_2019 0x14258ddc0

namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

extern void detail_FixedString_Append_2(void *self, const char *s);

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString(const C *ptr);

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString(const C *ptr)
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
	detail_FixedString_Append_2(this, ptr);
}

template FixedString<char, 512, 1, 0, StdAllocator<char> >::FixedString(const char *);

}
}
}
}   // namespace f4m_14258ddc0

// @f4 0x14258de10
// bnet::_impl::_detail::FixedString<char,512,1,0,bnet::_impl::StdAllocator<char> >::FixedString<char,512,1,0,bnet::_impl::StdAllocator<char> >   fixedstring.h:70
namespace f4m_14258de20 {
// src: PC_PDB_2019 0x14258de20
// bnet::_impl FixedString default constructor (base class, N=512): clear the members, orphan any iterators
// through the CRT's container base, then point the second member at the first.
namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString();

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString()
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
}

template class FixedString<char, 512, 1, 0, StdAllocator<char> >;

}
}
}
}   // namespace f4m_14258de20

// @f4 0x14258de50
// bnet::_impl::_detail::FixedString<char,50,1,1,bnet::_impl::StdAllocator<char> >::FixedString<char,50,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:77
namespace f4m_14258de60 {
// src: PC_PDB_2019 0x14258de60

namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

extern void detail_FixedString_Append_3(void *self, const char *s);

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString(const C *ptr);

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString(const C *ptr)
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
	detail_FixedString_Append_3(this, ptr);
}

template FixedString<char, 50, 1, 1, StdAllocator<char> >::FixedString(const char *);

}
}
}
}   // namespace f4m_14258de60

// @f4 0x14258deb0
// bnet::_impl::_detail::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char> >::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:98
namespace f4m_14258dec0 {
// src: PC_PDB_2019 0x14258dec0
// bnet::_impl::_detail::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char> > move constructor.

namespace bnet {
namespace _impl {

template <typename T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <typename U>
    struct rebind {
        typedef StdAllocator<U> other;
    };
    StdAllocator() throw() {}
    StdAllocator(const StdAllocator&) throw() {}
    template <typename U>
    StdAllocator(const StdAllocator<U>&) throw() {}
    pointer allocate(size_type count) {
        return static_cast<pointer>(::operator new(count * sizeof(T)));
    }
    void deallocate(pointer p, size_type) { ::operator delete(p); }
    void construct(pointer p, const T& value) { new (p) T(value); }
    void destroy(pointer p) { p->~T(); }
    size_type max_size() const throw() {
        return static_cast<size_type>(-1) / sizeof(T);
    }
    pointer address(reference value) const { return &value; }
    const_pointer address(const_reference value) const { return &value; }
    template <typename U>
    bool operator==(const StdAllocator<U>&) const { return true; }
    template <typename U>
    bool operator!=(const StdAllocator<U>&) const { return false; }
};

namespace _detail {

// The iterator-orphan hook the placement containers call before they release their storage.
extern "C" void (*const DAT_142c176f8)(void*);

template <typename T, int N, bool DynamicCopy, bool DynamicMove, typename Allocator>
class FixedString {
public:
    FixedString(FixedString&& other);

private:
    void Append(const T* data, size_t length);

    std::vector<T, Allocator> m_dynamicBuffer;
    size_t m_length;
    T m_buffer[N];
};

template <typename T, int N, bool DynamicCopy, bool DynamicMove, typename Allocator>
FixedString<T, N, DynamicCopy, DynamicMove, Allocator>::FixedString(FixedString&& other)
    : m_dynamicBuffer()
    , m_length(0)
{
    m_buffer[0] = 0;
    DAT_142c176f8(&m_dynamicBuffer);
    m_dynamicBuffer.clear();
    if (other.m_dynamicBuffer.capacity() != 0) {
        m_dynamicBuffer = std::move(other.m_dynamicBuffer);
        m_length = other.m_length;
    } else {
        Append(other.m_buffer, other.m_length);
    }
    other.m_length = 0;
    other.m_buffer[0] = 0;
    DAT_142c176f8(&other.m_dynamicBuffer);
    other.m_dynamicBuffer.clear();
}

} // namespace _detail
} // namespace _impl
} // namespace bnet

template bnet::_impl::_detail::FixedString<char, 64, true, true, bnet::_impl::StdAllocator<char> >::FixedString(
    bnet::_impl::_detail::FixedString<char, 64, true, true, bnet::_impl::StdAllocator<char> >&&);
}   // namespace f4m_14258dec0

// @f4 0x14258df50
// bnet::_impl::_detail::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char> >::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:77
namespace f4m_14258df60 {
// src: PC_PDB_2019 0x14258df60

namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

extern void detail_FixedString_Append_4(void *self, const char *s);

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString(const C *ptr);

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString(const C *ptr)
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
	detail_FixedString_Append_4(this, ptr);
}

template FixedString<char, 64, 1, 1, StdAllocator<char> >::FixedString(const char *);

}
}
}
}   // namespace f4m_14258df60

// @f4 0x14258dfb0
// bnet::_impl::_detail::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char> >::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:70
namespace f4m_14258dfc0 {
// src: PC_PDB_2019 0x14258dfc0
// bnet::_impl FixedString default constructor (base class, N=96): clear the members, orphan any iterators
// through the CRT's container base, then point the second member at the first.
namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString();

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString()
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
}

template class FixedString<char, 96, 1, 1, StdAllocator<char> >;

}
}
}
}   // namespace f4m_14258dfc0

// @f4 0x14258dff0
// bnet::_impl::_detail::FixedString<char,96,1,1,bnet::_impl::StdAllocator<char> >::FixedString<char,96,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:70
namespace f4m_14258e000 {
// src: PC_PDB_2019 0x14258e000
// bnet::_impl FixedString default constructor (base class, N=96): clear the members, orphan any iterators
// through the CRT's container base, then point the second member at the first.
namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocatorB {
public:
	StdAllocatorB() {}
	~StdAllocatorB();
};

namespace _detail {

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString();

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString()
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
}

template class FixedString<char, 96, 1, 1, StdAllocatorB<char> >;

}
}
}
}   // namespace f4m_14258e000

// @f4 0x14258e030
// bnet::_impl::_detail::FixedString<char,128,1,1,bnet::_impl::StdAllocator<char> >::FixedString<char,128,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:77
namespace f4m_14258e040 {
// src: PC_PDB_2019 0x14258e040

namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

extern void detail_FixedString_Append(void *self, const char *s);

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString(const C *ptr);

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString(const C *ptr)
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
	detail_FixedString_Append(this, ptr);
}

template FixedString<char, 128, 1, 1, StdAllocator<char> >::FixedString(const char *);

}
}
}
}   // namespace f4m_14258e040

// @f4 0x14258e090
// bnet::_impl::_detail::FixedString<char,128,1,1,bnet::_impl::StdAllocator<char> >::FixedString<char,128,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:70
namespace f4m_14258e0a0 {
// src: PC_PDB_2019 0x14258e0a0
// bnet::_impl FixedString default constructor (base class, N=128): clear the members, orphan any iterators
// through the CRT's container base, then point the second member at the first.
namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString();

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString()
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
}

template class FixedString<char, 128, 1, 1, StdAllocator<char> >;

}
}
}
}   // namespace f4m_14258e0a0

// @f4 0x14258e190
// bnet::_impl::ScopedMutex<bnet::_impl::SharedMutex>::ScopedMutex<bnet::_impl::SharedMutex>   scopedmutex.h:13
namespace f4m_14258e1a0 {
uint64_t impl_Mutex_lock(uint64_t);

uint64_t impl_ScopedMutex_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    if (arg2 == 0) {
        return arg1;
    }
    impl_Mutex_lock(arg2 + 0x10);
    return arg1;
}
}   // namespace f4m_14258e1a0

// @f4 0x14258e410
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponse   uniqueptrfactory.h:89
namespace f4m_14258e420 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && bnet_impl_OnAssertFail(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_14258e420

// @f4 0x14258e460
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl:   uniqueptrfactory.h:89
namespace f4m_14258e470 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor_2(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && bnet_impl_OnAssertFail(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_14258e470

// @f4 0x14258e4b0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>,BSPlatform::BSM   uniqueptrfactory.h:89
namespace f4m_14258e4c0 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor_3(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && bnet_impl_OnAssertFail(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_14258e4c0

// @f4 0x14258e500
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bne   uniqueptrfactory.h:89
namespace f4m_14258e510 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor_4(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && bnet_impl_OnAssertFail(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_14258e510

// @f4 0x14258e550
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::Un   uniqueptrfactory.h:89
namespace f4m_14258e560 {
typedef void (*PointerDeleter)(void*);

struct PointerWithDeleter {
    PointerWithDeleter(void* pointer, PointerDeleter deleter);

    void* m_ptr;
    PointerDeleter m_deleter;
};

extern const char DAT_143038420[];
bool bnet_impl_OnAssertFail(const char* expression, const char* message, const char* file, int line);

// src: string m_ptr == nullptr || m_deleter != nullptr; REASONED constructs a pointer/deleter pair.
PointerWithDeleter::PointerWithDeleter(void* pointer, PointerDeleter deleter)
    : m_ptr(pointer), m_deleter(deleter) {
    if (m_ptr && !m_deleter &&
        bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr",
                      "Expected no deleter with null pointer", DAT_143038420, 90)) {
        __debugbreak();
    }
}
}   // namespace f4m_14258e560

// @f4 0x14258e5a0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bn   uniqueptrfactory.h:89
namespace f4m_14258e5b0 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor_5(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && bnet_impl_OnAssertFail(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_14258e5b0

// @f4 0x14258e5f0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::Uniqu   uniqueptrfactory.h:89
namespace f4m_14258e600 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor_6(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && bnet_impl_OnAssertFail(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_14258e600

// @f4 0x14258e640
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet:   uniqueptrfactory.h:89
namespace f4m_14258e650 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor_7(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && bnet_impl_OnAssertFail(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_14258e650

// @f4 0x14258e690
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::UniquePtr<bnet::CallbackBind<bnet::Callback<bne   uniqueptrfactory.h:89
namespace f4m_14258e6a0 {
extern "C" {
    extern char DAT_143038420[];
    bool bnet_impl_OnAssertFail(const char* expression, const char* message, const void* source, uint32_t line);
}

// Constructs a pointer/deleter pair, then verifies that a non-null pointer always
// has an accompanying deleter.
void* bnet_UniquePtr_ctor_8(void* self, void* ptr, void* deleter)
{
    *(void**)self = ptr;
    *((void**)self + 1) = deleter;

    if (ptr != nullptr && deleter == nullptr)
    {
        if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr",
                          "Expected no deleter with null pointer",
                          DAT_143038420, 90))
        {
            __debugbreak();
        }
    }

    return self;
}
}   // namespace f4m_14258e6a0

// @f4 0x14258fb60
// BSPlatform::BSAsyncRequestBase::BSAsyncRequestBase   bsasyncrequest.h:51
namespace f4m_14258fb70 {
// src: PC_PDB_2019 0x14258fb70
// BSPlatform::BSAsyncRequestBase::BSAsyncRequestBase(bnet::AsyncOperationProxy&& aAsyncProxy)
// 115 bytes.

// bnet::AsyncOperationProxy's move constructor is not in the shared symbol map yet.
extern "C" void bnet_AsyncOperationProxy_ctor(void* pThis, void* pOther);

// src: msvcr110 __imp__Xtime_get_ticks 0x142c17808
extern "C" __declspec(dllimport) __int64 __cdecl _Xtime_get_ticks(void);

// The kit has no BSFixedString header.
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* m_pData;
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        AsyncOperationProxy(AsyncOperationProxy&& aOther) { bnet_AsyncOperationProxy_ctor(this, &aOther); }
        ~AsyncOperationProxy();

        char m_kUnknown[0x20];
    };
}

namespace BSPlatform
{
    class BSAsyncRequestBase
    {
    public:
        BSAsyncRequestBase(bnet::AsyncOperationProxy&& aAsyncProxy);

        virtual ~BSAsyncRequestBase();

        // +0x08
        bnet::AsyncOperationProxy asyncProxy;
        // +0x28
        __int64 iCreateTime;
        // +0x30
        ::BSFixedString sName;
        // +0x38
        unsigned int uNameCrc32;
    };
}

BSPlatform::BSAsyncRequestBase::BSAsyncRequestBase(bnet::AsyncOperationProxy&& aAsyncProxy)
    : asyncProxy(static_cast<bnet::AsyncOperationProxy&&>(aAsyncProxy))
    , iCreateTime(0)
    , sName()
    , uNameCrc32(0)
{
    iCreateTime = _Xtime_get_ticks() / 10000;
}
}   // namespace f4m_14258fb70

// @f4 0x14258fbe0
// bnet::_detail::UgcAuthorFilterInfo::UgcAuthorFilterInfo   ugcauthorfilterinfo.h:45
namespace f4m_14258fbf0 {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _detail {

struct CharVector : public std::_Container_base0 {
    ~CharVector();
    CharVector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    void clear() { _Orphan_all(); _Mylast = _Myfirst; }
    char* _Myfirst;
    char* _Mylast;
    char* _Myend;
};

struct FixedString64 {
    ~FixedString64();
    FixedString64() : m_length(0) { m_buffer[0] = 0; m_data.clear(); }
    CharVector m_data;
    uint64_t m_length;
    char m_buffer[64];
};

struct UgcAuthorFilterInfo {
    UgcAuthorFilterInfo();
    FixedString64 m_authorName;
};

// src: PC_PDB_2019 0x14258fbf0
UgcAuthorFilterInfo::UgcAuthorFilterInfo()
{
}
}
}
}   // namespace f4m_14258fbf0

// @f4 0x14258fc30
// bnet::UgcBrowseInfo::UgcBrowseInfo   ugcbrowseinfo.h:55
namespace f4m_14258fc40 {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace UgcType {
enum Sort {};
enum Order {};
}

namespace _detail {
struct UgcFilterInfo {
    UgcFilterInfo();
    ~UgcFilterInfo();
    uint8_t pad00[0x1258];
};

struct CharVector : public std::_Container_base0 {
    CharVector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    ~CharVector();
    void clear() { _Orphan_all(); _Mylast = _Myfirst; }
    char* _Myfirst;
    char* _Mylast;
    char* _Myend;
};

struct FixedString {
    FixedString() : m_length(0) { m_buffer[0] = 0; m_data.clear(); }
    CharVector m_data;
    uint64_t m_length;
    char m_buffer[16];
};

struct UgcAuthorFilterInfo {
    UgcAuthorFilterInfo() {}
    FixedString m_author;
    uint8_t pad[0x60 - sizeof(FixedString)];
};

struct UgcPageFilterInfo {
    UgcPageFilterInfo(UgcType::Sort s, UgcType::Order o, int p, int r)
        : sort(s), order(o), page(p), resultCount(r) {}
    int sort;
    int order;
    int page;
    int resultCount;
};
}

struct UgcBrowseInfo : _detail::UgcFilterInfo, _detail::UgcAuthorFilterInfo, _detail::UgcPageFilterInfo {
    UgcBrowseInfo(UgcType::Sort sort, UgcType::Order order, int page, int resultCount);
};

// src: PC_PDB_2019 0x14258fc40
UgcBrowseInfo::UgcBrowseInfo(UgcType::Sort sort, UgcType::Order order, int page, int resultCount)
    : UgcFilterInfo(), UgcAuthorFilterInfo(), UgcPageFilterInfo(sort, order, page, resultCount)
{
}
}
}   // namespace f4m_14258fc40

// @f4 0x14258fcd0
// bnet::UgcBrowseSelfInfo::UgcBrowseSelfInfo   ugcbrowseselfinfo.h:54
namespace f4m_14258fce0 {
struct Object_14258fce0
{
    char pad[0x1258];
    uint32_t a;     // 0x1258
    uint32_t b;     // 0x125c
    uint32_t c;     // 0x1260
    uint32_t d;     // 0x1264
};

void detail_UgcFilterInfo_ctor(Object_14258fce0* self) throw();
Object_14258fce0* bnet_UgcBrowseSelfInfo_ctor(Object_14258fce0* self, uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    detail_UgcFilterInfo_ctor(self);
    self->a = a;
    self->b = b;
    self->c = c;
    self->d = d;
    return self;
}
}   // namespace f4m_14258fce0

// @f4 0x14258fd30
// bnet::UgcEditInfo::UgcEditInfo   ugceditinfo.h:257
namespace f4m_14258fd40 {
namespace std {
    struct __declspec(dllimport) _Container_base0 {
        void _Orphan_all();
    };
}

extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    const char* bnet_LanguageEnumToString(int idx);
    void detail_FixedString_Append_3(void* dst, const char* src) throw(...);
}

// The heap block of a string, freed when anything after it fails.
struct CharBlock : public std::_Container_base0
{
    void* ptr;
    void* cur;
    void* cap;

    CharBlock() : ptr(0), cur(0), cap(0) {}
    ~CharBlock();
};

template <size_t N>
struct FixedString_14258fd40 {
    CharBlock block;
    uint64_t len;
    char buf[N];

    FixedString_14258fd40() : len(0) {
        buf[0] = 0;
        block._Orphan_all();
        block.cur = block.ptr;
    }

    FixedString_14258fd40(const char* s) : len(0) {
        buf[0] = 0;
        block._Orphan_all();
        block.cur = block.ptr;
        detail_FixedString_Append_3(this, s);
    }

    ~FixedString_14258fd40();
};

template <size_t Bytes>
struct FixedVector_14258fd40 {
    void* ptr;
    void* cur;
    void* cap;
    uint64_t len;
    uint8_t buf[Bytes];

    FixedVector_14258fd40() : ptr(0), cur(0), cap(0), len(0) {}
    ~FixedVector_14258fd40() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

namespace bnet {
struct UgcEditInfo {
    FixedString_14258fd40<0x80> m0;
    uint8_t bA0;
    FixedString_14258fd40<0x200> mA8;
    uint8_t b2C8;
    FixedVector_14258fd40<0xf00> m2D0;
    uint8_t b11F0;
    FixedString_14258fd40<0x38> m11F8;
    uint32_t dw1250;
    uint8_t b1254;
    FixedVector_14258fd40<0x300> m1258;
    uint8_t b1578;
    FixedVector_14258fd40<0xa00> m1580;
    uint8_t b1FA0;
    FixedVector_14258fd40<0x28> m1FA8;
    uint8_t b1FF0;
    FixedVector_14258fd40<0x28> m1FF8;
    uint8_t b2040;
    uint8_t pad2041;
    uint8_t b2042;

    UgcEditInfo();
};
}

// Initializes a UgcEditInfo instance with empty strings, vectors, and default flags.
// src: PC_PDB_2019 0x14258fd40
bnet::UgcEditInfo::UgcEditInfo()
    : m0(),
      bA0(0),
      mA8(),
      b2C8(0),
      m2D0(),
      b11F0(0),
      m11F8(bnet_LanguageEnumToString(2)),
      dw1250(0),
      b1254(0),
      m1258(),
      b1578(0),
      m1580(),
      b1FA0(0),
      m1FA8(),
      b1FF0(0),
      m1FF8(),
      b2040(0),
      b2042(0)
{
}
}   // namespace f4m_14258fd40

// @f4 0x14258fed0
// bnet::_detail::UgcFilterInfo::UgcFilterInfo   ugcfilterinfo.h:137
namespace f4m_14258fee0 {
// 0x14258fee0

namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _detail {

// The heap block of a string, freed when anything after it fails.
struct CharBlock : public std::_Container_base0 {
    char* first;
    char* last;
    char* limit;

    CharBlock() : first(0), last(0), limit(0) {}
    ~CharBlock();
};

template <int N>
struct FixedText {
    CharBlock block;
    uint64_t length;
    char text[N];

    FixedText() : length(0) {
        text[0] = 0;
        block._Orphan_all();
        block.last = block.first;
    }
    ~FixedText();
};

struct CategoryList {
    void* first;
    void* last;
    void* limit;
    uint64_t length;
    uint8_t items[0xf00];

    CategoryList() : first(0), last(0), limit(0), length(0) {}
    ~CategoryList();
};

struct UgcFilterInfo {
    FixedText<256> first;
    CategoryList unk120;
    FixedText<128> second;
    FixedText<128> third;
    FixedText<10> fourth;
    FixedText<128> fifth;
    uint8_t unk1250;
    uint8_t unk1251;
    uint8_t unk1252;
    uint8_t unk1253;

    UgcFilterInfo();
};

    // src: PC_PDB_2019 0x14258fee0
UgcFilterInfo::UgcFilterInfo()
    : unk1251(0)
    , unk1253(0)
{
}

} // namespace _detail
} // namespace bnet
}   // namespace f4m_14258fee0

// @f4 0x142590040
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> >::~BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> >
namespace f4m_142590050 {
class BSFixedString
{
public:
    ~BSFixedString();
    const char* data;
};

namespace bnet { namespace _impl {

class AsyncOperation;
template <class T, class E> class Observable;

template <class T>
class Observer
{
public:
    ~Observer() { Release(); }
    void Release();
    void* pSubject;
};

} }

namespace bnet { enum BNetError { kNoError = 0 }; }

namespace BSPlatform {

enum BNetResult { kResultOk = 0 };

class BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequestBase() {}
    virtual void Dispatch();

    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > observer;    // 0x08
    char pad10[0x30 - 0x10];
    BSFixedString name;                                                                                         // 0x30
    char pad38[8];
};

template <class F>
class __declspec(novtable) BSAsyncRequest : public BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequest();

    F callback;                 // 0x40
};

// src: PC_PDB_2019 0x142590050
template <class F>
BSAsyncRequest<F>::~BSAsyncRequest()
{
}

template class BSAsyncRequest<std::function<void (BNetResult, unsigned __int64)> >;

}
}   // namespace f4m_142590050

// @f4 0x1425900c0
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &)> >::~BSAsyncRe
namespace f4m_1425900d0 {
// src: placeholder name BSPlatform_BSAsyncRequest_dtor (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425900d0)
// Destructor: reset the stored callback, destroy it as a member, then the base destructor: store the base
// vtable, destroy the name string and release the observer.
void impl_Observer_Release(void *observer);

class BSFixedString {
public:
    ~BSFixedString();
    void *data;
};

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Operation, int Error> class Observable;
template <class Subject> class Observer {
public:
    ~Observer() { impl_Observer_Release(this); }
    char storage[0x28];
};
}
}

struct FunctionImpl {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Type();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionBox {
    char space[0x18];
    FunctionImpl *impl;
    void Reset()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl *>(this));
            impl = 0;
        }
    }
    ~FunctionBox() { Reset(); }
};

namespace BSPlatform {
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase() {}
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, 0> > observer;
    BSFixedString name;
    void *pad;
};

class BSAsyncRequestDerived : public BSAsyncRequestBase {
public:
    FunctionBox callback;
};
}

void BSPlatform_BSAsyncRequest_dtor(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace f4m_1425900d0

// @f4 0x142590140
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &)> >::~BSAsyncRequest<std::function<
namespace f4m_142590150 {
// src: placeholder name BSPlatform_BSAsyncRequest_dtor_2 (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x142590150)
// Destructor: reset the stored callback, destroy it as a member, then the base destructor: store the base
// vtable, destroy the name string and release the observer.
void impl_Observer_Release(void *observer);

class BSFixedString {
public:
    ~BSFixedString();
    void *data;
};

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Operation, int Error> class Observable;
template <class Subject> class Observer {
public:
    ~Observer() { impl_Observer_Release(this); }
    char storage[0x28];
};
}
}

struct FunctionImpl {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Type();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionBox {
    char space[0x18];
    FunctionImpl *impl;
    void Reset()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl *>(this));
            impl = 0;
        }
    }
    ~FunctionBox() { Reset(); }
};

namespace BSPlatform {
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase() {}
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, 0> > observer;
    BSFixedString name;
    void *pad;
};

class BSAsyncRequestDerived : public BSAsyncRequestBase {
public:
    FunctionBox callback;
};
}

void BSPlatform_BSAsyncRequest_dtor_2(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace f4m_142590150

// @f4 0x1425901c0
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &)> >::~BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BN
namespace f4m_1425901d0 {
// src: placeholder name BSPlatform_BSAsyncRequest_dtor_3 (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425901d0)
// Destructor: reset the stored callback, destroy it as a member, then the base destructor: store the base
// vtable, destroy the name string and release the observer.
void impl_Observer_Release(void *observer);

class BSFixedString {
public:
    ~BSFixedString();
    void *data;
};

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Operation, int Error> class Observable;
template <class Subject> class Observer {
public:
    ~Observer() { impl_Observer_Release(this); }
    char storage[0x28];
};
}
}

struct FunctionImpl {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Type();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionBox {
    char space[0x18];
    FunctionImpl *impl;
    void Reset()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl *>(this));
            impl = 0;
        }
    }
    ~FunctionBox() { Reset(); }
};

namespace BSPlatform {
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase() {}
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, 0> > observer;
    BSFixedString name;
    void *pad;
};

class BSAsyncRequestDerived : public BSAsyncRequestBase {
public:
    FunctionBox callback;
};
}

void BSPlatform_BSAsyncRequest_dtor_3(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace f4m_1425901d0

// @f4 0x142590240
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)> >::~BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __i
namespace f4m_142590250 {
// src: placeholder name BSPlatform_BSAsyncRequest_dtor_4 (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x142590250)
// Destructor: reset the stored callback, destroy it as a member, then the base destructor: store the base
// vtable, destroy the name string and release the observer.
void impl_Observer_Release(void *observer);

class BSFixedString {
public:
    ~BSFixedString();
    void *data;
};

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Operation, int Error> class Observable;
template <class Subject> class Observer {
public:
    ~Observer() { impl_Observer_Release(this); }
    char storage[0x28];
};
}
}

struct FunctionImpl {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Type();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionBox {
    char space[0x18];
    FunctionImpl *impl;
    void Reset()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl *>(this));
            impl = 0;
        }
    }
    ~FunctionBox() { Reset(); }
};

namespace BSPlatform {
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase() {}
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, 0> > observer;
    BSFixedString name;
    void *pad;
};

class BSAsyncRequestDerived : public BSAsyncRequestBase {
public:
    FunctionBox callback;
};
}

void BSPlatform_BSAsyncRequest_dtor_4(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace f4m_142590250

// @f4 0x1425902d0
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::St   callback.h:107
namespace f4m_1425902e0 {
struct CallbackBase_1425902e0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425902e0() {}
};

struct Callback_1425902e0 : public CallbackBase_1425902e0 {
    virtual ~Callback_1425902e0();
};

// src: PC_PDB_2019 0x1425902e0
Callback_1425902e0::~Callback_1425902e0() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425902e0

// @f4 0x142590320
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>::~Callback<bnet::UniquePtr<bnet::_impl::FixedVecto   callback.h:107
namespace f4m_142590330 {
struct CallbackBase_142590330 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_142590330() {}
};

struct Callback_142590330 : public CallbackBase_142590330 {
    virtual ~Callback_142590330();
};

// src: PC_PDB_2019 0x142590330
Callback_142590330::~Callback_142590330() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142590330

// @f4 0x142590370
// bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>::~Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>   callback.h:107
namespace f4m_142590380 {
struct CallbackBase_142590380 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_142590380() {}
};

struct Callback_142590380 : public CallbackBase_142590380 {
    virtual ~Callback_142590380();
};

// src: PC_PDB_2019 0x142590380
Callback_142590380::~Callback_142590380() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142590380

// @f4 0x1425903c0
// bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>::~Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>   callback.h:107
namespace f4m_1425903d0 {
struct CallbackBase_1425903d0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425903d0() {}
};

struct Callback_1425903d0 : public CallbackBase_1425903d0 {
    virtual ~Callback_1425903d0();
};

// src: PC_PDB_2019 0x1425903d0
Callback_1425903d0::~Callback_1425903d0() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425903d0

// @f4 0x142590410
// bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>::~Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>   callback.h:107
namespace f4m_142590420 {
struct CallbackBase_142590420 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_142590420() {}
};

struct Callback_142590420 : public CallbackBase_142590420 {
    virtual ~Callback_142590420();
};

// src: PC_PDB_2019 0x142590420
Callback_142590420::~Callback_142590420() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142590420

// @f4 0x142590460
// bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>::~Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>   callback.h:107
namespace f4m_142590470 {
struct CallbackBase_142590470 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_142590470() {}
};

struct Callback_142590470 : public CallbackBase_142590470 {
    virtual ~Callback_142590470();
};

// src: PC_PDB_2019 0x142590470
Callback_142590470::~Callback_142590470() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142590470

// @f4 0x1425904b0
// bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>::~Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>   callback.h:107
namespace f4m_1425904c0 {
struct CallbackBase_1425904c0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425904c0() {}
};

struct Callback_1425904c0 : public CallbackBase_1425904c0 {
    virtual ~Callback_1425904c0();
};

// src: PC_PDB_2019 0x1425904c0
Callback_1425904c0::~Callback_1425904c0() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425904c0

// @f4 0x142590500
// bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>::~Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>   callback.h:107
namespace f4m_142590510 {
struct CallbackBase_142590510 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_142590510() {}
};

struct Callback_142590510 : public CallbackBase_142590510 {
    virtual ~Callback_142590510();
};

// src: PC_PDB_2019 0x142590510
Callback_142590510::~Callback_142590510() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142590510

// @f4 0x142590550
// bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::~CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>   callbackbind.h:52
namespace f4m_142590560 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void bnet_CallbackBind_dtor(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_142590560

// @f4 0x142590560
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,   callbackbind.h:52
namespace f4m_142590570 {
struct CallbackBase_142590570 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_142590570() {}
};

struct Callback_142590570 : public CallbackBase_142590570 {
    virtual ~Callback_142590570();
};

// src: PC_PDB_2019 0x142590570
Callback_142590570::~Callback_142590570() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142590570

// @f4 0x1425905b0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::~Ca   callbackbind.h:52
namespace f4m_1425905c0 {
struct CallbackBase_1425905c0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425905c0() {}
};

struct Callback_1425905c0 : public CallbackBase_1425905c0 {
    virtual ~Callback_1425905c0();
};

// src: PC_PDB_2019 0x1425905c0
Callback_1425905c0::~Callback_1425905c0() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425905c0

// @f4 0x142590600
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::~CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseI   callbackbind.h:52
namespace f4m_142590610 {
struct CallbackBase_142590610 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_142590610() {}
};

struct Callback_142590610 : public CallbackBase_142590610 {
    virtual ~Callback_142590610();
};

// src: PC_PDB_2019 0x142590610
Callback_142590610::~Callback_142590610() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142590610

// @f4 0x142590650
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::~CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResul   callbackbind.h:52
namespace f4m_142590660 {
struct CallbackBase_142590660 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_142590660() {}
};

struct Callback_142590660 : public CallbackBase_142590660 {
    virtual ~Callback_142590660();
};

// src: PC_PDB_2019 0x142590660
Callback_142590660::~Callback_142590660() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142590660

// @f4 0x1425906a0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::~CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpRespons   callbackbind.h:52
namespace f4m_1425906b0 {
struct CallbackBase_1425906b0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425906b0() {}
};

struct Callback_1425906b0 : public CallbackBase_1425906b0 {
    virtual ~Callback_1425906b0();
};

// src: PC_PDB_2019 0x1425906b0
Callback_1425906b0::~Callback_1425906b0() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425906b0

// @f4 0x1425906f0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::~CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bne   callbackbind.h:52
namespace f4m_142590700 {
struct CallbackBase_142590700 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_142590700() {}
};

struct Callback_142590700 : public CallbackBase_142590700 {
    virtual ~Callback_142590700();
};

// src: PC_PDB_2019 0x142590700
Callback_142590700::~Callback_142590700() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142590700

// @f4 0x142590740
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::~CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategorie   callbackbind.h:52
namespace f4m_142590750 {
struct CallbackBase_142590750 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_142590750() {}
};

struct Callback_142590750 : public CallbackBase_142590750 {
    virtual ~Callback_142590750();
};

// src: PC_PDB_2019 0x142590750
Callback_142590750::~Callback_142590750() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142590750

// @f4 0x142590790
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::~CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedConten   callbackbind.h:52
namespace f4m_1425907a0 {
struct CallbackBase_1425907a0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425907a0() {}
};

struct Callback_1425907a0 : public CallbackBase_1425907a0 {
    virtual ~Callback_1425907a0();
};

// src: PC_PDB_2019 0x1425907a0
Callback_1425907a0::~Callback_1425907a0() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425907a0

// @f4 0x1425907e0
// bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >::~FixedString<10,1,1,bnet::_impl::StdAllocator<char> >
namespace f4m_1425907f0 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void impl_FixedString_dtor(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_1425907f0

// @f4 0x142590820
// bnet::_impl::FixedString<256,1,1,bnet::_impl::StdAllocator<char> >::~FixedString<256,1,1,bnet::_impl::StdAllocator<char> >
namespace f4m_142590830 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void impl_FixedString_dtor_2(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_142590830

// @f4 0x142590860
// bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> >::~FixedString<32,1,1,bnet::_impl::StdAllocator<char> >
namespace f4m_142590870 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void impl_FixedString_dtor_3(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_142590870

// @f4 0x1425908a0
// bnet::_impl::FixedString<512,1,0,bnet::_impl::StdAllocator<char> >::~FixedString<512,1,0,bnet::_impl::StdAllocator<char> >
namespace f4m_1425908b0 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void impl_FixedString_dtor_4(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_1425908b0

// @f4 0x1425908e0
// bnet::_impl::FixedString<50,1,1,bnet::_impl::StdAllocator<char> >::~FixedString<50,1,1,bnet::_impl::StdAllocator<char> >
namespace f4m_1425908f0 {
// std::vector storage tidy with the module's allocator: when it owns a buffer, orphans its iterators, frees the
// buffer through the module's free hook and leaves the vector empty.

namespace std
{
	// The C++ runtime's container base as the game links it: _Orphan_all comes from the runtime DLL.
	struct __declspec(dllimport) _Container_base0
	{
		void _Orphan_all();
	};
}

extern void (*DAT_1465a34c0)(void* a_memory);  // free hook

struct HookedVector : std::_Container_base0
{
	void impl_FixedString_dtor_5();

	void* first;  // 00
	void* last;   // 08
	void* end;    // 10
};

void HookedVector::impl_FixedString_dtor_5()
{
	if (first) {
		_Orphan_all();
		DAT_1465a34c0(first);
		first = 0;
		last = 0;
		end = 0;
	}
}
}   // namespace f4m_1425908f0

// @f4 0x142590920
// bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >::~FixedString<64,1,1,bnet::_impl::StdAllocator<char> >
namespace f4m_142590930 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void impl_FixedString_dtor_6(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_142590930

// @f4 0x142590960
// bnet::_impl::FixedString<96,1,1,bnet::_impl::StdAllocator<char> >::~FixedString<96,1,1,bnet::_impl::StdAllocator<char> >
namespace f4m_142590970 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void impl_FixedString_dtor_7(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_142590970

// @f4 0x1425909a0
// bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> >::~FixedString<128,1,1,bnet::_impl::StdAllocator<char> >
namespace f4m_1425909b0 {
// src: MSVC STL RTTI / import table: _Container_base0::_Orphan_all is reached via the import address table.
namespace std {
    struct _Container_base0 {
        __declspec(dllimport) void _Orphan_all();
    };
}

// src: data reference in the executable (DAT_1465a34c0): the global deallocator entry point.
typedef void (*Deallocator)(void*);
extern "C" extern Deallocator DAT_1465a34c0;

// A three-pointer owning container.  src: field offsets in the disassembly.
struct Container : std::_Container_base0 {
    void* first;
    void* last;
    void* end;

    void impl_FixedString_dtor_8();
};

void Container::impl_FixedString_dtor_8() {
    if (first) {
        _Orphan_all();
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_1425909b0

// @f4 0x1425909e0
// bnet::_impl::_detail::FixedString<char,10,1,1,bnet::_impl::StdAllocator<char> >::~FixedString<char,10,1,1,bnet::_impl::StdAllocator<char> >
namespace f4m_1425909f0 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void detail_FixedString_dtor(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_1425909f0

// @f4 0x142590a20
// bnet::_impl::_detail::FixedString<char,256,1,1,bnet::_impl::StdAllocator<char> >::~FixedString<char,256,1,1,bnet::_impl::StdAllocator<char> >
namespace f4m_142590a30 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void detail_FixedString_dtor_2(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_142590a30

// @f4 0x142590a60
// bnet::_impl::_detail::FixedString<char,32,1,1,bnet::_impl::StdAllocator<char> >::~FixedString<char,32,1,1,bnet::_impl::StdAllocator<char> >
namespace f4m_142590a70 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void detail_FixedString_dtor_3(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_142590a70

// @f4 0x142590aa0
// bnet::_impl::_detail::FixedString<char,512,1,0,bnet::_impl::StdAllocator<char> >::~FixedString<char,512,1,0,bnet::_impl::StdAllocator<char> >
namespace f4m_142590ab0 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void detail_FixedString_dtor_4(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_142590ab0

// @f4 0x142590ae0
// bnet::_impl::_detail::FixedString<char,50,1,1,bnet::_impl::StdAllocator<char> >::~FixedString<char,50,1,1,bnet::_impl::StdAllocator<char> >
namespace f4m_142590af0 {
namespace std
{
struct _Container_base0
{
    __declspec(dllimport) void _Orphan_all();
};
}

struct PointerVectorStorage : std::_Container_base0
{
    void* begin;
    void* end;
    void* capacityEnd;
};

extern void (*DAT_1465a34c0)(void* memory);

// src: reasoned name; releases a vector allocation and resets its three storage pointers.
void ReleasePointerVectorStorage(PointerVectorStorage* vector)
{
    if (vector->begin) {
        vector->_Orphan_all();
        DAT_1465a34c0(vector->begin);
        vector->begin = 0;
        vector->end = 0;
        vector->capacityEnd = 0;
    }
}
}   // namespace f4m_142590af0

// @f4 0x142590b20
// bnet::_impl::_detail::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char> >::~FixedString<char,64,1,1,bnet::_impl::StdAllocator<char> >
namespace f4m_142590b30 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void detail_FixedString_dtor_5(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_142590b30

// @f4 0x142590b60
// bnet::_impl::_detail::FixedString<char,96,1,1,bnet::_impl::StdAllocator<char> >::~FixedString<char,96,1,1,bnet::_impl::StdAllocator<char> >
namespace f4m_142590b70 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void detail_FixedString_dtor_6(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_142590b70

// @f4 0x142590ba0
// bnet::_impl::_detail::FixedString<char,128,1,1,bnet::_impl::StdAllocator<char> >::~FixedString<char,128,1,1,bnet::_impl::StdAllocator<char> >
namespace f4m_142590bb0 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void detail_FixedString_dtor_7(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_142590bb0

// @f4 0x142590be0
// bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> > > >::~FixedV   fixedvector.h:138
namespace f4m_142590bf0 {
// src: PC_PDB_2019 0x142590bf0
// bnet::_impl::FixedVector<FixedString<10>,16>::~FixedVector

extern void (*DAT_1465a34c0)(void* apMemory);

namespace std
{
    struct _Container_base0
    {
        __declspec(dllimport) void _Orphan_all();
    };
}

typedef std::_Container_base0 ContainerBase;

struct FixedStringElement;

void std_vector_Destroy(void* apAllocator, FixedStringElement* apFirst, FixedStringElement* apLast);

struct StringVectorBase : ContainerBase
{
    FixedStringElement* pFirst;
    FixedStringElement* pLast;
    FixedStringElement* pEnd;

    void std_vector_clear();

    ~StringVectorBase()
    {
        if (pFirst)
        {
            _Orphan_all();
            std_vector_Destroy(this, pFirst, pLast);
            DAT_1465a34c0(pFirst);
            pFirst = 0;
            pLast = 0;
            pEnd = 0;
        }
    }
};

struct FixedStringVector : StringVectorBase
{
    uint64_t m_size;
    unsigned char m_buffer[768];

    void impl_FixedVector_ClearStaticBuffer();

    ~FixedStringVector();
};

FixedStringVector::~FixedStringVector()
{
    if (pFirst == pLast)
        impl_FixedVector_ClearStaticBuffer();
    else
        std_vector_clear();
    m_size = 0;
}
}   // namespace f4m_142590bf0

// @f4 0x142590c60
// bnet::_impl::FixedVector<bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> > > >::~FixedV   fixedvector.h:138
namespace f4m_142590c70 {

namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}

extern void (*DAT_1465a34c0)(void*);

struct HeapVector;
void impl_FixedVector_ClearStaticBuffer_2(HeapVector* container);
void std_vector_clear_2(HeapVector* container);
void std_vector_Destroy_2(HeapVector* container, void* begin, void* end);

// The heap part of the vector: it frees its block when it goes away.
struct HeapVector : std::_Container_base0
{
    ~HeapVector()
    {
        if (m_begin)
        {
            _Orphan_all();
            std_vector_Destroy_2(this, m_begin, m_end);
            DAT_1465a34c0(m_begin);
            m_begin = 0;
            m_end = 0;
            m_limit = 0;
        }
    }

    void* m_begin;
    void* m_end;
    void* m_limit;
};

struct Container_142590c70
{
    __forceinline ~Container_142590c70()
    {
        if (heap.m_begin == heap.m_end)
            impl_FixedVector_ClearStaticBuffer_2(&heap);
        else
            std_vector_clear_2(&heap);
        size = 0;
    }

    HeapVector heap;
    unsigned __int64 size;
};

void impl_FixedVector_dtor(Container_142590c70* container)
{
    container->~Container_142590c70();
}

}   // namespace f4m_142590c70

// @f4 0x142590ce0
// bnet::_impl::FixedVector<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >,40,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > > >::~FixedV   fixedvector.h:138
namespace f4m_142590cf0 {
// src: PC_PDB_2019 0x142590cf0

extern void (*DAT_1465a34c0)(void*);

struct Elem_142597e10;
void DestroyRange_142597e10(void* alloc, Elem_142597e10* first, Elem_142597e10* last);

namespace std {

struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};

template <class T, class Alloc>
class vector : public _Container_base0 {
public:
    T* first;
    T* last;
    T* end;

    void clear();

    ~vector() {
        if (first) {
            _Orphan_all();
            DestroyRange_142597e10(
                this,
                reinterpret_cast<Elem_142597e10*>(first),
                reinterpret_cast<Elem_142597e10*>(last));
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
};

template <size_t N, int A, int B, class Alloc>
class FixedString {
public:
    uint8_t storage[0x60];
};

template <class T, size_t N, int A, class Alloc>
class FixedVector : public std::vector<T, Alloc> {
private:
    size_t m_size;

    void ClearStaticBuffer();

public:
    ~FixedVector();
};

template <>
FixedVector<
    FixedString<64, 1, 1, StdAllocator<char>>,
    40,
    1,
    StdAllocator<FixedString<64, 1, 1, StdAllocator<char>>>>::~FixedVector() {
    if (this->first == this->last) {
        ClearStaticBuffer();
    } else {
        this->clear();
    }
    m_size = 0;
}

}
}
}   // namespace f4m_142590cf0

// @f4 0x142590d60
// bnet::_impl::FixedVector<bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> > > >::~Fixe   fixedvector.h:138
namespace f4m_142590d70 {

namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}

extern void (*DAT_1465a34c0)(void*);

struct HeapVector;
void impl_FixedVector_ClearStaticBuffer_3(HeapVector* container);
void std_vector_clear_3(HeapVector* container);
void std_vector_Destroy_3(HeapVector* container, void* begin, void* end);

// The heap part of the vector: it frees its block when it goes away.
struct HeapVector : std::_Container_base0
{
    ~HeapVector()
    {
        if (m_begin)
        {
            _Orphan_all();
            std_vector_Destroy_3(this, m_begin, m_end);
            DAT_1465a34c0(m_begin);
            m_begin = 0;
            m_end = 0;
            m_limit = 0;
        }
    }

    void* m_begin;
    void* m_end;
    void* m_limit;
};

struct Container_142590d70
{
    __forceinline ~Container_142590d70()
    {
        if (heap.m_begin == heap.m_end)
            impl_FixedVector_ClearStaticBuffer_3(&heap);
        else
            std_vector_clear_3(&heap);
        size = 0;
    }

    HeapVector heap;
    unsigned __int64 size;
};

void impl_FixedVector_dtor_2(Container_142590d70* container)
{
    container->~Container_142590d70();
}

}   // namespace f4m_142590d70

// @f4 0x142590de0
// bnet::_impl::FixedVector<enum bnet::Platform,10,1,bnet::_impl::StdAllocator<enum bnet::Platform> >::~FixedVector<enum bnet::Platform,10,1,bnet::_impl::StdAllocator<enum bnet::Platform> >   fixedvector.h:138
namespace f4m_142590df0 {

namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}

extern void (*DAT_1465a34c0)(void*);

namespace bnet
{
enum Platform { Platform_None = 0 };

namespace _impl
{
template <class T> struct StdAllocator { };

// The heap part of the vector: it frees its block when it goes away.
template <class T>
struct HeapVector : std::_Container_base0
{
    ~HeapVector()
    {
        if (m_begin)
        {
            _Orphan_all();
            DAT_1465a34c0(m_begin);
            m_begin = 0;
            m_end = 0;
            m_limit = 0;
        }
    }

    T* m_begin;
    T* m_end;
    T* m_limit;
};

template <class T, int N, int InlineCapacity, class Allocator>
struct FixedVector
{
    HeapVector<T> m_heap;
    unsigned __int64 m_size;
    unsigned char m_buffer[N * sizeof(T)];

    ~FixedVector();
};
} // namespace _impl
} // namespace bnet

// src: PC_PDB_2019 0x142590df0
bnet::_impl::FixedVector<bnet::Platform, 10, 1, bnet::_impl::StdAllocator<bnet::Platform> >::~FixedVector()
{
    if (m_heap.m_begin != m_heap.m_end)
    {
        m_heap._Orphan_all();
        m_heap.m_end = m_heap.m_begin;
    }
    m_size = 0;
}

}   // namespace f4m_142590df0

// @f4 0x142590e50
// bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation,enum bnet::BNetError> >::~Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation,enum bnet::BNetError> >   observer.h:83
namespace f4m_142590e60 {
void impl_Observer_Release();

void impl_Observer_dtor(void)
{
    impl_Observer_Release();
    return;
}
}   // namespace f4m_142590e60

// @f4 0x142590e60
// bnet::Optional<bool,1>::~Optional<bool,1>
namespace f4m_142590e70 {
// An object with a flag at +0x1.  src: reasoned name
struct Object {
    char unknown000[0x1];
    bool flag;

    void bnet_Optional_dtor();
};

// Clears the flag if it is set.
void Object::bnet_Optional_dtor()
{
    if (flag)
        flag = false;
}
}   // namespace f4m_142590e70

// @f4 0x142590e70
// bnet::detail::Optional<bool>::~Optional<bool>   optional.h:166
namespace f4m_142590e80 {
// An object with a flag at +0x1.  src: reasoned name
struct Object {
    char unknown000[0x1];
    bool flag;

    void detail_Optional_dtor();
};

// Clears the flag if it is set.
void Object::detail_Optional_dtor()
{
    if (flag)
        flag = false;
}
}   // namespace f4m_142590e80

// @f4 0x142590e80
// bnet::_impl::ScopedMutex<bnet::_impl::SharedMutex>::~ScopedMutex<bnet::_impl::SharedMutex>   scopedmutex.h:25
namespace f4m_142590e90 {
struct Inner_142590e90
{
    char pad00[0x10];
    char member[0x8];           // 0x10
};

struct Holder_142590e90
{
    Inner_142590e90* inner;     // 0x00
};

void impl_Mutex_unlock(void* member);

// Runs impl_Mutex_unlock on the held object's member at 0x10, when there is one.
void impl_ScopedMutex_dtor(Holder_142590e90* holder)
{
    if (holder->inner)
        impl_Mutex_unlock(holder->inner->member);
}
}   // namespace f4m_142590e90

// @f4 0x142590ea0
// bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char   uniqueptr.h:53
namespace f4m_142590eb0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_142590eb0

// @f4 0x142590ee0
// bnet::UniquePtr<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo> >::~UniquePtr<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo> >   uniqueptr.h:53
namespace f4m_142590ef0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_2(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_142590ef0

// @f4 0x142590f20
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1   uniqueptr.h:53
namespace f4m_142590f30 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_3(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_142590f30

// @f4 0x142590f60
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo> >::~UniquePtr<bnet::Callback<bnet:   uniqueptr.h:53
namespace f4m_142590f70 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_4(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_142590f70

// @f4 0x142590fa0
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo> >::~UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo> >   uniqueptr.h:53
namespace f4m_142590fb0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_5(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_142590fb0

// @f4 0x142590fe0
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo> >::~UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo> >   uniqueptr.h:53
namespace f4m_142590ff0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_6(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_142590ff0

// @f4 0x142591020
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo> >::~UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo> >   uniqueptr.h:53
namespace f4m_142591030 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_7(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_142591030

// @f4 0x142591060
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo> >::~UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo> >   uniqueptr.h:53
namespace f4m_142591070 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_8(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_142591070

// @f4 0x1425910a0
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo> >::~UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo   uniqueptr.h:53
namespace f4m_1425910b0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_9(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425910b0

// @f4 0x1425910e0
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo> >::~UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponse   uniqueptr.h:53
namespace f4m_1425910f0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_10(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425910f0

// @f4 0x142591120
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::~UniquePtr<bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpRespons   uniqueptr.h:53
namespace f4m_142591130 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_11(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_142591130

// @f4 0x142591160
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl:   uniqueptr.h:53
namespace f4m_142591170 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_12(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_142591170

// @f4 0x1425911a0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>,BSPlatform::BSM   uniqueptr.h:53
namespace f4m_1425911b0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_13(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425911b0

// @f4 0x1425911e0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::~UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bn   uniqueptr.h:53
namespace f4m_1425911f0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_14(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425911f0

// @f4 0x142591220
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::~UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::U   uniqueptr.h:53
namespace f4m_142591230 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_15(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_142591230

// @f4 0x142591260
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::~UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<b   uniqueptr.h:53
namespace f4m_142591270 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_16(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_142591270

// @f4 0x1425912a0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::~UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::Uniq   uniqueptr.h:53
namespace f4m_1425912b0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_17(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425912b0

// @f4 0x1425912e0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::~UniquePtr<bnet::CallbackBind<bnet::Callback<bnet   uniqueptr.h:53
namespace f4m_1425912f0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_18(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425912f0

// @f4 0x142591320
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::~UniquePtr<bnet::CallbackBind<bnet::Callback<bn   uniqueptr.h:53
namespace f4m_142591330 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_19(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_142591330

// @f4 0x142591360
// bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >::~UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet   uniqueptr.h:53
namespace f4m_142591370 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_20(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_142591370

// @f4 0x1425913a0
// bnet::UniquePtr<bnet::FileChunk>::~UniquePtr<bnet::FileChunk>   uniqueptr.h:53
namespace f4m_1425913b0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_21(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425913b0

// @f4 0x1425913e0
// bnet::UniquePtr<bnet::UgcChunkUploadResult>::~UniquePtr<bnet::UgcChunkUploadResult>   uniqueptr.h:53
namespace f4m_1425913f0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_22(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425913f0

// @f4 0x142591420
// bnet::UniquePtr<bnet::UgcContent>::~UniquePtr<bnet::UgcContent>   uniqueptr.h:53
namespace f4m_142591430 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_23(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_142591430

// @f4 0x142591460
// bnet::UniquePtr<bnet::UgcCreationResult>::~UniquePtr<bnet::UgcCreationResult>   uniqueptr.h:53
namespace f4m_142591470 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_24(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_142591470

// @f4 0x1425914a0
// bnet::UniquePtr<bnet::UgcListCategoriesResult>::~UniquePtr<bnet::UgcListCategoriesResult>   uniqueptr.h:53
namespace f4m_1425914b0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_25(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425914b0

// @f4 0x1425914e0
// bnet::UniquePtr<bnet::UgcPagedContentListResult>::~UniquePtr<bnet::UgcPagedContentListResult>   uniqueptr.h:53
namespace f4m_1425914f0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_26(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425914f0

// @f4 0x1425915d0
// std::unique_ptr<BSPlatform::BSDownloadRequest,std::default_delete<BSPlatform::BSDownloadRequest> >::~unique_ptr<BSPlatform::BSDownloadRequest,std::default_delete<BSPlatform::BSDownloadRequest> >   memory:1398
namespace f4m_1425915e0 {
struct FUN_14148a140_VirtualTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern "C" void FUN_14148a140_VirtualMethod(void* rdx, int32_t edx);

extern "C" void std_unique_ptr_dtor(void* rcx)
{
    void* obj = *(void**)rcx;

    if (obj != nullptr)
    {
        FUN_14148a140_VirtualTable* vtable = *(FUN_14148a140_VirtualTable**)obj;
        void* method_ptr = vtable->unk00;
        ((void (*)(void*, int32_t))method_ptr)(obj, 1);
    }
}
}   // namespace f4m_1425915e0

// @f4 0x1425915f0
// std::unique_ptr<BSSystemFileStorage,std::default_delete<BSSystemFileStorage> >::~unique_ptr<BSSystemFileStorage,std::default_delete<BSSystemFileStorage> >   memory:1398
namespace f4m_142591600 {
struct FUN_14148a140_VirtualTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern "C" void FUN_14148a140_VirtualMethod(void* rdx, int32_t edx);

extern "C" void std_unique_ptr_dtor_2(void* rcx)
{
    void* obj = *(void**)rcx;

    if (obj != nullptr)
    {
        FUN_14148a140_VirtualTable* vtable = *(FUN_14148a140_VirtualTable**)obj;
        void* method_ptr = vtable->unk00;
        ((void (*)(void*, int32_t))method_ptr)(obj, 1);
    }
}
}   // namespace f4m_142591600

// @f4 0x142591610
// std::unique_ptr<BSPlatform::BSUploadRequest,std::default_delete<BSPlatform::BSUploadRequest> >::~unique_ptr<BSPlatform::BSUploadRequest,std::default_delete<BSPlatform::BSUploadRequest> >   memory:1398
namespace f4m_142591620 {
struct FUN_14148a140_VirtualTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern "C" void FUN_14148a140_VirtualMethod(void* rdx, int32_t edx);

extern "C" void std_unique_ptr_dtor_3(void* rcx)
{
    void* obj = *(void**)rcx;

    if (obj != nullptr)
    {
        FUN_14148a140_VirtualTable* vtable = *(FUN_14148a140_VirtualTable**)obj;
        void* method_ptr = vtable->unk00;
        ((void (*)(void*, int32_t))method_ptr)(obj, 1);
    }
}
}   // namespace f4m_142591620

// @f4 0x142591630
// std::vector<char,bnet::_impl::StdAllocator<char> >::~vector<char,bnet::_impl::StdAllocator<char> >   vector:899
namespace f4m_142591640 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void std_vector_dtor(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_142591640

// @f4 0x142591670
// std::vector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> > > >::~vector<bnet::_impl::Fixe   vector:899
namespace f4m_142591680 {
extern "C" void std_vector_Destroy(void* self, void* ptr, void* end);
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Container_142591680 {
    void* begin;
    void* end;
    void* capacity;
};

extern "C" void std_vector_dtor_2(Container_142591680* self)
{
    if (self->begin != nullptr) {
        reinterpret_cast<void(*)(Container_142591680*)>(DAT_142c176f8)(self);
        std_vector_Destroy(self, self->begin, self->end);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace f4m_142591680

// @f4 0x1425916b0
// std::vector<bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> > > >::~vector<bnet::_impl::Fixe   vector:899
namespace f4m_1425916c0 {
extern "C" void std_vector_Destroy_2(void* self, void* ptr, void* end);
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Container_142591680 {
    void* begin;
    void* end;
    void* capacity;
};

extern "C" void std_vector_dtor_3(Container_142591680* self)
{
    if (self->begin != nullptr) {
        reinterpret_cast<void(*)(Container_142591680*)>(DAT_142c176f8)(self);
        std_vector_Destroy_2(self, self->begin, self->end);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace f4m_1425916c0

// @f4 0x1425916f0
// std::vector<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > > >::~vector<bnet::_impl::Fixe   vector:899
namespace f4m_142591700 {
extern "C" {
void std_vector_Destroy_4(void* self, void* begin, void* end);
extern void (*DAT_1465a34c0)(void* p);
}

namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

struct Container : std::_Container_base0 {
    void* first;
    void* last;
    void* limit;
};

// std_vector_dtor_4: destroy the elements and free the block.
void std_vector_dtor_4(Container* self)
{
    if (self->first) {
        self->_Orphan_all();
        std_vector_Destroy_4(self, self->first, self->last);
        void* p = self->first;
        DAT_1465a34c0(p);
        self->first = nullptr;
        self->last = nullptr;
        self->limit = nullptr;
    }
}
}   // namespace f4m_142591700

// @f4 0x142591730
// std::vector<bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> > > >::~vector<bnet::_impl::Fi   vector:899
namespace f4m_142591740 {
extern "C" void std_vector_Destroy_3(void* self, void* ptr, void* end);
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Container_142591680 {
    void* begin;
    void* end;
    void* capacity;
};

extern "C" void std_vector_dtor_5(Container_142591680* self)
{
    if (self->begin != nullptr) {
        reinterpret_cast<void(*)(Container_142591680*)>(DAT_142c176f8)(self);
        std_vector_Destroy_3(self, self->begin, self->end);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace f4m_142591740

// @f4 0x142591770
// std::vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >::~vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >   vector:899
namespace f4m_142591780 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void std_vector_dtor_6(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_142591780

// @f4 0x1425917b0
// bnet::AsyncOperationProxy::~AsyncOperationProxy
namespace f4m_1425917c0 {
// src: PC_PDB_2019 0x1425917c0
namespace bnet
{
    enum BNetError : int;

    namespace _impl
    {
        class AsyncOperation;

        template <class Operation, class Error>
        class Observable;

        template <class Subject>
        class Observer
        {
        public:
            void Release();

        private:
            // src: reasoned from the observer's size and subscription lifetime
            Subject* m_subject;
            Observer* m_previous;
            Observer* m_next;
        };
    }

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        _impl::Observer<_impl::Observable<_impl::AsyncOperation, BNetError> > m_observer;
        unsigned __int64 m_operationId;
    };

    // src: PC_PDB_2019 0x1425917c0
    AsyncOperationProxy::~AsyncOperationProxy()
    {
        m_observer.Release();
    }
}
}   // namespace f4m_1425917c0

// @f4 0x1425917c0
// BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase   bsasyncrequest.h:68
namespace f4m_1425917d0 {
// The kit has no BSFixedString header, so the member is a private stand-in with the same
// class name and a declared destructor: the mangled call resolves to BSFixedString::~BSFixedString
// through the shared symbol map.
class BSFixedString
{
public:
    ~BSFixedString();

    const char* m_pData;
};

// src: PC_PDB_2019 0x1425917d0
// BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase()  - virtual destructor, 64-byte object.
// Cleanup: vtable store, BSFixedString member at +0x30, then the bnet proxy member at +0x08,
// whose inline destructor calls Release().

namespace bnet
{
    enum BNetError
    {
    };

    namespace _impl
    {
        class AsyncOperation
        {
        };

        template <class T, class E>
        class Observable
        {
        };

        // The proxy member's destructor is the header-inline shape: ~Observer() { Release(); }
        template <class T>
        class Observer
        {
        public:
            ~Observer() { Release(); }
            void Release();

            char m_kUnknown[0x20];
        };
    }
}

namespace BSPlatform
{
    class BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequestBase();

        // +0x08
        bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > asyncProxy;
        // +0x28
        __int64 iCreateTime;
        // +0x30
        ::BSFixedString sName;
        // +0x38
        unsigned int uNameCrc32;
    };
}

BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase()
{
}
}   // namespace f4m_1425917d0

// @f4 0x142591800
// bnet::_detail::UgcAuthorFilterInfo::~UgcAuthorFilterInfo   ugcauthorfilterinfo.h:36
namespace f4m_142591810 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void detail_UgcAuthorFilterInfo_dtor(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_142591810

// @f4 0x142591840
// bnet::UgcBrowseInfo::~UgcBrowseInfo
namespace f4m_142591850 {
extern void (__cdecl* DAT_1465a34c0)(void* pBlock);

namespace std {

// src: PDB 1.10.155
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};

}  // namespace std

namespace bnet {
namespace _detail {

// src: PDB 1.10.155
class UgcFilterInfo
{
protected:
    ~UgcFilterInfo();

private:
    unsigned char _fields[0x1258];
};

}  // namespace _detail

namespace _impl {

// src: PDB 1.10.155
struct DynamicBuffer : std::_Container_base0
{
    char* _Myfirst;
    char* _Mylast;
    char* _Myend;
};

}  // namespace _impl

// src: PC_PDB_2019 0x142591850
class UgcBrowseInfo : public _detail::UgcFilterInfo
{
public:
    ~UgcBrowseInfo();

private:
    _impl::DynamicBuffer _authorName;
};

}  // namespace bnet

// src: PC_PDB_2019 0x142591850
bnet::UgcBrowseInfo::~UgcBrowseInfo()
{
    _impl::DynamicBuffer* authorName = &_authorName;
    if (authorName->_Myfirst != nullptr)
    {
        authorName->_Orphan_all();
        DAT_1465a34c0(authorName->_Myfirst);
        authorName->_Myfirst = nullptr;
        authorName->_Mylast = nullptr;
        authorName->_Myend = nullptr;
    }
}
}   // namespace f4m_142591850

// @f4 0x1425918a0
// bnet::UgcBrowseSelfInfo::~UgcBrowseSelfInfo
namespace f4m_1425918b0 {
void detail_UgcFilterInfo_dtor();

void bnet_UgcBrowseSelfInfo_dtor(void)
{
    detail_UgcFilterInfo_dtor();
    return;
}
}   // namespace f4m_1425918b0

// @f4 0x1425918b0
// bnet::UgcCreationInfo::~UgcCreationInfo
namespace f4m_1425918c0 {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

extern void (*DAT_1465a34c0)(void *);
extern const char DAT_143037150[], DAT_143037160[], DAT_1430370d0[];
// The assertion passes four arguments and tests the returned byte.
extern bool bnet_impl_OnAssertFail(const char *condition, const char *message, const char *file, int line);

namespace bnet {
enum Platform : int;

namespace _impl {
template<class T> class StdAllocator;

template<class T, class A>
class DynamicBuffer : public std::_Container_base0 {
    T *first;
    T *last;
    T *limit;

public:
    void clear() {
        if (first != last) {
            _Orphan_all();
            last = first;
        }
    }
    ~DynamicBuffer() throw() { // Q14: Nonthrowing cleanup preserves zero reuse in the next member.
        if (first) {
            _Orphan_all();
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }
};

namespace _detail {
template<class T, size_t N, bool Dynamic, bool Truncate, class A>
class FixedString {
    DynamicBuffer<T, A> m_dynamicBuffer;
    size_t m_length;
    T m_buffer[N];
};
}

template<size_t N, bool Dynamic = true, bool Truncate = true, class A = StdAllocator<char> >
class FixedString : public _detail::FixedString<char, N, Dynamic, Truncate, A> {};

template<class T, size_t N, bool Dynamic = true, class A = StdAllocator<T> >
class FixedVector : public DynamicBuffer<T, A> {
    size_t m_size;
    unsigned char m_buffer[N * sizeof(T)];
public:
    ~FixedVector();
};

template<> inline FixedVector<Platform, 10>::~FixedVector() {
    clear();
    m_size = 0;
}
}

namespace detail {
template<class T> class Optional {
    unsigned char m_data[sizeof(T)];
    bool m_hasData;
    bool HasData() const { return m_hasData; }

    __forceinline const T &GetRefData() const {
        if (!HasData() && bnet_impl_OnAssertFail(DAT_143037150, DAT_143037160, DAT_1430370d0, 327))
            __debugbreak();
        return *reinterpret_cast<const T *>(m_data);
    }
    __forceinline T &GetRefData() {
        if (!HasData() && bnet_impl_OnAssertFail(DAT_143037150, DAT_143037160, DAT_1430370d0, 322))
            __debugbreak();
        return const_cast<T &>(static_cast<const Optional &>(*this).GetRefData());
    }
    __forceinline void DestroyData() {
        if (!HasData() && bnet_impl_OnAssertFail(DAT_143037150, DAT_143037160, DAT_1430370d0, 342))
            __debugbreak();
        GetRefData().~T();
        m_hasData = false;
    }
public:
    ~Optional() {
        if (HasData())
            DestroyData();
    }
};
}

template<class T, bool Copyable = true> class Optional : public detail::Optional<T> {};

class UgcCreationInfo {
    _impl::FixedString<128> m_title;
    _impl::FixedString<512, true, false> m_description;
    bool m_notesSet;
    _impl::FixedString<256> m_notes;
    _impl::FixedVector<_impl::FixedString<64>, 40> m_categories;
    bool m_langSet;
    _impl::FixedString<50> m_lang;
    bool m_productNameSet;
    _impl::FixedString<128> m_productName;
    _impl::FixedVector<Platform, 10> m_platforms;
    _impl::FixedVector<_impl::FixedString<10>, 16> m_requiredMods;
    _impl::FixedVector<_impl::FixedString<32>, 16> m_requiredDlcs;
    Optional<bool> m_wip;
    Optional<bool> m_cc_isCreationClubContent;
    Optional<bool> m_isBundle;
    _impl::FixedString<96> m_cc_authorEmail;
public:
    ~UgcCreationInfo();
};

// src: PC_PDB_2019 0x1425918c0
UgcCreationInfo::~UgcCreationInfo() {}
}
}   // namespace f4m_1425918c0

// @f4 0x142591b90
// bnet::UgcEditInfo::~UgcEditInfo
#pragma push_macro("BNET_ASSERT")
namespace f4m_142591ba0 {
extern void (*DAT_1465a34c0)(void* block);
extern const char DAT_143037160[];   // assert message: "Optional did not have valid data, fix the implementation!"
extern const char DAT_1430370d0[];   // assert source file path (Optional.h)
bool bnet_impl_OnAssertFail(const char* expression, const char* message, const char* file, int line);

#define BNET_ASSERT(expr, line) if (!(expr)) { if (bnet_impl_OnAssertFail(#expr, DAT_143037160, DAT_1430370d0, line)) __debugbreak(); }

namespace bnet { namespace _impl {
    template <class T> class StdAllocator {
    public:
        void deallocate(T* block, unsigned __int64) { DAT_1465a34c0(block); }
    };
}}

namespace std {
    struct _Container_base0 {
        __declspec(dllimport) void _Orphan_all();
    };

    template <class T, class A> class vector : public _Container_base0 {
    public:
        ~vector() { _Tidy(); }
        void clear()
        {
            if (_Myfirst != _Mylast) {
                _Orphan_all();
                _Mylast = _Myfirst;
            }
        }
    private:
        void _Tidy()
        {
            if (_Myfirst != 0) {
                _Orphan_all();
                A().deallocate(_Myfirst, _Myend - _Myfirst);
                _Myfirst = 0;
                _Mylast = 0;
                _Myend = 0;
            }
        }
        T* _Myfirst;
        T* _Mylast;
        T* _Myend;
    };
}

namespace bnet {
    enum Platform {};

    namespace _impl {
        template <int N, bool B1, bool B2, class A>
        class FixedString {
            std::vector<char, A> m_heap;
            unsigned __int64 m_size;
            char m_storage[N];
        };

        template <class T, int N, bool B, class A>
        class FixedVector : private std::vector<T, A> {
        public:
            ~FixedVector();
        private:
            unsigned __int64 m_size;
            T m_storage[N];
        };

        template <>
        inline FixedVector<Platform, 10, true, StdAllocator<Platform> >::~FixedVector()
        {
            this->clear();
            m_size = 0;
        }
    }

    template <class T, bool B>
    class Optional {
    public:
        ~Optional() { if (HasData()) Reset(); }
        bool HasData() const { return m_hasData; }
        T& Get() { BNET_ASSERT(HasData(), 0x147); return m_value; }
        void Reset()
        {
            BNET_ASSERT(HasData(), 0x147);
            BNET_ASSERT(HasData(), 0x142);
            Get();
            m_hasData = false;
        }
    private:
        T m_value;
        bool m_hasData;
    };

    class UgcEditInfo {
    public:
        ~UgcEditInfo();
    private:
        typedef _impl::StdAllocator<char> CharAlloc;
        _impl::FixedString<128, true, true, CharAlloc> m_title;
        bool m_titleSet;
        _impl::FixedString<512, true, false, CharAlloc> m_description;
        bool m_descriptionSet;
        _impl::FixedVector<_impl::FixedString<64, true, true, CharAlloc>, 40, true, _impl::StdAllocator<_impl::FixedString<64, true, true, CharAlloc> > > m_categories;
        bool m_categoriesSet;
        _impl::FixedString<50, true, true, CharAlloc> m_language;
        bool m_languageSet;
        bool m_isPublic;
        bool m_isPublicSet;
        bool m_isPublished;
        bool m_isPublishedSet;
        _impl::FixedVector<_impl::FixedString<10, true, true, CharAlloc>, 16, true, _impl::StdAllocator<_impl::FixedString<10, true, true, CharAlloc> > > m_requiredMods;
        bool m_requiredModsSet;
        _impl::FixedVector<_impl::FixedString<128, true, true, CharAlloc>, 16, true, _impl::StdAllocator<_impl::FixedString<128, true, true, CharAlloc> > > m_requiredDlc;
        bool m_requiredDlcSet;
        _impl::FixedVector<Platform, 10, true, _impl::StdAllocator<Platform> > m_publicPlatforms;
        bool m_publicPlatformsSet;
        _impl::FixedVector<Platform, 10, true, _impl::StdAllocator<Platform> > m_privatePlatforms;
        bool m_privatePlatformsSet;
        Optional<bool, true> m_wip;
    };
}

// src: PC_PDB_2019 0x142591ba0
bnet::UgcEditInfo::~UgcEditInfo()
{
}
}   // namespace f4m_142591ba0
#pragma pop_macro("BNET_ASSERT")

// @f4 0x142591d70
// bnet::_detail::UgcFilterInfo::~UgcFilterInfo   ugcfilterinfo.h:118
namespace f4m_142591d80 {
extern bool bnet_impl_OnAssertFail(const char* expression, const char* function, const char* file, int line);
extern "C" const char DAT_143037160[];
extern "C" const char DAT_1430370d0[];
extern "C" void (*DAT_1465a34c0)(void*);
extern "C" void (*DAT_142c176f8)(std::_Container_base0*);

namespace bnet
{
namespace _impl
{
// src: PC_PDB_2019 0x14258a790
template <class T>
class StdAllocator : public std::allocator<T>
{
public:
    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    void deallocate(T* buffer, size_t)
    {
        DAT_1465a34c0(buffer);
    }
};

// src: reasoned from heap buffer ownership and iterator cleanup
template <class T, class Allocator>
class OverflowBuffer : private std::_Container_base0
{
public:
    ~OverflowBuffer()
    {
        if (m_begin != nullptr)
        {
            DAT_142c176f8(this);
            Allocator().deallocate(m_begin, m_capacityEnd - m_begin);
            m_begin = nullptr;
            m_end = nullptr;
            m_capacityEnd = nullptr;
        }
    }

private:
    T* m_begin;
    T* m_end;
    T* m_capacityEnd;
};

// src: PC_PDB_2019 0x14258e040
template <size_t Capacity, bool NullTerminate, bool AllowOverflow, class Allocator>
class FixedString
{
    OverflowBuffer<char, Allocator> m_dynamicBuffer;
    size_t m_size;
    char m_staticBuffer[Capacity];
};

// src: PC_PDB_2019 0x142590cf0
template <class T, size_t Capacity, bool AllowOverflow, class Allocator>
class FixedVector
{
public:
    ~FixedVector();

private:
    std::vector<T, Allocator> m_dynamicBuffer;
    size_t m_size;
    typename std::aligned_storage<sizeof(T) * Capacity, __alignof(T)>::type m_staticBuffer;
};
}

namespace detail
{
// src: PC_PDB_2019 0x142596590
template <class T>
class Optional
{
public:
    ~Optional()
    {
        if (HasData())
        {
            ValidateAccess();
            GetRefData().~T();
            m_hasData = false;
        }
    }

private:
    bool HasData() const
    {
        return m_hasData;
    }

    void ValidateAccess() const
    {
        if (!HasData() && bnet_impl_OnAssertFail("HasData()", DAT_143037160, DAT_1430370d0, 322))
            __debugbreak();
    }

    T& GetRefData()
    {
        ValidateAccess();
        if (!HasData() && bnet_impl_OnAssertFail("HasData()", DAT_143037160, DAT_1430370d0, 327))
            __debugbreak();

        return m_data;
    }

    T m_data;
    bool m_hasData;
};
}

// src: PC_PDB_2019 0x142591d80
template <class T, bool Enabled>
class Optional : public detail::Optional<T>
{
};

namespace _detail
{
// src: PC_PDB_2019 0x142591d80
class UgcFilterInfo
{
protected:
    ~UgcFilterInfo();

private:
    typedef _impl::StdAllocator<char> CharAllocator;
    typedef _impl::FixedString<64, true, true, CharAllocator> Category;
    typedef _impl::FixedString<128, true, true, CharAllocator> ContentString;

    _impl::FixedString<256, true, true, CharAllocator> m_searchText;
    _impl::FixedVector<Category, 40, true, _impl::StdAllocator<Category>> m_categories;
    ContentString m_contentName;
    ContentString m_franchise;
    _impl::FixedString<10, true, true, CharAllocator> m_platform;
    ContentString m_product;
    Optional<bool, true> m_creationClubContent;
    Optional<bool, true> m_creationClubStudioMods;
};
}
}

// src: PC_PDB_2019 0x142591d80
bnet::_detail::UgcFilterInfo::~UgcFilterInfo()
{
}
}   // namespace f4m_142591d80

// @f4 0x142591f60
// bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >::operator=   fixedstring.h:78
namespace f4m_142591f70 {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}
extern "C" void detail_FixedString_Append_5(void* dst, const char* s);
struct Str : std::_Container_base0 {
    char* ptr;
    char* unk8;
    size_t cap;
    size_t len;
    char buf[16];
    Str(const char* s);
};
Str::Str(const char* s) {
    len = 0;
    buf[0] = 0;
    _Orphan_all();
    unk8 = ptr;
    detail_FixedString_Append_5(this, s);
}
}   // namespace f4m_142591f70

// @f4 0x142591fb0
// bnet::_impl::FixedString<256,1,1,bnet::_impl::StdAllocator<char> >::operator=   fixedstring.h:78
namespace f4m_142591fc0 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector_142597200 : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor_142597200
{
	char* m_ptr;  // 00

	ByteCursor_142597200& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer_142591fc0
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer_142591fc0& impl_FixedString_op_assign(const char* a_string);
	void detail_FixedString_Append_6(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (detail_FixedString_Append_6); returns
// *this.
ByteBuffer_142591fc0& ByteBuffer_142591fc0::impl_FixedString_op_assign(const char* a_string)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	detail_FixedString_Append_6(a_string);
	return *this;
}
}   // namespace f4m_142591fc0

// @f4 0x142592000
// bnet::_impl::FixedString<512,1,0,bnet::_impl::StdAllocator<char> >::operator=   fixedstring.h:78
namespace f4m_142592010 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector_142597200 : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor_142597200
{
	char* m_ptr;  // 00

	ByteCursor_142597200& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer_142592010
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer_142592010& impl_FixedString_op_assign_2(const char* a_string);
	void detail_FixedString_Append_2(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (detail_FixedString_Append_2); returns
// *this.
ByteBuffer_142592010& ByteBuffer_142592010::impl_FixedString_op_assign_2(const char* a_string)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	detail_FixedString_Append_2(a_string);
	return *this;
}
}   // namespace f4m_142592010

// @f4 0x142592050
// bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >::operator=   fixedstring.h:78
namespace f4m_142592060 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector_142597200 : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor_142597200
{
	char* m_ptr;  // 00

	ByteCursor_142597200& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer_142592060
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer_142592060& impl_FixedString_op_assign_3(const char* a_string);
	void detail_FixedString_Append_4(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (detail_FixedString_Append_4); returns
// *this.
ByteBuffer_142592060& ByteBuffer_142592060::impl_FixedString_op_assign_3(const char* a_string)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	detail_FixedString_Append_4(a_string);
	return *this;
}
}   // namespace f4m_142592060

// @f4 0x1425920a0
// bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> >::operator=   fixedstring.h:78
namespace f4m_1425920b0 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector_142597200 : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor_142597200
{
	char* m_ptr;  // 00

	ByteCursor_142597200& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer_1425920b0
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer_1425920b0& impl_FixedString_op_assign_4(const char* a_string);
	void detail_FixedString_Append(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (detail_FixedString_Append); returns
// *this.
ByteBuffer_1425920b0& ByteBuffer_1425920b0::impl_FixedString_op_assign_4(const char* a_string)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	detail_FixedString_Append(a_string);
	return *this;
}
}   // namespace f4m_1425920b0

// @f4 0x1425920f0
// bnet::_impl::_detail::FixedString<char,10,1,1,bnet::_impl::StdAllocator<char> >::operator=   fixedstring.h:146
namespace f4m_142592100 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector_142597200 : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor_142597200
{
	char* m_ptr;  // 00

	ByteCursor_142597200& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer_142592100
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer_142592100& detail_FixedString_op_assign(const char* a_string);
	void detail_FixedString_Append_5(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (detail_FixedString_Append_5); returns
// *this.
ByteBuffer_142592100& ByteBuffer_142592100::detail_FixedString_op_assign(const char* a_string)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	detail_FixedString_Append_5(a_string);
	return *this;
}
}   // namespace f4m_142592100

// @f4 0x142592140
// bnet::_impl::_detail::FixedString<char,256,1,1,bnet::_impl::StdAllocator<char> >::operator=   fixedstring.h:146
namespace f4m_142592150 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector_142597200 : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor_142597200
{
	char* m_ptr;  // 00

	ByteCursor_142597200& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer_142592150
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer_142592150& detail_FixedString_op_assign_2(const char* a_string);
	void detail_FixedString_Append_6(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (detail_FixedString_Append_6); returns
// *this.
ByteBuffer_142592150& ByteBuffer_142592150::detail_FixedString_op_assign_2(const char* a_string)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	detail_FixedString_Append_6(a_string);
	return *this;
}
}   // namespace f4m_142592150

// @f4 0x142592190
// bnet::_impl::_detail::FixedString<char,512,1,0,bnet::_impl::StdAllocator<char> >::operator=   fixedstring.h:146
namespace f4m_1425921a0 {
// The game's STL orphaning hook, declared with its import name so the call goes through the IAT.
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}  // namespace std

// Appends a C string to the collection's text.  // src: callee at 0x142594780
void detail_FixedString_Append_2(void* self, const char* text);

// Collection with its array at the front and a trailing count and dirty flag.
struct FUN_1425921a0_T : std::_Container_base0 {
    void* first;    // 0x00
    void* last;     // 0x08
    void* end;      // 0x10
    size_t count;   // 0x18
    bool dirty;     // 0x20
};

// Clears the collection and appends the supplied text.  // src: reasoned name from callee and field layout
FUN_1425921a0_T* detail_FixedString_op_assign_3(FUN_1425921a0_T* self, const char* text) {
    size_t* countOut = &self->count;
    *countOut = 0;
    self->dirty = false;
    self->_Orphan_all();
    self->last = self->first;
    detail_FixedString_Append_2(self, text);
    return self;
}
}   // namespace f4m_1425921a0

// @f4 0x1425921e0
// bnet::_impl::_detail::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char> >::operator=   fixedstring.h:146
namespace f4m_1425921f0 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector_142597200 : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor_142597200
{
	char* m_ptr;  // 00

	ByteCursor_142597200& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer_1425921f0
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer_1425921f0& detail_FixedString_op_assign_4(const char* a_string);
	void detail_FixedString_Append_4(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (detail_FixedString_Append_4); returns
// *this.
ByteBuffer_1425921f0& ByteBuffer_1425921f0::detail_FixedString_op_assign_4(const char* a_string)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	detail_FixedString_Append_4(a_string);
	return *this;
}
}   // namespace f4m_1425921f0

// @f4 0x142592230
// bnet::_impl::_detail::FixedString<char,128,1,1,bnet::_impl::StdAllocator<char> >::operator=   fixedstring.h:146
namespace f4m_142592240 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector_142597200 : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor_142597200
{
	char* m_ptr;  // 00

	ByteCursor_142597200& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer_142592240
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer_142592240& detail_FixedString_op_assign_5(const char* a_string);
	void detail_FixedString_Append(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (detail_FixedString_Append); returns
// *this.
ByteBuffer_142592240& ByteBuffer_142592240::detail_FixedString_op_assign_5(const char* a_string)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	detail_FixedString_Append(a_string);
	return *this;
}
}   // namespace f4m_142592240

// @f4 0x142592280
// bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char   uniqueptr.h:212
namespace f4m_142592290 {
typedef void (*ReleaseFunc)(void*);

struct Handle
{
    void* object;
    ReleaseFunc release;
};

Handle* bnet_UniquePtr_op_assign(Handle* left, Handle* right)
{
    ReleaseFunc oldRightRelease = right->release;
    ReleaseFunc oldLeftRelease = left->release;
    left->release = oldRightRelease;

    void* oldRightObject = right->object;
    right->release = oldLeftRelease;
    void* oldLeftObject = left->object;
    left->object = oldRightObject;
    right->object = oldLeftObject;

    if (right->release != NULL)
        right->release(right->object);

    right->object = NULL;

    return left;
}
}   // namespace f4m_142592290

// @f4 0x1425922f0
// bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >::operator=   uniqueptr.h:212
namespace f4m_142592300 {
struct CallbackOwnedPointer142592300 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer142592300* MoveCallbackOwnedPointer_142592300(CallbackOwnedPointer142592300* destination, CallbackOwnedPointer142592300* source)
{
    const CallbackOwnedPointer142592300::Release sourceRelease = source->release;
    const CallbackOwnedPointer142592300::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer142592300::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142592300

// @f4 0x142592360
// bnet::UniquePtr<bnet::FileChunk>::operator=   uniqueptr.h:212
namespace f4m_142592370 {
struct CallbackOwnedPointer142592370 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer142592370* MoveCallbackOwnedPointer_142592370(CallbackOwnedPointer142592370* destination, CallbackOwnedPointer142592370* source)
{
    const CallbackOwnedPointer142592370::Release sourceRelease = source->release;
    const CallbackOwnedPointer142592370::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer142592370::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142592370

// @f4 0x1425923d0
// bnet::UniquePtr<bnet::UgcChunkUploadResult>::operator=   uniqueptr.h:212
namespace f4m_1425923e0 {
// An owned data pointer together with the routine that frees it.  src: reasoned from code
struct Owned {
    void* data;
    void (*release)(void*);
};

// Give the first object the second object's contents and free the first object's old data.  src: reasoned from code
Owned& takeOver(Owned& a, Owned& b) {
    void (*oldRelease)(void*) = a.release;
    a.release = b.release;
    b.release = oldRelease;
    void* oldData = a.data;
    a.data = b.data;
    b.data = oldData;
    if (b.release) {
        b.release(b.data);
        b.data = nullptr;
        return a;
    }
    b.data = nullptr;
    return a;
}
}   // namespace f4m_1425923e0

// @f4 0x142592440
// bnet::UniquePtr<bnet::UgcContent>::operator=   uniqueptr.h:212
namespace f4m_142592450 {
struct CallbackOwnedPointer142592450 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer142592450* MoveCallbackOwnedPointer_142592450(CallbackOwnedPointer142592450* destination, CallbackOwnedPointer142592450* source)
{
    const CallbackOwnedPointer142592450::Release sourceRelease = source->release;
    const CallbackOwnedPointer142592450::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer142592450::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142592450

// @f4 0x1425924b0
// bnet::UniquePtr<bnet::UgcCreationResult>::operator=   uniqueptr.h:212
namespace f4m_1425924c0 {
struct CallbackOwnedPointer1425924c0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1425924c0* MoveCallbackOwnedPointer_1425924c0(CallbackOwnedPointer1425924c0* destination, CallbackOwnedPointer1425924c0* source)
{
    const CallbackOwnedPointer1425924c0::Release sourceRelease = source->release;
    const CallbackOwnedPointer1425924c0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1425924c0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1425924c0

// @f4 0x142592520
// bnet::UniquePtr<bnet::UgcListCategoriesResult>::operator=   uniqueptr.h:212
namespace f4m_142592530 {
struct CallbackOwnedPointer142592530 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer142592530* MoveCallbackOwnedPointer_142592530(CallbackOwnedPointer142592530* destination, CallbackOwnedPointer142592530* source)
{
    const CallbackOwnedPointer142592530::Release sourceRelease = source->release;
    const CallbackOwnedPointer142592530::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer142592530::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142592530

// @f4 0x142592590
// bnet::UniquePtr<bnet::UgcPagedContentListResult>::operator=   uniqueptr.h:212
namespace f4m_1425925a0 {
struct CompletionContext
{
    typedef void (*Cleanup)(void* context);

    void* context;
    Cleanup cleanup;

    CompletionContext& bnet_UniquePtr_op_assign_2(CompletionContext&& incoming);
};

CompletionContext& CompletionContext::bnet_UniquePtr_op_assign_2(CompletionContext&& incoming)
{
    Cleanup previousCleanup = cleanup;
    cleanup = incoming.cleanup;
    void* nextContext = incoming.context;
    incoming.cleanup = previousCleanup;
    void* previousContext = context;
    context = nextContext;
    Cleanup release = incoming.cleanup;
    incoming.context = previousContext;
    if (release)
        release(previousContext);
    incoming.context = 0;
    return *this;
}
}   // namespace f4m_1425925a0

// @f4 0x142592600
// std::unique_ptr<unsigned char [0],std::default_delete<unsigned char [0]> >::operator=   memory:1517
namespace f4m_142592610 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct Holder_142592610
{
    void* data;

    Holder_142592610* std_unique_ptr_op_assign_2(Holder_142592610* other);
};

Holder_142592610* Holder_142592610::std_unique_ptr_op_assign_2(Holder_142592610* other)
{
    if (this != other)
    {
        void* incoming = other->data;
        other->data = 0;
        void* old = data;
        if (incoming != old)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(old, false);
            data = incoming;
        }
    }
    return this;
}
}   // namespace f4m_142592610

// @f4 0x142592680
// std::unique_ptr<BSStorage,std::default_delete<BSStorage> >::operator=   memory:1381
namespace f4m_142592690 {
struct _142592690_Base {
    virtual void* ScalarDtor(uint32_t flags) = 0;
};

struct _142592690_Ptr {
    _142592690_Base* p;

    // src: reasoned name
    _142592690_Ptr* __fastcall MoveAssign(_142592690_Ptr* rhs);
};

_142592690_Ptr* __fastcall _142592690_Ptr::MoveAssign(_142592690_Ptr* rhs) {
    if (this != rhs) {
        _142592690_Base* np = rhs->p;
        rhs->p = 0;
        _142592690_Base* cur = p;
        if (np != cur) {
            if (cur) {
                cur->ScalarDtor(1);
            }
            p = np;
        }
    }
    return this;
}
}   // namespace f4m_142592690

// @f4 0x1425926d0
// std::vector<char,bnet::_impl::StdAllocator<char> >::operator=   vector:803
namespace f4m_1425926e0 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_142c17800;
extern "C" void* DAT_1465a34c0;

struct Container_1425926e0 {
    void* first;
    void* last;
    void* end;
};

extern "C" Container_1425926e0* std_vector_op_assign(Container_1425926e0* self, Container_1425926e0* other)
{
    if (self != other) {
        if (self->first != nullptr) {
            reinterpret_cast<void(*)(Container_1425926e0*)>(DAT_142c176f8)(self);
            reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->first);
            self->first = nullptr;
            self->last = nullptr;
            self->end = nullptr;
        }
        reinterpret_cast<void(*)(Container_1425926e0*, Container_1425926e0*)>(DAT_142c17800)(self, other);
        self->first = other->first;
        self->last = other->last;
        self->end = other->end;
        other->first = nullptr;
        other->last = nullptr;
        other->end = nullptr;
    }
    return self;
}
}   // namespace f4m_1425926e0

// @f4 0x142592a10
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_142592a20 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apA, void* apB);
};

void std_Func_class_op_call(char* apThis, int aiA, void* apB)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2(&aiA, &apB);
}
}   // namespace f4m_142592a20

// @f4 0x142592a50
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_142592a60 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apA, void* apB);
};

void std_Func_class_op_call_2(char* apThis, int aiA, void* apB)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2(&aiA, &apB);
}
}   // namespace f4m_142592a60

// @f4 0x142592a90
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operato   functional:516
namespace f4m_142592aa0 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apA, void* apB);
};

void std_Func_class_op_call_3(char* apThis, int aiA, void* apB)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2(&aiA, &apB);
}
}   // namespace f4m_142592aa0

// @f4 0x142592ad0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:516
namespace f4m_142592ae0 {
// The callable behind a std::function: slot 2 invokes it with each argument by reference.
struct Callable_142592ae0
{
    virtual void unk00();
    virtual void unk01();
    virtual void Invoke(uint32_t& a, void*& b, void*& c); // slot 2
};

struct Function_142592ae0
{
    void std_Func_class_op_call_4(uint32_t a, void* b, void* c);

    uint8_t             unk00[0x18];
    Callable_142592ae0* impl; // 0x18
};

// std::function call operator: throws bad_function_call when empty.
void Function_142592ae0::std_Func_class_op_call_4(uint32_t a, void* b, void* c)
{
    if (!impl)
    {
        std::_Xbad_function_call();
    }
    impl->Invoke(a, b, c);
}
}   // namespace f4m_142592ae0

// @f4 0x142592b10
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:516
namespace f4m_142592b20 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apA, void* apB);
};

void std_Func_class_op_call_5(char* apThis, int aiA, void* apB)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2(&aiA, &apB);
}
}   // namespace f4m_142592b20

// @f4 0x142592b50
// std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &,enum BSPla   functional:1269
namespace f4m_142592b60 {
struct CallbackContext;
struct RequestData;
struct CallbackData;
struct CallbackResult;
struct CompletionData;

struct Callback
{
    typedef void (*Handler)(CallbackContext*, uint32_t, const RequestData*,
                            const CallbackData*, CallbackResult*, const CompletionData*);
    Handler invoke;
};

void std_Pmf_wrap_op_call(const Callback* callback, CallbackContext* context, uint32_t event,
                   const RequestData* request, const CallbackData* data,
                   CallbackResult* result, const CompletionData* completion)
{
    callback->invoke(context, event, request, data, result, completion);
}
}   // namespace f4m_142592b60

// @f4 0x142592ba0
// std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &,enum BSPlatform::BNetResult *,   functional:1269
namespace f4m_142592bb0 {
extern "C" void std_Pmf_wrap_op_call_2(void* self, void* a2, uint32_t a3, void* a4, void* a5, void* a6, void* a7)
{
    typedef void (*Fn)(void*, uint32_t, void*, void*, void*, void*);
    Fn fn = *reinterpret_cast<Fn*>(self);
    fn(a2, a3, a4, a5, a6, a7);
}
}   // namespace f4m_142592bb0

// @f4 0x142592bf0
// std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &,enum BSPlatform::BNetResult *,BSPlatform::BSUserContent *),voi   functional:1269
namespace f4m_142592c00 {
typedef void (*FUN_142592c00_Function)(void* first, uint32_t second, void* third, void* fourth, void* fifth, void* sixth);

struct FUN_142592c00_Callable {
    FUN_142592c00_Function function;
};

// Invokes the stored function with the arguments, dropping the callable itself.
void std_Pmf_wrap_op_call_3(FUN_142592c00_Callable* callable, void* first, uint32_t second, void* third, void* fourth, void* fifth, void* sixth)
{
    callable->function(first, second, third, fourth, fifth, sixth);
}
}   // namespace f4m_142592c00

// @f4 0x142592c40
// std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,enum BSPlatform::BNetResult *),void,BSPlatform::BSModsManager,enum BSPlatform::BNetResult,unsign   functional:1269
namespace f4m_142592c50 {
struct Dispatcher
{
    void (*invoke)(void* context, uint32_t value, void* data, void* extra);
};

void std_Pmf_wrap_op_call_4(Dispatcher* object, void* context, uint32_t value, void* data, void* extra)
{
    object->invoke(context, value, data, extra);
}
}   // namespace f4m_142592c50

// @f4 0x142592c70
// std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,char const *,enum BSPlatform::BNetResult *),void,BSPlatform::BSModsManager,enum BSPlatform::BNet   functional:1269
namespace f4m_142592c80 {
struct DispatchObject_142592c80
{
    void (*handler)(void* target, int index, void* arg4, void* arg5, void* arg6);  
};

void std_Pmf_wrap_op_call_5(DispatchObject_142592c80* self, void* target, int index, void* arg4, void* arg5, void* arg6)
{
    self->handler(target, index, arg4, arg5, arg6);
}
}   // namespace f4m_142592c80

// @f4 0x142592cb0
// std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,char const *,enum BSPlatform::BNetResult *,BSStringT<char,-1,DynamicMemoryManagementPol> *),void   functional:1269
namespace f4m_142592cc0 {
// Holds a callback invoked with the six arguments following the holder pointer.
struct Callback_142592cc0 {
    void* fn;
};

// Forwards args 2-7 of the call to the callback stored at offset 0 of the holder.
int std_Pmf_wrap_op_call_6(Callback_142592cc0* self, void* a, int b, void* c,
                  void* h, void* i, void* j) {
    typedef int (*Fn)(void* a, int b, void* c, void* h, void* i, void* j);
    return ((Fn)self->fn)(a, b, c, h, i, j);
}
}   // namespace f4m_142592cc0

// @f4 0x142592d80
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> >::`scalar deleting destructor'
namespace f4m_142592d90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor_5(void*, int);

void* BSPlatform_BSAsyncRequest_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSPlatform_BSAsyncRequest_dtor_5(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142592d90

// @f4 0x142592de0
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &)> >::`scalar de
namespace f4m_142592df0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor(void*, int);

void* BSPlatform_BSAsyncRequest_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    BSPlatform_BSAsyncRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142592df0

// @f4 0x142592e40
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &)> >::`scalar deleting destructor'
namespace f4m_142592e50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor_2(void*, int);

void* BSPlatform_BSAsyncRequest_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    BSPlatform_BSAsyncRequest_dtor_2(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142592e50

// @f4 0x142592ea0
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &)> >::`scalar deleting destructor'
namespace f4m_142592eb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor_3(void*, int);

void* BSPlatform_BSAsyncRequest_scalar_deleting_destructor_4(void* apArg1, int apArg2)
{
    BSPlatform_BSAsyncRequest_dtor_3(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142592eb0

// @f4 0x142592f00
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)> >::`scalar deleting destructor'
namespace f4m_142592f10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor_4(void*, int);

void* BSPlatform_BSAsyncRequest_scalar_deleting_destructor_5(void* apArg1, int apArg2)
{
    BSPlatform_BSAsyncRequest_dtor_4(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142592f10

// @f4 0x142592f60
// bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>::`scalar deleting destructor'
namespace f4m_142592f70 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace bnet
{
    // src: RTTI
    class BaseCallback
    {
    public:
        virtual ~BaseCallback() {}

        BaseCallback* bnet_Callback_scalar_deleting_destructor(uint32_t flags);
    };

    // Deleting destructor: runs the destructor and frees the callback when bit 0 is set.
    BaseCallback* BaseCallback::bnet_Callback_scalar_deleting_destructor(uint32_t flags)
    {
        this->BaseCallback::~BaseCallback();
        if (flags & 1)
        {
            MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
        }
        return this;
    }
}
}   // namespace f4m_142592f70

// @f4 0x142592fb0
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::St
namespace f4m_142592fc0 {
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> > > > const>,bnet::HttpResponseInfo>::scalar deleting destructor
// The deleting destructor is generated by the compiler from the class, so the class is written out.

class MemoryManager {
protected:
    static void UpdateInitState(char* state, unsigned int* flags);
    friend void operator delete(void* memory);

public:
    void Deallocate(void* memory, bool aligned);
};

extern "C" unsigned int DAT_1438cce00;    // MemoryManager::FlagsMemoryManager
extern "C" MemoryManager DAT_1438cc980;   // the memory manager object

// The engine's operator delete, inlined into every deleting destructor.
inline void operator delete(void* memory) {
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

namespace bnet {
namespace _impl {
template <class T>
class StdAllocator {};

template <int N, int M, int K, class TAllocator>
class FixedString {};

template <class T, int N, int M, class TAllocator>
class FixedVector {};
}  // namespace _impl

class HttpResponseInfo {};

class BaseCallback {
public:
    virtual ~BaseCallback() {}
    void* m_unknown08;
    void* m_unknown10;
};

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_deleter(0) {}
    ~UniquePtr() {
        if (m_deleter != 0)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
    T* m_ptr;
    void (*m_deleter)(T*);
};

template <class T, class U>
class Callback : public BaseCallback {
public:
    virtual ~Callback() {}
    T m_value;
    U m_info;
};

}  // namespace bnet

// Force the class template's virtual functions and vtable to be emitted.
template class bnet::Callback<
    bnet::UniquePtr<const bnet::_impl::FixedVector<
        bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> >,
        16, 1,
        bnet::_impl::StdAllocator<
            bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > > > >,
    bnet::HttpResponseInfo>;
}   // namespace f4m_142592fc0

// @f4 0x142593e70
// BSPlatform::BSAsyncRequestBase::`scalar deleting destructor'
namespace f4m_142593e80 {
extern char DAT_1438cc980[];                                  // MemoryManager::cbuffer (PC_PDB_2019 data name)
extern unsigned int DAT_1438cce00;                            // MemoryManager::uiinitFence
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitFence); // MemoryManager::UpdateInitState

inline MemoryManager& QMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

inline void __cdecl operator delete(void* apMemory) throw() { QMemoryManager().Deallocate(apMemory, false); }

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pString;
};

namespace bnet
{
    enum BNetError
    {
        BNET_ERROR_NONE
    };

    namespace _impl
    {
        class AsyncOperation;

        template <class T, class E>
        class Observable;

        template <class T_Observable>
        class Observer
        {
        public:
            ~Observer() { Release(); }
            void Release();

            T_Observable* pObservable;
        };
    }

    class AsyncOperationProxy
    {
    public:
        _impl::Observer<_impl::Observable<_impl::AsyncOperation, BNetError> > kObserver;  // 00
        uint64_t uiUnk08;
        uint64_t uiUnk10;
        uint64_t uiUnk18;
    };
}

namespace BSPlatform
{
    class BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequestBase() {}

        void* BSPlatform_BSAsyncRequestBase_scalar_deleting_destructor(unsigned int auiFlags);

        bnet::AsyncOperationProxy asyncProxy;  // 08
        __int64 iCreateTime;                   // 28
        BSFixedString sName;                   // 30
        unsigned int uNameCrc32;               // 38
    };
}

// src: PC_PDB_2019 0x142593e80
// Q14: BSPlatform::BSAsyncRequestBase::`scalar deleting destructor' (compiler-generated), written by hand
void* BSPlatform::BSAsyncRequestBase::BSPlatform_BSAsyncRequestBase_scalar_deleting_destructor(unsigned int auiFlags)
{
    this->BSAsyncRequestBase::~BSAsyncRequestBase();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142593e80

// @f4 0x142594060
// bnet::UgcEditInfo::AddCategory   ugceditinfo.h:293
namespace f4m_142594070 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

extern void (*DAT_1465a34c0)(void*);

// The heap half of the string: frees its block when anything after it fails.
struct CharBlock_FUN_142591640 : std::_Container_base0
{
    CharBlock_FUN_142591640() : m_begin(0), m_end(0), m_limit(0) {}
    ~CharBlock_FUN_142591640()
    {
        if (m_begin)
        {
            _Orphan_all();
            DAT_1465a34c0(m_begin);
        }
    }
    void Clear()
    {
        _Orphan_all();
        m_end = m_begin;
    }

    char* m_begin;
    char* m_end;
    char* m_limit;
};

namespace bnet
{
	enum LoggerSeverity
	{
		kSeverityError = 4
	};

	class BdkMemoryLogT;

	struct Logger
	{
		template <class T>
		static void Log(LoggerSeverity a_severity, const char* a_tag, ...);
	};

namespace _impl
{
template <class T>
class StdAllocator
{
public:
    StdAllocator() {}
};
}
}

struct LoggerState_1438b09d4
{
	int unk00;
	int unk04;
};

extern void* bnet_Logger_s_logFct;
extern const char DAT_1430383c0[];
extern LoggerState_1438b09d4 bnet_Logger_s_minSeverity;
unsigned long long impl_StringUtil_CodePointLength(const char* a_text);
extern void (*DAT_1465a34c0)(void*);

namespace bnet
{
namespace _impl
{
namespace _detail
{
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    CharBlock_FUN_142591640 m_block;
    unsigned long long m_length;
    C m_buffer[N];

    FixedString(const C* apData) : m_length(0)
    {
        m_buffer[0] = 0;
        m_block.Clear();
        if (apData == 0) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity.unk00 <= 4 && bnet_Logger_s_minSeverity.unk04 >= 0)
                bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kSeverityError, DAT_1430383c0, "Appending FixedString with nullptr");
        } else {
            Append(apData, impl_StringUtil_CodePointLength(apData));
        }
    }

    ~FixedString() {}

private:
    void Append(const C* apData, size_t auiCount);
};
}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
public:
    FixedString(const char* apData) : _detail::FixedString<char, N, A, B, Alloc>(apData) {}
    ~FixedString() {}
};

template <class T, int N, int A, class Alloc>
class FixedVector
{
public:
    char* m_first;
    char* m_last;
    char* m_end;
    unsigned __int64 m_size;
    unsigned char m_buffer[N * sizeof(T)];

    void push_back(T&& arValue);
};
}

class UgcEditInfo
{
public:
    _impl::FixedString<128, 1, 1, _impl::StdAllocator<char> > m_title;
    bool m_titleSet;
    _impl::FixedString<512, 1, 0, _impl::StdAllocator<char> > m_description;
    bool m_descriptionSet;
    _impl::FixedVector<_impl::FixedString<64, 1, 1, _impl::StdAllocator<char> >, 40, 1, _impl::StdAllocator<_impl::FixedString<64, 1, 1, _impl::StdAllocator<char> > > > m_categories;
    bool m_categoriesSet;

    void bnet_UgcEditInfo_AddCategory(const char* category);
};
}

void bnet::UgcEditInfo::bnet_UgcEditInfo_AddCategory(const char* category)
{
    m_categories.push_back(_impl::FixedString<64, 1, 1, _impl::StdAllocator<char> >(category));
    m_categoriesSet = true;
}
}   // namespace f4m_142594070

// @f4 0x142594140
// bnet::_detail::UgcFilterInfo::AddCategory   ugcfilterinfo.h:144
namespace f4m_142594150 {
namespace std
{
struct _Container_base0
{
    __declspec(dllimport) void _Orphan_all();
};
}

extern void (*DAT_1465a34c0)(char*);

// The heap half of the string: frees its block when anything after it fails.
struct CharBlock_FUN_142591640 : std::_Container_base0
{
    CharBlock_FUN_142591640() : m_begin(0), m_end(0), m_limit(0) {}
    ~CharBlock_FUN_142591640()
    {
        if (m_begin)
        {
            _Orphan_all();
            DAT_1465a34c0(m_begin);
        }
    }
    void Clear()
    {
        _Orphan_all();
        m_end = m_begin;
    }

    char* m_begin;
    char* m_end;
    char* m_limit;
};

namespace bnet
{
namespace _impl
{
template<class T> class StdAllocator;
namespace _detail
{
// Layout from Append (0x142594c00): heap vector at 0x00, length at 0x18, inline text at 0x20.
// Field names, Assign and ClearBuffer are inferred names.
template<class Char, int Capacity, bool AllowOverflow, bool NullTerminate, class Allocator>
class FixedString
{
public:
    FixedString() : m_length(0)
    {
        m_buffer[0] = 0;
        m_block.Clear();
    }

    ~FixedString() {}

    void Assign(const Char* value)
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_block.Clear();
        Append(value);
    }

private:
    void Append(const Char* value);

    CharBlock_FUN_142591640 m_block;
    size_t m_length;          // characters in m_buffer (Append keeps it)
    Char m_buffer[Capacity];  // inline text, used while m_limit == m_begin
};
}

template<int Capacity, bool AllowOverflow, bool NullTerminate, class Allocator>
class FixedString : public _detail::FixedString<char, Capacity, AllowOverflow, NullTerminate, Allocator>
{
};

template<class T, int N, bool B, class A>
class FixedVector
{
public:
    bool UsesHeap() const { return pFirst != pLast; }
    T& back() { return UsesHeap() ? pFirst[uiSize - 1] : ((T*)aStorage)[uiSize - 1]; }

    void push_back(T&& arValue);

    T* pFirst;
    T* pLast;
    T* pEnd;
    uint64_t uiSize;
    char aStorage[N * sizeof(T)];   // inline storage for the first N items
};
}

namespace _detail
{
class UgcFilterInfo
{
public:
    void AddCategory(const char* category);

private:
    typedef _impl::FixedString<64, true, true, _impl::StdAllocator<char> > Category;
    typedef _impl::FixedVector<Category, 40, true, _impl::StdAllocator<Category> > Categories;

    _impl::FixedString<256, true, true, _impl::StdAllocator<char> > m_searchText;
    Categories m_categories;
};

// src: PC_PDB_2019 0x142594150
void UgcFilterInfo::AddCategory(const char* category)
{
    m_categories.push_back(Category());
    m_categories.back().Assign(category);
}
}
}
}   // namespace f4m_142594150

// @f4 0x142594220
// bnet::UgcEditInfo::AddPublicPlatform   ugceditinfo.h:155
namespace f4m_142594230 {
struct ArrayList_142594230
{
    uint8_t* begin;                   
    uint8_t* end;                     
    uint8_t* capacity;                
    union
    {
        uint64_t count;               
        struct
        {
            uint32_t countLow;        
            uint32_t slots[11];       
        } storage;
    };
};

struct Owner_142594230
{
    uint8_t unk00[0x1fa8];            
    ArrayList_142594230 list;         
    uint8_t changed;                  
};

void impl_FixedVector_CopyStaticToDynamic(ArrayList_142594230* list, uint64_t count);
void std_vector_push_back(ArrayList_142594230* list, uint32_t* value);

void bnet_UgcEditInfo_AddPublicPlatform(Owner_142594230* owner, uint32_t value)
{
    ArrayList_142594230* list = &owner->list;

    if (list->begin == list->end)
    {
        uint64_t index = list->count + 1;
        if (index > 10)
            impl_FixedVector_CopyStaticToDynamic(list, index);
        else
        {
            uint32_t* slot = &list->storage.slots[index];
            if (slot != 0)
                *slot = value;
            ++list->count;
            owner->changed = 1;
            return;
        }
    }

    std_vector_push_back(list, &value);
    list->count = (list->end - list->begin) >> 2;
    owner->changed = 1;
}
}   // namespace f4m_142594230

// @f4 0x1425942b0
// bnet::_impl::_detail::FixedString<char,10,1,1,bnet::_impl::StdAllocator<char> >::Append   fixedstring.h:562
namespace f4m_1425942c0 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
size_t impl_StringUtil_CodePointLength(const char* str);
void detail_FixedString_Append_7(void* self, const char* src, size_t count);
}

void detail_FixedString_Append_5(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = impl_StringUtil_CodePointLength(src);
    detail_FixedString_Append_7(self, src, len);
}
}   // namespace f4m_1425942c0

// @f4 0x142594320
// bnet::_impl::_detail::FixedString<char,10,1,1,bnet::_impl::StdAllocator<char> >::Append   fixedstring.h:573
namespace f4m_142594330 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
void std_vector_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 9;
    }

    void detail_FixedString_Append_7(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[16];
};

void FixedString::detail_FixedString_Append_7(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_142594330

// @f4 0x142594510
// bnet::_impl::_detail::FixedString<char,256,1,1,bnet::_impl::StdAllocator<char> >::Append   fixedstring.h:562
namespace f4m_142594520 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
size_t impl_StringUtil_CodePointLength(const char* str);
void detail_FixedString_Append_8(void* self, const char* src, size_t count);
}

void detail_FixedString_Append_6(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = impl_StringUtil_CodePointLength(src);
    detail_FixedString_Append_8(self, src, len);
}
}   // namespace f4m_142594520

// @f4 0x142594580
// bnet::_impl::_detail::FixedString<char,256,1,1,bnet::_impl::StdAllocator<char> >::Append   fixedstring.h:573
namespace f4m_142594590 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
void std_vector_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 255;
    }

    void detail_FixedString_Append_8(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[256];
};

void FixedString::detail_FixedString_Append_8(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_142594590

// @f4 0x142594770
// bnet::_impl::_detail::FixedString<char,512,1,0,bnet::_impl::StdAllocator<char> >::Append   fixedstring.h:562
namespace f4m_142594780 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
size_t impl_StringUtil_CodePointLength(const char* str);
void detail_FixedString_Append_9(void* self, const char* src, size_t count);
}

void detail_FixedString_Append_2(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = impl_StringUtil_CodePointLength(src);
    detail_FixedString_Append_9(self, src, len);
}
}   // namespace f4m_142594780

// @f4 0x142594920
// bnet::_impl::_detail::FixedString<char,50,1,1,bnet::_impl::StdAllocator<char> >::Append   fixedstring.h:562
namespace f4m_142594930 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
size_t impl_StringUtil_CodePointLength(const char* str);
void detail_FixedString_Append_10(void* self, const char* src, size_t count);
}

void detail_FixedString_Append_3(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = impl_StringUtil_CodePointLength(src);
    detail_FixedString_Append_10(self, src, len);
}
}   // namespace f4m_142594930

// @f4 0x142594990
// bnet::_impl::_detail::FixedString<char,50,1,1,bnet::_impl::StdAllocator<char> >::Append   fixedstring.h:573
namespace f4m_1425949a0 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
void std_vector_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 49;
    }

    void detail_FixedString_Append_10(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[50];
};

void FixedString::detail_FixedString_Append_10(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1425949a0

// @f4 0x142594b80
// bnet::_impl::_detail::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char> >::Append   fixedstring.h:562
namespace f4m_142594b90 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
size_t impl_StringUtil_CodePointLength(const char* str);
void detail_FixedString_Append_11(void* self, const char* src, size_t count);
}

void detail_FixedString_Append_4(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = impl_StringUtil_CodePointLength(src);
    detail_FixedString_Append_11(self, src, len);
}
}   // namespace f4m_142594b90

// @f4 0x142594bf0
// bnet::_impl::_detail::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char> >::Append   fixedstring.h:573
namespace f4m_142594c00 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
void std_vector_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 63;
    }

    void detail_FixedString_Append_11(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[64];
};

void FixedString::detail_FixedString_Append_11(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_142594c00

// @f4 0x142594de0
// bnet::_impl::_detail::FixedString<char,128,1,1,bnet::_impl::StdAllocator<char> >::Append   fixedstring.h:562
namespace f4m_142594df0 {
struct FixedString;
struct StringLog;
extern StringLog* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];

size_t impl_StringUtil_CodePointLength(const char* text);
void detail_FixedString_Append_12(FixedString* destination, const char* text, size_t length);
void bnet_Logger_Log(int32_t level, const char* category, const char* message, ...);

void detail_FixedString_Append(FixedString* destination, const char* suffix)
{
    if (!suffix)
    {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
            bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
    }
    else
    {
        const size_t length = impl_StringUtil_CodePointLength(suffix);
        detail_FixedString_Append_12(destination, suffix, length);
    }
}
}   // namespace f4m_142594df0

// @f4 0x142594e50
// bnet::_impl::_detail::FixedString<char,128,1,1,bnet::_impl::StdAllocator<char> >::Append   fixedstring.h:573
namespace f4m_142594e60 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
void std_vector_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 127;
    }

    void detail_FixedString_Append_12(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[128];
};

void FixedString::detail_FixedString_Append_12(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_142594e60

// @f4 0x1425951c0
// bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>::BaseClone   callback.h:112
namespace f4m_1425951d0 {
// src: PC_PDB_2019 0x1425951d0

namespace bnet_std {
    struct void_t {};
}

namespace bnet {

class HttpResponseInfo {
    uint8_t pad[0x428];
};

class BNetError {
    uint8_t pad[8];
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(void*);

    template <class U>
    UniquePtr(UniquePtr<U>&& other)
        : m_ptr(other.m_ptr)
        , m_deleter(other.m_deleter) {
        other.m_ptr = nullptr;
        other.m_deleter = nullptr;
    }

    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
    }

    T* m_ptr;
    Deleter m_deleter;
};

class BaseCallback {
public:
    virtual ~BaseCallback();
    virtual void Slot1();
    virtual UniquePtr<BaseCallback> BaseClone() const = 0;
    virtual void Slot3();
};

template <class T, class U>
class Callback : public BaseCallback {
public:
    virtual UniquePtr<BaseCallback> BaseClone() const;
    virtual UniquePtr<Callback<T, U>> Clone() const = 0;

    uint64_t m_operationId;
    bool m_dataSet;
    T m_data;
    BNetError m_error;
    U m_status;
};

template <class T, class U>
UniquePtr<BaseCallback> Callback<T, U>::BaseClone() const {
    return Clone();
}

template UniquePtr<BaseCallback> Callback<bnet_std::void_t, HttpResponseInfo>::BaseClone() const;

} // namespace bnet
}   // namespace f4m_1425951d0

// @f4 0x142595230
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::St   callback.h:112
namespace f4m_142595240 {
// src: PC_PDB_2019 0x142595240

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_142595240 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_142595240> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_142595240::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_142595240

// @f4 0x1425952a0
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>::BaseClone   callback.h:112
namespace f4m_1425952b0 {
// src: PC_PDB_2019 0x1425952b0

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_1425952b0 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1425952b0> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1425952b0::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1425952b0

// @f4 0x142595310
// bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>::BaseClone   callback.h:112
namespace f4m_142595320 {
// src: PC_PDB_2019 0x142595320

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_142595320 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_142595320> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_142595320::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_142595320

// @f4 0x142595380
// bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>::BaseClone   callback.h:112
namespace f4m_142595390 {
// src: PC_PDB_2019 0x142595390

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_142595390 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_142595390> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_142595390::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_142595390

// @f4 0x1425953f0
// bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>::BaseClone   callback.h:112
namespace f4m_142595400 {
// src: PC_PDB_2019 0x142595400

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_142595400 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_142595400> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_142595400::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_142595400

// @f4 0x142595460
// bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>::BaseClone   callback.h:112
namespace f4m_142595470 {
// src: PC_PDB_2019 0x142595470

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_142595470 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_142595470> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_142595470::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_142595470

// @f4 0x1425954d0
// bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>::BaseClone   callback.h:112
namespace f4m_1425954e0 {
// src: PC_PDB_2019 0x1425954e0

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_1425954e0 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1425954e0> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1425954e0::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1425954e0

// @f4 0x142595540
// bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>::BaseClone   callback.h:112
namespace f4m_142595550 {
// src: PC_PDB_2019 0x142595550

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_142595550 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_142595550> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_142595550::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_142595550

// @f4 0x1425955b0
// bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::Call   callbackbind.h:59
namespace f4m_1425955c0 {
bool bnet_impl_OnAssertFail(const char* apExpression, const char* apMessage, const char* apFile, int aiLine);

namespace BSPlatform { class BSModsManager; }

struct ModsCallbackBind
{
    void* vtable;
    int64_t iOperationId;
    char cPad10;
    char kResult[7];
    void* pUserData;
    char kResponse[0x448 - 0x20];
    BSPlatform::BSModsManager* pTarget;
    void (*pfnCallback)(BSPlatform::BSModsManager* apTarget, int64_t aiOperationId, const char* apResult, void* apUserData, const char* apResponse);

    void bnet_CallbackBind_Call();
};

void ModsCallbackBind::bnet_CallbackBind_Call()
{
    if (iOperationId == -1)
    {
        if (bnet_impl_OnAssertFail("this->GetOperationId() != INVALID_OPERATION_ID", "OperationId not set.", "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/CallbackBind.h", 0x3c))
            __debugbreak();
    }
    pfnCallback(pTarget, iOperationId, kResult, pUserData, kResponse);
}
}   // namespace f4m_1425955c0

// @f4 0x142595610
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,   callbackbind.h:59
namespace f4m_142595620 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_142595620 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_142595620() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_142595620() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_142595620 {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x142595620
void CallbackBind_142595620::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_142595620 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_142595620

// @f4 0x1425956d0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::Cal   callbackbind.h:59
namespace f4m_1425956e0 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425956e0 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425956e0() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425956e0() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425956e0 {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425956e0
void CallbackBind_1425956e0::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425956e0 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425956e0

// @f4 0x142595790
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::Call   callbackbind.h:59
namespace f4m_1425957a0 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425957a0 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425957a0() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425957a0() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425957a0 {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425957a0
void CallbackBind_1425957a0::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425957a0 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425957a0

// @f4 0x142595850
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::Call   callbackbind.h:59
namespace f4m_142595860 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_142595860 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_142595860() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_142595860() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_142595860 {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x142595860
void CallbackBind_142595860::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_142595860 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_142595860

// @f4 0x142595910
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::Call   callbackbind.h:59
namespace f4m_142595920 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_142595920 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_142595920() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_142595920() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_142595920 {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x142595920
void CallbackBind_142595920::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_142595920 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_142595920

// @f4 0x1425959d0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::Call   callbackbind.h:59
namespace f4m_1425959e0 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425959e0 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425959e0() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425959e0() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425959e0 {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425959e0
void CallbackBind_1425959e0::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425959e0 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425959e0

// @f4 0x142595a90
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::Call   callbackbind.h:59
namespace f4m_142595aa0 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_142595aa0 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_142595aa0() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_142595aa0() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_142595aa0 {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x142595aa0
void CallbackBind_142595aa0::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_142595aa0 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_142595aa0

// @f4 0x142595b50
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::Call   callbackbind.h:59
namespace f4m_142595b60 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_142595b60 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_142595b60() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_142595b60() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_142595b60 {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x142595b60
void CallbackBind_142595b60::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_142595b60 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_142595b60

// @f4 0x142595c10
// bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> > > >::ClearSt   fixedvector.h:635
namespace f4m_142595c20 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// The release hook the vectors' storage goes back through (a global function pointer).
typedef void (*FreeHook_142595c20)(void* a_block);
extern FreeHook_142595c20 DAT_1465a34c0;

// A vector laid out as the runtime's vector: first, last, end of storage.
struct HookVector_142595c20 : std::_Container_base0
{
	void** m_first;  // 00
	void** m_last;   // 08
	void** m_end;    // 10

	void Tidy()
	{
		if (m_first) {
			_Orphan_all();
			DAT_1465a34c0(m_first);
			m_first = 0;
			m_last = 0;
			m_end = 0;
		}
	}
};

// One entry: a vector and three more words.
struct Entry_142595c20
{
	HookVector_142595c20 m_vector;  // 00
	void* m_unk18;                  // 18
	void* m_unk20;                  // 20
	void* m_unk28;                  // 28
};

// A count of entries followed by the entries themselves (the capacity is not known here).
struct EntryTable_142595c20
{
	void* m_unk00;                  // 00
	void* m_unk08;                  // 08
	void* m_unk10;                  // 10
	unsigned long long m_count;     // 18
	Entry_142595c20 m_entries[1];   // 20

	void impl_FixedVector_ClearStaticBuffer();
};

// Frees every entry's vector storage (the count is left as it is).
void EntryTable_142595c20::impl_FixedVector_ClearStaticBuffer()
{
	for (unsigned long long i = 0; i < m_count; ++i)
		m_entries[i].m_vector.Tidy();
}
}   // namespace f4m_142595c20

// @f4 0x142595c80
// bnet::_impl::FixedVector<bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> > > >::ClearSt   fixedvector.h:635
namespace f4m_142595c90 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Cls_142595c90 {
    uint8_t unk00[0x18];
    uint64_t count;
    uint8_t unk20[0x40];
};

struct Sub_142595c90 {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void impl_FixedVector_ClearStaticBuffer_2(Cls_142595c90* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x20;
        do {
            Sub_142595c90* sub = reinterpret_cast<Sub_142595c90*>(p);
            if (sub->ptr != nullptr) {
                reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(sub);
                reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(sub->ptr);
                sub->ptr = nullptr;
                sub->unk08 = 0;
                sub->unk10 = 0;
            }
            ++i;
            p += 0x40;
        } while (i < self->count);
    }
}
}   // namespace f4m_142595c90

// @f4 0x142595cf0
// bnet::_impl::FixedVector<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >,40,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > > >::ClearSt   fixedvector.h:635
namespace f4m_142595d00 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// The release hook the vectors' storage goes back through (a global function pointer).
typedef void (*FreeHook_142595c20)(void* a_block);
extern FreeHook_142595c20 DAT_1465a34c0;

// A vector laid out as the runtime's vector: first, last, end of storage.
struct HookVector_142595c20 : std::_Container_base0
{
	void** m_first;  // 00
	void** m_last;   // 08
	void** m_end;    // 10

	void Tidy()
	{
		if (m_first) {
			_Orphan_all();
			DAT_1465a34c0(m_first);
			m_first = 0;
			m_last = 0;
			m_end = 0;
		}
	}
};

// One entry: a vector and nine more words.
struct Entry_142595d00
{
	HookVector_142595c20 m_vector;  // 00
	void* m_unk18;                  // 18
	void* m_unk20;                  // 20
	void* m_unk28;                  // 28
	void* m_unk30;                  // 30
	void* m_unk38;                  // 38
	void* m_unk40;                  // 40
	void* m_unk48;                  // 48
	void* m_unk50;                  // 50
	void* m_unk58;                  // 58
};

// A count of entries followed by the entries themselves (the capacity is not known here).
struct EntryTable_142595d00
{
	void* m_unk00;                  // 00
	void* m_unk08;                  // 08
	void* m_unk10;                  // 10
	unsigned long long m_count;     // 18
	Entry_142595d00 m_entries[1];   // 20

	void impl_FixedVector_ClearStaticBuffer_4();
};

// Frees every entry's vector storage (the count is left as it is).
void EntryTable_142595d00::impl_FixedVector_ClearStaticBuffer_4()
{
	for (unsigned long long i = 0; i < m_count; ++i)
		m_entries[i].m_vector.Tidy();
}
}   // namespace f4m_142595d00

// @f4 0x142595d60
// bnet::_impl::FixedVector<bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> > > >::Clear   fixedvector.h:635
namespace f4m_142595d70 {
// Frees the buffer of the vector at the start of every entry (through the module's free hook) and leaves each vector
// empty.

extern void (*DAT_1465a34c0)(void* a_memory);  // free hook

namespace std
{
	// The C++ runtime's container base as the game links it: _Orphan_all comes from the runtime DLL.
	struct __declspec(dllimport) _Container_base0
	{
		void _Orphan_all();
	};
}

// The storage part of a std::vector with the module's allocator.
struct HookedVector : std::_Container_base0
{
	void Tidy()
	{
		if (first) {
			_Orphan_all();
			DAT_1465a34c0(first);
			first = 0;
			last = 0;
			end = 0;
		}
	}

	void* first;  // 00
	void* last;   // 08
	void* end;    // 10
};

struct VectorEntry
{
	HookedVector values;  // 00
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	uint64_t unk90;  // 90
	uint64_t unk98;  // 98
};

struct VectorEntryTable
{
	void impl_FixedVector_ClearStaticBuffer_3();

	uint64_t unk00;          // 00
	uint64_t unk08;          // 08
	uint64_t unk10;          // 10
	uint64_t count;          // 18
	VectorEntry entries[1];  // 20 (count entries)
};

void VectorEntryTable::impl_FixedVector_ClearStaticBuffer_3()
{
	for (uint64_t i = 0; i < count; ++i)
		entries[i].values.Tidy();
}
}   // namespace f4m_142595d70

// @f4 0x142595de0
// bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::Clone   callbackbind.h:68
namespace f4m_142595df0 {
class CallbackBind_142595df0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142595df0Ptr
{
public:
    ~CallbackBind_142595df0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142595df0* m_ptr;
    void (*m_deleter)(CallbackBind_142595df0*);
};

CallbackBind_142595df0Ptr bnet_CallbackFactory_Create_17(const CallbackBind_142595df0& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackBind_142595df0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142595df0.
class CallbackBind_142595df0
{
public:
    virtual bnet_UniquePtr_dtor_2 Clone() const;
};

// src: PC_PDB_2019 0x142595df0
bnet_UniquePtr_dtor_2 CallbackBind_142595df0::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_17(*this));
}
}   // namespace f4m_142595df0

// @f4 0x142595e40
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,   callbackbind.h:68
namespace f4m_142595e50 {
class CallbackBind_142595e50;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_3
{
public:
    ~bnet_UniquePtr_dtor_3();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142595e50Ptr
{
public:
    ~CallbackBind_142595e50Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142595e50* m_ptr;
    void (*m_deleter)(CallbackBind_142595e50*);
};

CallbackBind_142595e50Ptr bnet_CallbackFactory_Create_2(const CallbackBind_142595e50& source);
bnet_UniquePtr_dtor_3 impl_UniquePtrFactory_StaticCast_2(CallbackBind_142595e50Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142595e50.
class CallbackBind_142595e50
{
public:
    virtual bnet_UniquePtr_dtor_3 Clone() const;
};

// src: PC_PDB_2019 0x142595e50
bnet_UniquePtr_dtor_3 CallbackBind_142595e50::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_142595e50

// @f4 0x142595ea0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::Clo   callbackbind.h:68
namespace f4m_142595eb0 {
class CallbackBind_142595eb0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_4
{
public:
    ~bnet_UniquePtr_dtor_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142595eb0Ptr
{
public:
    ~CallbackBind_142595eb0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142595eb0* m_ptr;
    void (*m_deleter)(CallbackBind_142595eb0*);
};

CallbackBind_142595eb0Ptr bnet_CallbackFactory_Create_4(const CallbackBind_142595eb0& source);
bnet_UniquePtr_dtor_4 impl_UniquePtrFactory_StaticCast_3(CallbackBind_142595eb0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142595eb0.
class CallbackBind_142595eb0
{
public:
    virtual bnet_UniquePtr_dtor_4 Clone() const;
};

// src: PC_PDB_2019 0x142595eb0
bnet_UniquePtr_dtor_4 CallbackBind_142595eb0::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_3(bnet_CallbackFactory_Create_4(*this));
}
}   // namespace f4m_142595eb0

// @f4 0x142595f00
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::Clone   callbackbind.h:68
namespace f4m_142595f10 {
class CallbackBind_142595f10;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_5
{
public:
    ~bnet_UniquePtr_dtor_5();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142595f10Ptr
{
public:
    ~CallbackBind_142595f10Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142595f10* m_ptr;
    void (*m_deleter)(CallbackBind_142595f10*);
};

CallbackBind_142595f10Ptr bnet_CallbackFactory_Create_6(const CallbackBind_142595f10& source);
bnet_UniquePtr_dtor_5 impl_UniquePtrFactory_StaticCast_4(CallbackBind_142595f10Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142595f10.
class CallbackBind_142595f10
{
public:
    virtual bnet_UniquePtr_dtor_5 Clone() const;
};

// src: PC_PDB_2019 0x142595f10
bnet_UniquePtr_dtor_5 CallbackBind_142595f10::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_4(bnet_CallbackFactory_Create_6(*this));
}
}   // namespace f4m_142595f10

// @f4 0x142595f60
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::Clone   callbackbind.h:68
namespace f4m_142595f70 {
class CallbackBind_142595f70;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142595f70Ptr
{
public:
    ~CallbackBind_142595f70Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142595f70* m_ptr;
    void (*m_deleter)(CallbackBind_142595f70*);
};

CallbackBind_142595f70Ptr bnet_CallbackFactory_Create_18(const CallbackBind_142595f70& source);
bnet_UniquePtr_dtor_6 impl_UniquePtrFactory_StaticCast_5(CallbackBind_142595f70Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142595f70.
class CallbackBind_142595f70
{
public:
    virtual bnet_UniquePtr_dtor_6 Clone() const;
};

// src: PC_PDB_2019 0x142595f70
bnet_UniquePtr_dtor_6 CallbackBind_142595f70::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_5(bnet_CallbackFactory_Create_18(*this));
}
}   // namespace f4m_142595f70

// @f4 0x142595fc0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::Clone   callbackbind.h:68
namespace f4m_142595fd0 {
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class UgcContent;
class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

template <class A, class B>
class Callback {
public:
    virtual UniquePtr<Callback<A, B> > Clone() const = 0;
};

namespace _impl {
class UniquePtrFactory {
public:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& src);
};
}

class CallbackFactory {
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg arg);
};

template <class Cb, class Listener>
class CallbackBind : public Cb {
public:
    virtual UniquePtr<Cb> Clone() const;
};

// src: PC_PDB_2019 0x142595fd0
template <class Cb, class Listener>
UniquePtr<Cb> CallbackBind<Cb, Listener>::Clone() const {
    return _impl::UniquePtrFactory::StaticCast<Cb, CallbackBind<Cb, Listener> >(
        CallbackFactory::Create<CallbackBind<Cb, Listener>, const CallbackBind<Cb, Listener>&>(*this));
}

template UniquePtr<Callback<UniquePtr<UgcContent>, HttpResponseInfo> >
CallbackBind<Callback<UniquePtr<UgcContent>, HttpResponseInfo>, BSPlatform::BSModsManager>::Clone() const;

}
}   // namespace f4m_142595fd0

// @f4 0x142596020
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::Clone   callbackbind.h:68
namespace f4m_142596030 {
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class UgcCreationResult;
class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

template <class A, class B>
class Callback {
public:
    virtual UniquePtr<Callback<A, B> > Clone() const = 0;
};

namespace _impl {
class UniquePtrFactory {
public:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& src);
};
}

class CallbackFactory {
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg arg);
};

template <class Cb, class Listener>
class CallbackBind : public Cb {
public:
    virtual UniquePtr<Cb> Clone() const;
};

// src: PC_PDB_2019 0x142596030
template <class Cb, class Listener>
UniquePtr<Cb> CallbackBind<Cb, Listener>::Clone() const {
    return _impl::UniquePtrFactory::StaticCast<Cb, CallbackBind<Cb, Listener> >(
        CallbackFactory::Create<CallbackBind<Cb, Listener>, const CallbackBind<Cb, Listener>&>(*this));
}

template UniquePtr<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> >
CallbackBind<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo>, BSPlatform::BSModsManager>::Clone() const;

}
}   // namespace f4m_142596030

// @f4 0x142596080
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::Clone   callbackbind.h:68
namespace f4m_142596090 {
class CallbackBind_142596090;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_9
{
public:
    ~bnet_UniquePtr_dtor_9();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142596090Ptr
{
public:
    ~CallbackBind_142596090Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142596090* m_ptr;
    void (*m_deleter)(CallbackBind_142596090*);
};

CallbackBind_142596090Ptr bnet_CallbackFactory_Create_13(const CallbackBind_142596090& source);
bnet_UniquePtr_dtor_9 impl_UniquePtrFactory_StaticCast_8(CallbackBind_142596090Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142596090.
class CallbackBind_142596090
{
public:
    virtual bnet_UniquePtr_dtor_9 Clone() const;
};

// src: PC_PDB_2019 0x142596090
bnet_UniquePtr_dtor_9 CallbackBind_142596090::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_8(bnet_CallbackFactory_Create_13(*this));
}
}   // namespace f4m_142596090

// @f4 0x1425960e0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::Clone   callbackbind.h:68
namespace f4m_1425960f0 {
class CallbackBind_1425960f0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_10
{
public:
    ~bnet_UniquePtr_dtor_10();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425960f0Ptr
{
public:
    ~CallbackBind_1425960f0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425960f0* m_ptr;
    void (*m_deleter)(CallbackBind_1425960f0*);
};

CallbackBind_1425960f0Ptr bnet_CallbackFactory_Create_15(const CallbackBind_1425960f0& source);
bnet_UniquePtr_dtor_10 impl_UniquePtrFactory_StaticCast_9(CallbackBind_1425960f0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425960f0.
class CallbackBind_1425960f0
{
public:
    virtual bnet_UniquePtr_dtor_10 Clone() const;
};

// src: PC_PDB_2019 0x1425960f0
bnet_UniquePtr_dtor_10 CallbackBind_1425960f0::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_9(bnet_CallbackFactory_Create_15(*this));
}
}   // namespace f4m_1425960f0

// @f4 0x142596140
// bnet::_impl::FixedVector<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >,40,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > > >::CopySta   fixedvector.h:641
namespace f4m_142596150 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
    struct _Container_base0 {
        __declspec(dllimport) void _Orphan_all();
    };
}

extern void (*DAT_1465a34c0)(void* ptr);

struct VecMember_142596150 : std::_Container_base0 {
    void* ptr;
    void* last;
    void* end;
};
struct Elem_142596150 {
    VecMember_142596150 vec;
    uint8_t post[0x48];
};

struct DynArray_142596150;
extern void std_vector_Reallocate(DynArray_142596150* self, size_t count);
extern void std_vector_push_back_2(DynArray_142596150* self, const Elem_142596150& val);

struct DynArray_142596150 {
    Elem_142596150* m_first;
    Elem_142596150* m_last;
    Elem_142596150* m_end;
    size_t m_inlineSize;
    Elem_142596150 m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_142596150::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x2aaaaaaaaaaaaaaULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_2(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        if (m_inlineBuf[i].vec.ptr) {
            m_inlineBuf[i].vec._Orphan_all();
            DAT_1465a34c0(m_inlineBuf[i].vec.ptr);
            m_inlineBuf[i].vec.ptr = 0;
            m_inlineBuf[i].vec.last = 0;
            m_inlineBuf[i].vec.end = 0;
        }
    }
}
}   // namespace f4m_142596150

// @f4 0x142596230
// bnet::_impl::FixedVector<enum bnet::Platform,10,1,bnet::_impl::StdAllocator<enum bnet::Platform> >::CopyStaticToDynamic   fixedvector.h:641
namespace f4m_142596240 {
struct _142596240_Holder {
    uint32_t* myfirst;
    uint32_t* mylast;
    uint32_t* myend;
    size_t count;
    uint32_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall std_vector_Reallocate_2(_142596240_Holder* self, size_t n);
extern "C" void __fastcall std_vector_Reserve(_142596240_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _142596240_Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x3fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_2(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint32_t* ptr = &items[i];
        uint32_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                std_vector_Reserve(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                std_vector_Reserve(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace f4m_142596240

// @f4 0x142596320
// bnet::detail::Optional<bool>::DestroyData   optional.h:341
namespace f4m_142596330 {
// The optional value: a flag in its second byte.
struct Optional
{
    unsigned char pad00;
    unsigned char hasData;  // 0x01
};

extern "C" bool bnet_impl_OnAssertFail(const char* expression, const char* message,
                              const char* file, uint32_t line);

static const char* const kExpression = "HasData()";
static const char* const kMessage = "Optional did not have valid data, fix the implementation!";
static const char* const kFile = "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Optional.h";

// Asserts that the optional still holds data, then clears the flag.
extern "C" void detail_Optional_DestroyData(Optional* self)
{
    if (self->hasData == 0)
    {
        if (bnet_impl_OnAssertFail(kExpression, kMessage, kFile, 0x156))
            __debugbreak();
    }

    if (self->hasData == 0)
    {
        if (bnet_impl_OnAssertFail(kExpression, kMessage, kFile, 0x142))
            __debugbreak();
    }

    if (self->hasData == 0)
    {
        if (bnet_impl_OnAssertFail(kExpression, kMessage, kFile, 0x147))
            __debugbreak();
    }

    self->hasData = 0;
}
}   // namespace f4m_142596330

// @f4 0x142596430
// bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>::GetError   callback.h:136
namespace f4m_142596440 {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk142596440 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* bnet_Callback_GetError();
};

void* Unk142596440::bnet_Callback_GetError() {
    return unk18;
}
}   // namespace f4m_142596440

// @f4 0x142596440
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::St   callback.h:136
namespace f4m_142596450 {
// The object whose pointer field this accessor returns.
struct LinkedObject {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Return the pointer stored at offset 0x28 of the object.
void* bnet_Callback_GetError_2(LinkedObject* self)
{
    return self->unk28;
}
}   // namespace f4m_142596450

// @f4 0x142596450
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>::GetError   callback.h:136
namespace f4m_142596460 {
// A linked node whose forward link sits at offset 0x28.
struct LinkedObjectB {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Returns the node's link field.
void* bnet_Callback_GetError_3(LinkedObjectB* self)
{
    return self->unk28;
}
}   // namespace f4m_142596460

// @f4 0x142596460
// bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>::GetError   callback.h:136
namespace f4m_142596470 {
struct Getter142596470 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* value28;
};

void* bnet_Callback_GetError_4(Getter142596470* self) {
    return self->value28;
}
}   // namespace f4m_142596470

// @f4 0x142596470
// bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>::GetError   callback.h:136
namespace f4m_142596480 {
struct Getter142596480 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* value28;
};

void* bnet_Callback_GetError_5(Getter142596480* self) {
    return self->value28;
}
}   // namespace f4m_142596480

// @f4 0x142596480
// bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>::GetError   callback.h:136
namespace f4m_142596490 {
struct Getter142596490 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* value28;
};

void* bnet_Callback_GetError_6(Getter142596490* self) {
    return self->value28;
}
}   // namespace f4m_142596490

// @f4 0x142596490
// bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>::GetError   callback.h:136
namespace f4m_1425964a0 {
struct Getter1425964a0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* value28;
};

void* bnet_Callback_GetError_7(Getter1425964a0* self) {
    return self->value28;
}
}   // namespace f4m_1425964a0

// @f4 0x1425964a0
// bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>::GetError   callback.h:136
namespace f4m_1425964b0 {
struct Getter1425964b0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* value28;
};

void* bnet_Callback_GetError_8(Getter1425964b0* self) {
    return self->value28;
}
}   // namespace f4m_1425964b0

// @f4 0x1425964b0
// bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>::GetError   callback.h:136
namespace f4m_1425964c0 {
// src: RTTI (bnet::Callback<...> virtual slot); returns the member at offset 0x28.

struct UgcPagedContentListCallback_1425964c0 {
    void* m_vftable;   // 0x00
    void* m_state;     // 0x08
    void* m_request;   // 0x10
    void* m_owner;     // 0x18
    void* m_context;   // 0x20
    void* m_result;    // 0x28
};

void* bnet_Callback_GetError_9(UgcPagedContentListCallback_1425964c0* self) {
    return self->m_result;
}
}   // namespace f4m_1425964c0

// @f4 0x1425964c0
// bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>::GetOperationId   callback.h:187
namespace f4m_1425964d0 {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback_1425964d0 {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* bnet_Callback_GetOperationId(UgcPagedContentListCallback_1425964d0* self) {
    return self->m_value;
}
}   // namespace f4m_1425964d0

// @f4 0x1425964d0
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::St   callback.h:187
namespace f4m_1425964e0 {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback_1425964e0 {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* bnet_Callback_GetOperationId_2(UgcPagedContentListCallback_1425964e0* self) {
    return self->m_value;
}
}   // namespace f4m_1425964e0

// @f4 0x1425964e0
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>::GetOperationId   callback.h:187
namespace f4m_1425964f0 {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback_1425964f0 {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* bnet_Callback_GetOperationId_3(UgcPagedContentListCallback_1425964f0* self) {
    return self->m_value;
}
}   // namespace f4m_1425964f0

// @f4 0x1425964f0
// bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>::GetOperationId   callback.h:187
namespace f4m_142596500 {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback_142596500 {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* bnet_Callback_GetOperationId_4(UgcPagedContentListCallback_142596500* self) {
    return self->m_value;
}
}   // namespace f4m_142596500

// @f4 0x142596500
// bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>::GetOperationId   callback.h:187
namespace f4m_142596510 {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback_142596510 {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* bnet_Callback_GetOperationId_5(UgcPagedContentListCallback_142596510* self) {
    return self->m_value;
}
}   // namespace f4m_142596510

// @f4 0x142596510
// bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>::GetOperationId   callback.h:187
namespace f4m_142596520 {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback_142596520 {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* bnet_Callback_GetOperationId_6(UgcPagedContentListCallback_142596520* self) {
    return self->m_value;
}
}   // namespace f4m_142596520

// @f4 0x142596520
// bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>::GetOperationId   callback.h:187
namespace f4m_142596530 {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback_142596530 {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* bnet_Callback_GetOperationId_7(UgcPagedContentListCallback_142596530* self) {
    return self->m_value;
}
}   // namespace f4m_142596530

// @f4 0x142596530
// bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>::GetOperationId   callback.h:187
namespace f4m_142596540 {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback_142596540 {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* bnet_Callback_GetOperationId_8(UgcPagedContentListCallback_142596540* self) {
    return self->m_value;
}
}   // namespace f4m_142596540

// @f4 0x142596540
// bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>::GetOperationId   callback.h:187
namespace f4m_142596550 {
// Stand-in for the object this getter reads; only the first two pointer
// slots are known so far.
struct Unk142596550 {
    void* unk00;
    void* unk08;
};

// Returns the pointer stored in the object's second slot.
void* bnet_Callback_GetOperationId_9(Unk142596550* obj) {
    return obj->unk08;
}
}   // namespace f4m_142596550

// @f4 0x142596550
// bnet::AsyncOperationProxy::GetOperationId   asyncoperationproxy.h:39
namespace f4m_142596560 {
// src: reasoned name: accessor returning the pointer stored at offset 0x18.

struct Callback_142596560 {
    void* m_vftable;  // 0x00
    void* m_field08;  // 0x08
    void* m_field10;  // 0x10
    void* m_owner;  // 0x18
};

void* bnet_AsyncOperationProxy_GetOperationId(Callback_142596560* self) {
    return self->m_owner;
}
}   // namespace f4m_142596560

// @f4 0x142596560
// bnet::UgcContent::GetProduct   ugccontent.h:69
namespace f4m_142596570 {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x2f0];
    Item* first;
    char unknown2f8[0x8];
    Item* other;
    char unknown308[0x8];
    Item storage;

    Item* bnet_UgcContent_GetProduct();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::bnet_UgcContent_GetProduct()
{
    return other != first ? first : &storage;
}
}   // namespace f4m_142596570

// @f4 0x142596580
// bnet::detail::Optional<bool>::GetRefData   optional.h:321
namespace f4m_142596590 {
extern const char DAT_143037160[];
extern const char DAT_1430370d0[];
bool bnet_impl_OnAssertFail(const char* expression, const char* file, const char* function, int32_t line);

struct OptionalValue {
    OptionalValue* detail_Optional_GetRefData();

    uint8_t unk00;
    bool hasData;
};

// Asserts the value is present (twice, from two inlined accessors).
OptionalValue* OptionalValue::detail_Optional_GetRefData() {
    if (!hasData && bnet_impl_OnAssertFail("HasData()", DAT_143037160, DAT_1430370d0, 0x142)) {
        __debugbreak();
    }
    if (!hasData && bnet_impl_OnAssertFail("HasData()", DAT_143037160, DAT_1430370d0, 0x147)) {
        __debugbreak();
    }
    return this;
}
}   // namespace f4m_142596590

// @f4 0x1425965f0
// bnet::detail::Optional<bool>::GetRefData   optional.h:326
namespace f4m_142596600 {
extern char DAT_1430370d0;
extern char DAT_143037160;
extern char DAT_1431a1a40;

bool bnet_impl_OnAssertFail(const char* expression, const char* file, const char* message, int line);

struct DataHolder_142596600 {
    uint8_t unk00;
    uint8_t hasData;
};

DataHolder_142596600* detail_Optional_GetRefData_2(DataHolder_142596600* holder)
{
    if (holder->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &DAT_143037160, &DAT_1430370d0, 0x147)) {
            __debugbreak();
        }
    }
    return holder;
}
}   // namespace f4m_142596600

// @f4 0x1425967d0
// bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>::MakePtr   callback.h:114
namespace f4m_1425967e0 {
// bnet_Callback_MakePtr: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1425967e0 {
    Result_1425967e0();
    Result_1425967e0(const Result_1425967e0& a_other);

    uint64_t unk00;  // 00
};

class Object_1425967e0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1425967e0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1425967e0 bnet_Callback_MakePtr(void* a_arg1, void* a_arg2);
};

Result_1425967e0 Object_1425967e0::bnet_Callback_MakePtr(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1425967e0

// @f4 0x1425967f0
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::St   callback.h:114
namespace f4m_142596800 {
// bnet_Callback_MakePtr_2: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_142596800 {
    Result_142596800();
    Result_142596800(const Result_142596800& a_other);

    uint64_t unk00;  // 00
};

class Object_142596800 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_142596800 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_142596800 bnet_Callback_MakePtr_2(void* a_arg1, void* a_arg2);
};

Result_142596800 Object_142596800::bnet_Callback_MakePtr_2(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_142596800

// @f4 0x142596810
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>::MakePtr   callback.h:114
namespace f4m_142596820 {
// Virtual interface of the HTTP response callback; slots 0 to 4 are implemented elsewhere.
class HttpResponseCallback {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* first, void* second, void* third, int flags) = 0;
    virtual void* bnet_Callback_MakePtr_3(void* first, void* second, void* third);
};

void* HttpResponseCallback::bnet_Callback_MakePtr_3(void* first, void* second, void* third)
{
    Slot4(first, second, third, 0);
    return first;
}
}   // namespace f4m_142596820

// @f4 0x142596830
// bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>::MakePtr   callback.h:114
namespace f4m_142596840 {
// bnet_Callback_MakePtr_4: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_142596840 {
    Result_142596840();
    Result_142596840(const Result_142596840& a_other);

    uint64_t unk00;  // 00
};

class Object_142596840 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_142596840 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_142596840 bnet_Callback_MakePtr_4(void* a_arg1, void* a_arg2);
};

Result_142596840 Object_142596840::bnet_Callback_MakePtr_4(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_142596840

// @f4 0x142596850
// bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>::MakePtr   callback.h:114
namespace f4m_142596860 {
// bnet_Callback_MakePtr_5: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_142596860 {
    Result_142596860();
    Result_142596860(const Result_142596860& a_other);

    uint64_t unk00;  // 00
};

class Object_142596860 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_142596860 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_142596860 bnet_Callback_MakePtr_5(void* a_arg1, void* a_arg2);
};

Result_142596860 Object_142596860::bnet_Callback_MakePtr_5(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_142596860

// @f4 0x142596870
// bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>::MakePtr   callback.h:114
namespace f4m_142596880 {
// bnet_Callback_MakePtr_6: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_142596880 {
    Result_142596880();
    Result_142596880(const Result_142596880& a_other);

    uint64_t unk00;  // 00
};

class Object_142596880 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_142596880 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_142596880 bnet_Callback_MakePtr_6(void* a_arg1, void* a_arg2);
};

Result_142596880 Object_142596880::bnet_Callback_MakePtr_6(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_142596880

// @f4 0x142596890
// bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>::MakePtr   callback.h:114
namespace f4m_1425968a0 {
// bnet_Callback_MakePtr_7: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1425968a0 {
    Result_1425968a0();
    Result_1425968a0(const Result_1425968a0& a_other);

    uint64_t unk00;  // 00
};

class Object_1425968a0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1425968a0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1425968a0 bnet_Callback_MakePtr_7(void* a_arg1, void* a_arg2);
};

Result_1425968a0 Object_1425968a0::bnet_Callback_MakePtr_7(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1425968a0

// @f4 0x1425968b0
// bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>::MakePtr   callback.h:114
namespace f4m_1425968c0 {
// bnet_Callback_MakePtr_8: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1425968c0 {
    Result_1425968c0();
    Result_1425968c0(const Result_1425968c0& a_other);

    uint64_t unk00;  // 00
};

class Object_1425968c0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1425968c0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1425968c0 bnet_Callback_MakePtr_8(void* a_arg1, void* a_arg2);
};

Result_1425968c0 Object_1425968c0::bnet_Callback_MakePtr_8(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1425968c0

// @f4 0x1425968d0
// bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>::MakePtr   callback.h:114
namespace f4m_1425968e0 {
// bnet_Callback_MakePtr_9: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1425968e0 {
    Result_1425968e0();
    Result_1425968e0(const Result_1425968e0& a_other);

    uint64_t unk00;  // 00
};

class Object_1425968e0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1425968e0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1425968e0 bnet_Callback_MakePtr_9(void* a_arg1, void* a_arg2);
};

Result_1425968e0 Object_1425968e0::bnet_Callback_MakePtr_9(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1425968e0

// @f4 0x1425968f0
// bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::MakePtr   callbackbind.h:76
namespace f4m_142596900 {
class CallbackBind_142596900;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142596900Ptr
{
public:
    ~CallbackBind_142596900Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142596900* m_ptr;
    void (*m_deleter)(CallbackBind_142596900*);
};

CallbackBind_142596900Ptr bnet_CallbackFactory_Create(CallbackBind_142596900& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackBind_142596900Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142596900.
class CallbackBind_142596900
{
public:
    virtual bnet_UniquePtr_dtor_2 MakePtr();
};

// src: PC_PDB_2019 0x142596900
bnet_UniquePtr_dtor_2 CallbackBind_142596900::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_142596900

// @f4 0x142596950
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,   callbackbind.h:76
namespace f4m_142596960 {
class CallbackBind_142596960;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_3
{
public:
    ~bnet_UniquePtr_dtor_3();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142596960Ptr
{
public:
    ~CallbackBind_142596960Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142596960* m_ptr;
    void (*m_deleter)(CallbackBind_142596960*);
};

CallbackBind_142596960Ptr bnet_CallbackFactory_Create_3(CallbackBind_142596960& source);
bnet_UniquePtr_dtor_3 impl_UniquePtrFactory_StaticCast_2(CallbackBind_142596960Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142596960.
class CallbackBind_142596960
{
public:
    virtual bnet_UniquePtr_dtor_3 MakePtr();
};

// src: PC_PDB_2019 0x142596960
bnet_UniquePtr_dtor_3 CallbackBind_142596960::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_3(*this));
}
}   // namespace f4m_142596960

// @f4 0x1425969b0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::Mak   callbackbind.h:76
namespace f4m_1425969c0 {
class CallbackBind_1425969c0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_4
{
public:
    ~bnet_UniquePtr_dtor_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425969c0Ptr
{
public:
    ~CallbackBind_1425969c0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425969c0* m_ptr;
    void (*m_deleter)(CallbackBind_1425969c0*);
};

CallbackBind_1425969c0Ptr bnet_CallbackFactory_Create_5(CallbackBind_1425969c0& source);
bnet_UniquePtr_dtor_4 impl_UniquePtrFactory_StaticCast_3(CallbackBind_1425969c0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425969c0.
class CallbackBind_1425969c0
{
public:
    virtual bnet_UniquePtr_dtor_4 MakePtr();
};

// src: PC_PDB_2019 0x1425969c0
bnet_UniquePtr_dtor_4 CallbackBind_1425969c0::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_3(bnet_CallbackFactory_Create_5(*this));
}
}   // namespace f4m_1425969c0

// @f4 0x142596a10
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::MakePtr   callbackbind.h:76
namespace f4m_142596a20 {
class CallbackBind_142596a20;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_5
{
public:
    ~bnet_UniquePtr_dtor_5();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142596a20Ptr
{
public:
    ~CallbackBind_142596a20Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142596a20* m_ptr;
    void (*m_deleter)(CallbackBind_142596a20*);
};

CallbackBind_142596a20Ptr bnet_CallbackFactory_Create_7(CallbackBind_142596a20& source);
bnet_UniquePtr_dtor_5 impl_UniquePtrFactory_StaticCast_4(CallbackBind_142596a20Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142596a20.
class CallbackBind_142596a20
{
public:
    virtual bnet_UniquePtr_dtor_5 MakePtr();
};

// src: PC_PDB_2019 0x142596a20
bnet_UniquePtr_dtor_5 CallbackBind_142596a20::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_4(bnet_CallbackFactory_Create_7(*this));
}
}   // namespace f4m_142596a20

// @f4 0x142596a70
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::MakePtr   callbackbind.h:76
namespace f4m_142596a80 {
class CallbackBind_142596a80;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142596a80Ptr
{
public:
    ~CallbackBind_142596a80Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142596a80* m_ptr;
    void (*m_deleter)(CallbackBind_142596a80*);
};

CallbackBind_142596a80Ptr bnet_CallbackFactory_Create_8(CallbackBind_142596a80& source);
bnet_UniquePtr_dtor_6 impl_UniquePtrFactory_StaticCast_5(CallbackBind_142596a80Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142596a80.
class CallbackBind_142596a80
{
public:
    virtual bnet_UniquePtr_dtor_6 MakePtr();
};

// src: PC_PDB_2019 0x142596a80
bnet_UniquePtr_dtor_6 CallbackBind_142596a80::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_5(bnet_CallbackFactory_Create_8(*this));
}
}   // namespace f4m_142596a80

// @f4 0x142596ad0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::MakePtr   callbackbind.h:76
namespace f4m_142596ae0 {
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class UgcContent;
class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

template <class A, class B>
class Callback {
public:
    virtual UniquePtr<Callback<A, B> > MakePtr() = 0;
};

namespace _impl {
class UniquePtrFactory {
public:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& src);
};
}

class CallbackFactory {
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg);
};

template <class Cb, class Listener>
class CallbackBind : public Cb {
public:
    virtual UniquePtr<Cb> MakePtr();
};

// src: PC_PDB_2019 0x142596ae0
template <class Cb, class Listener>
UniquePtr<Cb> CallbackBind<Cb, Listener>::MakePtr() {
    return _impl::UniquePtrFactory::StaticCast<Cb, CallbackBind<Cb, Listener> >(
        CallbackFactory::Create<CallbackBind<Cb, Listener>, CallbackBind<Cb, Listener> >(
            static_cast<CallbackBind<Cb, Listener>&&>(*this)));
}

template UniquePtr<Callback<UniquePtr<UgcContent>, HttpResponseInfo> >
CallbackBind<Callback<UniquePtr<UgcContent>, HttpResponseInfo>, BSPlatform::BSModsManager>::MakePtr();

}
}   // namespace f4m_142596ae0

// @f4 0x142596b30
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::MakePtr   callbackbind.h:76
namespace f4m_142596b40 {
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class UgcCreationResult;
class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

template <class A, class B>
class Callback {
public:
    virtual UniquePtr<Callback<A, B> > MakePtr() = 0;
};

namespace _impl {
class UniquePtrFactory {
public:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& src);
};
}

class CallbackFactory {
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg);
};

template <class Cb, class Listener>
class CallbackBind : public Cb {
public:
    virtual UniquePtr<Cb> MakePtr();
};

// src: PC_PDB_2019 0x142596b40
template <class Cb, class Listener>
UniquePtr<Cb> CallbackBind<Cb, Listener>::MakePtr() {
    return _impl::UniquePtrFactory::StaticCast<Cb, CallbackBind<Cb, Listener> >(
        CallbackFactory::Create<CallbackBind<Cb, Listener>, CallbackBind<Cb, Listener> >(
            static_cast<CallbackBind<Cb, Listener>&&>(*this)));
}

template UniquePtr<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> >
CallbackBind<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo>, BSPlatform::BSModsManager>::MakePtr();

}
}   // namespace f4m_142596b40

// @f4 0x142596b90
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::MakePtr   callbackbind.h:76
namespace f4m_142596ba0 {
class CallbackBind_142596ba0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_9
{
public:
    ~bnet_UniquePtr_dtor_9();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142596ba0Ptr
{
public:
    ~CallbackBind_142596ba0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142596ba0* m_ptr;
    void (*m_deleter)(CallbackBind_142596ba0*);
};

CallbackBind_142596ba0Ptr bnet_CallbackFactory_Create_14(CallbackBind_142596ba0& source);
bnet_UniquePtr_dtor_9 impl_UniquePtrFactory_StaticCast_8(CallbackBind_142596ba0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142596ba0.
class CallbackBind_142596ba0
{
public:
    virtual bnet_UniquePtr_dtor_9 MakePtr();
};

// src: PC_PDB_2019 0x142596ba0
bnet_UniquePtr_dtor_9 CallbackBind_142596ba0::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_8(bnet_CallbackFactory_Create_14(*this));
}
}   // namespace f4m_142596ba0

// @f4 0x142596bf0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::MakePtr   callbackbind.h:76
namespace f4m_142596c00 {
class CallbackBind_142596c00;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_10
{
public:
    ~bnet_UniquePtr_dtor_10();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142596c00Ptr
{
public:
    ~CallbackBind_142596c00Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142596c00* m_ptr;
    void (*m_deleter)(CallbackBind_142596c00*);
};

CallbackBind_142596c00Ptr bnet_CallbackFactory_Create_16(CallbackBind_142596c00& source);
bnet_UniquePtr_dtor_10 impl_UniquePtrFactory_StaticCast_9(CallbackBind_142596c00Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142596c00.
class CallbackBind_142596c00
{
public:
    virtual bnet_UniquePtr_dtor_10 MakePtr();
};

// src: PC_PDB_2019 0x142596c00
bnet_UniquePtr_dtor_10 CallbackBind_142596c00::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_9(bnet_CallbackFactory_Create_16(*this));
}
}   // namespace f4m_142596c00

// @f4 0x142596c60
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::St   callback.h:121
namespace f4m_142596c70 {
namespace bnet
{
namespace _impl
{
template <class T> struct StdAllocator { };
template <int N, int A, int B, class Alloc> struct FixedString { char data[N]; };
template <class T, int N, int A, class Alloc> struct FixedVector { T items[N]; };
}

template <class U>
inline U&& Move(U& u) { return static_cast<U&&>(u); }

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.m_deleter;
        other.m_deleter = 0;
        m_deleter = takenDeleter;
        auto takenPtr = other.m_ptr;
        other.m_ptr = 0;
        m_ptr = takenPtr;
    }
    ~UniquePtr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }
    void Reset()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }

    T* m_ptr;
    Deleter m_deleter;
};

struct HttpResponseInfo { char pad[0x420]; };

template <class T, class S>
class Callback
{
public:
    T&& MoveData();

    void* vtable;
    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
    T m_data;                   // 0x18
};

typedef _impl::FixedString<10, 1, 1, _impl::StdAllocator<char> > Str;
typedef _impl::FixedVector<Str, 16, 1, _impl::StdAllocator<Str> > Vec;

// src: PC_PDB_2019 0x142596c70
template <>
UniquePtr<const Vec>&& Callback<UniquePtr<const Vec>, HttpResponseInfo>::MoveData()
{
    if (!m_dataSet)
    {
        UniquePtr<const Vec> old;
        old.Take(m_data);
        old.Reset();
    }
    return Move(m_data);
}
}
}   // namespace f4m_142596c70

// @f4 0x142596cc0
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>::MoveData   callback.h:121
namespace f4m_142596cd0 {
// src: PC_PDB_2019 0x142596cd0
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_142596cd0

// @f4 0x142596d20
// bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>::MoveData   callback.h:121
namespace f4m_142596d30 {
// src: PC_PDB_2019 0x142596d30
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData_2(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_142596d30

// @f4 0x142596d80
// bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>::MoveData   callback.h:121
namespace f4m_142596d90 {
// src: PC_PDB_2019 0x142596d90
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData_3(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_142596d90

// @f4 0x142596de0
// bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>::MoveData   callback.h:121
namespace f4m_142596df0 {
namespace bnet
{
struct UgcContent;

template <class U>
inline U&& Move(U& u) { return static_cast<U&&>(u); }

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.m_deleter;
        other.m_deleter = 0;
        m_deleter = takenDeleter;
        auto takenPtr = other.m_ptr;
        other.m_ptr = 0;
        m_ptr = takenPtr;
    }
    ~UniquePtr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }
    void Reset()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }

    T* m_ptr;
    Deleter m_deleter;
};

struct HttpResponseInfo { char pad[0x420]; };

template <class T, class S>
class Callback
{
public:
    T&& MoveData();

    void* vtable;
    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
    T m_data;                   // 0x18
};

// src: PC_PDB_2019 0x142596df0
template <>
UniquePtr<UgcContent>&& Callback<UniquePtr<UgcContent>, HttpResponseInfo>::MoveData()
{
    if (!m_dataSet)
    {
        UniquePtr<UgcContent> old;
        old.Take(m_data);
        old.Reset();
    }
    return Move(m_data);
}
}
}   // namespace f4m_142596df0

// @f4 0x142596e40
// bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>::MoveData   callback.h:121
namespace f4m_142596e50 {
// src: PC_PDB_2019 0x142596e50
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData_4(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_142596e50

// @f4 0x142596ea0
// bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>::MoveData   callback.h:121
namespace f4m_142596eb0 {
// src: PC_PDB_2019 0x142596eb0
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData_5(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_142596eb0

// @f4 0x142596f00
// bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>::MoveData   callback.h:121
namespace f4m_142596f10 {
// src: PC_PDB_2019 0x142596f10
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData_6(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_142596f10

// @f4 0x142596f60
// bnet::_impl::Observable<bnet::_impl::AsyncOperation,enum bnet::BNetError>::OnObserverDestruction   observer.h:272
namespace f4m_142596f70 {
struct Lock_142596f70
{
    char pad00[0x10];
    char lock10[8];
};

void impl_Mutex_lock(void* lock) throw();
void impl_Mutex_unlock(void* lock) throw();

struct Obj_142596f70
{
    void impl_Observable_OnObserverDestruction();
    char pad00[0x10];
    void* field10;
    Lock_142596f70* guard;     // 0x18
};

void Obj_142596f70::impl_Observable_OnObserverDestruction()
{
    Lock_142596f70* g = guard;
    if (g)
        impl_Mutex_lock(&g->lock10);
    field10 = 0;
    if (g)
        impl_Mutex_unlock(&g->lock10);
}
}   // namespace f4m_142596f70

// @f4 0x142596fa0
// bnet::PlatformEnumToString   platform.h:62
namespace f4m_142596fb0 {
bool bnet_impl_OnAssertFail(const char* expression, const char* message, const char* file, int32_t line);

enum Platform
{
    kAndroid,
    kXboxOne,
    kPlayStation4,
    kWindows,
    kIOS,
    kLinux,
    kBethesdaNet,
    kNintendoNetwork,
    kUnspecified
};

const char* bnet_PlatformEnumToString(Platform platform)
{
    switch (platform)
    {
        case kAndroid: return "ANDROID";
        case kXboxOne: return "XB1";
        case kPlayStation4: return "PS4";
        case kWindows: return "WINDOWS";
        case kIOS: return "iOS";
        case kLinux: return "LINUX";
        case kBethesdaNet: return "BNET";
        case kNintendoNetwork: return "NINTENDONETWORK";
        case kUnspecified: break;
        default:
            if (bnet_impl_OnAssertFail("false", "Invalid platform specified",
                              "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Platform.h", 83))
            {
                __debugbreak();
            }
            break;
    }
    return "";
}
}   // namespace f4m_142596fb0

// @f4 0x1425970c0
// BSPlatform::BSSearchParams::QSearchOrder   bsusercontent.h:422
namespace f4m_1425970d0 {
// Same code as 0x14014c150 (matched). Original name unknown.

int BSPlatform_BSSearchParams_QSearchOrder(int* record)
{
    return record[2];
}
}   // namespace f4m_1425970d0

// @f4 0x1425970f0
// bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation,enum bnet::BNetError> >::Release   observer.h:180
namespace f4m_142597100 {
namespace bnet
{

enum BNetError
{
};

namespace _impl
{

class Mutex;
class SharedMutex;
class AsyncOperation;

void impl_Mutex_lock(Mutex *mutex);
void impl_Mutex_unlock(Mutex *mutex);

// The game's allocator entry points live in a table of function pointers.
extern void (*DAT_1465a34c0)(void *block);

class Mutex
{
public:
    void lock() { impl_Mutex_lock(this); }
    void unlock() { impl_Mutex_unlock(this); }

private:
    unsigned char m_criticalSection[0x28];
};

class RefCount
{
public:
    // Virtual destructor slot: the object is torn down, then its block is returned separately.
    virtual void dtr_RefCount(unsigned int flags); // src: PDB 1.10.155

    std::atomic<int> m_counter;
};

class SharedMutex : public RefCount
{
public:
    Mutex m_mutex;
};

// Holds a shared mutex for the duration of a scope.
template <class T>
class ScopedMutex
{
public:
    explicit ScopedMutex(T *mutex) : m_mutex(mutex)
    {
        if (m_mutex != nullptr)
            m_mutex->m_mutex.lock();
    }

    ~ScopedMutex()
    {
        if (m_mutex != nullptr)
            m_mutex->m_mutex.unlock();
    }

private:
    T *m_mutex;
};

class AsyncOperation
{
public:
    virtual void Cancel();
    virtual float GetProgress();
    virtual ~AsyncOperation();

    unsigned __int64 m_operationId;
};

template <class T, class E>
class Observable;

template <class O>
class Observer
{
public:
    void Release();

    O *m_observable;
    BNetError m_terminationState;
    SharedMutex *m_mutex;
};

template <class T, class E>
class Observable : public T
{
public:
    Observer<Observable<T, E> > *m_observer;
    SharedMutex *m_mutex;
    E m_terminationState;
};

typedef Observable<AsyncOperation, BNetError> AsyncObservable;
typedef Observer<AsyncObservable> AsyncObserver;

// src: PC_PDB_2019 0x142597100
void AsyncObserver::Release()
{
    if (m_mutex != nullptr)
    {
        {
            ScopedMutex<SharedMutex> lock(m_mutex);
            AsyncObservable *observable = m_observable;
            if (observable != nullptr)
            {
                ScopedMutex<SharedMutex> observableLock(observable->m_mutex);
                observable->m_observer = nullptr;
            }
            m_observable = nullptr;
        }
        SharedMutex *mutex = m_mutex;
        if (--mutex->m_counter <= 0 && mutex != nullptr)
        {
            mutex->dtr_RefCount(0);
            DAT_1465a34c0(mutex);
        }
        m_mutex = nullptr;
    }
}

} // namespace _impl
} // namespace bnet
}   // namespace f4m_142597100

// @f4 0x1425971b0
// bnet::_impl::RefCount::Release   refcount.h:41
namespace f4m_1425971c0 {
extern "C" long _InterlockedDecrement(long* value);

struct Object
{
    virtual void unknown000(int flag);
    long refCount;
};

extern "C" void (*DAT_1465a34c0)(Object* object);

void impl_RefCount_Release(Object* object)
{
    if (_InterlockedDecrement(&object->refCount) > 0)
        return;
    if (object != NULL)
    {
        object->unknown000(0);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425971c0

// @f4 0x1425971f0
// bnet::_impl::_detail::FixedString<char,10,1,1,bnet::_impl::StdAllocator<char> >::Reset   fixedstring.h:425
namespace f4m_142597200 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector_142597200 : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor_142597200
{
	char* m_ptr;  // 00

	ByteCursor_142597200& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer_142597200
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	void detail_FixedString_Reset();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer_142597200::detail_FixedString_Reset()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace f4m_142597200

// @f4 0x142597220
// bnet::_impl::_detail::FixedString<char,256,1,1,bnet::_impl::StdAllocator<char> >::Reset   fixedstring.h:425
namespace f4m_142597230 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector_142597200 : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor_142597200
{
	char* m_ptr;  // 00

	ByteCursor_142597200& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer_142597230
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	void detail_FixedString_Reset_2();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer_142597230::detail_FixedString_Reset_2()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace f4m_142597230

// @f4 0x142597250
// bnet::_impl::_detail::FixedString<char,512,1,0,bnet::_impl::StdAllocator<char> >::Reset   fixedstring.h:425
namespace f4m_142597260 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector_142597200 : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor_142597200
{
	char* m_ptr;  // 00

	ByteCursor_142597200& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer_142597260
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	void detail_FixedString_Reset_3();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer_142597260::detail_FixedString_Reset_3()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace f4m_142597260

// @f4 0x142597280
// bnet::_impl::_detail::FixedString<char,50,1,1,bnet::_impl::StdAllocator<char> >::Reset   fixedstring.h:425
namespace f4m_142597290 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector_142597200 : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor_142597200
{
	char* m_ptr;  // 00

	ByteCursor_142597200& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer_142597290
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	void detail_FixedString_Reset_4();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer_142597290::detail_FixedString_Reset_4()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace f4m_142597290

// @f4 0x1425972b0
// bnet::_impl::_detail::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char> >::Reset   fixedstring.h:425
namespace f4m_1425972c0 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector_142597200 : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor_142597200
{
	char* m_ptr;  // 00

	ByteCursor_142597200& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer_1425972c0
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	void detail_FixedString_Reset_5();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer_1425972c0::detail_FixedString_Reset_5()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace f4m_1425972c0

// @f4 0x1425972e0
// bnet::_impl::_detail::FixedString<char,96,1,1,bnet::_impl::StdAllocator<char> >::Reset   fixedstring.h:425
namespace f4m_1425972f0 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector_142597200 : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor_142597200
{
	char* m_ptr;  // 00

	ByteCursor_142597200& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer_1425972f0
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	void detail_FixedString_Reset_6();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer_1425972f0::detail_FixedString_Reset_6()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace f4m_1425972f0

// @f4 0x142597310
// bnet::_impl::_detail::FixedString<char,128,1,1,bnet::_impl::StdAllocator<char> >::Reset   fixedstring.h:425
namespace f4m_142597320 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector_142597200 : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor_142597200
{
	char* m_ptr;  // 00

	ByteCursor_142597200& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer_142597320
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	void detail_FixedString_Reset_7();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer_142597320::detail_FixedString_Reset_7()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace f4m_142597320

// @f4 0x142597340
// bnet::_detail::UgcAuthorFilterInfo::SetAuthorName   ugcauthorfilterinfo.h:48
namespace f4m_142597350 {
namespace std {
// The container base of the standard vector (internal MSVC type).  src: reasoned name
class _Container_base0 {
public:
    __declspec(dllimport) void _Orphan_all();
};
}

// The object holding the container.  src: reasoned name
struct Container {
    void* begin;     // +0x00
    void* end;       // +0x08
    char pad10[0x08];
    void* field18;   // +0x18
    uint8_t field20; // +0x20
};

void detail_FixedString_Append_4(void* self, void* arg);

// Resets the container and forwards to the assignment helper.  src: reasoned name
void detail_UgcAuthorFilterInfo_SetAuthorName(Container* self, void* arg)
{
    void*& slot = self->field18;
    slot = NULL;
    self->field20 = 0;

    ((std::_Container_base0*)self)->_Orphan_all();

    self->end = self->begin;
    detail_FixedString_Append_4(self, arg);
}
}   // namespace f4m_142597350

// @f4 0x142597380
// bnet::UgcEditInfo::SetDescription   ugceditinfo.h:288
namespace f4m_142597390 {
struct FixedString512
{
    char* pBegin;
    char* pEnd;
    char* pCapacity;
    uint64_t uiLength;
    char acBuffer[512];
};

extern void (*DAT_142c176f8)(FixedString512* apContainer);
void detail_FixedString_Append_2(FixedString512* apString, const char* apText);

namespace bnet {
class UgcEditInfo
{
public:
    void SetDescription(const char* description);

    char pad0[0xa8];
    FixedString512 kDescription;
    bool bDescriptionSet;
};

// src: PC_PDB_2019 0x142597390
void UgcEditInfo::SetDescription(const char* description)
{
    FixedString512* pString = &kDescription;
    pString->uiLength = 0;
    pString->acBuffer[0] = 0;
    DAT_142c176f8(pString);
    pString->pEnd = pString->pBegin;
    detail_FixedString_Append_2(pString, description);
    bDescriptionSet = true;
}
}
}   // namespace f4m_142597390

// @f4 0x1425973e0
// bnet::_detail::UgcFilterInfo::SetPlatform   ugcfilterinfo.h:157
namespace f4m_1425973f0 {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
enum Platform {};
const char* PlatformEnumToString(Platform platform);
}

struct CharVector_1425973f0 : public std::_Container_base0 {
    void clear() { _Orphan_all(); _Mylast = _Myfirst; }

    char* _Myfirst;     // 0x00
    char* _Mylast;      // 0x08
    char* _Myend;       // 0x10
};

struct FixedString10_1425973f0 {
    void detail_FixedString_Append_5(const char* text);

    CharVector_1425973f0 m_data;   // 0x00
    uint64_t m_length;             // 0x18
    char m_buffer[16];             // 0x20
};

struct UgcFilterInfo_1425973f0 {
    void detail_UgcFilterInfo_SetPlatform(bnet::Platform platform);

    uint8_t pad00[0x1180];
    FixedString10_1425973f0 m_platform;    // 0x1180
};

// src: PC_PDB_2019 0x1425973f0 (bnet::_detail::UgcFilterInfo::SetPlatform)
void UgcFilterInfo_1425973f0::detail_UgcFilterInfo_SetPlatform(bnet::Platform platform)
{
    const char* text = bnet::PlatformEnumToString(platform);
    FixedString10_1425973f0& s = m_platform;
    s.m_length = 0;
    s.m_buffer[0] = 0;
    s.m_data.clear();
    s.detail_FixedString_Append_5(text);
}
}   // namespace f4m_1425973f0

// @f4 0x142597430
// bnet::_detail::UgcFilterInfo::SetProduct   ugcfilterinfo.h:161
namespace f4m_142597440 {
extern "C" void* DAT_142c176f8;
extern "C" void detail_FixedString_Append(void* self, void* arg);

struct Container_142597440 {
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

extern "C" void detail_UgcFilterInfo_SetProduct(void* self, void* arg)
{
    Container_142597440* c = reinterpret_cast<Container_142597440*>(reinterpret_cast<uint8_t*>(self) + 0x11B0);
    c->unk18 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    c->unk20 = 0;
    reinterpret_cast<void(__fastcall*)(void*)>(DAT_142c176f8)(c);
    c->unk08 = c->unk00;
    detail_FixedString_Append(c, arg);
}
}   // namespace f4m_142597440

// @f4 0x142597480
// bnet::UgcCreationInfo::SetProductName   ugccreationinfo.h:208
namespace f4m_142597490 {
namespace std {
    struct _Container_base0 {
        __declspec(dllimport) void _Orphan_all();
    };
}

struct VectorData_142597490 : std::_Container_base0 {
    void* first;                 
    void* last;                  
    uint64_t unk10;              
    void* storage;               
    uint8_t flag;                
};

struct OwnerData_142597490 {
    uint8_t unk000[0x1368];      
    uint8_t active;              
    uint8_t unk369[7];           
    VectorData_142597490 vector; 
};

void detail_FixedString_Append(VectorData_142597490* self, void* arg);

void bnet_UgcCreationInfo_SetProductName(OwnerData_142597490* owner, void* arg)
{
    VectorData_142597490* vec = &owner->vector;
    owner->active = 1;
    vec->storage = 0;
    (&vec->flag)[0] = 0;
    vec->_Orphan_all();
    vec->last = vec->first;
    detail_FixedString_Append(vec, arg);
}
}   // namespace f4m_142597490

// @f4 0x1425974d0
// bnet::_detail::UgcFilterInfo::SetSearchText   ugcfilterinfo.h:140
namespace f4m_1425974e0 {
extern "C" void* DAT_142c176f8;
extern "C" void detail_FixedString_Append_6(void* self, void* arg);

struct Cls_1425974e0 {
    void* data;
    void* unk08;
    uint8_t unk10[8];
    void* unk18;
    uint8_t unk20;
};

extern "C" void detail_UgcFilterInfo_SetSearchText(Cls_1425974e0* self, void* arg)
{
    self->unk18 = 0;
    (&self->unk20)[0] = 0;
    reinterpret_cast<void(__fastcall*)(void*)>(DAT_142c176f8)(self);
    self->unk08 = self->data;
    detail_FixedString_Append_6(self, arg);
}
}   // namespace f4m_1425974e0

// @f4 0x142597510
// bnet::UgcEditInfo::SetTitle   ugceditinfo.h:283
namespace f4m_142597520 {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

// Vector of pointers (std::vector layout): first, last, end.
struct PtrVectorStandIn : std::_Container_base0 {
    void **first;  // +0x00
    void **last;   // +0x08
    void **end;    // +0x10

    void clear()
    {
        this->_Orphan_all();
        last = first;
    }
};

struct ListStandIn {
    PtrVectorStandIn items;  // +0x00
    size_t count;            // +0x18
    volatile bool dirty;     // +0x20
    void *unk28;             // +0x28
    void *unk30;             // +0x30
    void *unk38;             // +0x38
    void *unk40;             // +0x40
    void *unk48;             // +0x48
    void *unk50;             // +0x50
    void *unk58;             // +0x58
    void *unk60;             // +0x60
    void *unk68;             // +0x68
    void *unk70;             // +0x70
    void *unk78;             // +0x78
    void *unk80;             // +0x80
    void *unk88;             // +0x88
    void *unk90;             // +0x90
    void *unk98;             // +0x98
    bool ready;              // +0xa0
};

void detail_FixedString_Append(ListStandIn *self, void *arg);

// Empty the list, rebuild it from the argument, then mark it ready.
void bnet_UgcEditInfo_SetTitle(ListStandIn *self, void *arg)
{
    self->count = 0;
    self->dirty = false;
    self->items.clear();
    detail_FixedString_Append(self, arg);
    self->ready = true;
}
}   // namespace f4m_142597520

// @f4 0x1425975c0
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_1425975d0 {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void BSTArrayInternal_SwapElements(Record16* first, Record16* second, Record16* result, uint64_t size);

void BSTArray_Swap(RecordArray* object, uint32_t firstIndex, uint32_t secondIndex)
{
    Record16 result;
    BSTArrayInternal_SwapElements(object->elements + firstIndex, object->elements + secondIndex, &result, sizeof(Record16));
}
}   // namespace f4m_1425975d0

// @f4 0x142597600
// BSTArrayInternal::SwapItems<BSStringT<char,-1,DynamicMemoryManagementPol>,16>::Swap   bstarray.inl:1231
namespace f4m_142597610 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_Swap(Arg* a, Arg* b)
{
    Scratch scratch;
    BSTArrayInternal_SwapElements(a, b, &scratch, 16);
}
}   // namespace f4m_142597610

// @f4 0x142597620
// std::vector<char,bnet::_impl::StdAllocator<char> >::_Assign_rv   vector:824
namespace f4m_142597630 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Swap_all(_Container_base0& right);
};
}

// A std::vector of pointers, as laid out by the C++ library.
struct PointerVector142597630 : std::_Container_base0 {
    void** first;
    void** last;
    void** end;

    void AssignMove(PointerVector142597630& right);
};

// src: reasoned name (std::vector move assignment: takes over the other vector's storage)
void PointerVector142597630::AssignMove(PointerVector142597630& right)
{
    _Swap_all(right);
    first = right.first;
    last = right.last;
    end = right.end;
    right.first = 0;
    right.last = 0;
    right.end = 0;
}
}   // namespace f4m_142597630

// @f4 0x142597730
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryMan   functional:239
namespace f4m_142597740 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* DAT_14303bb38[];

Object* std_Func_impl_Copy(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x48, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_14303bb38;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace f4m_142597740

// @f4 0x1425977c0
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArray   functional:239
namespace f4m_1425977d0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* DAT_14303baf8[];

Object* std_Func_impl_Copy_2(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x48, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_14303baf8;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace f4m_1425977d0

// @f4 0x142597850
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &,enum BSPl   functional:239
namespace f4m_142597860 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Allocate from the heap: size, alignment, aligned.
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// vftable of std::_Func_impl<_Callable_obj<_Bind<..., BSPlatform::BSModsManager ...>>> (src: RTTI)
extern const void* const DAT_14303ba78[];

// Stand-in for the std::function implementation object holding
// std::bind(&BSPlatform::BSModsManager::<callback>, manager, _1, _2, _3, result, content).
struct ModsManagerBoundCallback
{
    const void* const* vftable;  // 00
    void* method;                // 08 member function pointer
    void* methodAdjust;          // 10
    void* manager;               // 18
    void* placeholders[3];       // 20
    void* boundArg;              // 38
    void* unused40;              // 40

    ModsManagerBoundCallback* Copy(void* where) const;
};

// src: RTTI - std::_Func_impl<...>::_Copy, virtual slot 0: copy the callable into `where`, or a new heap block.
ModsManagerBoundCallback* ModsManagerBoundCallback::Copy(void* where) const
{
    if (where == NULL)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        where = MemoryManager_Allocate(DAT_1438cc980, sizeof(ModsManagerBoundCallback), 0, false);
        if (where == NULL)
        {
            std::_Xbad_alloc();
        }
    }
    ModsManagerBoundCallback* copy = static_cast<ModsManagerBoundCallback*>(where);
    copy->vftable = DAT_14303ba78;
    copy->method = method;
    copy->methodAdjust = methodAdjust;
    copy->manager = manager;
    copy->boundArg = boundArg;
    return copy;
}
}   // namespace f4m_142597860

// @f4 0x1425978e0
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,enum BSPlatform::BNetResult *),void,BSPlatf   functional:239
namespace f4m_1425978f0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	char pad18[0x10];
	unsigned __int64 u28;
	char pad30[0x8];
};
extern void* DAT_14303ba38[];

Object* std_Func_impl_Copy_3(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x38, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_14303ba38;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u28 = apThis->u28;
	return pObject;
}
}   // namespace f4m_1425978f0

// @f4 0x142597960
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,char const *,enum BSPlatform::BNetResult *)   functional:239
namespace f4m_142597970 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	char pad18[0x18];
	unsigned __int64 u30;
	char pad38[0x8];
};
extern void* DAT_14303bab8[];

Object* std_Func_impl_Copy_4(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x40, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_14303bab8;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u30 = apThis->u30;
	return pObject;
}
}   // namespace f4m_142597970

// @f4 0x1425979e0
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,char const *,enum BSPlatform::BNetResult *,   functional:239
namespace f4m_1425979f0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* DAT_14303b9f8[];

Object* std_Func_impl_Copy_5(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x48, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_14303b9f8;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace f4m_1425979f0

// @f4 0x142597ad0
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryMan   functional:239
namespace f4m_142597ae0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSPlatform::BSModsManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSStringT<char>>&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct ModsManagerStringArrayBindFuncImpl
{
    virtual ModsManagerStringArrayBindFuncImpl* _Copy(void* where) = 0;
    virtual ModsManagerStringArrayBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* strings) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ModsManagerStringArrayBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ModsManagerStringArrayBindFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142597ae0

// @f4 0x142597b30
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArray   functional:239
namespace f4m_142597b40 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSPlatform::BSModsManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSUserContent>&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct ModsManagerUserContentArrayBindFuncImpl
{
    virtual ModsManagerUserContentArrayBindFuncImpl* _Copy(void* where) = 0;
    virtual ModsManagerUserContentArrayBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* contents) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ModsManagerUserContentArrayBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ModsManagerUserContentArrayBindFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142597b40

// @f4 0x142597b90
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &,enum BSPl   functional:239
namespace f4m_142597ba0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSPlatform::BSModsManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSUserContent&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct ModsManagerUserContentBindFuncImpl
{
    virtual ModsManagerUserContentBindFuncImpl* _Copy(void* where) = 0;
    virtual ModsManagerUserContentBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* content) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ModsManagerUserContentBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ModsManagerUserContentBindFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142597ba0

// @f4 0x142597bf0
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,enum BSPlatform::BNetResult *),void,BSPlatf   functional:239
namespace f4m_142597c00 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSPlatform::BSModsManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct ModsManagerResultBindFuncImpl
{
    virtual ModsManagerResultBindFuncImpl* _Copy(void* where) = 0;
    virtual ModsManagerResultBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ModsManagerResultBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ModsManagerResultBindFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142597c00

// @f4 0x142597c50
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,char const *,enum BSPlatform::BNetResult *)   functional:239
namespace f4m_142597c60 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSPlatform::BSModsManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const char*)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct ModsManagerStringBindFuncImpl
{
    virtual ModsManagerStringBindFuncImpl* _Copy(void* where) = 0;
    virtual ModsManagerStringBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const char* text) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ModsManagerStringBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ModsManagerStringBindFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142597c60

// @f4 0x142597cb0
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,char const *,enum BSPlatform::BNetResult *,   functional:239
namespace f4m_142597cc0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSModsManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const char*)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct ModsManagerStringResultOutBindFuncImpl
{
    virtual ModsManagerStringResultOutBindFuncImpl* _Copy(void* where) = 0;
    virtual ModsManagerStringResultOutBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const char* text) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ModsManagerStringResultOutBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ModsManagerStringResultOutBindFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142597cc0

// @f4 0x142597d20
// std::vector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> > > >::_Destroy   vector:1478
namespace f4m_142597d30 {
extern "C" {
    extern void (*DAT_142c176f8)(void* p);
    extern void (*DAT_1465a34c0)(void* p);
}

struct Elem_142597d30 {
    void* buf;
    void* last;
    void* end;
    uint8_t pad18[0x18];

    void Destroy() {
        if (buf) {
            DAT_142c176f8(this);
            DAT_1465a34c0(buf);
            buf = NULL;
            last = NULL;
            end = NULL;
        }
    }
};


// src: reasoned name
void DestroyRange_142597d30(void* unused, Elem_142597d30* cur, Elem_142597d30* end);


// Destroys and frees element buffers across [cur, end) with stride 0x30.
void DestroyRange_142597d30(void* unused, Elem_142597d30* cur, Elem_142597d30* end)
{
    for (; cur != end; ++cur) {
        if (cur) {
            cur->Destroy();
        }
    }
}
}   // namespace f4m_142597d30

// @f4 0x142597d90
// std::vector<bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> > > >::_Destroy   vector:1478
namespace f4m_142597da0 {
extern "C" {
    extern void (*DAT_142c176f8)(void* p);
    extern void (*DAT_1465a34c0)(void* p);
}

struct Elem_142597da0 {
    void* buf;
    void* last;
    void* end;
    uint8_t pad18[0x28];

    void Destroy() {
        if (buf) {
            DAT_142c176f8(this);
            DAT_1465a34c0(buf);
            buf = NULL;
            last = NULL;
            end = NULL;
        }
    }
};


// src: reasoned name
void DestroyRange_142597da0(void* unused, Elem_142597da0* cur, Elem_142597da0* end);


// Destroys and frees element buffers across [cur, end) with stride 0x40.
void DestroyRange_142597da0(void* unused, Elem_142597da0* cur, Elem_142597da0* end)
{
    for (; cur != end; ++cur) {
        if (cur) {
            cur->Destroy();
        }
    }
}
}   // namespace f4m_142597da0

// @f4 0x142597e00
// std::vector<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > > >::_Destroy   vector:1478
namespace f4m_142597e10 {
extern "C" {
    extern void (*DAT_142c176f8)(void* p);
    extern void (*DAT_1465a34c0)(void* p);
}

struct Elem_142597e10 {
    void* buf;
    void* last;
    void* end;
    uint8_t pad18[0x48];

    void Destroy() {
        if (buf) {
            DAT_142c176f8(this);
            DAT_1465a34c0(buf);
            buf = NULL;
            last = NULL;
            end = NULL;
        }
    }
};


// src: reasoned name
void DestroyRange_142597e10(void* unused, Elem_142597e10* cur, Elem_142597e10* end);


// Destroys and frees element buffers across [cur, end) with stride 0x60.
void DestroyRange_142597e10(void* unused, Elem_142597e10* cur, Elem_142597e10* end)
{
    for (; cur != end; ++cur) {
        if (cur) {
            cur->Destroy();
        }
    }
}
}   // namespace f4m_142597e10

// @f4 0x142597e70
// std::vector<bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> > > >::_Destroy   vector:1478
namespace f4m_142597e80 {
extern "C" {
    extern void (*DAT_142c176f8)(void* p);
    extern void (*DAT_1465a34c0)(void* p);
}

struct Elem_142597e80 {
    void* buf;
    void* last;
    void* end;
    uint8_t pad18[0x88];

    void Destroy() {
        if (buf) {
            DAT_142c176f8(this);
            DAT_1465a34c0(buf);
            buf = NULL;
            last = NULL;
            end = NULL;
        }
    }
};


// src: reasoned name
void DestroyRange_142597e80(void* unused, Elem_142597e80* cur, Elem_142597e80* end);


// Destroys and frees element buffers across [cur, end) with stride 0xa0.
void DestroyRange_142597e80(void* unused, Elem_142597e80* cur, Elem_142597e80* end)
{
    for (; cur != end; ++cur) {
        if (cur) {
            cur->Destroy();
        }
    }
}
}   // namespace f4m_142597e80

// @f4 0x142597ef0
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryMan   functional:239
namespace f4m_142597f00 {
struct Object {
    uint8_t unknown000[8];
    void (*unknown008)(void*, uint32_t, void*, void*, uint64_t, uint64_t);
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[0x18];
    void* unknown038;
};

void std_Func_impl_Do_call(Object* object, const uint32_t& value, void* const& source, void* context)
{
    object->unknown008(object->unknown038, value, source, context, object->unknown018, object->unknown010);
}
}   // namespace f4m_142597f00

// @f4 0x142597f20
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArray   functional:239
namespace f4m_142597f30 {
struct Object {
    uint8_t unknown000[8];
    void (*unknown008)(void*, uint32_t, void*, void*, uint64_t, uint64_t);
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[0x18];
    void* unknown038;
};

void std_Func_impl_Do_call_2(Object* object, const uint32_t& value, void* const& source, void* context)
{
    object->unknown008(object->unknown038, value, source, context, object->unknown018, object->unknown010);
}
}   // namespace f4m_142597f30

// @f4 0x142597f50
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &,enum BSPl   functional:239
namespace f4m_142597f60 {
struct Object {
    uint8_t unknown000[8];
    void (*unknown008)(void*, uint32_t, void*, void*, uint64_t, uint64_t);
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[0x18];
    void* unknown038;
};

void std_Func_impl_Do_call_3(Object* object, const uint32_t& value, void* const& source, void* context)
{
    object->unknown008(object->unknown038, value, source, context, object->unknown018, object->unknown010);
}
}   // namespace f4m_142597f60

// @f4 0x142597f80
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,enum BSPlatform::BNetResult *),void,BSPlatf   functional:239
namespace f4m_142597f90 {
extern "C" {
    extern void FUN_142597f90_target(void* rcx, uint32_t edx, void* r8, void* r9);
}

void std_Func_impl_Do_call_4(void* rcx, void* rdx, void* r8) {
    void* r9 = *(void**)((uint8_t*)rcx + 0x10);
    void* r8_ptr = *(void**)(r8);
    uint32_t edx = *(uint32_t*)(rdx);
    void* rax = rcx;
    void* rcx_new = *(void**)((uint8_t*)rcx + 0x28);

    void (*vtable_call)(void*, uint32_t, void*, void*) = (void (*)(void*, uint32_t, void*, void*))(*(void**)((uint8_t*)rax + 8));
    vtable_call(rcx_new, edx, r8_ptr, r9);
}
}   // namespace f4m_142597f90

// @f4 0x142597fa0
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,char const *,enum BSPlatform::BNetResult *)   functional:239
namespace f4m_142597fb0 {
typedef void (*FUN_142597fb0_Fn)(void* target, uint32_t a, void* b, void* c, void* user);

// Reasoned: a bound callback; invokes it on the target (0x30) with the user data (0x10).
struct FUN_142597fb0_Callback
{
    void std_Func_impl_Do_call_5(const uint32_t* a, void* const* b, void* const* c);

    uint64_t         unk00;
    FUN_142597fb0_Fn fn;     // 0x08
    void*            user;   // 0x10
    uint8_t          unk18[0x18];
    void*            target; // 0x30
};

void FUN_142597fb0_Callback::std_Func_impl_Do_call_5(const uint32_t* a, void* const* b, void* const* c)
{
    fn(target, *a, *b, *c, user);
}
}   // namespace f4m_142597fb0

// @f4 0x142597fd0
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,char const *,enum BSPlatform::BNetResult *,   functional:239
namespace f4m_142597fe0 {
struct Object {
    uint8_t unknown000[8];
    void (*unknown008)(void*, uint32_t, void*, void*, uint64_t, uint64_t);
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[0x18];
    void* unknown038;
};

void std_Func_impl_Do_call_6(Object* object, const uint32_t& value, void* const& source, void* const& context)
{
    object->unknown008(object->unknown038, value, source, context, object->unknown018, object->unknown010);
}
}   // namespace f4m_142597fe0

// @f4 0x142598150
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryMan   functional:239
namespace f4m_142598160 {
// A linked node whose second link field sits at offset 0x08.
struct LinkedObjectC {
    void* unk00;
    void* unk08;
};

// Returns the address of the node's second link field.
void** std_Func_impl_Get(LinkedObjectC* self)
{
    return &self->unk08;
}
}   // namespace f4m_142598160

// @f4 0x142598160
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArray   functional:239
namespace f4m_142598170 {
// A linked node whose forward link sits at offset 0x08.
struct LinkedObjectD {
    void* unk00;
    void* unk08;
};

// Returns the address of the node's link field.
void** std_Func_impl_Get_2(LinkedObjectD* self)
{
    return &self->unk08;
}
}   // namespace f4m_142598170

// @f4 0x142598170
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &,enum BSPl   functional:239
namespace f4m_142598180 {
// src: reasoned name: accessor returning the address of the member at offset 0x08.

struct StdFuncImpl_142598180 {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void** std_Func_impl_Get_3(StdFuncImpl_142598180* self) {
    return &self->m_value;
}
}   // namespace f4m_142598180

// @f4 0x142598180
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,enum BSPlatform::BNetResult *),void,BSPlatf   functional:239
namespace f4m_142598190 {
// src: reasoned name: accessor returning the address of the member at offset 0x08.

struct StdFuncImpl_142598190 {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void** std_Func_impl_Get_4(StdFuncImpl_142598190* self) {
    return &self->m_value;
}
}   // namespace f4m_142598190

// @f4 0x142598190
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,char const *,enum BSPlatform::BNetResult *)   functional:239
namespace f4m_1425981a0 {
// The callable node whose data pointer sits at offset 0x08.
struct FuncImplHolder {
    void* unk00;
    void* unk08;
};

// Returns the address of the node's second field.
void** std_Func_impl_Get_5(FuncImplHolder* self)
{
    return &self->unk08;
}
}   // namespace f4m_1425981a0

// @f4 0x1425981a0
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,char const *,enum BSPlatform::BNetResult *,   functional:239
namespace f4m_1425981b0 {
// src: reasoned name: accessor returning the address of the member at offset 0x08.

struct StdFuncImpl_1425981b0 {
    void* m_vftable;  // 0x00
    void* m_value;  // 0x08
};

void** std_Func_impl_Get_6(StdFuncImpl_1425981b0* self) {
    return &self->m_value;
}
}   // namespace f4m_1425981b0

// @f4 0x1425981b0
// std::tuple<BSStringT<char,-1,DynamicMemoryManagementPol> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_1425981c0 {
void* std_tuple_Get_rest(void* value)
{
    return value;
}
}   // namespace f4m_1425981c0

// @f4 0x1425981c0
// std::tuple<BSStringT<char,-1,DynamicMemoryManagementPol> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_1425981d0 {
void* std_tuple_Get_rest_2(void* value)
{
    return value;
}
}   // namespace f4m_1425981d0

// @f4 0x1425981d0
// std::tuple<BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil   tuple:521
namespace f4m_1425981e0 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_3(void* object)
{
    return object;
}
}   // namespace f4m_1425981e0

// @f4 0x1425981e0
// std::tuple<BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil   tuple:521
namespace f4m_1425981f0 {
void* std_tuple_Get_rest_4(void* value)
{
    return value;
}
}   // namespace f4m_1425981f0

// @f4 0x1425981f0
// std::tuple<BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_re   tuple:521
namespace f4m_142598200 {
void* std_tuple_Get_rest_5(void* value)
{
    return value;
}
}   // namespace f4m_142598200

// @f4 0x142598200
// std::tuple<BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_re   tuple:521
namespace f4m_142598210 {
void* std_tuple_Get_rest_6(void* value)
{
    return value;
}
}   // namespace f4m_142598210

// @f4 0x142598210
// std::tuple<BSPlatform::BSModsManager *,std::_Ph<1>,std::_Ph<2>,enum BSPlatform::BNetResult *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_142598220 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_7(void* object)
{
    return object;
}
}   // namespace f4m_142598220

// @f4 0x142598220
// std::tuple<BSPlatform::BSModsManager *,std::_Ph<1>,std::_Ph<2>,enum BSPlatform::BNetResult *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_142598230 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_8(void* object)
{
    return object;
}
}   // namespace f4m_142598230

// @f4 0x142598230
// std::tuple<BSPlatform::BSModsManager *,std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSStringT<char,-1,DynamicMemoryManagementPol> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   tuple:521
namespace f4m_142598240 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_9(void* object)
{
    return object;
}
}   // namespace f4m_142598240

// @f4 0x142598240
// std::tuple<BSPlatform::BSModsManager *,std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSStringT<char,-1,DynamicMemoryManagementPol> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   tuple:521
namespace f4m_142598250 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_10(void* object)
{
    return object;
}
}   // namespace f4m_142598250

// @f4 0x142598250
// std::tuple<BSPlatform::BSModsManager *,std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> *,std::_Nil,std::   tuple:521
namespace f4m_142598260 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_11(void* object)
{
    return object;
}
}   // namespace f4m_142598260

// @f4 0x142598260
// std::tuple<BSPlatform::BSModsManager *,std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> *,std::_Nil,std::   tuple:521
namespace f4m_142598270 {
void* std_tuple_Get_rest_12(void* value)
{
    return value;
}
}   // namespace f4m_142598270

// @f4 0x142598270
// std::tuple<BSPlatform::BSModsManager *,std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::   tuple:521
namespace f4m_142598280 {
void* std_tuple_Get_rest_13(void* value)
{
    return value;
}
}   // namespace f4m_142598280

// @f4 0x142598280
// std::tuple<BSPlatform::BSModsManager *,std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::   tuple:521
namespace f4m_142598290 {
void* std_tuple_Get_rest_14(void* value)
{
    return value;
}
}   // namespace f4m_142598290

// @f4 0x142598290
// std::tuple<BSPlatform::BSModsManager *,std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSPlatform::BSUserContent *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   tuple:521
namespace f4m_1425982a0 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_15(void* object)
{
    return object;
}
}   // namespace f4m_1425982a0

// @f4 0x1425982a0
// std::tuple<BSPlatform::BSModsManager *,std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSPlatform::BSUserContent *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   tuple:521
namespace f4m_1425982b0 {
void* std_tuple_Get_rest_16(void* value)
{
    return value;
}
}   // namespace f4m_1425982b0

// @f4 0x1425982b0
// std::tuple<BSPlatform::BSModsManager *,std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_1425982c0 {
void* std_tuple_Get_rest_17(void* value)
{
    return value;
}
}   // namespace f4m_1425982c0

// @f4 0x1425982c0
// std::tuple<BSPlatform::BSModsManager *,std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_1425982d0 {
void* std_tuple_Get_rest_18(void* value)
{
    return value;
}
}   // namespace f4m_1425982d0

// @f4 0x1425982d0
// std::tuple<BSPlatform::BSUserContent *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_1425982e0 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_19(void* object)
{
    return object;
}
}   // namespace f4m_1425982e0

// @f4 0x1425982e0
// std::tuple<BSPlatform::BSUserContent *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_1425982f0 {
void* std_tuple_Get_rest_20(void* value)
{
    return value;
}
}   // namespace f4m_1425982f0

// @f4 0x1425982f0
// std::tuple<enum BSPlatform::BNetResult *,BSStringT<char,-1,DynamicMemoryManagementPol> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:   tuple:521
namespace f4m_142598300 {
void* std_tuple_Get_rest_21(void* value)
{
    return value;
}
}   // namespace f4m_142598300

// @f4 0x142598300
// std::tuple<enum BSPlatform::BNetResult *,BSStringT<char,-1,DynamicMemoryManagementPol> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>:   tuple:521
namespace f4m_142598310 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_22(void* object)
{
    return object;
}
}   // namespace f4m_142598310

// @f4 0x142598310
// std::tuple<enum BSPlatform::BNetResult *,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil   tuple:521
namespace f4m_142598320 {
void* std_tuple_Get_rest_23(void* value)
{
    return value;
}
}   // namespace f4m_142598320

// @f4 0x142598320
// std::tuple<enum BSPlatform::BNetResult *,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil   tuple:521
namespace f4m_142598330 {
void* std_tuple_Get_rest_24(void* value)
{
    return value;
}
}   // namespace f4m_142598330

// @f4 0x142598330
// std::tuple<enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil   tuple:521
namespace f4m_142598340 {
void* std_tuple_Get_rest_25(void* value)
{
    return value;
}
}   // namespace f4m_142598340

// @f4 0x142598340
// std::tuple<enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil   tuple:521
namespace f4m_142598350 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_26(void* object)
{
    return object;
}
}   // namespace f4m_142598350

// @f4 0x142598350
// std::tuple<enum BSPlatform::BNetResult *,BSPlatform::BSUserContent *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_142598360 {
void* std_tuple_Get_rest_27(void* value)
{
    return value;
}
}   // namespace f4m_142598360

// @f4 0x142598360
// std::tuple<enum BSPlatform::BNetResult *,BSPlatform::BSUserContent *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_142598370 {
void* std_tuple_Get_rest_28(void* value)
{
    return value;
}
}   // namespace f4m_142598370

// @f4 0x142598370
// std::tuple<enum BSPlatform::BNetResult *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_142598380 {
void* std_tuple_Get_rest_29(void* value)
{
    return value;
}
}   // namespace f4m_142598380

// @f4 0x142598380
// std::tuple<enum BSPlatform::BNetResult *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_142598390 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_30(void* object)
{
    return object;
}
}   // namespace f4m_142598390

// @f4 0x142598390
// std::tuple<std::_Ph<1>,std::_Ph<2>,enum BSPlatform::BNetResult *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_1425983a0 {
void* std_tuple_Get_rest_31(void* value)
{
    return value;
}
}   // namespace f4m_1425983a0

// @f4 0x1425983a0
// std::tuple<std::_Ph<1>,std::_Ph<2>,enum BSPlatform::BNetResult *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_1425983b0 {
void* std_tuple_Get_rest_32(void* value)
{
    return value;
}
}   // namespace f4m_1425983b0

// @f4 0x1425983b0
// std::tuple<std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSStringT<char,-1,DynamicMemoryManagementPol> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   tuple:521
namespace f4m_1425983c0 {
void* std_tuple_Get_rest_33(void* value)
{
    return value;
}
}   // namespace f4m_1425983c0

// @f4 0x1425983c0
// std::tuple<std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSStringT<char,-1,DynamicMemoryManagementPol> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   tuple:521
namespace f4m_1425983d0 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_34(void* object)
{
    return object;
}
}   // namespace f4m_1425983d0

// @f4 0x1425983d0
// std::tuple<std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std   tuple:521
namespace f4m_1425983e0 {
void* std_tuple_Get_rest_35(void* value)
{
    return value;
}
}   // namespace f4m_1425983e0

// @f4 0x1425983e0
// std::tuple<std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std   tuple:521
namespace f4m_1425983f0 {
void* std_tuple_Get_rest_36(void* value)
{
    return value;
}
}   // namespace f4m_1425983f0

// @f4 0x1425983f0
// std::tuple<std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std   tuple:521
namespace f4m_142598400 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_37(void* object)
{
    return object;
}
}   // namespace f4m_142598400

// @f4 0x142598400
// std::tuple<std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std   tuple:521
namespace f4m_142598410 {
void* std_tuple_Get_rest_38(void* value)
{
    return value;
}
}   // namespace f4m_142598410

// @f4 0x142598410
// std::tuple<std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSPlatform::BSUserContent *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_142598420 {
void* std_tuple_Get_rest_39(void* value)
{
    return value;
}
}   // namespace f4m_142598420

// @f4 0x142598420
// std::tuple<std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSPlatform::BSUserContent *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_142598430 {
void* std_tuple_Get_rest_40(void* value)
{
    return value;
}
}   // namespace f4m_142598430

// @f4 0x142598430
// std::tuple<std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_142598440 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_41(void* object)
{
    return object;
}
}   // namespace f4m_142598440

// @f4 0x142598440
// std::tuple<std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_142598450 {
void* std_tuple_Get_rest_42(void* value)
{
    return value;
}
}   // namespace f4m_142598450

// @f4 0x142598450
// std::tuple<std::_Ph<2>,enum BSPlatform::BNetResult *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_142598460 {
void* std_tuple_Get_rest_43(void* value)
{
    return value;
}
}   // namespace f4m_142598460

// @f4 0x142598460
// std::tuple<std::_Ph<2>,enum BSPlatform::BNetResult *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_142598470 {
void* std_tuple_Get_rest_44(void* value)
{
    return value;
}
}   // namespace f4m_142598470

// @f4 0x142598470
// std::tuple<std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSStringT<char,-1,DynamicMemoryManagementPol> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   tuple:521
namespace f4m_142598480 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_45(void* object)
{
    return object;
}
}   // namespace f4m_142598480

// @f4 0x142598480
// std::tuple<std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSStringT<char,-1,DynamicMemoryManagementPol> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   tuple:521
namespace f4m_142598490 {
void* std_tuple_Get_rest_46(void* value)
{
    return value;
}
}   // namespace f4m_142598490

// @f4 0x142598490
// std::tuple<std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   tuple:521
namespace f4m_1425984a0 {
void* std_tuple_Get_rest_47(void* value)
{
    return value;
}
}   // namespace f4m_1425984a0

// @f4 0x1425984a0
// std::tuple<std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   tuple:521
namespace f4m_1425984b0 {
void* std_tuple_Get_rest_48(void* value)
{
    return value;
}
}   // namespace f4m_1425984b0

// @f4 0x1425984b0
// std::tuple<std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   tuple:521
namespace f4m_1425984c0 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_49(void* object)
{
    return object;
}
}   // namespace f4m_1425984c0

// @f4 0x1425984c0
// std::tuple<std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   tuple:521
namespace f4m_1425984d0 {
void* std_tuple_Get_rest_50(void* value)
{
    return value;
}
}   // namespace f4m_1425984d0

// @f4 0x1425984d0
// std::tuple<std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSPlatform::BSUserContent *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_1425984e0 {
void* std_tuple_Get_rest_51(void* value)
{
    return value;
}
}   // namespace f4m_1425984e0

// @f4 0x1425984e0
// std::tuple<std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSPlatform::BSUserContent *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_1425984f0 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_52(void* object)
{
    return object;
}
}   // namespace f4m_1425984f0

// @f4 0x1425984f0
// std::tuple<std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_142598500 {
void* std_tuple_Get_rest_53(void* value)
{
    return value;
}
}   // namespace f4m_142598500

// @f4 0x142598500
// std::tuple<std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_142598510 {
void* std_tuple_Get_rest_54(void* value)
{
    return value;
}
}   // namespace f4m_142598510

// @f4 0x142598510
// std::tuple<std::_Ph<3>,enum BSPlatform::BNetResult *,BSStringT<char,-1,DynamicMemoryManagementPol> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil   tuple:521
namespace f4m_142598520 {
void* std_tuple_Get_rest_55(void* value)
{
    return value;
}
}   // namespace f4m_142598520

// @f4 0x142598520
// std::tuple<std::_Ph<3>,enum BSPlatform::BNetResult *,BSStringT<char,-1,DynamicMemoryManagementPol> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil   tuple:521
namespace f4m_142598530 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_56(void* object)
{
    return object;
}
}   // namespace f4m_142598530

// @f4 0x142598530
// std::tuple<std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   tuple:521
namespace f4m_142598540 {
void* std_tuple_Get_rest_57(void* value)
{
    return value;
}
}   // namespace f4m_142598540

// @f4 0x142598540
// std::tuple<std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   tuple:521
namespace f4m_142598550 {
void* std_tuple_Get_rest_58(void* value)
{
    return value;
}
}   // namespace f4m_142598550

// @f4 0x142598550
// std::tuple<std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   tuple:521
namespace f4m_142598560 {
void* std_tuple_Get_rest_59(void* value)
{
    return value;
}
}   // namespace f4m_142598560

// @f4 0x142598560
// std::tuple<std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   tuple:521
namespace f4m_142598570 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_60(void* object)
{
    return object;
}
}   // namespace f4m_142598570

// @f4 0x142598570
// std::tuple<std::_Ph<3>,enum BSPlatform::BNetResult *,BSPlatform::BSUserContent *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_142598580 {
void* std_tuple_Get_rest_61(void* value)
{
    return value;
}
}   // namespace f4m_142598580

// @f4 0x142598580
// std::tuple<std::_Ph<3>,enum BSPlatform::BNetResult *,BSPlatform::BSUserContent *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_142598590 {
void* std_tuple_Get_rest_62(void* value)
{
    return value;
}
}   // namespace f4m_142598590

// @f4 0x142598590
// std::tuple<std::_Ph<3>,enum BSPlatform::BNetResult *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_1425985a0 {
void* std_tuple_Get_rest_63(void* value)
{
    return value;
}
}   // namespace f4m_1425985a0

// @f4 0x1425985a0
// std::tuple<std::_Ph<3>,enum BSPlatform::BNetResult *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_rest   tuple:521
namespace f4m_1425985b0 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_64(void* object)
{
    return object;
}
}   // namespace f4m_1425985b0

// @f4 0x1425985b0
// std::_Vector_alloc<0,std::_Vec_base_types<char,bnet::_impl::StdAllocator<char> > >::_Getal   vector:646
namespace f4m_1425985c0 {
void* std_Vector_alloc_Getal(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_1425985c0

// @f4 0x1425985c0
// std::_Vector_alloc<0,std::_Vec_base_types<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >    vector:646
namespace f4m_1425985d0 {
void* std_Vector_alloc_Getal_2(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_1425985d0

// @f4 0x1425985d0
// std::_Vector_alloc<0,std::_Vec_base_types<bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> >    vector:646
namespace f4m_1425985e0 {
// Returns its second argument unchanged.
void* std_Vector_alloc_Getal_3(void* object, void* value)
{
    return value;
}
}   // namespace f4m_1425985e0

// @f4 0x1425985e0
// std::_Vector_alloc<0,std::_Vec_base_types<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >    vector:646
namespace f4m_1425985f0 {
void* std_Vector_alloc_Getal_4(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_1425985f0

// @f4 0x1425985f0
// std::_Vector_alloc<0,std::_Vec_base_types<bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char>    vector:646
namespace f4m_142598600 {
void* std_Vector_alloc_Getal_5(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_142598600

// @f4 0x142598600
// std::_Vector_alloc<0,std::_Vec_base_types<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> > >::_Getal   vector:646
namespace f4m_142598610 {
void* std_Vector_alloc_Getal_6(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_142598610

// @f4 0x142598610
// std::vector<char,bnet::_impl::StdAllocator<char> >::_Grow_to   vector:1484
namespace f4m_142598620 {
struct ByteBuffer
{
    const unsigned char* begin;
    const unsigned char* end;
    const unsigned char* limit;

    size_t std_vector_Grow_to(size_t minimum) const;
};

size_t ByteBuffer::std_vector_Grow_to(size_t minimum) const
{
    size_t capacity = static_cast<size_t>(limit - begin);
    const size_t extra = capacity / 2;
    capacity = size_t(-1) - extra < capacity ? 0 : capacity + extra;
    if (capacity < minimum)
        capacity = minimum;
    return capacity;
}
}   // namespace f4m_142598620

// @f4 0x142598650
// std::vector<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > > >::_Grow_to   vector:1484
namespace f4m_142598660 {
size_t std_vector_Grow_to_2(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 96);
    const size_t maxSize = 0x2aaaaaaaaaaaaaaULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace f4m_142598660

// @f4 0x1425986b0
// std::vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >::_Grow_to   vector:1484
namespace f4m_1425986c0 {
struct Buffer
{
    uint32_t* begin;
    uint8_t unknown008[0x8];
    uint32_t* end;
};

uint64_t std_vector_Grow_to_3(const Buffer* buffer, uint64_t value)
{
    uint64_t capacity = buffer->end - buffer->begin;
    uint64_t half = capacity >> 1;
    uint64_t limit = 0x3fffffffffffffffULL - half;
    if (limit < capacity)
        capacity = 0;
    else
        capacity += half;
    if (capacity < value)
        capacity = value;
    return capacity;
}
}   // namespace f4m_1425986c0

// @f4 0x1425986f0
// std::vector<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > > >::_Inside   vector:1495
namespace f4m_142598700 {
struct Range
{
    uint64_t lower;
    uint64_t upper;
};

bool std_vector_Inside(const Range* range, uint64_t value)
{
    if (value < range->upper && range->lower <= value)
        return true;
    return false;
}
}   // namespace f4m_142598700

// @f4 0x142598710
// std::vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >::_Inside   vector:1495
namespace f4m_142598720 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_Inside_2(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_142598720

// @f4 0x142598730
// std::vector<char,bnet::_impl::StdAllocator<char> >::_Make_iter   vector:1001
namespace f4m_142598740 {
// An eight-byte result returned through memory.
struct Result_142598740
{
    Result_142598740(void* value) : value(value) {}

    void* value;
};

struct Object_142598740
{
    Result_142598740 std_vector_Make_iter(void* value);
};

// Wraps the value.
Result_142598740 Object_142598740::std_vector_Make_iter(void* value)
{
    return Result_142598740(value);
}
}   // namespace f4m_142598740

// @f4 0x142598740
// std::vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >::_Make_iter   vector:1001
namespace f4m_142598750 {
// Opaque handle wrapping a single pointer.
struct Handle
{
    void* value;
};

struct HandleFactory
{
    Handle std_vector_Make_iter_2(void* value);
};

// Wraps the given pointer in a handle.
Handle HandleFactory::std_vector_Make_iter_2(void* value)
{
    Handle handle;
    handle.value = value;
    return handle;
}
}   // namespace f4m_142598750

// @f4 0x142598750
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryMan   functional:239
namespace f4m_142598760 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* DAT_14303bb38[];

Object* std_Func_impl_Move(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x48, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_14303bb38;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace f4m_142598760

// @f4 0x1425987e0
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArray   functional:239
namespace f4m_1425987f0 {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern const unsigned char DAT_14303baf8[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void MemoryManager_UpdateInitState(void* cbuffer, unsigned* initFence);                         // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned int align, bool zeroed); // MemoryManager::Allocate       // src: PDB 1.10.155

// Layout of the callable object stored by a std::function wrapper.
struct BoundCallable
{
    const void* vftable;          // 0x00
    const void* memberFunction;   // 0x08
    const void* firstBoundArg;    // 0x10
    const void* secondBoundArg;   // 0x18
    unsigned char reserved[0x18]; // 0x20 - 0x37
    const void* thirdBoundArg;    // 0x38
};

// Moves the wrapped callable into a heap storage block, allocating one when needed.
void* std_Func_impl_Move_2(BoundCallable* self, BoundCallable* where)
{
    if (where == nullptr)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        where = (BoundCallable*)MemoryManager_Allocate(DAT_1438cc980, 0x48, 0, false);
        if (where == nullptr)
        {
            std::_Xbad_alloc();
            __debugbreak();
        }
    }
    where->vftable = DAT_14303baf8;
    where->memberFunction = self->memberFunction;
    where->firstBoundArg = self->firstBoundArg;
    where->secondBoundArg = self->secondBoundArg;
    where->thirdBoundArg = self->thirdBoundArg;
    return where;
}
}   // namespace f4m_1425987f0

// @f4 0x142598870
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &,enum BSPl   functional:239
namespace f4m_142598880 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* DAT_14303ba78[];

Object* std_Func_impl_Move_3(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x48, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_14303ba78;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace f4m_142598880

// @f4 0x142598900
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,enum BSPlatform::BNetResult *),void,BSPlatf   functional:239
namespace f4m_142598910 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	char pad18[0x10];
	unsigned __int64 u28;
	char pad30[0x8];
};
extern void* DAT_14303ba38[];

Object* std_Func_impl_Move_4(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x38, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_14303ba38;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u28 = apThis->u28;
	return pObject;
}
}   // namespace f4m_142598910

// @f4 0x142598980
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,char const *,enum BSPlatform::BNetResult *)   functional:239
namespace f4m_142598990 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	char pad18[0x18];
	unsigned __int64 u30;
	char pad38[0x8];
};
extern void* DAT_14303bab8[];

Object* std_Func_impl_Move_5(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x40, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_14303bab8;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u30 = apThis->u30;
	return pObject;
}
}   // namespace f4m_142598990

// @f4 0x142598a00
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,char const *,enum BSPlatform::BNetResult *,   functional:239
namespace f4m_142598a10 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* DAT_14303b9f8[];

Object* std_Func_impl_Move_6(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x48, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_14303b9f8;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace f4m_142598a10

// @f4 0x142598ac0
// std::vector<char,bnet::_impl::StdAllocator<char> >::_Reallocate   vector:1500
namespace f4m_142598ad0 {
extern char* (*impl_Memory_s_allocator)(unsigned __int64 count);
extern void (*DAT_1465a34c0)(char* block);

namespace bnet { namespace _impl {
    template <class T> class StdAllocator {
    public:
        T* allocate(unsigned __int64 count) { return (T*)impl_Memory_s_allocator(count); }
        void deallocate(T* block, unsigned __int64) { DAT_1465a34c0((char*)block); }
    };
}}

namespace std {
    struct _Container_base0 {
        __declspec(dllimport) void _Orphan_all();
    };
    struct _Nonscalar_ptr_iterator_tag {};
    template <class A> struct _Wrap_alloc : public A {};

    template <class InIt, class FwdIt, class Alloc, class Val>
    FwdIt _Uninit_move(InIt first, InIt last, FwdIt dest, _Wrap_alloc<Alloc>& al, Val*, _Nonscalar_ptr_iterator_tag);

    template <class T, class A> class vector;

    template <> class vector<char, bnet::_impl::StdAllocator<char> > : public _Container_base0 {
    public:
        void _Reallocate(unsigned __int64 _Count);
    private:
        char* _Myfirst;
        char* _Mylast;
        char* _Myend;
    };
}

// src: PC_PDB_2019 0x142598ad0
void std::vector<char, bnet::_impl::StdAllocator<char> >::_Reallocate(unsigned __int64 _Count)
{
    _Wrap_alloc<bnet::_impl::StdAllocator<char> > _Alval;
    char* _Ptr = _Alval.allocate(_Count);
    try {
        std::_Uninit_move<char*, char*, bnet::_impl::StdAllocator<char>, char>(_Myfirst, _Mylast, _Ptr, _Alval, (char*)0, std::_Nonscalar_ptr_iterator_tag());
    } catch (...) {
        _Alval.deallocate(_Ptr, _Count);
        throw;
    }
    unsigned __int64 _Size = _Mylast - _Myfirst;
    if (_Myfirst != 0)
        _Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    _Orphan_all();
    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace f4m_142598ad0

// @f4 0x142598b50
// std::vector<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > > >::_Reallocate   vector:1500
namespace f4m_142598b60 {
namespace std
{
// src: PDB 1.10.155
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}  // namespace std

namespace bnet
{
namespace _impl
{
// src: PDB 1.10.155
class StdAllocator
{
};

// src: PDB 1.10.155
template <unsigned int Size, unsigned int FlagA, unsigned int FlagB, class Allocator>
class FixedString
{
public:
    char storage[96];   // inline text buffer plus its length bookkeeping
};
}  // namespace _impl
}  // namespace bnet

typedef bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator> FixedString64;

// std::_Wrap_alloc<bnet::_impl::StdAllocator<FixedString64> >, an empty allocator wrapper  // src: PDB 1.10.155
struct VectorAllocator
{
};

// std::_Nonscalar_ptr_iterator_tag, an empty iterator-category tag  // src: PDB 1.10.155
struct NonscalarPtrIteratorTag
{
};

// The vector's three-past-the-store layout.  // src: PDB 1.10.155
class FixedStringVector : public std::_Container_base0
{
public:
    FixedString64* _Myfirst;
    FixedString64* _Mylast;
    FixedString64* _Myend;
};

typedef unsigned __int64 (*AllocateFn)(unsigned __int64 size);
typedef void (__cdecl* DeallocateFn)(void* pBlock);

extern AllocateFn impl_Memory_s_allocator;      // allocator entry that hands out raw blocks
extern DeallocateFn DAT_1465a34c0;    // allocator entry that takes them back

extern "C"
{
// std::_Uninit_move<FixedString64 *, FixedString64 *, StdAllocator<FixedString64>, FixedString64>
FixedString64* std_Uninit_move_3(FixedString64* first, FixedString64* last, FixedString64* dest,
    void* allocator, FixedString64* valueType, NonscalarPtrIteratorTag tag);

// std::vector<FixedString64>::_Destroy
void std_vector_Destroy_4(FixedStringVector* self, FixedString64* first, FixedString64* last);
}

// std::_Ptr_cat: pointers to elements that are not scalars report the non-scalar category.
inline NonscalarPtrIteratorTag PtrCategory(FixedString64* first, FixedString64* dest)
{
    NonscalarPtrIteratorTag category;
    return category;
}

// std::_Umove: moves an element range into raw storage using the vector's allocator.
inline FixedString64* Umove(FixedString64* first, FixedString64* last, FixedString64* dest,
    VectorAllocator& allocator)
{
    return std_Uninit_move_3(first, last, dest, &allocator, nullptr, PtrCategory(first, dest));
}

// Grows the vector to a store of count elements: the live range is moved into a fresh block,
// the old block is destroyed and freed, and the vector is repointed at the new one.
void std_vector_Reallocate(FixedStringVector* self, unsigned __int64 count)
{
    FixedString64* newBlock = (FixedString64*)impl_Memory_s_allocator(count * sizeof(FixedString64));
    VectorAllocator allocator;
    try
    {
        Umove(self->_Myfirst, self->_Mylast, newBlock, allocator);
    }
    catch (...)
    {
        DAT_1465a34c0(newBlock);
        throw;
    }

    __int64 liveCount = self->_Mylast - self->_Myfirst;
    if (self->_Myfirst != nullptr)
    {
        std_vector_Destroy_4(self, self->_Myfirst, self->_Mylast);
        DAT_1465a34c0(self->_Myfirst);
    }
    self->_Orphan_all();
    self->_Myend = newBlock + count;
    self->_Mylast = newBlock + liveCount;
    self->_Myfirst = newBlock;
}
}   // namespace f4m_142598b60

// @f4 0x142598c30
// std::vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >::_Reallocate   vector:1500
namespace f4m_142598c40 {
namespace std {
struct _Container_base0
{
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
enum Platform {};
}

extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);

struct PlatformAllocator {};
struct NonscalarPointerIteratorTag {};

bnet::Platform* std_Uninit_move(bnet::Platform* first, bnet::Platform* last,
    bnet::Platform* destination, PlatformAllocator& allocator, bnet::Platform*,
    NonscalarPointerIteratorTag);

class PlatformVector : public std::_Container_base0
{
public:
    void std_vector_Reallocate_2(size_t count);

private:
    bnet::Platform* first;
    bnet::Platform* last;
    bnet::Platform* capacityEnd;
};

// src: PC_PDB_2019 0x142598c40
void PlatformVector::std_vector_Reallocate_2(size_t count)
{
    bnet::Platform* storage = static_cast<bnet::Platform*>(impl_Memory_s_allocator(count * sizeof(bnet::Platform)));
    try {
        PlatformAllocator allocator;
        std_Uninit_move(first, last, storage, allocator, 0, NonscalarPointerIteratorTag());
    } catch (...) {
        DAT_1465a34c0(storage);
        throw;
    }

    const size_t size = last - first;
    if (first)
        DAT_1465a34c0(first);
    _Orphan_all();
    capacityEnd = storage + count;
    last = storage + size;
    first = storage;
}
}   // namespace f4m_142598c40

// @f4 0x142598cd0
// std::vector<char,bnet::_impl::StdAllocator<char> >::_Reserve   vector:1525
namespace f4m_142598ce0 {
// std::vector<char,bnet::_impl::StdAllocator<char>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct char_bnet_impl_StdAllocator_char_Vector {
    // char,bnet::_impl::StdAllocator<char>: 1 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[1];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // Grows by half, or at least to count.  src: modding community (Buffout 4 PDB)
    size_t _Grow_to(size_t count) const
    {
        size_t newCapacity = capacity();
        newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
        if (newCapacity < count)
            newCapacity = count;
        return newCapacity;
    }
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate_3(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void char_bnet_impl_StdAllocator_char_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_3(_Grow_to(size() + count));
    }
}
}   // namespace f4m_142598ce0

// @f4 0x142598d50
// std::vector<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > > >::_Reserve   vector:1525
namespace f4m_142598d60 {
// std::vector<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>,bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Vector {
    // bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>,bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>>: 96 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[96];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t std_vector_Grow_to_2(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate(std_vector_Grow_to_2(size() + count));
    }
}
}   // namespace f4m_142598d60

// @f4 0x142598df0
// std::vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >::_Reserve   vector:1525
namespace f4m_142598e00 {
extern "C" void std_vector_Reallocate_2(void* vec, uint64_t newCap);

struct _VectorBuffer_142598e00 {
    uint32_t* first;
    uint32_t* last;
    uint32_t* end;

    void ReserveCapacity_142598e00(uint64_t count);
};

// Ensures vector buffer has space for at least count additional elements.
// src: reasoned name
void _VectorBuffer_142598e00::ReserveCapacity_142598e00(uint64_t count) {
    if ((uint64_t)(end - last) < count) {
        if (0x3fffffffffffffffULL - (uint64_t)(last - first) < count) {
            std::_Xlength_error("vector<T> too long");
        }
        uint64_t needed = (uint64_t)(last - first) + count;
        uint64_t cap = (uint64_t)(end - first);
        if (0x3fffffffffffffffULL - (cap >> 1) < cap) {
            cap = 0;
        } else {
            cap = cap + (cap >> 1);
        }
        if (cap < needed) {
            cap = needed;
        }
        std_vector_Reallocate_2(this, cap);
    }
}
}   // namespace f4m_142598e00

// @f4 0x142598e80
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_142598e90 {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void std_Func_class_Resetm(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        Node* sc = src->child;
        if (sc) {
            sc->Destroy(sc != src);
            src->child = 0;
        }
        return;
    }
    dst->child = c;
    src->child = 0;
}
}   // namespace f4m_142598e90

// @f4 0x142598f00
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_142598f10 {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void std_Func_class_Resetm_2(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        Node* sc = src->child;
        if (sc) {
            sc->Destroy(sc != src);
            src->child = 0;
        }
        return;
    }
    dst->child = c;
    src->child = 0;
}
}   // namespace f4m_142598f10

// @f4 0x142598f80
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Resetm   functional:516
namespace f4m_142598f90 {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void std_Func_class_Resetm_3(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        Node* sc = src->child;
        if (sc) {
            sc->Destroy(sc != src);
            src->child = 0;
        }
        return;
    }
    dst->child = c;
    src->child = 0;
}
}   // namespace f4m_142598f90

// @f4 0x142599000
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Resetm   functional:516
namespace f4m_142599010 {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void std_Func_class_Resetm_4(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        Node* sc = src->child;
        if (sc) {
            sc->Destroy(sc != src);
            src->child = 0;
        }
        return;
    }
    dst->child = c;
    src->child = 0;
}
}   // namespace f4m_142599010

// @f4 0x142599080
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Resetm   functional:516
namespace f4m_142599090 {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void std_Func_class_Resetm_5(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        Node* sc = src->child;
        if (sc) {
            sc->Destroy(sc != src);
            src->child = 0;
        }
        return;
    }
    dst->child = c;
    src->child = 0;
}
}   // namespace f4m_142599090

// @f4 0x142599100
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryMan   functional:239
namespace f4m_142599110 {
// src: reasoned name

extern unsigned char DAT_1438ae8c0[];

void* std_Func_impl_Target_type()
{
    return DAT_1438ae8c0;
}
}   // namespace f4m_142599110

// @f4 0x142599110
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArray   functional:239
namespace f4m_142599120 {
// src: reasoned name

extern unsigned char DAT_1438ae6e0[];

void* std_Func_impl_Target_type_2()
{
    return DAT_1438ae6e0;
}
}   // namespace f4m_142599120

// @f4 0x142599120
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &,enum BSPl   functional:239
namespace f4m_142599130 {
// src: reasoned name

extern unsigned char DAT_1438ae420[];

void* std_Func_impl_Target_type_3()
{
    return DAT_1438ae420;
}
}   // namespace f4m_142599130

// @f4 0x142599130
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,enum BSPlatform::BNetResult *),void,BSPlatf   functional:239
namespace f4m_142599140 {
// src: reasoned name

extern unsigned char DAT_1438ae2f0[];

void* std_Func_impl_Target_type_4()
{
    return DAT_1438ae2f0;
}
}   // namespace f4m_142599140

// @f4 0x142599140
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,char const *,enum BSPlatform::BNetResult *)   functional:239
namespace f4m_142599150 {
// src: reasoned name

extern unsigned char DAT_1438ae5a0[];

void* std_Func_impl_Target_type_5()
{
    return DAT_1438ae5a0;
}
}   // namespace f4m_142599150

// @f4 0x142599150
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,char const *,enum BSPlatform::BNetResult *,   functional:239
namespace f4m_142599160 {
// src: reasoned name

extern unsigned char DAT_1438ae130[];

void* std_Func_impl_Target_type_6()
{
    return DAT_1438ae130;
}
}   // namespace f4m_142599160

// @f4 0x142599160
// std::vector<char,bnet::_impl::StdAllocator<char> >::_Tidy   vector:1535
namespace f4m_142599170 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void std_vector_Tidy(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_142599170

// @f4 0x1425991a0
// std::vector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> > > >::_Tidy   vector:1535
namespace f4m_1425991b0 {
extern "C" void std_vector_Destroy(void* self, void* ptr, void* end);
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Container_142591680 {
    void* begin;
    void* end;
    void* capacity;
};

extern "C" void std_vector_Tidy_2(Container_142591680* self)
{
    if (self->begin != nullptr) {
        reinterpret_cast<void(*)(Container_142591680*)>(DAT_142c176f8)(self);
        std_vector_Destroy(self, self->begin, self->end);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace f4m_1425991b0

// @f4 0x1425991e0
// std::vector<bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> > > >::_Tidy   vector:1535
namespace f4m_1425991f0 {
extern "C" void std_vector_Destroy_2(void* self, void* ptr, void* end);
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Container_142591680 {
    void* begin;
    void* end;
    void* capacity;
};

extern "C" void std_vector_Tidy_3(Container_142591680* self)
{
    if (self->begin != nullptr) {
        reinterpret_cast<void(*)(Container_142591680*)>(DAT_142c176f8)(self);
        std_vector_Destroy_2(self, self->begin, self->end);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace f4m_1425991f0

// @f4 0x142599220
// std::vector<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > > >::_Tidy   vector:1535
namespace f4m_142599230 {
extern "C" void std_vector_Destroy_4(void* self, void* ptr, void* end);
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Container_142591680 {
    void* begin;
    void* end;
    void* capacity;
};

extern "C" void std_vector_Tidy_4(Container_142591680* self)
{
    if (self->begin != nullptr) {
        reinterpret_cast<void(*)(Container_142591680*)>(DAT_142c176f8)(self);
        std_vector_Destroy_4(self, self->begin, self->end);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace f4m_142599230

// @f4 0x142599260
// std::vector<bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> > > >::_Tidy   vector:1535
namespace f4m_142599270 {
namespace std {
// The container base of the standard vector (internal MSVC type).  src: reasoned name
class _Container_base0 {
public:
    __declspec(dllimport) void _Orphan_all();
};
}

// Destroys a range of vector elements.  src: reasoned name
extern "C" void std_vector_Destroy_3(void* self, void* first, void* last);

// The allocator's block free entry point.  src: reasoned name
extern "C" void (*DAT_1465a34c0)(void* block);

// The three pointers of a growable element array.  src: reasoned name
struct ElementArray {
    void* first;  // +0x00
    void* last;   // +0x08
    void* end;    // +0x10
};

// Destroys the elements, frees the storage and leaves the array empty.
void std_vector_Tidy_5(ElementArray* self)
{
    if (self->first != NULL) {
        ((std::_Container_base0*)self)->_Orphan_all();
        std_vector_Destroy_3(self, self->first, self->last);
        DAT_1465a34c0(self->first);
        self->first = NULL;
        self->last = NULL;
        self->end = NULL;
    }
}
}   // namespace f4m_142599270

// @f4 0x1425992a0
// std::vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >::_Tidy   vector:1535
namespace f4m_1425992b0 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void std_vector_Tidy_6(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_1425992b0

// @f4 0x142599330
// std::vector<char,bnet::_impl::StdAllocator<char> >::_Xlen   vector:1666
namespace f4m_142599340 {
// std_vector_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142599340

// @f4 0x142599350
// std::vector<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > > >::_Xlen   vector:1666
namespace f4m_142599360 {
// std_vector_Xlen_2: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_2()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142599360

// @f4 0x142599370
// std::vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >::_Xlen   vector:1666
namespace f4m_142599380 {
// std_vector_Xlen_3: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_3()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142599380

// @f4 0x1425993f0
// std::allocator<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,D   xmemory0:590
namespace f4m_142599400 {
// std_allocator_allocate: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142599400 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142599400(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_142599400 {
    Item_142599400* std_allocator_allocate(size_t a_count);
};

Item_142599400* Allocator_142599400::std_allocator_allocate(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142599400) < a_count ||
               (block = HeapAllocate_142599400(a_count * sizeof(Item_142599400))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142599400*>(block);
}
}   // namespace f4m_142599400

// @f4 0x142599460
// std::allocator<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserC   xmemory0:590
namespace f4m_142599470 {
struct MemoryManager;
struct Allocator;
typedef std::aligned_storage<0x48, 8>::type AllocatedEntry;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

inline void* Allocate(size_t bytes)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, bytes, 0, false);
}

AllocatedEntry* std_allocator_allocate_2(Allocator*, size_t count)
{
    AllocatedEntry* entries = 0;
    if (count)
    {
        if (count > SIZE_MAX / sizeof(AllocatedEntry) ||
            !(entries = static_cast<AllocatedEntry*>(Allocate(count * sizeof(AllocatedEntry)))))
        {
            std::_Xbad_alloc();
        }
    }
    return entries;
}
}   // namespace f4m_142599470

// @f4 0x1425994d0
// std::allocator<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent co   xmemory0:590
namespace f4m_1425994e0 {
// std_allocator_allocate_3: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425994e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425994e0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_1425994e0 {
    Item_1425994e0* std_allocator_allocate_3(size_t a_count);
};

Item_1425994e0* Allocator_1425994e0::std_allocator_allocate_3(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425994e0) < a_count ||
               (block = HeapAllocate_1425994e0(a_count * sizeof(Item_1425994e0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425994e0*>(block);
}
}   // namespace f4m_1425994e0

// @f4 0x142599540
// std::allocator<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,enum BSPlatform::BNetResult    xmemory0:590
namespace f4m_142599550 {
// std_allocator_allocate_4: allocates room for a_count 56-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142599550 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142599550(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_142599550 {
    Item_142599550* std_allocator_allocate_4(size_t a_count);
};

Item_142599550* Allocator_142599550::std_allocator_allocate_4(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142599550) < a_count ||
               (block = HeapAllocate_142599550(a_count * sizeof(Item_142599550))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142599550*>(block);
}
}   // namespace f4m_142599550

// @f4 0x1425995b0
// std::allocator<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,char const *,enum BSPlatform   xmemory0:590
namespace f4m_1425995c0 {
// std_allocator_allocate_5: allocates room for a_count 64-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425995c0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425995c0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_1425995c0 {
    Item_1425995c0* std_allocator_allocate_5(size_t a_count);
};

Item_1425995c0* Allocator_1425995c0::std_allocator_allocate_5(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425995c0) < a_count ||
               (block = HeapAllocate_1425995c0(a_count * sizeof(Item_1425995c0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425995c0*>(block);
}
}   // namespace f4m_1425995c0

// @f4 0x142599620
// std::allocator<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,char const *,enum BSPlatform   xmemory0:590
namespace f4m_142599630 {
// std_allocator_allocate_6: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142599630 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142599630(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_142599630 {
    Item_142599630* std_allocator_allocate_6(size_t a_count);
};

Item_142599630* Allocator_142599630::std_allocator_allocate_6(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142599630) < a_count ||
               (block = HeapAllocate_142599630(a_count * sizeof(Item_142599630))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142599630*>(block);
}
}   // namespace f4m_142599630

// @f4 0x142599900
// bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> > > >::clear   fixedvector.h:287
namespace f4m_142599910 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint8_t unknown010[0x8];
    uint64_t unknown018;
};

void impl_FixedVector_ClearStaticBuffer(Object* object);
void std_vector_clear(Object* object);

void impl_FixedVector_clear(Object* object)
{
    uint64_t value = object->unknown008;
    if (object->unknown000 == value)
    {
        impl_FixedVector_ClearStaticBuffer(object);
    }
    else
    {
        std_vector_clear(object);
    }
    object->unknown018 = 0;
}
}   // namespace f4m_142599910

// @f4 0x142599940
// bnet::_impl::FixedVector<bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> > > >::clear   fixedvector.h:287
namespace f4m_142599950 {
void impl_FixedVector_ClearStaticBuffer_2();
void std_vector_clear_2(void* a1);

void impl_FixedVector_clear_2(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        impl_FixedVector_ClearStaticBuffer_2();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        std_vector_clear_2(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}
}   // namespace f4m_142599950

// @f4 0x142599980
// bnet::_impl::FixedVector<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >,40,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > > >::clear   fixedvector.h:287
namespace f4m_142599990 {
void impl_FixedVector_ClearStaticBuffer_4();
void std_vector_clear_4(void* a1);

void impl_FixedVector_clear_3(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        impl_FixedVector_ClearStaticBuffer_4();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        std_vector_clear_4(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}
}   // namespace f4m_142599990

// @f4 0x1425999c0
// bnet::_impl::FixedVector<bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> > > >::clear   fixedvector.h:287
namespace f4m_1425999d0 {
void impl_FixedVector_ClearStaticBuffer_3();
void std_vector_clear_3(void* a1);

void impl_FixedVector_clear_4(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        impl_FixedVector_ClearStaticBuffer_3();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        std_vector_clear_3(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}
}   // namespace f4m_1425999d0

// @f4 0x142599a00
// bnet::_impl::FixedVector<enum bnet::Platform,10,1,bnet::_impl::StdAllocator<enum bnet::Platform> >::clear   fixedvector.h:287
namespace f4m_142599a10 {
extern "C" void* DAT_142c176f8;

struct Container_142599a10 {
    void* begin;
    void* end;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void impl_FixedVector_clear_5(Container_142599a10* self)
{
    if (self->begin != self->end) {
        reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(self);
        void* begin = self->begin;
        self->unk18 = 0;
        self->end = begin;
    } else {
        self->unk18 = 0;
    }
}
}   // namespace f4m_142599a10

// @f4 0x142599a40
// std::vector<char,bnet::_impl::StdAllocator<char> >::clear   vector:1413
namespace f4m_142599a50 {
// std::_Container_base0 is the empty base of MSVC's non-debug STL containers.
// Declaring it dllimport keeps the _Orphan_all call that invalidates iterators.
namespace std {
    struct __declspec(dllimport) _Container_base0 {
        void _Orphan_all();
    };
}

// The three pointers of a release-mode vector: first element, one-past-last,
// and one-past-the-allocated-end.
struct VectorData {
    void* first;
    void* last;
    void* end;
};

// std_vector_clear_5: release-mode vector clear -- drop every element without
// destroying storage, then point last back at first.
void std_vector_clear_5(VectorData* v)
{
    ((std::_Container_base0*)v)->_Orphan_all();
    v->last = v->first;
}
}   // namespace f4m_142599a50

// @f4 0x142599a60
// std::vector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> > > >::clear   vector:1413
namespace f4m_142599a70 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Element_142599a70 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Container_142599a70 {
    Element_142599a70* begin;
    Element_142599a70* end;
};

extern "C" void std_vector_clear(Container_142599a70* self)
{
    reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(self);
    Element_142599a70* end = self->end;
    Element_142599a70* it = self->begin;
    if (it != end) {
        do {
            if (it != nullptr && it->unk00 != nullptr) {
                reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(it);
                reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(it->unk00);
                it->unk00 = nullptr;
                it->unk08 = nullptr;
                it->unk10 = nullptr;
            }
            it += 1;
        } while (it != end);
        self->end = self->begin;
    } else {
        self->end = it;
    }
}
}   // namespace f4m_142599a70

// @f4 0x142599af0
// std::vector<bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> > > >::clear   vector:1413
namespace f4m_142599b00 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Cls_142599b00 {
    uint8_t* begin;
    uint8_t* end;
};

extern "C" void std_vector_clear_2(Cls_142599b00* self)
{
    reinterpret_cast<void(__fastcall*)(void*)>(DAT_142c176f8)(self);
    uint8_t* rsi = self->end;
    uint8_t* rbx = self->begin;
    if (rbx != rsi) {
        do {
            if (rbx != nullptr && *reinterpret_cast<void**>(rbx) != nullptr) {
                reinterpret_cast<void(__fastcall*)(void*)>(DAT_142c176f8)(rbx);
                reinterpret_cast<void(__fastcall*)(void*)>(DAT_1465a34c0)(*reinterpret_cast<void**>(rbx));
                *reinterpret_cast<void**>(rbx) = nullptr;
                *reinterpret_cast<void**>(rbx + 8) = nullptr;
                *reinterpret_cast<void**>(rbx + 0x10) = nullptr;
            }
            rbx += 0x40;
        } while (rbx != rsi);
        self->end = self->begin;
    } else {
        self->end = rbx;
    }
}
}   // namespace f4m_142599b00

// @f4 0x142599b80
// std::vector<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > > >::clear   vector:1413
namespace f4m_142599b90 {
namespace std {
    struct _Container_base0 {
        __declspec(dllimport) void _Orphan_all();
    };
}

extern "C" void (*DAT_1465a34c0)(void* p);

struct Elem {
    void* first;
    void* last;
    void* end;
};

struct Vec {
    Elem* first;
    Elem* last;
};

void std_vector_clear_4(Vec* v)
{
    ((std::_Container_base0*)v)->_Orphan_all();
    Elem* end = v->last;
    Elem* it = v->first;
    while (it != end)
    {
        if (it && it->first != nullptr)
        {
            ((std::_Container_base0*)it)->_Orphan_all();
            DAT_1465a34c0(it->first);
            it->first = nullptr;
            it->last = nullptr;
            it->end = nullptr;
        }
        it = (Elem*)((uint8_t*)it + 0x60);
    }
    v->last = v->first;
}
}   // namespace f4m_142599b90

// @f4 0x142599c10
// std::vector<bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> > > >::clear   vector:1413
namespace f4m_142599c20 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Elem_142599c20 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint8_t unk18[0x88];
};

struct Cls_142599c20 {
    Elem_142599c20* begin;
    Elem_142599c20* end;
};

extern "C" void std_vector_clear_3(Cls_142599c20* self)
{
    reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(self);
    Elem_142599c20* rsi = self->end;
    Elem_142599c20* rbx = self->begin;
    if (rbx != rsi) {
        do {
            if (rbx != nullptr && rbx->unk00 != nullptr) {
                reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(rbx);
                reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(rbx->unk00);
                rbx->unk00 = nullptr;
                rbx->unk08 = nullptr;
                rbx->unk10 = nullptr;
            }
            rbx = reinterpret_cast<Elem_142599c20*>(reinterpret_cast<uint8_t*>(rbx) + 0xa0);
        } while (rbx != rsi);
        self->end = self->begin;
        return;
    }
    self->end = rbx;
}
}   // namespace f4m_142599c20

// @f4 0x142599cb0
// std::vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >::clear   vector:1413
namespace f4m_142599cc0 {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

struct Vector_142599cc0 : public std::_Container_base0 {
    void* first;
    void* last;
};

// Empties the vector: orphans its iterators and moves its end back to its start.
void std_vector_clear_6(Vector_142599cc0* vector)
{
    vector->_Orphan_all();
    vector->last = vector->first;
}
}   // namespace f4m_142599cc0

// @f4 0x142599ce0
// bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > >::construct   stdallocator.h:89
namespace f4m_142599cf0 {
// src: PC_PDB_2019 0x142599cf0
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void detail_FixedString_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { detail_FixedString_ctor(this, &other); }
};

void impl_StdAllocator_construct(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_142599cf0

// @f4 0x142599e60
// std::allocator<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,D   xmemory0:585
namespace f4m_142599e70 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142599e70

// @f4 0x142599ea0
// std::allocator<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserC   xmemory0:585
namespace f4m_142599eb0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142599eb0

// @f4 0x142599ee0
// std::allocator<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent co   xmemory0:585
namespace f4m_142599ef0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142599ef0

// @f4 0x142599f20
// std::allocator<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,enum BSPlatform::BNetResult    xmemory0:585
namespace f4m_142599f30 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142599f30

// @f4 0x142599f60
// std::allocator<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,char const *,enum BSPlatform   xmemory0:585
namespace f4m_142599f70 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_5(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142599f70

// @f4 0x142599fa0
// std::allocator<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSModsManager::*)(enum BSPlatform::BNetResult,unsigned __int64,char const *,enum BSPlatform   xmemory0:585
namespace f4m_142599fb0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_6(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142599fb0

// @f4 0x142599ff0
// bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> > >::destroy   stdallocator.h:93
namespace f4m_14259a000 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector14259a000 : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*DAT_1465a34c0)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void impl_StdAllocator_destroy(void* owner, PointerVector14259a000* vector) {
    if (vector) {
        if (vector->first) {
            vector->_Orphan_all();
            DAT_1465a34c0(vector->first);
            vector->first = 0;
            vector->last = 0;
            vector->end = 0;
        }
    }
}
}   // namespace f4m_14259a000

// @f4 0x14259a030
// bnet::_impl::StdAllocator<bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> > >::destroy   stdallocator.h:93
namespace f4m_14259a040 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector14259a040 : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*DAT_1465a34c0)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void impl_StdAllocator_destroy_2(void* owner, PointerVector14259a040* vector) {
    if (vector) {
        if (vector->first) {
            vector->_Orphan_all();
            DAT_1465a34c0(vector->first);
            vector->first = 0;
            vector->last = 0;
            vector->end = 0;
        }
    }
}
}   // namespace f4m_14259a040

// @f4 0x14259a070
// bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > >::destroy   stdallocator.h:93
namespace f4m_14259a080 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector14259a080 : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*DAT_1465a34c0)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void impl_StdAllocator_destroy_3(void* owner, PointerVector14259a080* vector) {
    if (vector) {
        if (vector->first) {
            vector->_Orphan_all();
            DAT_1465a34c0(vector->first);
            vector->first = 0;
            vector->last = 0;
            vector->end = 0;
        }
    }
}
}   // namespace f4m_14259a080

// @f4 0x14259a0b0
// bnet::_impl::StdAllocator<bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> > >::destroy   stdallocator.h:93
namespace f4m_14259a0c0 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector14259a0c0 : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*DAT_1465a34c0)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void impl_StdAllocator_destroy_4(void* owner, PointerVector14259a0c0* vector) {
    if (vector) {
        if (vector->first) {
            vector->_Orphan_all();
            DAT_1465a34c0(vector->first);
            vector->first = 0;
            vector->last = 0;
            vector->end = 0;
        }
    }
}
}   // namespace f4m_14259a0c0

// @f4 0x14259a180
// std::vector<char,bnet::_impl::StdAllocator<char> >::erase   vector:1381
namespace f4m_14259a190 {
// std::_Container_base0 is the empty base of MSVC's non-debug STL containers.
// Declaring it dllimport keeps the _Orphan_all call that invalidates iterators.
namespace std {
    struct __declspec(dllimport) _Container_base0 {
        void _Orphan_all();
    };
}

// A one-pointer iterator, as returned by vector::erase.
struct Iter { char* p; };

// The two live pointers of the byte vector: first element and one-past-the-last.
struct ByteVec : std::_Container_base0 {
    char* first;
    char* last;
};

// ByteVectorErase -- src: reasoned name; this is the release-mode
// std::vector<char>::erase(first, last) body: erase everything, else copy the
// tail down over the hole, and hand the returned iterator back through ret.
Iter* ByteVectorErase(ByteVec* v, Iter* ret, Iter first, Iter last)
{
    char* f = first.p;
    char* l = last.p;
    if (f == v->first && l == v->last) {
        v->_Orphan_all();
        v->last = v->first;
    } else if (f != l) {
        size_t count = (size_t)(v->last - l);
        memmove(f, l, count);
        v->last = f + count;
    }
    ret->p = first.p;
    return ret;
}
}   // namespace f4m_14259a190

// @f4 0x14259a230
// std::vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >::erase   vector:1381
namespace f4m_14259a240 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct ValueList;
extern void (*const DAT_142c176f8)(ValueList*);

struct ValueIterator
{
    uint32_t* current;

    explicit ValueIterator(uint32_t* value) : current(value) {}
};

struct ValueList
{
    uint32_t* begin;
    uint32_t* end;
    uint32_t* allocationEnd;

    ValueIterator std_vector_erase(ValueIterator first, ValueIterator last);
};

// std::vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >::erase in the 2019 PC symbols; placeholder name kept (template: std::vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >::erase)
ValueIterator ValueList::std_vector_erase(ValueIterator first, ValueIterator last)
{
    if (first.current == begin && last.current == end)
    {
        // Orphan iterators before clearing the complete range.
        DAT_142c176f8(this);
        end = begin;
    }
    else if (first.current != last.current)
    {
        uint32_t* destination = first.current;
        uint32_t* source = last.current;
        const ptrdiff_t remaining = end - source;
        const size_t bytes = static_cast<size_t>(remaining) * sizeof(uint32_t);
        memmove(destination, source, bytes);
        end = destination + remaining;
    }

    return first;
}
}   // namespace f4m_14259a240

// @f4 0x14259a4c0
// std::chrono::system_clock::now   chrono:705
namespace f4m_14259a4d0 {
extern "C" __declspec(dllimport) long long __cdecl _Xtime_get_ticks();

// Initialises the time stamp with the current tick count and returns it.
long long* chrono_system_clock_now(long long* stamp)
{
    *stamp = _Xtime_get_ticks();
    return stamp;
}
}   // namespace f4m_14259a4d0

// @f4 0x14259a5e0
// bnet::_impl::FixedVector<enum bnet::Platform,10,1,bnet::_impl::StdAllocator<enum bnet::Platform> >::push_back   fixedvector.h:361
namespace f4m_14259a5f0 {
extern "C" void impl_FixedVector_CopyStaticToDynamic(void* self, uint64_t count);
extern "C" void std_vector_push_back_3(void* self, void* value);

struct Container_14259a5f0 {
    uint64_t* begin;
    uint64_t* end;
    uint64_t unk10;
    int64_t count;
    uint32_t inlineData[10];
};

extern "C" void impl_FixedVector_push_back(Container_14259a5f0* self, void* value)
{
    uint64_t* end = self->end;
    if (self->begin == end) {
        uint64_t newCount = self->count + 1;
        if (newCount > 10) {
            impl_FixedVector_CopyStaticToDynamic(self, newCount);
            std_vector_push_back_3(self, value);
            self->count = ((uint8_t*)self->end - (uint8_t*)self->begin) >> 2;
            return;
        }
        uint32_t* slot = (uint32_t*)((uint8_t*)self + 0x1c + newCount * 4);
        if (slot != nullptr) {
            *slot = *(uint32_t*)value;
        }
        ++self->count;
        return;
    }
    std_vector_push_back_3(self, value);
    self->count = ((uint8_t*)self->end - (uint8_t*)self->begin) >> 2;
}
}   // namespace f4m_14259a5f0

// @f4 0x14259a660
// bnet::_impl::FixedVector<enum bnet::Platform,10,1,bnet::_impl::StdAllocator<enum bnet::Platform> >::push_back   fixedvector.h:388
namespace f4m_14259a670 {
struct InlineIntVector {
    int* heapBegin;
    int* heapEnd;
    int* heapCapacityEnd;
    size_t inlineSize;
    int inlineValues[10];

    void impl_FixedVector_CopyStaticToDynamic(size_t capacity);
    void std_vector_push_back(const int& value);
    void PushBack(const int& value);
};

// src: reasoned name from inline insertion and fallback to heap storage.
void InlineIntVector::PushBack(const int& value) {
    if (heapBegin == heapEnd) {
        size_t newSize = inlineSize + 1;
        if (newSize > 10) {
            impl_FixedVector_CopyStaticToDynamic(newSize);
            std_vector_push_back(value);
            inlineSize = heapEnd - heapBegin;
        } else {
            new (inlineValues + newSize - 1) int(value);
            ++inlineSize;
        }
    } else {
        std_vector_push_back(value);
        inlineSize = heapEnd - heapBegin;
    }
}
}   // namespace f4m_14259a670

// @f4 0x14259a6e0
// std::vector<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > > >::push_back   vector:836
namespace f4m_14259a6f0 {
// The Bethesda.net client's fixed-capacity string.  src: PC_PDB_2019 (class names)
namespace bnet {
    namespace _impl {
        template <class T>
        class StdAllocator {
        public:
            template <class U, class Arg>
            void construct(U* p, Arg&& a_arg)
            {
                ::new (static_cast<void*>(p)) U(std::forward<Arg>(a_arg));
            }
        };

        namespace _detail {
            template <class Char, int Capacity, int A, int B, class Allocator>
            class FixedString {
            public:
                FixedString(FixedString&& a_rhs);

                uint8_t unk00[0x60];
            };
        }

        template <int Capacity, int A, int B, class Allocator>
        class FixedString : public _detail::FixedString<char, Capacity, A, B, Allocator> {
        public:
            typedef _detail::FixedString<char, Capacity, A, B, Allocator> Base;

            FixedString(FixedString&& a_rhs) : Base(std::move(static_cast<Base&>(a_rhs))) {}
        };
    }
}

typedef bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > ModString;

// std::vector<ModString, StdAllocator<ModString> > (first, last, end of storage).  src: PC_PDB_2019 (class name)
class ModStringVector {
public:
    // The allocator wrapper's construct, which forwards to the allocator's (std::_Wrap_alloc).
    struct WrapAlloc {
        template <class Arg>
        void construct(ModString* _Ptr, Arg&& _Arg)
        {
            bnet::_impl::StdAllocator<ModString> al;
            al.construct(_Ptr, std::forward<Arg>(_Arg));
        }
    };

    WrapAlloc _Getal() const { return WrapAlloc(); }

    void push_back(ModString&& _Val);

    bool _Inside(const ModString* _Ptr) const { return _Ptr < _Mylast && _Myfirst <= _Ptr; }

    ModString* _Myfirst;
    ModString* _Mylast;
    ModString* _Myend;
};

// std::vector<ModString>::_Reserve (bound in the shared symbol map)
void std_vector_Reserve_2(ModStringVector* vector, size_t _Count);

// src: PC_PDB_2019 0x14259a6f0 (std::vector<ModString>::push_back(ModString&&))
void ModStringVector::push_back(ModString&& _Val)
{
    if (_Inside(&_Val)) {
        const size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            std_vector_Reserve_2(this, 1);
        }
        _Getal().construct(_Mylast, std::forward<ModString>(_Myfirst[_Idx]));
        ++_Mylast;
    } else {
        if (_Mylast == _Myend) {
            std_vector_Reserve_2(this, 1);
        }
        _Getal().construct(_Mylast, std::forward<ModString>(_Val));
        ++_Mylast;
    }
}
}   // namespace f4m_14259a6f0

// @f4 0x14259a7b0
// std::vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >::push_back   vector:836
namespace f4m_14259a7c0 {
// A std::vector<uint32_t> (VC11 layout: first, last, end).
struct UIntVector14259a7c0 {
    uint32_t* first;  // 00
    uint32_t* last;   // 08
    uint32_t* end;    // 10

    void std_vector_push_back_3(const uint32_t& value);
};
// vector::_Reserve(count).
void std_vector_Reserve(UIntVector14259a7c0* vector, size_t count);

// src: VC11 <vector> - std::vector<uint32_t>::push_back (handles a value that lives inside the vector).
void UIntVector14259a7c0::std_vector_push_back_3(const uint32_t& value)
{
    if (&value < last && first <= &value)
    {
        size_t index = &value - first;
        if (last == end)
        {
            std_vector_Reserve(this, 1);
        }
        new (last) uint32_t(first[index]);
        ++last;
    }
    else
    {
        if (last == end)
        {
            std_vector_Reserve(this, 1);
        }
        new (last) uint32_t(value);
        ++last;
    }
}
}   // namespace f4m_14259a7c0

// @f4 0x14259a840
// std::vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >::push_back   vector:1184
namespace f4m_14259a850 {
// A std::vector<uint32_t> (VC11 layout: first, last, end).
struct UIntVector14259a850 {
    uint32_t* first;  // 00
    uint32_t* last;   // 08
    uint32_t* end;    // 10

    void std_vector_push_back(const uint32_t& value);
};
// vector::_Reserve(count).
void std_vector_Reserve(UIntVector14259a850* vector, size_t count);

// src: VC11 <vector> - std::vector<uint32_t>::push_back (handles a value that lives inside the vector).
void UIntVector14259a850::std_vector_push_back(const uint32_t& value)
{
    if (&value < last && first <= &value)
    {
        size_t index = &value - first;
        if (last == end)
        {
            std_vector_Reserve(this, 1);
        }
        new (last) uint32_t(first[index]);
        ++last;
    }
    else
    {
        if (last == end)
        {
            std_vector_Reserve(this, 1);
        }
        new (last) uint32_t(value);
        ++last;
    }
}
}   // namespace f4m_14259a850

// @f4 0x14259a910
// std::vector<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >,bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> > > >::reserve   vector:956
namespace f4m_14259a920 {
struct _14259a920_Item {
    uint8_t data[0x60];
};

extern "C" void __fastcall std_vector_Reallocate(void* v, size_t n);


struct _14259a920_Vec {
    _14259a920_Item* first;
    _14259a920_Item* last;
    _14259a920_Item* end;

    // src: reasoned name
    void Reserve_14259a920(size_t n);
};


// Reserves capacity for at least n elements if below current capacity.
void _14259a920_Vec::Reserve_14259a920(size_t n) {
    if (static_cast<size_t>(end - first) < n) {
        if (n > 0x2aaaaaaaaaaaaaaull) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(this, n);
    }
}
}   // namespace f4m_14259a920

// @f4 0x14259a970
// std::vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >::reserve   vector:956
namespace f4m_14259a980 {
uint64_t std_vector_Reallocate_2();

extern unsigned char DAT_142c67f50[];

uint64_t std_vector_reserve(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(static_cast<uint64_t>((static_cast<int64_t>((value1 - value2)) >> 2)) >= arg2)) {
        if (!(arg2 <= 0x3fffffffffffffffULL)) {
            std::_Xlength_error(reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(DAT_142c67f50)));
        }
        return std_vector_Reallocate_2();
    }
    return static_cast<uint64_t>((static_cast<int64_t>((value1 - value2)) >> 2));
}
}   // namespace f4m_14259a980

// @f4 0x14259a9b0
// bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char   uniqueptr.h:196
namespace f4m_14259a9c0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259a9c0

// @f4 0x14259a9f0
// bnet::UniquePtr<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo> >::reset   uniqueptr.h:196
namespace f4m_14259aa00 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_2(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259aa00

// @f4 0x14259aa30
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1   uniqueptr.h:196
namespace f4m_14259aa40 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_3(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259aa40

// @f4 0x14259aa70
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo> >::reset   uniqueptr.h:196
namespace f4m_14259aa80 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_4(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259aa80

// @f4 0x14259aab0
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo> >::reset   uniqueptr.h:196
namespace f4m_14259aac0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_5(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259aac0

// @f4 0x14259aaf0
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo> >::reset   uniqueptr.h:196
namespace f4m_14259ab00 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_6(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259ab00

// @f4 0x14259ab30
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo> >::reset   uniqueptr.h:196
namespace f4m_14259ab40 {
// bnet_UniquePtr_reset_7: frees the held pointer with its stored release callback, then clears it.
struct ReleaseHandle
{
	void* ptr;                      // 00
	void (*release)(void* ptr);     // 08

	void bnet_UniquePtr_reset_7();
};

void ReleaseHandle::bnet_UniquePtr_reset_7()
{
	if (release)
		release(ptr);
	ptr = 0;
}
}   // namespace f4m_14259ab40

// @f4 0x14259ab70
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo> >::reset   uniqueptr.h:196
namespace f4m_14259ab80 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_8(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259ab80

// @f4 0x14259abb0
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo> >::reset   uniqueptr.h:196
namespace f4m_14259abc0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_9(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259abc0

// @f4 0x14259abf0
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo> >::reset   uniqueptr.h:196
namespace f4m_14259ac00 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_10(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259ac00

// @f4 0x14259ac30
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::reset   uniqueptr.h:196
namespace f4m_14259ac40 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_11(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259ac40

// @f4 0x14259ac70
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl:   uniqueptr.h:196
namespace f4m_14259ac80 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_12(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259ac80

// @f4 0x14259acb0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>,BSPlatform::BSM   uniqueptr.h:196
namespace f4m_14259acc0 {
struct OwnedResource
{
    void* resource;
    void (*release)(void* resource);

    void bnet_UniquePtr_reset_13();
};

void OwnedResource::bnet_UniquePtr_reset_13()
{
    if (release)
        release(resource);
    resource = 0;
}
}   // namespace f4m_14259acc0

// @f4 0x14259acf0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::reset   uniqueptr.h:196
namespace f4m_14259ad00 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_14(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259ad00

// @f4 0x14259ad30
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::reset   uniqueptr.h:196
namespace f4m_14259ad40 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_15(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259ad40

// @f4 0x14259ad70
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::reset   uniqueptr.h:196
namespace f4m_14259ad80 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_16(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259ad80

// @f4 0x14259adb0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::reset   uniqueptr.h:196
namespace f4m_14259adc0 {
struct OwnedResource
{
    void* resource;
    void (*release)(void* resource);

    void bnet_UniquePtr_reset_17();
};

void OwnedResource::bnet_UniquePtr_reset_17()
{
    if (release)
        release(resource);
    resource = 0;
}
}   // namespace f4m_14259adc0

// @f4 0x14259adf0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::reset   uniqueptr.h:196
namespace f4m_14259ae00 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_18(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259ae00

// @f4 0x14259ae30
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager> >::reset   uniqueptr.h:196
namespace f4m_14259ae40 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_19(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259ae40

// @f4 0x14259ae70
// bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >::reset   uniqueptr.h:196
namespace f4m_14259ae80 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_20(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259ae80

// @f4 0x14259aeb0
// bnet::UniquePtr<bnet::FileChunk>::reset   uniqueptr.h:196
namespace f4m_14259aec0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_21(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259aec0

// @f4 0x14259aef0
// bnet::UniquePtr<bnet::UgcChunkUploadResult>::reset   uniqueptr.h:196
namespace f4m_14259af00 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_22(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259af00

// @f4 0x14259af30
// bnet::UniquePtr<bnet::UgcContent>::reset   uniqueptr.h:196
namespace f4m_14259af40 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_23(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259af40

// @f4 0x14259af70
// bnet::UniquePtr<bnet::UgcCreationResult>::reset   uniqueptr.h:196
namespace f4m_14259af80 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_24(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259af80

// @f4 0x14259afb0
// bnet::UniquePtr<bnet::UgcListCategoriesResult>::reset   uniqueptr.h:196
namespace f4m_14259afc0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_25(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259afc0

// @f4 0x14259aff0
// bnet::UniquePtr<bnet::UgcPagedContentListResult>::reset   uniqueptr.h:196
namespace f4m_14259b000 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_26(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259b000

// @f4 0x14259b030
// std::unique_ptr<unsigned char [0],std::default_delete<unsigned char [0]> >::reset   memory:1584
namespace f4m_14259b040 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14259b040 {
    void* ptr;
};

extern "C" void std_unique_ptr_reset(Cls_14259b040* self, void* value)
{
    void* old = self->ptr;
    if (value != old) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, old, false);
        self->ptr = value;
    }
}
}   // namespace f4m_14259b040

// @f4 0x14259b090
// std::unique_ptr<BSStorage,std::default_delete<BSStorage> >::reset   memory:1432
namespace f4m_14259b0a0 {
struct Deletable
{
	virtual void* Dtor(unsigned int auiFlags);
};

void std_unique_ptr_reset_2(Deletable** apThis, Deletable* apObject)
{
	if (apObject != *apThis)
	{
		if (*apThis)
			(*apThis)->Dtor(1);
		*apThis = apObject;
	}
}
}   // namespace f4m_14259b0a0

// @f4 0x14259b0d0
// std::vector<char,bnet::_impl::StdAllocator<char> >::resize   vector:1059
namespace f4m_14259b0e0 {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}
}

typedef std::vector<char, bnet::_impl::StdAllocator<char> > ByteVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<char> > ByteAlloc;

struct ByteIter
{
    char* m_ptr;
};

struct ByteVector;
ByteIter* std_vector_erase_2(ByteVector* a_vector, ByteIter* a_result, ByteIter a_first, ByteIter a_last);

void std_Uninit_def_fill_n(char* first, size_t count, ByteAlloc& al, char* val, std::_Nonscalar_ptr_iterator_tag tag);

inline void UninitDefFillN(char* first, size_t count, ByteAlloc& al, char* val, std::_Scalar_ptr_iterator_tag)
{
    std_Uninit_def_fill_n(first, count, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct ByteVector : ByteVec
{
    void std_vector_Reallocate_3(size_t count);
    void std_vector_resize(size_t _Newsize);
};

void ByteVector::std_vector_resize(size_t _Newsize)
{
    if (_Newsize < size())
    {
        ByteIter result;
        ByteIter first = { this->_Myfirst + _Newsize };
        ByteIter last = { this->_Mylast };
        std_vector_erase_2(this, &result, first, last);
    }
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        size_t _Count = _Newsize - size();
        if (_Unused_capacity() < _Count)
        {
            if (max_size() - size() < _Count)
                _Xlen();
            size_t wanted = size() + _Count;
            size_t capacity = this->capacity();
            capacity = max_size() - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
            if (capacity < wanted)
                capacity = wanted;
            std_vector_Reallocate_3(capacity);
        }
        try
        {
            UninitDefFillN(this->_Mylast, _Newsize - size(), _Alval, std::_Val_type(this->_Mylast), std::_Ptr_cat(this->_Mylast, this->_Mylast));
        }
        catch (...)
        {
            _Tidy();
            throw;
        }
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace f4m_14259b0e0

// @f4 0x142b41450
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142b41460 {
extern float DEG_1_f;
extern float DEG_10_f;

// Derives one global setting from another at startup.
void init_DEG_10()
{
    DEG_10_f = DEG_1_f * 10.0f;
}
}   // namespace f4m_142b41460

// @f4 0x142b41470
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142b41480 {
extern float DEG_1_f;
extern float DEG_120_f;

// Derives one global setting from another at startup.
void init_DEG_120()
{
    DEG_120_f = DEG_1_f * 120.0f;
}
}   // namespace f4m_142b41480

// @f4 0x142b41490
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142b414a0 {
extern float DEG_1_f;
extern float DEG_135_f;

// Derives one global setting from another at startup.
void init_DEG_135()
{
    DEG_135_f = DEG_1_f * 135.0f;
}
}   // namespace f4m_142b414a0

// @f4 0x142b414b0
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142b414c0 {
extern float DEG_1_f;
extern float DEG_150_f;

// Derives one global setting from another at startup.
void init_DEG_150()
{
    DEG_150_f = DEG_1_f * 150.0f;
}
}   // namespace f4m_142b414c0

// @f4 0x142b414d0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b414e0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142b414e0

// @f4 0x142b414f0
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142b41500 {
extern float DEG_1_f;
extern float DEG_180_f;

// Derives one global setting from another at startup.
void init_DEG_180()
{
    DEG_180_f = DEG_1_f * 180.0f;
}
}   // namespace f4m_142b41500

// @f4 0x142b41510
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b41520 {
extern "C" float DEG_TO_RAD;
extern "C" float DEG_1_f;

void init_DEG_1()
{
    float val = DEG_TO_RAD;
    DEG_1_f = val;
}
}   // namespace f4m_142b41520

// @f4 0x142b41530
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142b41540 {
extern float DEG_1_f;
extern float DEG_270_f;

// Derives one global setting from another at startup.
void init_DEG_270()
{
    DEG_270_f = DEG_1_f * 270.0f;
}
}   // namespace f4m_142b41540

// @f4 0x142b41550
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142b41560 {
extern float DEG_1_f;
extern float DEG_30_f;

// Derives one global setting from another at startup.
void init_DEG_30()
{
    DEG_30_f = DEG_1_f * 30.0f;
}
}   // namespace f4m_142b41560

// @f4 0x142b41570
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142b41580 {
extern float DEG_1_f;
extern float DEG_360_f;

// Derives one global setting from another at startup.
void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 360.0f;
}
}   // namespace f4m_142b41580

// @f4 0x142b41590
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142b415a0 {
extern float DEG_1_f;
extern float DEG_45_f;

// Derives one global setting from another at startup.
void init_DEG_45()
{
    DEG_45_f = DEG_1_f * 45.0f;
}
}   // namespace f4m_142b415a0

// @f4 0x142b415b0
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142b415c0 {
extern float DEG_1_f;
extern float DEG_5_f;

// Derives one global setting from another at startup.
void init_DEG_5()
{
    DEG_5_f = DEG_1_f * 5.0f;
}
}   // namespace f4m_142b415c0

// @f4 0x142b415d0
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142b415e0 {
extern float DEG_1_f;
extern float DEG_60_f;

// Derives one global setting from another at startup.
void init_DEG_60()
{
    DEG_60_f = DEG_1_f * 60.0f;
}
}   // namespace f4m_142b415e0

// @f4 0x142b415f0
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142b41600 {
extern float DEG_1_f;
extern float DEG_75_f;

// Derives one global setting from another at startup.
void init_DEG_75()
{
    DEG_75_f = DEG_1_f * 75.0f;
}
}   // namespace f4m_142b41600

// @f4 0x142b41610
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142b41620 {
extern float DEG_1_f;
extern float DEG_90_f;

// Derives one global setting from another at startup.
void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 90.0f;
}
}   // namespace f4m_142b41620

// @f4 0x142c041e0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Iostream_object''
namespace f4m_142c04480 {
struct StaticHandle
{
    void* object;
};

void FUN_1425aba80(StaticHandle* handle);

extern StaticHandle DAT_1465a22f0;

// Releases the static handle at exit and clears its pointer.
void destroy_Iostream_object()
{
    FUN_1425aba80(&DAT_1465a22f0);
    DAT_1465a22f0.object = NULL;
}
}   // namespace f4m_142c04480

// @f4 0x142c041f0
// `dynamic atexit destructor for 'uiDefaultNumSearchResults''
namespace f4m_142c04200 {
// src: placeholder name destroy_uiDefaultNumSearchResults (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142c04200)

extern SettingT<INISettingCollection> uiDefaultNumSearchResults_f;

void destroy_uiDefaultNumSearchResults()
{
    uiDefaultNumSearchResults_f.~SettingT();
}
}   // namespace f4m_142c04200

// @f4 0x142c04240
// `dynamic atexit destructor for 'uiDownloadBufferSize''
namespace f4m_142c04250 {
extern SettingT<INISettingCollection> uiDownloadBufferSize_f;

// Atexit destructor of the INI setting uiDownloadBufferSize (BSModsManager.cpp).
// src: PC_PDB_2019 0x142c04250
void destroy_uiDownloadBufferSize()
{
    uiDownloadBufferSize_f.~SettingT();
}
}   // namespace f4m_142c04250

// @f4 0x142c04290
// `dynamic atexit destructor for 'uiUploadBufferSize''
namespace f4m_142c042a0 {
// `dynamic atexit destructor for 'uiUploadBufferSize'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c042a0
// The object (key "uiUploadBufferSize:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> uiUploadBufferSize_f;

void destroy_uiUploadBufferSize()
{
    uiUploadBufferSize_f.~SettingT<INISettingCollection>();
}
}   // namespace f4m_142c042a0
