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
