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
