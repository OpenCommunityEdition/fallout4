#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include <functional>
#include <utility>
#include <new>

// @f4 0x1425b3750
// BSPlatform::BSBNetAccountManager::CreateQuickAccountAsync   bsbnetaccountmanager.cpp:628
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425b3760 {
#define BSTARRAY_SPECIAL_MEMBERS
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void (*DAT_142c176f8)(void*);
extern void (*DAT_1465a34c0)(void*);
extern void* DAT_14303b1d0[];
extern void* DAT_14303b1e0[];
extern const char DAT_143045bd8[];
extern const char DAT_142c4bb83[];
}

extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void impl_Observer_Release(void* op);

class DynamicMemoryManagementPol;

template <class T, int N, class Alloc>
class BSStringT {
public:
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    uint32_t pad0c;
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
};

template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    BSTArray() : Alloc(), BSTArrayBase() {}
    __forceinline ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t i) { return ((T*)this->data)[i]; }
    const T& operator[](uint32_t i) const { return ((const T*)this->data)[i]; }
};

extern int32_t bnet_CountryStringToEnum(const char* s);
extern int32_t bnet_LanguageStringToEnum(const char* s);
extern void BSPlatform_BSBNetAccountManager_OnQuickCreate();
extern void detail_FixedString_Append(void* fixedStr, const char* s);

namespace bnet {

struct BNetVec_1425b3760 {
    char* pBegin;
    char* pEnd;
    char* pCap;

    __forceinline BNetVec_1425b3760() : pBegin(0), pEnd(0), pCap(0) {}
    __forceinline ~BNetVec_1425b3760() {
        if (pBegin) {
            DAT_142c176f8(this);
            DAT_1465a34c0(pBegin);
            pBegin = 0;
            pEnd = 0;
            pCap = 0;
        }
    }
    __forceinline void Clear() {
        DAT_142c176f8(this);
        pEnd = pBegin;
    }
};

template <int N>
struct FixedStringBuf_1425b3760 {
    BNetVec_1425b3760 vec;
    size_t len;
    char buf[N];

    __forceinline FixedStringBuf_1425b3760() : vec(), len(0) {
        buf[0] = '\0';
        vec.Clear();
    }
    __forceinline void Clear() {
        len = 0;
        buf[0] = '\0';
        vec.Clear();
    }
};




namespace _impl {
template <class T> class StdAllocator;
}

template <class T, int N>
struct FixedVector_1425b3760 {
    T* pBegin;
    T* pEnd;
    T* pCap;
    size_t uiSize;
    T aBuffer[N];

    void impl_FixedVector_CopyStaticToDynamic(size_t auiCount);
    void std_vector_push_back(const T& arValue);

    __forceinline void push_back(T aValue) {
        if (pBegin != pEnd) {
            std_vector_push_back(aValue);
            uiSize = pEnd - pBegin;
        } else {
            size_t uiNew = uiSize + 1;
            if (uiNew > N) {
                impl_FixedVector_CopyStaticToDynamic(uiNew);
                std_vector_push_back(aValue);
                uiSize = pEnd - pBegin;
            } else {
                T* p = &aBuffer[uiNew - 1];
                if (p) {
                    new (p) T(aValue);
                }
                ++uiSize;
            }
        }
    }
};

enum Country {};
enum Language {};

class AccountAuthenticationStatus {
public:
    class System {
    public:
        uint8_t data[0x258];
        System();
        ~System();
    };
};

class AccountQuickCreationInfo {
public:
    uint8_t pad00[0x90];
    FixedStringBuf_1425b3760<64> sUsername;
    FixedVector_1425b3760<int, 16> kLegalDocuments;
    uint64_t unk150;
    uint64_t unk158;

    AccountQuickCreationInfo(const char* apEmail, Country aeCountry, Language aeLanguage, bool abNewsOptIn, bool abCoppa);
    ~AccountQuickCreationInfo();
};

} // namespace bnet

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

typedef std::function<void(BNetResult, uint64_t)> Fn_1425b3760;

struct AsyncOp_1425b3760 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425b3760() {}
    AsyncOp_1425b3760(const AsyncOp_1425b3760& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp_1425b3760() { impl_Observer_Release(this); }
};

struct BaseCallback_1425b3760 {
    virtual ~BaseCallback_1425b3760() {}
};

// The result and the function that frees it.
struct ResultPtr {
    void* m00;
    void (*m08)(void*);

    ResultPtr() : m00(0), m08(0) {}
    ~ResultPtr() {
        if (m08) {
            m08(m00);
        }
        m00 = 0;
    }
};

struct MidCallback_1425b3760 : public BaseCallback_1425b3760 {
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    ResultPtr m18;
    void* m28;
    bnet::AccountAuthenticationStatus::System aSystems[5];

    MidCallback_1425b3760() : m08((uint64_t)-1), m10(0), m18(), m28(0) {}
    virtual ~MidCallback_1425b3760() {}
};

struct CallbackBind_1425b3760 : public MidCallback_1425b3760 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425b3760(void* obj, void (*handler)()) : MidCallback_1425b3760() {
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_1425b3760 {
    const char* pData;
    BSFixedString_1425b3760() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase_1425b3760 {
    void* vtbl;
    AsyncOp_1425b3760 kOp;
    int64_t iTimestamp;
    BSFixedString_1425b3760 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425b3760(const AsyncOp_1425b3760& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425b3760() {}
};

struct BSAsyncRequest_1425b3760 : public BSAsyncRequestBase_1425b3760 {
    Fn_1425b3760 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_1425b3760&& SetVtbl(Fn_1425b3760&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_1425b3760(const AsyncOp_1425b3760& arOp, Fn_1425b3760&& arCb)
        : BSAsyncRequestBase_1425b3760(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct BSStringT_1425b3760 {
    const char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    const char* c_str() const { return pString ? pString : DAT_142c4bb83; }
};

struct BSBethesdaPlatform {
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
    uint8_t pad0b[0x80 - 0x0b];
    BSStringT_1425b3760 sLanguage;
    BSStringT_1425b3760 sCountry;
};

class BSBNetAccountInfo {
public:
    BSStringT_1425b3760 sEmailAddress;
    BSStringT_1425b3760 sUsername;
    bool bNewsOptIn;
    bool bCoppaCompliant;
    bool ValidForQuickCreate() const;
    void GetAcceptedLegalDocuments(BSTArray<int, BSTArrayHeapAllocator>& arDocuments) const;
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp_1425b3760 bnet_Account_QuickCreate(
    const bnet::AccountQuickCreationInfo& arInfo,
    const BSPlatform::BaseCallback_1425b3760& arCallback);

namespace BSPlatform {

struct BSBNetAccountManager {
    BSBethesdaPlatform* pParent;
    int32_t iEntitlementsProductId;
    struct UserPtr {
        void* p;
        void (*pfnDelete)(void*);
        void reset() {
            if (pfnDelete) {
                pfnDelete(p);
            }
            p = 0;
        }
    } upUser;
    uint64_t CreateQuickAccountAsync(const BSBNetAccountInfo& arAccountInfo, Fn_1425b3760 aCallback);
};

// src: PC_PDB_2019 0x1425b3760
// Drops the current user and requests a quick account creation, registering its completion callback.
uint64_t BSBNetAccountManager::CreateQuickAccountAsync(const BSBNetAccountInfo& arAccountInfo, Fn_1425b3760 aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    upUser.reset();
    if (pParent && pParent->bInitialized && arAccountInfo.ValidForQuickCreate()) {
        bool bCoppaCompliant = arAccountInfo.bCoppaCompliant;
        bool bNewsOptIn = arAccountInfo.bNewsOptIn;
        bnet::AccountQuickCreationInfo accountInfo(
            arAccountInfo.sEmailAddress.c_str(),
            (bnet::Country)bnet_CountryStringToEnum(pParent->sLanguage.c_str()),
            (bnet::Language)bnet_LanguageStringToEnum(pParent->sCountry.c_str()),
            bNewsOptIn,
            bCoppaCompliant);

        const char* pUsername = arAccountInfo.sUsername.pString;
        if (pUsername && *pUsername) {
            accountInfo.sUsername.Clear();
            detail_FixedString_Append(&accountInfo.sUsername, pUsername);
        }

        BSTArray<int, BSTArrayHeapAllocator> acceptedDocuments;
        arAccountInfo.GetAcceptedLegalDocuments(acceptedDocuments);
        for (uint32_t i = 0; i < acceptedDocuments.size; ++i) {
            accountInfo.kLegalDocuments.push_back(acceptedDocuments[i]);
        }

        AsyncOp_1425b3760 asyncProxy = bnet_Account_QuickCreate(
            accountInfo,
            CallbackBind_1425b3760(this, (void(*)())BSPlatform_BSBNetAccountManager_OnQuickCreate));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_1425b3760* pReq = new BSAsyncRequest_1425b3760(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pParent, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, DAT_143045bd8);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_1425b3760
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425b5bb0
// BSPlatform::BSBNetAccountManager::GetUnacceptedLegalDocumentsListAsync   bsbnetaccountmanager.cpp:1666
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425b5bc0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void (*DAT_142c176f8)(void*);
extern void (*DAT_1465a34c0)(void*);
extern void* DAT_14303b1d0[];
extern void* DAT_143045e60[];
extern const char DAT_143045e88[];
extern const char DAT_143045e50[];
extern const char DAT_142c4bb83[];
}

extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void impl_Observer_Release(void* op);

class DynamicMemoryManagementPol;

template <class T, int N, class Alloc>
class BSStringT {
public:
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    uint32_t pad0c;
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
};

template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    BSTArray() : Alloc(), BSTArrayBase() {}
};

extern int32_t bnet_CountryStringToEnum(const char* s);
extern int32_t bnet_LanguageStringToEnum(const char* s);
extern void BSPlatform_BSBNetAccountManager_OnListLegalDocuments();

extern size_t impl_StringUtil_CodePointLength(const char* s);
extern void detail_FixedString_Append_2(void* fixedStr, const char* s, size_t len);

namespace bnet {

struct BNetVec_1425b5bc0 {
    char* pBegin;
    char* pEnd;
    char* pCap;

    __forceinline BNetVec_1425b5bc0() : pBegin(0), pEnd(0), pCap(0) {}
    __forceinline ~BNetVec_1425b5bc0() {
        if (pBegin) {
            DAT_142c176f8(this);
            DAT_1465a34c0(pBegin);
            pBegin = 0;
            pEnd = 0;
            pCap = 0;
        }
    }
    __forceinline void Clear() {
        DAT_142c176f8(this);
        pEnd = pBegin;
    }
};

template <int N>
struct FixedStringBuf_1425b5bc0 {
    BNetVec_1425b5bc0 vec;
    size_t len;
    char buf[N];

    __forceinline FixedStringBuf_1425b5bc0() : vec(), len(0) {
        buf[0] = '\0';
        vec.Clear();
    }
    __forceinline FixedStringBuf_1425b5bc0(const char* s) : vec(), len(0) {
        buf[0] = '\0';
        vec.Clear();
        detail_FixedString_Append_2(this, s, impl_StringUtil_CodePointLength(s));
    }
};

template <int N>
struct FixedStringArg_1425b5bc0 {
    FixedStringBuf_1425b5bc0<N> kString;
    __forceinline FixedStringArg_1425b5bc0(const char* s) : kString(s) {}
};

} // namespace bnet

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSLegalDocument;

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSLegalDocument, BSTArrayHeapAllocator>&)> Fn_1425b5bc0;
struct AsyncOp_1425b5bc0 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425b5bc0() {}
    AsyncOp_1425b5bc0(const AsyncOp_1425b5bc0& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp_1425b5bc0() { impl_Observer_Release(this); }
};

struct CallbackSub_1425b5bc0 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_1425b5bc0() : m00(0), m08(0) {}
};

struct BaseCallback_1425b5bc0 {
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub_1425b5bc0 s1;
    uint8_t pad48[0x200];
    CallbackSub_1425b5bc0 s2;
    uint8_t pad258[0x1f8];

    BaseCallback_1425b5bc0()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    virtual ~BaseCallback_1425b5bc0() { }
};

struct MidCallback_1425b5bc0 : public BaseCallback_1425b5bc0 {
    virtual ~MidCallback_1425b5bc0() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind_1425b5bc0 : public MidCallback_1425b5bc0 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425b5bc0(void* obj, void (*handler)()) : MidCallback_1425b5bc0() {
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_1425b5bc0 {
    const char* pData;
    BSFixedString_1425b5bc0() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase_1425b5bc0 {
    void* vtbl;
    AsyncOp_1425b5bc0 kOp;
    int64_t iTimestamp;
    BSFixedString_1425b5bc0 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425b5bc0(const AsyncOp_1425b5bc0& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425b5bc0() {}
};

struct BSAsyncRequest_1425b5bc0 : public BSAsyncRequestBase_1425b5bc0 {
    Fn_1425b5bc0 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_1425b5bc0&& SetVtbl(Fn_1425b5bc0&& arCb) { vtbl = DAT_143045e60; return std::move(arCb); }
    BSAsyncRequest_1425b5bc0(const AsyncOp_1425b5bc0& arOp, Fn_1425b5bc0&& arCb)
        : BSAsyncRequestBase_1425b5bc0(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct BSStringT_1425b5bc0 {
    const char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    const char* c_str() const { return pString ? pString : DAT_142c4bb83; }
};

struct BSBethesdaPlatform {
    uint8_t pad00[0x80];
    BSStringT_1425b5bc0 sLanguage;
    BSStringT_1425b5bc0 sCountry;
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp_1425b5bc0 bnet_Legal_ListUnacceptedLegalDocuments(
    void* pUser,
    int32_t iCountry,
    const bnet::FixedStringArg_1425b5bc0<32>& arFormat,
    int32_t iLanguage,
    bool bUnacceptedOnly,
    const BSPlatform::BaseCallback_1425b5bc0& arCallback);

namespace BSPlatform {

struct BSBNetAccountManager {
    BSBethesdaPlatform* pParent;
    int32_t iEntitlementsProductId;
    struct UserPtr { void* p; void* get() const { return p; } } upUser;
    bool IsLoggedIn(bool abCheck) const;
    uint64_t GetUnacceptedLegalDocumentsListAsync(Fn_1425b5bc0 aCallback);
};

// src: PC_PDB_2019 0x1425b5bc0
// Requests the legal documents the user has not accepted yet and registers its completion callback.
uint64_t BSBNetAccountManager::GetUnacceptedLegalDocumentsListAsync(Fn_1425b5bc0 aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (IsLoggedIn(false)) {
        AsyncOp_1425b5bc0 op = bnet_Legal_ListUnacceptedLegalDocuments(
            upUser.get(),
            bnet_LanguageStringToEnum(pParent->sCountry.c_str()),
            DAT_143045e50,
            bnet_CountryStringToEnum(pParent->sLanguage.c_str()),
            true,
            CallbackBind_1425b5bc0(this, (void(*)())BSPlatform_BSBNetAccountManager_OnListLegalDocuments));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_1425b5bc0* pReq = new BSAsyncRequest_1425b5bc0(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pParent, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, DAT_143045e88);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_1425b5bc0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425b6ec0
// BSPlatform::BSBNetAccountManager::OnListLegalDocuments   bsbnetaccountmanager.cpp:1692
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1425b6ed0 {
// src: PC_PDB_2019 0x1425b6ed0
#define BSTARRAY_SPECIAL_MEMBERS

namespace bnet {
enum BNetError : unsigned long long { BNETERROR_NONE = 0 };
class HttpResponseInfo;

class LegalDocument {
public:
  uint64_t q[0x25];
};

namespace _impl {
template <class T>
class StdAllocator {};

template <class T, int N, int M, class A>
class FixedVector {
public:
  T* data() { return m_data != m_inline ? m_data : reinterpret_cast<T*>(&m_first); }
  T* begin() { return data(); }
  T* end() { return m_data != m_inline ? m_data + m_size : reinterpret_cast<T*>(&m_first) + m_size; }

  T* m_data;
  T* m_inline;
  uint64_t unk10;
  size_t m_size;
  uint64_t m_first;
};
}

template <class T>
class UniquePtr {
public:
  T* get() const { return m_ptr; }

  T* m_ptr;
  void* m_deleter;
};
}

namespace BSPlatform {
enum BNetResult { BNETRESULT_OK = 0 };
BNetResult GetBNetResult(bnet::BNetError aeError);

class BSBNetLogger {
public:
  static void SubmitResponseForLogging(uint64_t aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arInfo);
};

class BSLegalDocument {
public:
  BSLegalDocument(const bnet::LegalDocument& arDocument);
  BSLegalDocument(BSLegalDocument&& arOther);
  ~BSLegalDocument();
  uint64_t q[8];
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {}
  ~BSTArray() { Clear(); }

  void Clear() {
    T* pData = static_cast<T*>(this->data);
    if (pData) {
      T* pElement = pData;
      if (size) {
        size_t i = size;
        do {
          pElement->~T();
          ++pElement;
        } while (--i);
      }
      this->Deallocate();
      size = 0;
    }
  }

  void push_back(T&& arValue) {
    uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
    T* pElement = static_cast<T*>(this->data) + index;
    new (pElement) T(static_cast<T&&>(arValue));
  }
};

namespace BSPlatform {

class BSAsyncRequestBase {
public:
  virtual ~BSAsyncRequestBase();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  T callback;
};

struct DocumentLess {
  bool unused;
};
uint32_t ArrayPartitionRecursive(BSTArray<BSLegalDocument, BSTArrayHeapAllocator>& arArray, DocumentLess& arCompare, uint32_t aLow, uint32_t aHigh);
void ArrayQuickSortRecursive(BSTArray<BSLegalDocument, BSTArrayHeapAllocator>& arArray, DocumentLess& arCompare, uint32_t aLow, uint32_t aHigh);

class BSBethesdaPlatform {
  friend class BSBNetAccountManager;

public:
  bool DeleteRequest(uint64_t aOperationId);

private:
  BSAsyncRequestBase* GetRequest(uint64_t aOperationId) const;
};

class BSBNetAccountManager {
private:
  void OnListLegalDocuments(uint64_t aOperationId,
                                  bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > >&& aupResult,
                                  bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

  BSBethesdaPlatform* pParent;
};

void BSBNetAccountManager::OnListLegalDocuments(uint64_t aOperationId,
                                                       bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > >&& aupResult,
                                                       bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

  BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
  if (pRequest) {
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSLegalDocument, BSTArrayHeapAllocator>&)> Callback;
    BSAsyncRequest<Callback>* pTypedRequest = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
    if (pTypedRequest) {
      BNetResult result = GetBNetResult(aeErrorCode);
      BSTArray<BSLegalDocument, BSTArrayHeapAllocator> documents;
      if (aupResult.get() && result == BNETRESULT_OK) {
        for (bnet::LegalDocument* it = aupResult.get()->begin(); it != aupResult.get()->end(); ++it)
          documents.push_back(BSLegalDocument(*it));
        DocumentLess compare = DocumentLess();
        uint32_t count = documents.size;
        if (count > 1) {
          uint32_t high = count - 1;
          if (high != 0) {
            uint32_t pivot = ArrayPartitionRecursive(documents, compare, 0, high);
            if (pivot != 0)
              ArrayQuickSortRecursive(documents, compare, 0, pivot - 1);
            if (pivot < documents.size - 1)
              ArrayQuickSortRecursive(documents, compare, pivot + 1, high);
          }
        }
      }
      if (pTypedRequest->callback)
        pTypedRequest->callback(result, aOperationId, documents);
    }
    pParent->DeleteRequest(aOperationId);
  }
}
}
}   // namespace f4m_1425b6ed0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1425b7230
// BSPlatform::BSBNetAccountManager::OnListEntitlements   bsbnetaccountmanager.cpp:1915
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1425b7240 {
// src: PC_PDB_2019 0x1425b7240
#define BSTARRAY_SPECIAL_MEMBERS

namespace bnet {
enum BNetError : unsigned long long { BNETERROR_NONE = 0 };
class HttpResponseInfo;

namespace Entitlements {
class Item {
public:
  uint64_t q[0xa3];
};
}

namespace _impl {
template <class T>
class Vector {
public:
  T* begin() { return m_begin; }
  T* end() { return m_end; }

  T* m_begin;
  T* m_end;
};
}

template <class T>
class UniquePtr {
public:
  T* get() const { return m_ptr; }

  T* m_ptr;
  void* m_deleter;
};
}

namespace BSPlatform {
enum BNetResult { BNETRESULT_OK = 0 };
BNetResult GetBNetResult(bnet::BNetError aeError);

class BSBNetLogger {
public:
  static void SubmitResponseForLogging(uint64_t aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arInfo);
};

class BSEntitlement {
public:
  BSEntitlement(const bnet::Entitlements::Item& arItem);
  BSEntitlement(const BSEntitlement& arOther);
  ~BSEntitlement();
  uint64_t q[6];
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {}
  ~BSTArray() { Clear(); }

  void Clear() {
    T* pData = static_cast<T*>(this->data);
    if (pData) {
      T* pElement = pData;
      if (size) {
        size_t i = size;
        do {
          pElement->~T();
          ++pElement;
        } while (--i);
      }
      this->Deallocate();
      size = 0;
    }
  }

  void push_back(const T& arValue) {
    uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
    T* pElement = static_cast<T*>(this->data) + index;
    new (pElement) T(arValue);
  }
};

namespace BSPlatform {

class BSAsyncRequestBase {
public:
  virtual ~BSAsyncRequestBase();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  T callback;
};

class BSBethesdaPlatform {
  friend class BSBNetAccountManager;

public:
  bool DeleteRequest(uint64_t aOperationId);

private:
  BSAsyncRequestBase* GetRequest(uint64_t aOperationId) const;
};

class BSBNetAccountManager {
private:
  void OnListEntitlements(uint64_t aOperationId,
                                  bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >&& aupResult,
                                  bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

  BSBethesdaPlatform* pParent;
};

void BSBNetAccountManager::OnListEntitlements(uint64_t aOperationId,
                                                       bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >&& aupResult,
                                                       bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

  BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
  if (pRequest) {
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSEntitlement, BSTArrayHeapAllocator>&)> Callback;
    BSAsyncRequest<Callback>* pTypedRequest = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
    if (pTypedRequest) {
      BNetResult result = GetBNetResult(aeErrorCode);
      BSTArray<BSEntitlement, BSTArrayHeapAllocator> entitlements;
      if (aupResult.get() && result == BNETRESULT_OK) {
        for (bnet::Entitlements::Item* it = aupResult.get()->begin(); it != aupResult.get()->end(); ++it)
          entitlements.push_back(BSEntitlement(*it));
      }
      if (pTypedRequest->callback)
        pTypedRequest->callback(result, aOperationId, entitlements);
    }
    pParent->DeleteRequest(aOperationId);
  }
}
}
}   // namespace f4m_1425b7240
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
