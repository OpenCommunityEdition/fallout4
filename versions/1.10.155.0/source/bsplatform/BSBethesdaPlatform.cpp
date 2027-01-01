#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include <map>
#include <utility>
#include <windows.h>
#include <stdarg.h>
#include <vector>
#include <chrono>
#include "BSSpinLock.h"
#include <string.h>
#include <algorithm>
#include <cstring>
#include <cstdint>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x142571eb0
// BSPlatform::BSBethesdaPlatform::InitSDM   bsbethesdaplatform.cpp:112
namespace f4m_142571ec0 {
namespace BSPlatform {
class BSBethesdaPlatform {
public:
    BSBethesdaPlatform();
    static void InitSDM();
};
}

extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;
extern unsigned char DAT_146595360[];

// src: PC_PDB_2019 0x142571ec0
void BSPlatform::BSBethesdaPlatform::InitSDM() {
    if (!DAT_145a679f0) {
        void* storage = DAT_146595360;
        DAT_145a679f0 = new (storage) BSBethesdaPlatform();
    }
}
}   // namespace f4m_142571ec0

// @f4 0x142571ef0
// BSPlatform::BSBethesdaPlatform::KillSDM   bsbethesdaplatform.cpp:120
namespace f4m_142571f00 {
extern "C" void BSPlatform_BSBethesdaPlatform_Shutdown(void* self);
extern "C" void* DAT_145a679f0;

extern "C" void BSPlatform_BSBethesdaPlatform_KillSDM()
{
    BSPlatform_BSBethesdaPlatform_Shutdown(DAT_145a679f0);
    void* obj = DAT_145a679f0;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*DestroyFunc)(void*, uint32_t);
        DestroyFunc destroy = reinterpret_cast<DestroyFunc>(vtable[0]);
        destroy(obj, 0);
        DAT_145a679f0 = nullptr;
    }
}
}   // namespace f4m_142571f00

// @f4 0x142571f30
// BSPlatform::BSBethesdaPlatform::BSBethesdaPlatform   bsbethesdaplatform.cpp:140
namespace f4m_142571f40 {
// src: PC_PDB_2019 0x1400030d0 (the engine's global allocation over its memory manager)
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110 (the engine's global release over its memory manager)
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x142571f40 (function name)
// src: PDB 1.10.155 (class, member, method, enumeration and layout names of the stand-in types; template parameter names are ours)

// src: PDB 1.10.155 (struct _RTL_CRITICAL_SECTION is the Windows type)

// src: PDB 1.10.155 (class BSCriticalSection: the member, the constructor, the destructor, Lock and Unlock, the size, 0x28)
class BSCriticalSection
{
public:
    BSCriticalSection(bool) { InitializeCriticalSection(&CriticalSection); }
    ~BSCriticalSection();

    void Lock(const char* = 0) { EnterCriticalSection(&CriticalSection); }
    void Unlock() { LeaveCriticalSection(&CriticalSection); }

    _RTL_CRITICAL_SECTION CriticalSection;
};

// src: PDB 1.10.155 (class template DynamicMemoryManagementPol over its character type and length)
template <class TChar, int IMaxLen>
class DynamicMemoryManagementPol
{
};

// src: PDB 1.10.155 (class template FixedLengthMemoryManagementPol over its character type and length: the buffer member, the size for the 40 instance, 0x28)
template <class TChar, int IMaxLen>
class FixedLengthMemoryManagementPol
{
public:
    TChar unknown000[IMaxLen];
};

// src: PDB 1.10.155 (class template BSStringT: the policy base, the members, Init, the constructors, the destructor, Set)
template <class TChar, int IMaxLen, template <class, int> class TMgmt>
class BSStringT : private TMgmt<TChar, IMaxLen>
{
public:
    BSStringT() { Init(); }
    BSStringT(const TChar* apString) { Init(); Set(apString, 0); }
    ~BSStringT();

    void Init()
    {
        pString = 0;
        sLen = 0;
        sMaxLen = 0;
    }

    bool Set(const TChar* apString, unsigned __int64 auiLength);

    TChar* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// src: PDB 1.10.155 (class template BSStaticStringT over its string base)
template <int IMaxLen>
class BSStaticStringT : public BSStringT<char, IMaxLen, FixedLengthMemoryManagementPol>
{
public:
    ~BSStaticStringT();
};

namespace bnet
{
// src: PDB 1.10.155 (enumeration bnet::BNetError: the enumerator the code initializes from)
enum BNetError : unsigned __int64
{
    Success = 0
};

template <class T> class UniquePtr;
class BaseCallback;

namespace _impl
{
// src: PDB 1.10.155 (class template bnet::_impl::StdAllocator over std::allocator)
template <class T>
class StdAllocator : public std::allocator<T>
{
};

namespace _detail
{
// src: PDB 1.10.155 (class template bnet::_impl::_detail::FixedString: the nested FakeVector, the members, the default constructor)
template <class ZElem, size_t ZBufferSize, int B1, int B2, class Alloc>
class FixedString
{
public:
    struct FakeVector
    {
        unsigned char unknown000[0x8];
    };

    FixedString() : m_length(0) { m_buffer[0] = 0; }

    FakeVector m_dynamicBuffer;
    unsigned __int64 m_length;
    ZElem m_buffer[ZBufferSize];
};
}

// src: PDB 1.10.155 (class template bnet::_impl::FixedString over its detail base)
template <size_t ZBufferSize, int B1, int B2, class Alloc>
class FixedString : public _detail::FixedString<char, ZBufferSize, B1, B2, Alloc>
{
};
}

// src: PDB 1.10.155 (class bnet::HttpResponseInfo: the members and the default constructor)
class HttpResponseInfo
{
public:
    HttpResponseInfo() : m_status(-1), m_code(-1) {}

    int m_status;
    int m_code;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char> > m_serverMessage;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char> > m_additionalInformation;
};

// src: PDB 1.10.155 (class bnet::BaseCallback: the virtual destructor, Call, BaseClone and GetError)
class BaseCallback
{
public:
    virtual ~BaseCallback();
    virtual void Call() = 0;
    virtual UniquePtr<BaseCallback> BaseClone() const = 0;
    virtual BNetError GetError() const;
};

// src: PDB 1.10.155 (class template bnet::Callback: the base, the members, the default constructor, the virtual destructor, BaseClone, GetError, Clone and MakePtr)
template <class ZData, class ZStatus>
class Callback : public BaseCallback
{
public:
    Callback() : m_operationId(-1), m_dataSet(false), m_error(Success) {}
    virtual ~Callback();
    virtual UniquePtr<BaseCallback> BaseClone() const;
    virtual ZData GetError() const;
    virtual UniquePtr<Callback<ZData, ZStatus> > Clone() const = 0;
    virtual UniquePtr<Callback<ZData, ZStatus> > MakePtr();

    unsigned __int64 m_operationId;
    bool m_dataSet;
    ZData m_data;
    ZData m_error;
    ZStatus m_status;
};
}

namespace BSPlatform
{
class BSBethesdaPlatform;
class BSTerminatedCallback;
class BSAsyncRequestBase;

// src: PDB 1.10.155 (enumeration BSPlatform::BSBizIntEventManager::TrackedMenuType)
class BSBizIntEventManager
{
public:
    enum TrackedMenuType : unsigned int
    {
        Unknown = 0
    };

    BSBizIntEventManager() : eMenuTypeOn(Unknown), bDidInitialDauEvent(false) {}
    ~BSBizIntEventManager();

    BSStaticStringT<40> sSessionUuid;
    BSStaticStringT<40> sPersistentUuid;
    BSStringT<char, -1, DynamicMemoryManagementPol> sAccountId;
    TrackedMenuType eMenuTypeOn;
    bool bDidInitialDauEvent;
};

// src: PDB 1.10.155 (class BSPlatform::BSBNetEnvironment: the members, the constructor and the destructor, the size, 0x70)
class BSBNetEnvironment
{
public:
    BSBNetEnvironment();
    ~BSBNetEnvironment();

    int eEnvironment;
    unsigned int unknown004;
    BSStringT<char, -1, DynamicMemoryManagementPol> sBeamKey;
    BSStringT<char, -1, DynamicMemoryManagementPol> sOAuthId;
    int iEntitlementsProductId;
    int iMotdProductId;
    BSStringT<char, -1, DynamicMemoryManagementPol> sLoggingKey;
    int iLoggingProductId;
    bool bEnableLogging;
    unsigned char unknown045[3];
    int iMinHttpResonseStatusToLog;
    bool bEnableEventLogging;
    bool bIsLiveEventLogging;
    unsigned char unknown04e[2];
    BSStringT<char, -1, DynamicMemoryManagementPol> sAccountsURL;
    BSStringT<char, -1, DynamicMemoryManagementPol> sModsURL;
};

class BSBNetAccountManager;
class BSModsManager;
class BSCreationClubManager;
class BSCoreServicesManager;

// src: PDB 1.10.155 (class BSPlatform::BSTerminatedCallback: the base, the constructor, Clone, Call, the member, the destructor, the size, 0x458)
class BSTerminatedCallback : public bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo>
{
public:
    BSTerminatedCallback(BSBethesdaPlatform* apBethesdaPlatform) : pBethesdaPlatform(apBethesdaPlatform) {}
    virtual ~BSTerminatedCallback();
    virtual bnet::UniquePtr<bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo> > Clone() const;
    virtual void Call();

    BSBethesdaPlatform* pBethesdaPlatform;
};
}

// src: PDB 1.10.155 (struct template BSTSingletonSDMOpStaticBuffer: the default constructor, the size, 0x1)
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
    unsigned char unknown000[0x1];
};

// src: PDB 1.10.155 (struct template BSTSDMTraits: the object and operations types)
template <class T, class TOperations>
struct BSTSDMTraits
{
    typedef T ObjectType;
    typedef TOperations OperationsType;
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMBase: the traits base, the operations base)
template <class TTraits>
struct BSTSingletonSDMBase : public TTraits, private TTraits::OperationsType
{
    typedef typename TTraits::ObjectType ObjectType;

    BSTSingletonSDMBase() { QInstancePtr() = static_cast<ObjectType*>(static_cast<TTraits::OperationsType*>(this)); }
    ~BSTSingletonSDMBase();

    static ObjectType*& QInstancePtr();
};

namespace BSPlatform
{
// the function-local static pinstance of BSTSingletonSDMBase<...>::QInstancePtr (src: PDB 1.10.155); the shared map names no symbol there
extern BSBethesdaPlatform* DAT_145a679f0;
}

// src: PDB 1.10.155 (the explicit specialization of QInstancePtr for this instance: its function-local static pinstance is read through the placeholder above)
template <>
inline BSPlatform::BSBethesdaPlatform*& BSTSingletonSDMBase<BSTSDMTraits<BSPlatform::BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform> > >::QInstancePtr()
{
    return BSPlatform::DAT_145a679f0;
}

// src: PDB 1.10.155 (struct template BSTSingletonSDM over its base)
template <class T, template <class> class TOperations>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, TOperations<T> > >
{
protected:
    ~BSTSingletonSDM();
};

namespace BSPlatform
{
// src: PDB 1.10.155 (class BSPlatform::BSBethesdaPlatform: the base, the members, the constructor, the virtual destructor, the size, 0x188)
class BSBethesdaPlatform : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>
{
public:
    BSBethesdaPlatform();
    virtual ~BSBethesdaPlatform();

    bool bEnablePlatform; // 09
    bool bInitialized;    // 0a
    bool bEditor;         // 0b
    unsigned char unknown00c[0x4];
    BSBNetEnvironment Environment; // 10
    BSStringT<char, -1, DynamicMemoryManagementPol> sCountryCode;  // 80
    BSStringT<char, -1, DynamicMemoryManagementPol> sLanguageCode; // 90
    BSBNetAccountManager* pAccountManager;                         // a0
    BSModsManager* pModsManager;                                   // a8
    BSCreationClubManager* pCreationClubManager;                   // b0
    BSCoreServicesManager* pCoreServicesManager;                   // b8
    BSBizIntEventManager BizIntEventManager;                       // c0
    std::map<unsigned __int64, BSAsyncRequestBase*, std::less<unsigned __int64>, std::allocator<std::pair<const unsigned __int64, BSAsyncRequestBase*> > > AsyncRequests; // 148
    BSCriticalSection AsyncRequestsCS; // 158
    BSTerminatedCallback* pTerminatedCallback; // 180
};
}

// src: PC_PDB_2019 0x142571f40
BSPlatform::BSBethesdaPlatform::BSBethesdaPlatform()
    : bEnablePlatform(false), bInitialized(false), bEditor(false), sCountryCode(""), sLanguageCode(""),
      pAccountManager(0), pModsManager(0), pCreationClubManager(0), pCoreServicesManager(0), AsyncRequestsCS(false),
      pTerminatedCallback(0)
{
    pTerminatedCallback = new BSTerminatedCallback(this);
}
}   // namespace f4m_142571f40

// @f4 0x1425720f0
// BSPlatform::BSBethesdaPlatform::~BSBethesdaPlatform   bsbethesdaplatform.cpp:148
namespace f4m_142572100 {
extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

// The game routes the global delete to its own heap.
inline void __cdecl operator delete(void* pMemory)
{
    MemoryManager::GetSingleton().Deallocate(pMemory, false);
}

class BSCriticalSection
{
public:
    ~BSCriticalSection() { DeleteCriticalSection(&kSection); }

    CRITICAL_SECTION kSection;
};

struct DynamicMemoryManagementPol {};

// Heap-backed string: the buffer is released with the game heap.
template <class T, int N, class MemoryPolicy>
class BSStringT
{
public:
    ~BSStringT()
    {
        T* pOld = pString;
        if (pOld) {
            MemoryManager::GetSingleton().Deallocate(pOld, false);
            pString = 0;
        }
    }

    T* pString;
    unsigned int uiLength;   // meaning unknown
    unsigned int uiCapacity; // meaning unknown
};

namespace BSPlatform {

class BSAsyncRequestBase;
class BSBNetAccountManager;
class BSModsManager;
class BSCreationClubManager;
class BSCoreServicesManager;

class BSTerminatedCallback
{
public:
    virtual ~BSTerminatedCallback();
};

enum EnvironmentType { ENV_UNKNOWN };

class BSBNetEnvironment
{
public:
    ~BSBNetEnvironment();

    EnvironmentType eEnvironment;
    BSStringT<char, -1, DynamicMemoryManagementPol> sBeamKey;
    BSStringT<char, -1, DynamicMemoryManagementPol> sOAuthId;
    int iEntitlementsProductId;
    int iMotdProductId;
    BSStringT<char, -1, DynamicMemoryManagementPol> sLoggingKey;
    int iLoggingProductId;
    bool bEnableLogging;
    int iMinHttpResonseStatusToLog;
    bool bEnableEventLogging;
    bool bIsLiveEventLogging;
    BSStringT<char, -1, DynamicMemoryManagementPol> sAccountsURL;
    BSStringT<char, -1, DynamicMemoryManagementPol> sModsURL;
};

// Layout not known: 136 bytes, meaning unknown.
class BSBizIntEventManager
{
public:
    ~BSBizIntEventManager();

    unsigned __int64 uiUnknown00;
    unsigned __int64 uiUnknown08;
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    unsigned __int64 uiUnknown28;
    unsigned __int64 uiUnknown30;
    unsigned __int64 uiUnknown38;
    unsigned __int64 uiUnknown40;
    unsigned __int64 uiUnknown48;
    unsigned __int64 uiUnknown50;
    unsigned __int64 uiUnknown58;
    unsigned __int64 uiUnknown60;
    unsigned __int64 uiUnknown68;
    unsigned __int64 uiUnknown70;
    unsigned __int64 uiUnknown78;
    unsigned __int64 uiUnknown80;
};

class BSBethesdaPlatform;
extern BSBethesdaPlatform* DAT_145a679f0;   // pinstanceS

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Policy>
class BSTSingletonSDM
{
public:
    ~BSTSingletonSDM() { DAT_145a679f0 = 0; }
};

class BSBethesdaPlatform : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSBethesdaPlatform();
    void Shutdown();

    bool bEnablePlatform;
    bool bInitialized;
    bool bEditor;
    BSBNetEnvironment Environment;
    BSStringT<char, -1, DynamicMemoryManagementPol> sCountryCode;
    BSStringT<char, -1, DynamicMemoryManagementPol> sLanguageCode;
    BSBNetAccountManager* pAccountManager;
    BSModsManager* pModsManager;
    BSCreationClubManager* pCreationClubManager;
    BSCoreServicesManager* pCoreServicesManager;
    BSBizIntEventManager BizIntEventManager;
    std::map<unsigned __int64, BSAsyncRequestBase*> AsyncRequests;
    BSCriticalSection AsyncRequestsCS;
    BSTerminatedCallback* pTerminatedCallback;
};

// src: PC_PDB_2019 0x142572100
BSBethesdaPlatform::~BSBethesdaPlatform()
{
    Shutdown();
    delete pTerminatedCallback;
}

}
}   // namespace f4m_142572100

// @f4 0x142577060
// BSPlatform::BSBethesdaPlatform::GetRequest   bsbethesdaplatform.cpp:3691
namespace f4m_142577070 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

struct CriticalSectionGuard_142577070
{
    explicit CriticalSectionGuard_142577070(void* s) throw() : section(s) { EnterCriticalSection(section); }
    ~CriticalSectionGuard_142577070() throw() { if (section) LeaveCriticalSection(section); }

    void* section;
};

struct Entry_142577070;

struct Registry_142577070
{
    char pad00[0x148];
    std::map<uint64_t, Entry_142577070*> entries;   // 0x148
    char lock[0x28];                                 // 0x158

    Entry_142577070* BSPlatform_BSBethesdaPlatform_GetRequest(uint64_t key);
};

Entry_142577070* Registry_142577070::BSPlatform_BSBethesdaPlatform_GetRequest(uint64_t key)
{
    CriticalSectionGuard_142577070 guard(lock);
    Entry_142577070* result = 0;
    std::map<uint64_t, Entry_142577070*>::iterator it = entries.find(key);
    if (it != entries.end())
        result = it->second;
    return result;
}
}   // namespace f4m_142577070

// @f4 0x142577110
// BSPlatform::BSBethesdaPlatform::FlushRequest   bsbethesdaplatform.cpp:3712
namespace f4m_142577120 {
// The spin-then-sleep wait (as in the verified 0x1427af460 and 0x1424ac560).
// Q14: the sleep counter in this object, not a plain local: with a plain local the counter and the request ID swap
// their callee-saved registers (rdi/rbx) and save slots.
struct SpinWait
{
    uint32_t uiSleepCount;

    SpinWait() : uiSleepCount(0) {}

    void Wait()
    {
        if (uiSleepCount < 10000)
        {
            ++uiSleepCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

// src: PC_PDB_2019 (BSCriticalSection, 40 bytes: the Win32 critical section); member names reasoned
class BSCriticalSection
{
public:
    void Enter() { EnterCriticalSection(&CriticalSection); }
    void Leave() { LeaveCriticalSection(&CriticalSection); }

    CRITICAL_SECTION CriticalSection;
};

// src: reasoned name (the status of a request's bnet state, 0x1000000000006 while it is still pending)
unsigned __int64 bnet_AsyncOperationProxy_GetTerminationState(void* apRequestState);
// src: reasoned name (runs the bnet service's pending work when the service exists)
void bnet_BNet_Pump();

namespace BSPlatform
{
    // src: PC_PDB_2019 (BNetResult); the names of the values used here are reasoned
    enum BNetResult
    {
        BNET_SUCCESS = 0,
        BNET_INVALID_REQUEST = 2,
        BNET_REQUEST_NOT_FOUND = 4
    };

    // src: RTTI (BSPlatform::BSAsyncRequestBase has a vtable); the request state at +8 is reasoned: only its address is
    // used here, and the status call reads +0x0 and +0x10 of it
    class BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequestBase();

        unsigned char RequestState[0x18];
    };

    // src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform: AsyncRequests +0x148, AsyncRequestsCS +0x158); the members
    // before them are left as one gap
    class BSBethesdaPlatform
    {
    public:
        unsigned char pad000[0x148];
        std::map<unsigned __int64, BSAsyncRequestBase*> AsyncRequests;
        BSCriticalSection AsyncRequestsCS;

    private:
        BNetResult FlushRequest(unsigned __int64 auiRequestId);
    };

    const unsigned __int64 BNET_STATUS_PENDING = 0x1000000000006ULL;  // src: reasoned name (see bnet_AsyncOperationProxy_GetTerminationState)

    // src: PC_PDB_2019 0x142577120
    BNetResult BSBethesdaPlatform::FlushRequest(unsigned __int64 auiRequestId)
    {
        if (auiRequestId != static_cast<unsigned __int64>(-1))
        {
            AsyncRequestsCS.Enter();
            std::map<unsigned __int64, BSAsyncRequestBase*>::iterator it = AsyncRequests.find(auiRequestId);
            if (it != AsyncRequests.end())
            {
                SpinWait spinWait;
                for (; it != AsyncRequests.end(); it = AsyncRequests.find(auiRequestId))
                {
                    if (it->second == NULL)
                        break;
                    // Q14: the state's address in a local before the call: written in the call itself, the map's
                    // head pointer moves from r8 to rdx in the first find (12 rows)
                    void* pRequestState = it->second->RequestState;
                    if (bnet_AsyncOperationProxy_GetTerminationState(pRequestState) != BNET_STATUS_PENDING)
                        break;
                    AsyncRequestsCS.Leave();
                    spinWait.Wait();
                    bnet_BNet_Pump();
                    AsyncRequestsCS.Enter();
                }

                AsyncRequestsCS.Leave();
                return BNET_SUCCESS;
            }

            AsyncRequestsCS.Leave();
            return BNET_REQUEST_NOT_FOUND;
        }

        return BNET_INVALID_REQUEST;
    }
}
}   // namespace f4m_142577120

// @f4 0x1425772c0
// `anonymous namespace'::OnBDKError   bsbethesdaplatform.cpp:65
namespace f4m_1425772d0 {
// Same code as 0x141085560 (matched). Original name unknown.

void BSPlatform_BSBNetLogger_SubmitResponseForLogging(void*, void*, void*);

void OnBDKError_f(void* apArg1, void* apArg2, void* apArg3)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging(apArg1, apArg3, apArg2);
}
}   // namespace f4m_1425772d0

// @f4 0x142577410
// bnet::_impl::UniquePtrFactory::Create<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>,void (__cdecl*)(unsigned __int64,bnet::BNetErrorResult &&,enum bnet::BNetError,bnet:   uniqueptrfactory.h:66
namespace f4m_142577420 {
extern "C" {
    void impl_Memory_Deleter(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_142577420 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_142577420(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_142577420();
};

UniquePtr_142577420 impl_UniquePtrFactory_Create(void* ptr) {
    return UniquePtr_142577420(ptr, &impl_Memory_Deleter);
}
}   // namespace f4m_142577420

// @f4 0x142577470
// bnet::CallbackFactory::Create<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>,void (__cdecl*)(unsigned __int64,bnet::BNetErrorResult &&,enum bnet::BNetError,bnet::EmptySt   callbackfactory.h:112
namespace f4m_142577480 {
// The Bethesda.net SDK's allocation hook (no symbol yet).
extern "C" void* (*g_1465a34b8)(size_t aSize);

namespace bnet
{
	class BNetErrorResult;
	struct EmptyStatus;

	enum BNetError
	{
	};

	template <class Result, class Status>
	class Callback
	{
	public:
		Callback(const Callback& arCallback);
		virtual ~Callback();

		unsigned char pad08[0x140 - 8];
	};

	template <class CallbackT, class Function>
	class CallbackWrapper : public CallbackT
	{
	public:
		virtual ~CallbackWrapper() {}

		Function pfnCallback;
	};

	template <class T>
	class UniquePtr
	{
	public:
		~UniquePtr();

		T* pObject;
	};

	namespace _impl
	{
		struct UniquePtrFactory
		{
			template <class T>
			static UniquePtr<T> Create(T* apObject);
		};
	}

	struct CallbackFactory
	{
		template <class T, class A1>
		static UniquePtr<T> Create(A1&& a1)
		{
			return _impl::UniquePtrFactory::Create<T>(new (g_1465a34b8(sizeof(T))) T(a1));
		}
	};

	typedef CallbackWrapper<Callback<BNetErrorResult, EmptyStatus>, void (*)(unsigned __int64, BNetErrorResult&&, BNetError, const EmptyStatus&)> ErrorResultCallbackWrapper;
}

// src: PC_PDB_2019 0x142577480
template bnet::UniquePtr<bnet::ErrorResultCallbackWrapper> bnet::CallbackFactory::Create<bnet::ErrorResultCallbackWrapper, const bnet::ErrorResultCallbackWrapper&>(const bnet::ErrorResultCallbackWrapper& a1);
}   // namespace f4m_142577480

// @f4 0x142577500
// bnet::CallbackFactory::Create<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>,void (__cdecl*)(unsigned __int64,bnet::BNetErrorResult &&,enum bnet::BNetError,bnet::EmptySt   callbackfactory.h:112
namespace f4m_142577510 {
extern void* (*impl_Memory_s_allocator)(size_t);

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

class BNetErrorResult
{
public:
    BNetError m_error;
    _impl::FixedString<256, 0, 0, _impl::StdAllocator<char> > m_message;
};

struct EmptyStatus
{
};

template <class T>
class UniquePtr
{
public:
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();

private:
    T* m_ptr;
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    Callback();
    Callback(Callback&& other);
    virtual ~Callback();

private:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

typedef void (__cdecl* CallbackFn)(unsigned __int64, BNetErrorResult&&, BNetError, EmptyStatus const&);

template <class Base, class F>
class CallbackWrapper : public Base
{
public:
    CallbackWrapper(CallbackWrapper&& other)
        : Base(static_cast<Base&&>(other)), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackWrapper();

private:
    F m_fct;
};

typedef Callback<BNetErrorResult, EmptyStatus> ErrorCallback;
typedef CallbackWrapper<ErrorCallback, CallbackFn> Wrapper;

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
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg1);
};

// src: PC_PDB_2019 0x142577510
template <>
UniquePtr<Wrapper> CallbackFactory::Create<Wrapper, Wrapper>(Wrapper&& arg1)
{
    void* ptr = impl_Memory_s_allocator(sizeof(Wrapper));
    Wrapper* callback = ::new (ptr) Wrapper(static_cast<Wrapper&&>(arg1));
    return _impl::UniquePtrFactory::Create(callback);
}
}
}   // namespace f4m_142577510

// @f4 0x142577590
// bnet::_impl::UniquePtrFactory::Create<BSPlatform::BSTerminatedCallback>   uniqueptrfactory.h:66
namespace f4m_1425775a0 {
extern "C" {
    void impl_Memory_Deleter_2(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425775a0 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425775a0(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425775a0();
};

UniquePtr_1425775a0 impl_UniquePtrFactory_Create_2(void* ptr) {
    return UniquePtr_1425775a0(ptr, &impl_Memory_Deleter_2);
}
}   // namespace f4m_1425775a0

// @f4 0x1425775f0
// bnet::CallbackFactory::Create<BSPlatform::BSTerminatedCallback,BSPlatform::BSBethesdaPlatform * const &>   callbackfactory.h:112
namespace f4m_142577600 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    __int64 m8; // +0x8
    uint8_t m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
    __int64 m28; // +0x28
    uint8_t pad30[0x8];
    void* m38; // +0x38
    unsigned char m40; // +0x40
    uint8_t pad41[0x207u];
    void* m248; // +0x248
    unsigned char m250; // +0x250
    int8_t pad251[0x1ff];
    void* m450; // +0x450
};

extern uint8_t DAT_143038568[];
extern Object2* (*impl_Memory_s_allocator)(int, void*, void*, void*, int32_t);
void* impl_UniquePtrFactory_Create_2(void*, Object2*);

void* bnet_CallbackFactory_Create(void* apArg1, Object* apArg2, void* apArg3, void* apArg4)
{
    Object2* result;
    result = (Object2*)(impl_Memory_s_allocator(0x458, apArg2, apArg3, apArg4, 0));
    Object2* value4;
    if (0 != result) {
        void* value2 = (&apArg2->m0)[0];
        result->m8 = -1;
        (&result->m10)[0] = 0;
        result->m20 = 0;
        (&result->m28)[0] = -1;
        result->m38 = 0;
        result->m40 = 0;
        result->m248 = 0;
        result->m250 = 0;
        (&result->m0)[0] = DAT_143038568;
        (&result->m450)[0] = value2;
        value4 = result;
    } else {
        value4 = 0;
    }
    impl_UniquePtrFactory_Create_2(apArg1, value4);
    return apArg1;
}
}   // namespace f4m_142577600

// @f4 0x1425776b0
// bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>::DefaultData<bnet::BNetErrorResult>   callback.h:198
namespace f4m_1425776c0 {
namespace bnet {
struct FixedString;
}
void detail_FixedString_Append(bnet::FixedString* apThis, const char* apText, uint64_t auiLength);
namespace bnet {

struct FixedString {
    FixedString& operator=(const FixedString& arOther) { uiLength = 0; acBuffer[0] = 0; detail_FixedString_Append(this, arOther.acBuffer, arOther.uiLength); return *this; }
    uint64_t unk00;
    uint64_t uiLength;
    char acBuffer[256];
};

struct BNetErrorResult {
    uint64_t uiCode;
    FixedString kMessage;
    BNetErrorResult() : uiCode(0)
    {
        kMessage.uiLength = 0;
        kMessage.acBuffer[0] = 0;
    }
    BNetErrorResult& operator=(const BNetErrorResult& arOther)
    {
        uiCode = arOther.uiCode;
        kMessage = arOther.kMessage;
        return *this;
    }
};

struct BNetError { uint64_t unk; };
struct EmptyStatus { uint64_t unk; };

template <class R, class S>
class Callback {
public:
    void* vtable;
    uint64_t m_operationId;
    bool m_dataSet;
    R m_data;
    BNetError m_error;
    S m_status;
    template <class T> void DefaultData();
};

// src: PC_PDB_2019 0x1425776c0
template <> template <>
void Callback<BNetErrorResult, EmptyStatus>::DefaultData<BNetErrorResult>()
{
    m_data = BNetErrorResult();
}

}
}   // namespace f4m_1425776c0

// @f4 0x1425776f0
// bnet::_impl::Memory::Delete<bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus> >   memory.h:734
namespace f4m_142577700 {
struct GameHeapObject
{
    virtual void unknown000(int deletionFlag) = 0;
};

extern void (*DAT_1465a34c0)(GameHeapObject* object);

void impl_Memory_Delete(GameHeapObject* object)
{
    if (object == NULL)
        return;
    object->unknown000(0);
    DAT_1465a34c0(object);
}
}   // namespace f4m_142577700

// @f4 0x142577720
// bnet::_impl::Memory::Delete<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>,void (__cdecl*)(unsigned __int64,bnet::BNetErrorResult &&,enum bnet::BNetError,bnet::EmptyStat   memory.h:734
namespace f4m_142577730 {
extern void *DAT_1465a34c0;

struct PolymorphicObject
{
    virtual ~PolymorphicObject();
};

void impl_Memory_Delete_2(PolymorphicObject *object)
{
    if (object)
    {
        object->~PolymorphicObject();
        ((void (*)(void *))DAT_1465a34c0)(object);
    }
}
}   // namespace f4m_142577730

// @f4 0x142577750
// bnet::_impl::Memory::Delete<BSPlatform::BSTerminatedCallback>   memory.h:734
namespace f4m_142577760 {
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
}   // namespace f4m_142577760

// @f4 0x142577780
// bnet::_impl::Memory::Deleter<bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus> >   memory.h:522
namespace f4m_142577790 {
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
}   // namespace f4m_142577790

// @f4 0x1425777b0
// bnet::_impl::Memory::Deleter<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>,void (__cdecl*)(unsigned __int64,bnet::BNetErrorResult &&,enum bnet::BNetError,bnet::EmptySta   memory.h:522
namespace f4m_1425777c0 {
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
}   // namespace f4m_1425777c0

// @f4 0x1425777e0
// bnet::_impl::Memory::Deleter<BSPlatform::BSTerminatedCallback>   memory.h:522
namespace f4m_1425777f0 {
// bnet::_impl::Memory::Deleter<BSPlatform::BSTerminatedCallback>  // src: PDB 1.10.155

struct BSTerminatedCallback;  // src: PDB 1.10.155

// The callback object starts with a pointer to its dispatch table; slot 0 is
// the vector deleting destructor, which takes the object and a flags word.
struct BSTerminatedCallbackVtbl  // src: PDB 1.10.155
{
    void (*dtr_BaseCallback)(BSTerminatedCallback*, int);
};

struct BSTerminatedCallback  // src: PDB 1.10.155
{
    BSTerminatedCallbackVtbl* vtable;
};

typedef void (*DeallocateFn)(BSTerminatedCallback*);

// The allocator's deallocate routine is stored as a function pointer here.
extern DeallocateFn DAT_1465a34c0;

void impl_Memory_Deleter_2(BSTerminatedCallback* ptr)
{
    if (ptr != nullptr)
    {
        ptr->vtable->dtr_BaseCallback(ptr, 0);
        DAT_1465a34c0(ptr);
    }
}
}   // namespace f4m_1425777f0

// @f4 0x142577810
// bnet::Logger::Log<bnet::BdkMemoryLogT>   logger.h:227
namespace f4m_142577820 {
extern bool bnet_BdkMemoryLogT_s_isEnabled;
extern int bnet_BdkMemoryLogT_s_channel;

// Writes one formatted line to the log for the given channel name.
void bnet_Logger_Log(int level, int category, const char* channel, const char* format, va_list args);

// Logs a formatted message on the "BDK Memory" channel when that channel is enabled.
void bnet_Logger_Log_2(int level, const char* format, ...)
{
    if (bnet_BdkMemoryLogT_s_isEnabled)
    {
        va_list args;
        va_start(args, format);
        bnet_Logger_Log(level, bnet_BdkMemoryLogT_s_channel, "BDK Memory", format, args);
        va_end(args);
    }
}
}   // namespace f4m_142577820

// @f4 0x142577850
// bnet::MakeCallback<bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>,void (__cdecl&)(unsigned __int64,bnet::BNetErrorResult &&,enum bnet::BNetError,bnet::EmptyStatus const &)>   callbackbind.h:165
namespace f4m_142577860 {
namespace bnet {

enum BNetError { BNET_OK = 0 };
struct EmptyStatus { uint64_t unk; };

struct FixedString {
    uint64_t unk00;
    uint64_t uiLength;
    char acBuffer[256];
};

class BNetErrorResult {
public:
    uint64_t uiCode;
    FixedString kMessage;
    BNetErrorResult() : uiCode(0)
    {
        kMessage.uiLength = 0;
        kMessage.acBuffer[0] = 0;
    }
};

class BaseCallback {
public:
    virtual ~BaseCallback();
    virtual void Invoke();
};

template <class R, class S>
class Callback : public BaseCallback {
public:
    uint64_t m_operationId;
    bool m_dataSet;
    R m_data;
    uint64_t m_error;
    S m_status;
    Callback() : m_operationId(~0ULL), m_dataSet(false), m_error(BNET_OK) {}
};

template <class C, class F>
class CallbackWrapper : public C {
public:
    F m_function;
    CallbackWrapper(F afFunction) : m_function(afFunction) {}
    virtual void Invoke();
};

typedef void (*CallbackFn)(uint64_t, BNetErrorResult&&, BNetError, const EmptyStatus&);

template <class C, class F>
CallbackWrapper<C, F*> MakeCallback(F& afFunction)
{
    return CallbackWrapper<C, F*>(&afFunction);
}

}

// src: PC_PDB_2019 0x142577860
bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, bnet::CallbackFn> bnet_MakeCallback(void (&afFunction)(uint64_t, bnet::BNetErrorResult&&, bnet::BNetError, const bnet::EmptyStatus&))
{
    return bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, bnet::CallbackFn>(&afFunction);
}
}   // namespace f4m_142577860

// @f4 0x142577890
// bnet::_impl::Memory::New<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>,void (__cdecl*)(unsigned __int64,bnet::BNetErrorResult &&,enum bnet::BNetError,bnet::EmptyStatus    memory.h:571
namespace f4m_1425778a0 {
// src: PC_PDB_2019 0x1425778a0

extern "C" {
    extern void* (*impl_Memory_s_allocator)(size_t);
}

namespace bnet {

class BNetErrorResult;
struct EmptyStatus;
enum BNetError {};

template <class Res, class Stat>
class Callback {
public:
    virtual ~Callback();
    char m_pad[0x138];
    Callback(const Callback&);
};

template <class Base, class Fn>
class CallbackWrapper : public Base {
public:
    Fn m_fn;
    virtual ~CallbackWrapper();
};

namespace _impl {

class Memory {
public:
    template <class T, class Arg>
    static T* New(const Arg& arg1) {
        void* ptr = impl_Memory_s_allocator(sizeof(T));
        return new (ptr) T(arg1);
    }
};

} // namespace _impl
} // namespace bnet

typedef bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus> CB;
typedef void (*Fn)(unsigned __int64, bnet::BNetErrorResult&&, bnet::BNetError, bnet::EmptyStatus const&);
typedef bnet::CallbackWrapper<CB, Fn> CW;

template CW* bnet::_impl::Memory::New<CW, CW const&>(CW const& arg1);
}   // namespace f4m_1425778a0

// @f4 0x142577900
// bnet::_impl::Memory::New<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>,void (__cdecl*)(unsigned __int64,bnet::BNetErrorResult &&,enum bnet::BNetError,bnet::EmptyStatus    memory.h:571
namespace f4m_142577910 {
extern void* (*impl_Memory_s_allocator)(size_t);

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

class BNetErrorResult
{
public:
    BNetError m_error;
    _impl::FixedString<256, 0, 0, _impl::StdAllocator<char> > m_message;
};

struct EmptyStatus
{
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    Callback();
    Callback(Callback&& other);
    virtual ~Callback();

private:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

typedef void (__cdecl* CallbackFn)(unsigned __int64, BNetErrorResult&&, BNetError, EmptyStatus const&);

template <class Base, class F>
class CallbackWrapper : public Base
{
public:
    CallbackWrapper(CallbackWrapper&& other)
        : Base(static_cast<Base&&>(other)), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackWrapper();

private:
    F m_fct;
};

typedef Callback<BNetErrorResult, EmptyStatus> ErrorCallback;
typedef CallbackWrapper<ErrorCallback, CallbackFn> Wrapper;

namespace _impl
{
class Memory
{
public:
    template <class T, class Arg>
    static T* New(Arg&& arg1);
};

// src: PC_PDB_2019 0x142577910
template <>
Wrapper* Memory::New<Wrapper, Wrapper>(Wrapper&& arg1)
{
    void* ptr = impl_Memory_s_allocator(sizeof(Wrapper));
    return ::new (ptr) Wrapper(static_cast<Wrapper&&>(arg1));
}
}
}
}   // namespace f4m_142577910

// @f4 0x142577970
// bnet::_impl::Memory::New<BSPlatform::BSTerminatedCallback,BSPlatform::BSBethesdaPlatform * const &>   memory.h:571
namespace f4m_142577980 {
struct Object;
struct Object2;

struct Object
{
    void* __restrict m0; // +0x0
    Object2* impl_Memory_New() throw();
};

struct Object2
{
    void* volatile m0; // +0x0
    volatile __int64 m8; // +0x8
    uint8_t m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
    volatile __int64 m28; // +0x28
    bool pad30[0x8];
    void* m38; // +0x38
    volatile uint8_t m40; // +0x40
    bool pad41[0x207];
    void* volatile m248; // +0x248
    volatile unsigned char m250; // +0x250
    uint8_t pad251[0x1ff];
    void* m450; // +0x450
    ~Object2() throw() {}
    __forceinline Object2& operator=(const Object2& rhs_) { m8 = rhs_.m8; m10 = (&rhs_.m10)[0]; m20 = (&rhs_.m20)[0]; m28 = (&rhs_.m28)[0]; m38 = (&rhs_.m38)[0]; m40 = rhs_.m40; m250 = (&rhs_.m250)[0]; m450 = (&rhs_.m450)[0]; memcpy(pad11, (&rhs_.pad11)[0], sizeof(pad11)); memcpy(pad30, (&rhs_.pad30)[0], sizeof(pad30)); memcpy(pad41, rhs_.pad41, sizeof(pad41)); memcpy(pad251, (&rhs_.pad251)[0], sizeof(pad251)); return *this; }
};

extern unsigned char DAT_143038568[];
extern Object2* (*impl_Memory_s_allocator)(uint32_t);

Object2* Object::impl_Memory_New()
{
    union { Object2* result; unsigned char pad_1[12]; };
    Object& self = *this;
    
    
    result = impl_Memory_s_allocator(0x458);
    Object2* ret_p2;
    
    if (0 != result)
      {
          void* value2 = (&self.m0)[0];
          (&result->m10)[0] = 0;
          (&result->m20)[0] = 0;
          (&result->m8)[0] = -1;
          (&result->m28)[0] = -1;
          (&result->m40)[0] = 0;
          (&result->m38)[0] = 0;
          (&result->m248)[0] = 0;
          (&result->m250)[0] = 0;
          (&result->m0)[0] = DAT_143038568;
          (&result->m450)[0] = value2;
          { ret_p2 = result; goto exit_p2; }
      }
      ret_p2 = (Object2*)(0);
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_142577980

// @f4 0x1425779e0
// bnet::UniquePtr<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>,void (__cdecl*)(unsigned __int64,bnet::BNetErrorResult &&,enum bnet::BNetError,bnet::EmptyStatus const &)>   uniqueptr.h:221
namespace f4m_1425779f0 {
// src: PC_PDB_2019 0x1425779f0
namespace bnet {

enum BNetError {};

class BNetErrorResult {
public:
    virtual ~BNetErrorResult();
};

struct EmptyStatus {};

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class FuncType>
class CallbackWrapper : public CallbackType {
public:
    virtual ~CallbackWrapper();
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

typedef Callback<BNetErrorResult, EmptyStatus> ErrorCallback;
typedef void (*ErrorCallbackFn)(unsigned __int64, BNetErrorResult&&, BNetError, const EmptyStatus&);
typedef CallbackWrapper<ErrorCallback, ErrorCallbackFn> ErrorCallbackWrapper;

template UniquePtr<ErrorCallback> UniquePtr<ErrorCallbackWrapper>::StaticCast<ErrorCallback, ErrorCallbackWrapper>(
    UniquePtr<ErrorCallbackWrapper>&& ptr,
    void (*newDeleter)(ErrorCallback*));

} // namespace bnet
}   // namespace f4m_1425779f0

// @f4 0x142577a10
// bnet::_impl::UniquePtrFactory::StaticCast<bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>,bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>,void (__cdecl*)(unsigned   uniqueptrfactory.h:81
namespace f4m_142577a20 {
struct Object;

void impl_Memory_Deleter_3();
void bnet_UniquePtr_StaticCast(Object* object, void* key, void (*callback)(), void* context, int flags);

Object* impl_UniquePtrFactory_StaticCast(Object* object, void* key, void* descriptor, void* context)
{
    bnet_UniquePtr_StaticCast(object, key, impl_Memory_Deleter_3, context, 0);
    return object;
}
}   // namespace f4m_142577a20

// @f4 0x142577a40
// std::_Allocate<std::_Tree_node<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *>,void *> >   xmemory0:22
namespace f4m_142577a50 {
// std_Allocate: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142577a50 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142577a50(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_142577a50* std_Allocate(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142577a50) < a_count ||
               (block = HeapAllocate_142577a50(a_count * sizeof(Item_142577a50))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142577a50*>(block);
}
}   // namespace f4m_142577a50

// @f4 0x142578170
// std::_Tree<std::_Tmap_traits<unsigned __int64,BSPlatform::BSAsyncRequestBase *,std::less<unsigned __int64>,std::allocator<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> >,0> >::in   xtree:1147
namespace f4m_142578180 {
struct Localm18;
struct Result0;
struct Result1;
struct Arg1;

struct Localm18
{
	char pad00[0x10];
};

struct Member20_Result0
{
	char data[0x8];
};

struct Result0
{
	char pad00[0x20];
	Member20_Result0 k20;
};

struct Result1
{
	unsigned __int64 u0;
	unsigned char u8;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned char u8;
};

Result0* std_Tree_buy_Buynode(unsigned __int64, unsigned __int64);
Result1* std_Tree_Insert_nohint(unsigned __int64, void*, unsigned int, void*, Result0*);

Arg1* std_Tree_insert(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2)
{
	Localm18 kLocalm18;
	Result0* r0 = std_Tree_buy_Buynode(auiArg0, auiArg2);
	Result1* r1 = std_Tree_Insert_nohint(auiArg0, &kLocalm18, 0, &r0->k20, r0);
	unsigned __int64 v0 = r1->u0;
	apArg1->u8 = (unsigned char)r1->u8;
	apArg1->u0 = v0;
	return apArg1;
}
}   // namespace f4m_142578180

// @f4 0x142578300
// bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>   callback.h:81
namespace f4m_142578310 {
namespace bnet {
namespace _impl {

    template <class T>
    class StdAllocator {
    };

    namespace _detail {

        // src: PC_PDB_2019 (class name).  Reasoned layout: a string with its storage inline.
        template <class C, int N, int A, int B, class Alloc>
        class FixedString {
        public:
            FixedString() : m_length(0) { m_data[0] = 0; }
            FixedString(FixedString&& other) : m_length(0)
            {
                m_data[0] = 0;
                Append(other.m_data, other.m_length);
                other.Clear();
            }
            ~FixedString() {}

            void Clear()
            {
                m_length = 0;
                m_data[0] = 0;
            }

        private:
            void Append(const C* apData, unsigned __int64 auiLength);

            Alloc m_allocator;            // 00
            unsigned __int64 m_length;    // 08
            C m_data[N];                  // 10
        };

    }  // namespace _detail
}  // namespace _impl

// src: PC_PDB_2019 (class names).  Reasoned layouts.
class BNetErrorResult {
public:
    BNetErrorResult(BNetErrorResult&& other) : m_code(other.m_code), m_message(static_cast<_impl::_detail::FixedString<char, 256, 0, 0, _impl::StdAllocator<char> >&&>(other.m_message)) {}

    unsigned __int64 m_code;                                                                // 00
    _impl::_detail::FixedString<char, 256, 0, 0, _impl::StdAllocator<char> > m_message;     // 08
};

struct BNetError {
    unsigned __int64 m_value;
};

struct EmptyStatus {
};

// src: PC_PDB_2019 (class name)
class BaseCallback {
public:
    BaseCallback() {}
    virtual ~BaseCallback();
};

template <class Result, class Status>
class Callback : public BaseCallback {
public:
    Callback(Callback&& other);
    virtual ~Callback();

    unsigned __int64 m_operationId;  // 08
    bool m_dataSet;                  // 10
    Result m_data;                   // 18
    BNetError m_error;               // 130
    Status m_status;                 // 138
};

// src: PC_PDB_2019 0x142578310
template <>
Callback<BNetErrorResult, EmptyStatus>::Callback(Callback&& other)
    : m_operationId(other.m_operationId),
      m_dataSet(other.m_dataSet),
      m_data(static_cast<BNetErrorResult&&>(other.m_data)),
      m_error(other.m_error),
      m_status(other.m_status)
{
}

}  // namespace bnet
}   // namespace f4m_142578310

// @f4 0x142578390
// bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>   callback.h:71
#pragma push_macro("BNET_ASSERT")
namespace f4m_1425783a0 {
extern const char DAT_143038800[];  // assert location text
extern const char DAT_1430387b0[];  // assert location text

namespace bnet {

// Reports a failed assertion; returns true when the debugger should break.
bool bnet_impl_OnAssertFail(const char* apExpression, const char* apFile, const char* apFunction, int aiLine);

#define BNET_ASSERT(expr, line) do { const bool bAssertOk = (expr); if (!bAssertOk && bnet_impl_OnAssertFail(#expr, DAT_143038800, DAT_1430387b0, line)) __debugbreak(); } while (0)

namespace _impl {

    template <class T>
    class StdAllocator {
    };

    namespace _detail {

        // src: PC_PDB_2019 (class name).  Reasoned layout: a string with its storage inline.
        template <class C, int N, int A, int B, class Alloc>
        class FixedString {
        public:
            FixedString() : m_length(0) { m_data[0] = 0; }
            FixedString(FixedString&& other) : m_length(0)
            {
                m_data[0] = 0;
                Append(other.m_data, other.m_length);
                other.Clear();
            }
            ~FixedString() {}

            void Clear()
            {
                m_length = 0;
                m_data[0] = 0;
            }

        private:
            void Append(const C* apData, unsigned __int64 auiLength);

            Alloc m_allocator;            // 00
            unsigned __int64 m_length;    // 08
            C m_data[N];                  // 10
        };

    }  // namespace _detail
}  // namespace _impl

// src: PC_PDB_2019 (class names).  Reasoned layouts.
class BNetErrorResult {
public:
    BNetErrorResult() : m_code(0) {}
    BNetErrorResult(BNetErrorResult&& other) : m_code(other.m_code), m_message(static_cast<_impl::_detail::FixedString<char, 256, 0, 0, _impl::StdAllocator<char> >&&>(other.m_message)) {}

    unsigned __int64 m_code;                                                                // 00
    _impl::_detail::FixedString<char, 256, 0, 0, _impl::StdAllocator<char> > m_message;     // 08
};

struct BNetError {
    BNetError() : m_value(0) {}
    BNetError(const BNetError& other) : m_value(other.m_value) {}
    unsigned __int64 m_value;
};

struct EmptyStatus {
};

// src: PC_PDB_2019 (class name)
class BaseCallback {
public:
    BaseCallback() {}
    virtual ~BaseCallback();
};

template <class Result, class Status>
class Callback : public BaseCallback {
public:
    Callback(Callback&& other);
    Callback(const Callback& other);
    virtual ~Callback();

    unsigned __int64 m_operationId;  // 08
    bool m_dataSet;                  // 10
    Result m_data;                   // 18
    BNetError m_error;               // 130
    Status m_status;                 // 138
};

// src: PC_PDB_2019 0x1425783a0
template <>
Callback<BNetErrorResult, EmptyStatus>::Callback(const Callback& other)
    : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet)
{
    BNET_ASSERT(!m_dataSet, 0x48);
}

}  // namespace bnet
}   // namespace f4m_1425783a0
#pragma pop_macro("BNET_ASSERT")

// @f4 0x142578480
// bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>,void (__cdecl*)(unsigned __int64,bnet::BNetErrorResult &&,enum bnet::BNetError,bnet::EmptyStatus const &)>::CallbackWrappe   callbackbind.h:119
namespace f4m_142578490 {
struct Object
{
	void** pVtable;
	char pad08[0x138];
	unsigned __int64 u140;
};

struct Source
{
	char pad00[0x140];
	unsigned __int64 u140;
};

void bnet_Callback_ctor(Object* apThis, Source* apOther);
extern void* DAT_1430385e8[];

Object* bnet_CallbackWrapper_ctor(Object* apThis, Source* apOther)
{
	bnet_Callback_ctor(apThis, apOther);
	apThis->pVtable = DAT_1430385e8;
	apThis->u140 = apOther->u140;
	return apThis;
}
}   // namespace f4m_142578490

// @f4 0x142578500
// bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>,void (__cdecl*)(unsigned __int64,bnet::BNetErrorResult &&,enum bnet::BNetError,bnet::EmptyStatus const &)>::CallbackWrappe   callbackbind.h:113
namespace f4m_142578510 {
struct Object
{
	void** pVtable;
	char pad08[0x138];
	unsigned __int64 u140;
};

struct Source
{
	char pad00[0x140];
	unsigned __int64 u140;
};

void bnet_Callback_ctor_2(Object* apThis, Source* apOther);
extern void* DAT_1430385e8[];

Object* bnet_CallbackWrapper_ctor_2(Object* apThis, Source* apOther)
{
	bnet_Callback_ctor_2(apThis, apOther);
	apThis->pVtable = DAT_1430385e8;
	apThis->u140 = apOther->u140;
	return apThis;
}
}   // namespace f4m_142578510

// @f4 0x142578550
// bnet::_impl::FixedString<256,0,1,bnet::_impl::StdAllocator<char> >::FixedString<256,0,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:48
namespace f4m_142578560 {
struct impl_FixedString_ctor;
void detail_FixedString_Append_2(impl_FixedString_ctor* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct impl_FixedString_ctor
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	impl_FixedString_ctor();
};

impl_FixedString_ctor::impl_FixedString_ctor() :
	bFlag(false)
{
	detail_FixedString_Append_2(this);
}
}   // namespace f4m_142578560

// @f4 0x142578590
// bnet::_impl::FixedString<256,0,0,bnet::_impl::StdAllocator<char> >::FixedString<256,0,0,bnet::_impl::StdAllocator<char> >   fixedstring.h:60
namespace f4m_1425785a0 {
// Moves the source's subobject into the destination.  src: traced callee
extern "C" void detail_FixedString_Append(void* out, void* source, uint64_t value);

// The moved-from holder: an offset/token at +0x08 and a subobject at +0x10.
// src: reasoned name
struct Holder {
    uint8_t pad00[8];       // 0x00
    uint64_t field8;        // 0x08
    volatile uint8_t field10; // 0x10
};

// The destination: the same shape.  src: reasoned name
struct Destination {
    uint8_t pad00[8];    // 0x00
    uint64_t field8;     // 0x08
    uint8_t field10;     // 0x10
};

// Transfers the source's subobject into the destination, clearing the source.
// src: reasoned name
Destination* impl_FixedString_ctor_2(Destination* out, Holder* source)
{
    out->field8 = 0;
    out->field10 = 0;
    detail_FixedString_Append(out, (uint8_t*)source + 0x10, source->field8);
    source->field8 = 0;
    source->field10 = 0;
    return out;
}
}   // namespace f4m_1425785a0

// @f4 0x142578600
// bnet::_impl::FixedString<33,0,1,bnet::_impl::StdAllocator<char> >::FixedString<33,0,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:48
namespace f4m_142578610 {
struct impl_FixedString_ctor_3;
void detail_FixedString_Append_3(impl_FixedString_ctor_3* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct impl_FixedString_ctor_3
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	impl_FixedString_ctor_3();
};

impl_FixedString_ctor_3::impl_FixedString_ctor_3() :
	bFlag(false)
{
	detail_FixedString_Append_3(this);
}
}   // namespace f4m_142578610

// @f4 0x142578650
// bnet::_impl::_detail::FixedString<char,256,0,1,bnet::_impl::StdAllocator<char> >::FixedString<char,256,0,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:77
namespace f4m_142578660 {
struct detail_FixedString_ctor;
void detail_FixedString_Append_2(detail_FixedString_ctor* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct detail_FixedString_ctor
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	detail_FixedString_ctor();
};

detail_FixedString_ctor::detail_FixedString_ctor() :
	bFlag(false)
{
	detail_FixedString_Append_2(this);
}
}   // namespace f4m_142578660

// @f4 0x142578690
// bnet::_impl::_detail::FixedString<char,256,0,0,bnet::_impl::StdAllocator<char> >::FixedString<char,256,0,0,bnet::_impl::StdAllocator<char> >   fixedstring.h:98
namespace f4m_1425786a0 {
extern "C" void detail_FixedString_Append(void* dst, const char* src, void* ptr);

struct _Base_1425786a0 {
    uint8_t pad00[0x8];
    void* ptr;
};

struct _MoveObj_1425786a0 : _Base_1425786a0 {
    char buf[8];

    _MoveObj_1425786a0* MoveConstruct_1425786a0(_MoveObj_1425786a0* rhs);
};

// Move-constructs by zeroing destination, transferring payload via detail_FixedString_Append, and clearing source.
// src: reasoned name
_MoveObj_1425786a0* _MoveObj_1425786a0::MoveConstruct_1425786a0(_MoveObj_1425786a0* rhs) {
    ptr = 0;
    buf[0] = 0;
    detail_FixedString_Append(this, rhs->buf, rhs->ptr);
    rhs->ptr = 0;
    rhs->buf[0] = 0;
    return this;
}
}   // namespace f4m_1425786a0

// @f4 0x142578700
// bnet::_impl::_detail::FixedString<char,33,0,1,bnet::_impl::StdAllocator<char> >::FixedString<char,33,0,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:77
namespace f4m_142578710 {
struct detail_FixedString_ctor_2;
void detail_FixedString_Append_3(detail_FixedString_ctor_2* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct detail_FixedString_ctor_2
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	detail_FixedString_ctor_2();
};

detail_FixedString_ctor_2::detail_FixedString_ctor_2() :
	bFlag(false)
{
	detail_FixedString_Append_3(this);
}
}   // namespace f4m_142578710

// @f4 0x142578780
// bnet::UniquePtr<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>,void (__cdecl*)(unsigned __int64,bnet::BNetErrorResult &&,enum bnet::BNetError,bnet::EmptyStatus const &)>   uniqueptrfactory.h:89
namespace f4m_142578790 {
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
}   // namespace f4m_142578790

// @f4 0x1425787d0
// bnet::UniquePtr<BSPlatform::BSTerminatedCallback>::UniquePtr<BSPlatform::BSTerminatedCallback>   uniqueptrfactory.h:89
namespace f4m_1425787e0 {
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
}   // namespace f4m_1425787e0

// @f4 0x142578820
// std::_Tree<std::_Tmap_traits<unsigned __int64,BSPlatform::BSAsyncRequestBase *,std::less<unsigned __int64>,std::allocator<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> >,0> >::_T   xtree:1071
namespace f4m_142578830 {
void* std_Tree_alloc_Buyheadnode(void*);

void* std_Tree_ctor(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_142578830

// @f4 0x142578850
// std::_Tree_alloc<0,std::_Tree_base_types<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *>,std::allocator<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> > > >::_   xtree:776
namespace f4m_142578860 {
void* std_Tree_alloc_Buyheadnode(void*);

void* std_Tree_alloc_ctor(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_142578860

// @f4 0x142578880
// std::_Tree_buy<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *>,std::allocator<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> > >::_Tree_buy<std::pair<unsigned    xtree:893
namespace f4m_142578890 {
void* std_Tree_alloc_Buyheadnode(void*);

void* std_Tree_buy_ctor(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_142578890

// @f4 0x1425788b0
// std::_Tree_comp<0,std::_Tmap_traits<unsigned __int64,BSPlatform::BSAsyncRequestBase *,std::less<unsigned __int64>,std::allocator<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> >,0   xtree:1007
namespace f4m_1425788c0 {
void* std_Tree_alloc_Buyheadnode(void*);

void* std_Tree_comp_ctor(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_1425788c0

// @f4 0x142578960
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)>   functional:575
namespace f4m_142578970 {
// src: PC_PDB_2019 0x142578970 (std::function<void (BSPlatform::BNetResult, unsigned __int64)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64)>;

}
}   // namespace f4m_142578970

// @f4 0x1425789b0
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform:   functional:575
namespace f4m_1425789c0 {
// src: PC_PDB_2019 0x1425789c0 (std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSExternalServerStatusInfo &)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSExternalServerStatusInfo &)>;

}
}   // namespace f4m_1425789c0

// @f4 0x142578a50
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &)>::function<void __cdecl(enum BSPlatform::   functional:575
namespace f4m_142578a60 {
// src: PC_PDB_2019 0x142578a60 (std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> &)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> &)>;

}
}   // namespace f4m_142578a60

// @f4 0x142578aa0
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __i   functional:575
namespace f4m_142578ab0 {
struct FuncBase_142578ab0
{
    virtual FuncBase_142578ab0* _Copy(void* _Where) = 0;
};

struct FuncClass_142578ab0
{
    ~FuncClass_142578ab0();

    char _Space[0x18];                // 0x00
    FuncBase_142578ab0* _Impl;        // 0x18
};

struct Function_142578ab0 : FuncClass_142578ab0
{
    Function_142578ab0(Function_142578ab0& _Right);
};

Function_142578ab0::Function_142578ab0(Function_142578ab0& _Right)
{
    FuncBase_142578ab0* pImpl = _Right._Impl;
    if (pImpl == 0)
        _Impl = 0;
    else if (pImpl == (FuncBase_142578ab0*)&_Right)
        _Impl = pImpl->_Copy(&_Space);
    else
        _Impl = pImpl->_Copy(0);
}
}   // namespace f4m_142578ab0

// @f4 0x142578af0
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> const &)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned    functional:575
namespace f4m_142578b00 {
// src: PC_PDB_2019 0x142578b00 (std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator> &)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator> &)>;

}
}   // namespace f4m_142578b00

// @f4 0x142578be0
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation cons   functional:575
namespace f4m_142578bf0 {
// src: PC_PDB_2019 0x142578bf0 (std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSCreation &)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSCreation &)>;

}
}   // namespace f4m_142578bf0

// @f4 0x142578c30
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserConten   functional:575
namespace f4m_142578c40 {
// src: PC_PDB_2019 0x142578c40 (std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSUserContent &)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSUserContent &)>;

}
}   // namespace f4m_142578c40

// @f4 0x142578c80
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,int)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,int)>   functional:575
namespace f4m_142578c90 {
// src: PC_PDB_2019 0x142578c90 (std::function<void (BSPlatform::BNetResult, unsigned __int64, int)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, int)>;

}
}   // namespace f4m_142578c90

// @f4 0x142578cd0
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)>   functional:575
namespace f4m_142578ce0 {
// src: PC_PDB_2019 0x142578ce0 (std::function<void (BSPlatform::BNetResult, unsigned __int64, const char *)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, const char *)>;

}
}   // namespace f4m_142578ce0

// @f4 0x142578d20
// std::map<unsigned __int64,BSPlatform::BSAsyncRequestBase *,std::less<unsigned __int64>,std::allocator<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> > >::map<unsigned __int64,BSPl   map:92
namespace f4m_142578d30 {
void* std_Tree_alloc_Buyheadnode(void*);

void* std_map_ctor(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_142578d30

// @f4 0x142578d70
// bnet::BNetErrorResult::BNetErrorResult   bneterrorcallback.h:85
namespace f4m_142578d80 {
struct Owner;

// A short buffer with inline storage.  src: reasoned name
struct Buffer {
    void* data;
    uint64_t size;
    char storage[8];
    void MoveFrom(Buffer* other);
};

void detail_FixedString_Append(Buffer* buffer, const char* text, uint64_t size);

inline void Buffer::MoveFrom(Buffer* other)
{
    size = 0;
    storage[0] = 0;
    detail_FixedString_Append(this, other->storage, other->size);
    other->size = 0;
    other->storage[0] = 0;
}

// src: reasoned name
struct Object {
    Owner* owner;
    Buffer buffer;
};

// Moves the other object's owner and buffer into this one, leaving the other empty.
Object* bnet_BNetErrorResult_ctor(Object* object, Object* other)
{
    object->owner = other->owner;
    object->buffer.MoveFrom(&other->buffer);
    return object;
}
}   // namespace f4m_142578d80

// @f4 0x142578f20
// bnet::Product::Product   product.h:306
namespace f4m_142578f30 {
// Allocation-free string with an inline buffer; the constructor only touches the
// bookkeeping pointer and the first byte of the buffer.
namespace bnet
{
    namespace _impl
    {
        namespace _detail
        {
            template <int N>
            class FixedString
            {
            public:
                void* m_pFirst;
                char* m_pData;
                char m_buf[N];

                void Clear()
                {
                    m_pData = 0;
                    m_buf[0] = 0;
                }
            };
        }
    }

    class Product
    {
    public:
        enum BILoggingPlatform
        {
            kNone = 0
        };

        Product(const char* beamKey, const char* name, const char* version,
                const char* webPurifyKey, const char* gspKey);

    private:
        char m_name[128];
        char m_version[32];
        _impl::_detail::FixedString<256> m_beamKey;
        _impl::_detail::FixedString<33> m_webPurifyKey;
        _impl::_detail::FixedString<256> m_oauthClientId;
        _impl::_detail::FixedString<37> m_applicationId;
        _impl::_detail::FixedString<256> m_notificationsProductId;
        _impl::_detail::FixedString<33> m_gspApiKey;
        _impl::_detail::FixedString<256> m_bnetKey;
        bool m_shouldUseBeamAuth;
        unsigned __int64 m_loggingProductId;
        _impl::_detail::FixedString<129> m_loggingSecretKey;
        BILoggingPlatform m_BILoggingPlatform;
        bool m_automatedMetricsLogging;
    };
}

void detail_FixedString_Append_2(void* self, const char* value);
void detail_FixedString_Append_3(void* self, const char* value);
void impl_StringUtil_SafeCopy(const char* source, char* destination, unsigned int size);

// src: PC_PDB_2019 0x142578f30
bnet::Product::Product(const char* beamKey, const char* name, const char* version,
                       const char* webPurifyKey, const char* gspKey)
{
    m_beamKey.Clear();
    detail_FixedString_Append_2(&m_beamKey, beamKey);
    m_webPurifyKey.Clear();
    detail_FixedString_Append_3(&m_webPurifyKey, webPurifyKey);
    m_oauthClientId.Clear();
    m_applicationId.Clear();
    m_notificationsProductId.Clear();
    m_gspApiKey.Clear();
    detail_FixedString_Append_3(&m_gspApiKey, gspKey);
    m_bnetKey.Clear();
    m_shouldUseBeamAuth = true;
    m_loggingProductId = 0;
    m_loggingSecretKey.Clear();
    m_BILoggingPlatform = kNone;
    m_automatedMetricsLogging = true;
    impl_StringUtil_SafeCopy(name, m_name, sizeof(m_name));
    impl_StringUtil_SafeCopy(version, m_version, sizeof(m_version));
}
}   // namespace f4m_142578f30

// @f4 0x142579030
// BSStaticStringT<40>::~BSStaticStringT<40>
namespace f4m_142579040 {
struct Obj {
    char m_pad_0x0[0x28];
    void* m_value;
};

void BSStaticStringT_dtor(Obj* self) { if (self->m_value) self->m_value = 0; }
}   // namespace f4m_142579040

// @f4 0x142579050
// BSStringT<char,40,FixedLengthMemoryManagementPol>::~BSStringT<char,40,FixedLengthMemoryManagementPol>   bsstring.h:670
namespace f4m_142579060 {
struct Obj {
    char m_pad_0x0[0x28];
    void* m_value;
};

void BSStringT_dtor(Obj* self) { if (self->m_value) self->m_value = 0; }
}   // namespace f4m_142579060

// @f4 0x142579070
// BSTSingletonSDM<BSPlatform::BSBethesdaPlatform,BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSPlatform::BSBethesdaPlatform,BSTSingletonSDMOpStaticBuffer>   bstsingleton.h:179
namespace f4m_142579080 {
extern void* DAT_145a679f0;

void BSTSingletonSDM_dtor()
{
    DAT_145a679f0 = 0;
}
}   // namespace f4m_142579080

// @f4 0x142579080
// BSTSingletonSDMBase<BSTSDMTraits<BSPlatform::BSBethesdaPlatform,BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform> > >::~BSTSingletonSDMBase<BSTSDMTraits<BSPlatform::BSBethesdaPlatform,BSTS   bstsingleton.h:92
namespace f4m_142579090 {
extern void* DAT_145a679f0;

void BSTSingletonSDMBase_dtor()
{
    DAT_145a679f0 = 0;
}
}   // namespace f4m_142579090

// @f4 0x142579090
// BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>::~BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>   bstsingleton.h:210
namespace f4m_1425790a0 {
// Does nothing (an empty override or callback).
void BSTSingletonSDMOpStaticBuffer_dtor()
{
}
}   // namespace f4m_1425790a0

// @f4 0x1425790a0
// bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>::~Callback<bnet::BNetErrorResult,bnet::EmptyStatus>   callback.h:107
namespace f4m_1425790b0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void bnet_Callback_dtor(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425790b0

// @f4 0x1425790b0
// bnet::Callback<enum bnet::BNetError,bnet::HttpResponseInfo>::~Callback<enum bnet::BNetError,bnet::HttpResponseInfo>   callback.h:107
namespace f4m_1425790c0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void bnet_Callback_dtor_2(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425790c0

// @f4 0x1425790c0
// bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>,void (__cdecl*)(unsigned __int64,bnet::BNetErrorResult &&,enum bnet::BNetError,bnet::EmptyStatus const &)>::~CallbackWrapp   callbackbind.h:123
namespace f4m_1425790d0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void bnet_CallbackWrapper_dtor(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425790d0

// @f4 0x1425790d0
// FixedLengthMemoryManagementPol<char,40>::~FixedLengthMemoryManagementPol<char,40>   bsstring.h:444
namespace f4m_1425790e0 {
// Does nothing (an empty override or callback).
void FixedLengthMemoryManagementPol_dtor()
{
}
}   // namespace f4m_1425790e0

// @f4 0x1425790e0
// bnet::_impl::FixedVector<int,32,0,bnet::_impl::StdAllocator<int> >::~FixedVector<int,32,0,bnet::_impl::StdAllocator<int> >   fixedvector.h:138
namespace f4m_1425790f0 {
struct Obj {
    void* m_value;
};

void impl_FixedVector_dtor(Obj* self) { self->m_value = 0; }
}   // namespace f4m_1425790f0

// @f4 0x1425790f0
// bnet::_impl::FixedVector<unsigned __int64,32,0,bnet::_impl::StdAllocator<unsigned __int64> >::~FixedVector<unsigned __int64,32,0,bnet::_impl::StdAllocator<unsigned __int64> >   fixedvector.h:138
namespace f4m_142579100 {
struct Obj {
    void* m_value;
};

void impl_FixedVector_dtor_2(Obj* self) { self->m_value = 0; }
}   // namespace f4m_142579100

// @f4 0x142579100
// bnet::Optional<std::chrono::duration<__int64,std::ratio<1,1000> >,1>::~Optional<std::chrono::duration<__int64,std::ratio<1,1000> >,1>
namespace f4m_142579110 {
// An object with a flag at +0x8.  src: reasoned name
struct Object {
    char unknown000[0x8];
    bool flag;

    void bnet_Optional_dtor();
};

// Clears the flag if it is set.
void Object::bnet_Optional_dtor()
{
    if (flag)
        flag = false;
}
}   // namespace f4m_142579110

// @f4 0x142579110
// bnet::detail::Optional<std::chrono::duration<__int64,std::ratio<1,1000> > >::~Optional<std::chrono::duration<__int64,std::ratio<1,1000> > >   optional.h:166
namespace f4m_142579120 {
// An object with a flag at +0x8.  src: reasoned name
struct Object {
    char unknown000[0x8];
    bool flag;

    void detail_Optional_dtor();
};

// Clears the flag if it is set.
void Object::detail_Optional_dtor()
{
    if (flag)
        flag = false;
}
}   // namespace f4m_142579120

// @f4 0x142579120
// bnet::Optional<enum bnet::ServerInfo::Protocol,1>::~Optional<enum bnet::ServerInfo::Protocol,1>
namespace f4m_142579130 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_Optional_dtor_2(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_142579130

// @f4 0x142579130
// bnet::detail::Optional<enum bnet::ServerInfo::Protocol>::~Optional<enum bnet::ServerInfo::Protocol>   optional.h:166
namespace f4m_142579140 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void detail_Optional_dtor_2(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_142579140

// @f4 0x142579140
// bnet::UniquePtr<bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus> >::~UniquePtr<bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus> >   uniqueptr.h:53
namespace f4m_142579150 {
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
}   // namespace f4m_142579150

// @f4 0x142579180
// bnet::UniquePtr<bnet::Callback<enum bnet::BNetError,bnet::HttpResponseInfo> >::~UniquePtr<bnet::Callback<enum bnet::BNetError,bnet::HttpResponseInfo> >   uniqueptr.h:53
namespace f4m_142579190 {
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
}   // namespace f4m_142579190

// @f4 0x1425791c0
// bnet::UniquePtr<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>,void (__cdecl*)(unsigned __int64,bnet::BNetErrorResult &&,enum bnet::BNetError,bnet::EmptyStatus const &)>   uniqueptr.h:53
namespace f4m_1425791d0 {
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
}   // namespace f4m_1425791d0

// @f4 0x142579200
// bnet::UniquePtr<BSPlatform::BSTerminatedCallback>::~UniquePtr<BSPlatform::BSTerminatedCallback>   uniqueptr.h:53
namespace f4m_142579210 {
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
}   // namespace f4m_142579210

// @f4 0x142579240
// bnet::UniquePtr<bnet::BaseCallback>::~UniquePtr<bnet::BaseCallback>   uniqueptr.h:53
namespace f4m_142579250 {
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
}   // namespace f4m_142579250

// @f4 0x142579280
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_   functional:516
namespace f4m_142579290 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142579290

// @f4 0x1425792b0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_1425792c0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1425792c0

// @f4 0x1425792e0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_1425792f0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_3(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1425792f0

// @f4 0x142579310
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_142579320 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_4(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142579320

// @f4 0x142579340
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_142579350 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_5(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142579350

// @f4 0x142579370
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:516
namespace f4m_142579380 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_6(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142579380

// @f4 0x1425793a0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_1425793b0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_7(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1425793b0

// @f4 0x1425793d0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_cla   functional:516
namespace f4m_1425793e0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_8(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1425793e0

// @f4 0x142579400
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_   functional:516
namespace f4m_142579410 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_9(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142579410

// @f4 0x142579430
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<void,enum BSPlatform::BN   functional:516
namespace f4m_142579440 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_10(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142579440

// @f4 0x142579460
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<void,enum BSPla   functional:516
namespace f4m_142579470 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_11(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142579470

// @f4 0x142579490
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<void,enum BSPlatfo   functional:516
namespace f4m_1425794a0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_12(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1425794a0

// @f4 0x1425794c0
// std::_Tree<std::_Tmap_traits<unsigned __int64,BSPlatform::BSAsyncRequestBase *,std::less<unsigned __int64>,std::allocator<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> >,0> >::~_   xtree:1188
namespace f4m_1425794d0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct ListNode {
    ListNode* next;
};

struct ListIter {
    ListNode* ptr;
    ListIter(ListNode* p) : ptr(p) {}
};

struct ListHead {
    ListNode* first;
    ListIter std_Tree_erase(ListNode* firstNode, ListNode* lastNode);
};

void* std_Tree_dtor(ListHead* head)
{
    ListNode* node = head->first;
    head->std_Tree_erase(node->next, node);
    node = head->first;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
}
}   // namespace f4m_1425794d0

// @f4 0x142579520
// std::_Tree_alloc<0,std::_Tree_base_types<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *>,std::allocator<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> > > >::~   xtree:782
namespace f4m_142579530 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_alloc_dtor(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142579530

// @f4 0x142579560
// std::_Tree_buy<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *>,std::allocator<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> > >::~_Tree_buy<std::pair<unsigned
namespace f4m_142579570 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_buy_dtor(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142579570

// @f4 0x1425795a0
// std::_Tree_comp<0,std::_Tmap_traits<unsigned __int64,BSPlatform::BSAsyncRequestBase *,std::less<unsigned __int64>,std::allocator<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> >,0
namespace f4m_1425795b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_comp_dtor(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425795b0

// @f4 0x1425795e0
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllocator> const &)>::~function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTA   functional:637
namespace f4m_1425795f0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor();
};

void ObjectStub::std_function_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1425795f0

// @f4 0x142579630
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> const &)>::~function<void __cdecl(enum BSPlatform::BNetResult,unsigned   functional:637
namespace f4m_142579640 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_2();
};

void ObjectStub::std_function_dtor_2()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_142579640

// @f4 0x142579680
// std::map<unsigned __int64,BSPlatform::BSAsyncRequestBase *,std::less<unsigned __int64>,std::allocator<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> > >::~map<unsigned __int64,BSP
namespace f4m_142579690 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct ListNode {
    ListNode* next;
};

struct ListIter {
    ListNode* ptr;
    ListIter(ListNode* p) : ptr(p) {}
};

struct ListHead {
    ListNode* first;
    ListIter std_Tree_erase(ListNode* firstNode, ListNode* lastNode);
};

void* std_map_dtor(ListHead* head)
{
    ListNode* node = head->first;
    head->std_Tree_erase(node->next, node);
    node = head->first;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
}
}   // namespace f4m_142579690

// @f4 0x1425796e0
// std::unique_ptr<BSStorage,std::default_delete<BSStorage> >::~unique_ptr<BSStorage,std::default_delete<BSStorage> >   memory:1398
namespace f4m_1425796f0 {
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
}   // namespace f4m_1425796f0

// @f4 0x142579700
// bnet::BNetOption::~BNetOption
namespace f4m_142579710 {
extern const char DAT_143037160[];
extern const char DAT_1430370d0[];

bool bnet_impl_OnAssertFail(const char* apExpression, const char* apFile, const char* apFunction, int aiLine);

namespace bnet {

    template <class T, int N>
    class FixedVector {
    public:
        ~FixedVector() {
            m_count = 0;
        }

        size_t m_count;
        T m_data[N];
    };

    template <class T, bool CheckOnAccess = true>
    class Optional {
    public:
        ~Optional() {
            if (HasData()) {
                Clear();
            }
        }

        bool HasData() const {
            return m_hasData;
        }

        T& Get() {
            if (!HasData() && bnet_impl_OnAssertFail("HasData()", DAT_143037160, DAT_1430370d0, 0x147)) {
                __debugbreak();
            }
            return *reinterpret_cast<T*>(m_storage);
        }

        void Destroy() {
            if (!HasData() && bnet_impl_OnAssertFail("HasData()", DAT_143037160, DAT_1430370d0, 0x142)) {
                __debugbreak();
            }
            Get().~T();
        }

        void Clear() {
            if (!HasData() && bnet_impl_OnAssertFail("HasData()", DAT_143037160, DAT_1430370d0, 0x13D)) {
                __debugbreak();
            }
            Destroy();
            m_hasData = false;
        }

        char m_storage[sizeof(T)];
        bool m_hasData;
    };

    class BNetOption {
    public:
        // src: PC_PDB_2019 0x142579710
        ~BNetOption();

        uint64_t m_allocator0;
        uint64_t m_allocator1;
        uint32_t m_userActivationSettings;
        uint32_t m_systemActivationSettings;
        void* m_logFct;
        uint32_t m_logMinSeverity;
        uint32_t m_pad24;
        void* m_assertFct;
        uint32_t m_jobThreadCount;
        uint32_t m_pad34;
        FixedVector<uint64_t, 32> m_threadAffinities;
        FixedVector<int, 32> m_threadPriorities;
        int m_threadSleepTime;
        uint32_t m_platformOptions;
        uint64_t m_formatCode[4];
        bool m_ignoreSslCertificate;
        uint8_t m_pad1F1[7];
        Optional<std::chrono::milliseconds, true> m_timeout;
    };

    // src: PC_PDB_2019 0x142579710
    BNetOption::~BNetOption() {
    }

}
}   // namespace f4m_142579710

// @f4 0x1425797a0
// BSPlatform::BSBNetEnvironment::~BSBNetEnvironment
namespace f4m_1425797b0 {
// The game heap: a static buffer that is set up on first use.
extern char DAT_1438cc980[];       // cbuffer
extern unsigned int DAT_1438cce00; // uiinitFence

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void* pMemory, bool bAligned);
protected:
    static void UpdateInitState(char*, unsigned int*);
};

struct DynamicMemoryManagementPol {};

template <class T, int N, class MemoryPolicy>
class BSStringT {
public:
    ~BSStringT() {
        T* pOld = pString;
        if (pOld) {
            MemoryManager::GetSingleton().Deallocate(pOld, false);
            pString = 0;
        }
    }
    T* pString;
    unsigned int uiUnknown08;
    unsigned int uiUnknown0C;
};

namespace BSPlatform {
enum EnvironmentType { ENV_UNKNOWN };

class BSBNetEnvironment {
public:
    ~BSBNetEnvironment();

    EnvironmentType eEnvironment;
    BSStringT<char, -1, DynamicMemoryManagementPol> sBeamKey;
    BSStringT<char, -1, DynamicMemoryManagementPol> sOAuthId;
    int iEntitlementsProductId;
    int iMotdProductId;
    BSStringT<char, -1, DynamicMemoryManagementPol> sLoggingKey;
    int iLoggingProductId;
    bool bEnableLogging;
    int iMinHttpResonseStatusToLog;
    bool bEnableEventLogging;
    bool bIsLiveEventLogging;
    BSStringT<char, -1, DynamicMemoryManagementPol> sAccountsURL;
    BSStringT<char, -1, DynamicMemoryManagementPol> sModsURL;
};

// src: PC_PDB_2019 0x1425797b0
BSBNetEnvironment::~BSBNetEnvironment() {}
}
}   // namespace f4m_1425797b0

// @f4 0x142579900
// BSPlatform::BSBizIntEventManager::~BSBizIntEventManager
namespace f4m_142579910 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_Deallocate(void*, char*, bool);
extern void MemoryManager_UpdateInitState(void*, unsigned*);

// src: PDB 1.10.155
template <class CharT, int N>
struct FixedLengthMemoryManagementPol
{
	CharT pMemberString[N];
};

// src: PDB 1.10.155
template <class CharT, int N>
struct DynamicMemoryManagementPol
{
};

// src: PDB 1.10.155
template <class CharT, int N, template <class, int> class MemoryManagementPol>
struct BSStringT;

// src: PDB 1.10.155
template <class CharT, int N>
struct BSStringT<CharT, N, FixedLengthMemoryManagementPol> : FixedLengthMemoryManagementPol<CharT, N>
{
	CharT* pString;
	unsigned short sLen;
	unsigned short sMaxLen;

	~BSStringT()
	{
		if (pString != nullptr)
			pString = nullptr;
	}
};

// src: PDB 1.10.155
template <class CharT, int N>
struct BSStringT<CharT, N, DynamicMemoryManagementPol> : DynamicMemoryManagementPol<CharT, N>
{
	CharT* pString;
	unsigned short sLen;
	unsigned short sMaxLen;

	~BSStringT()
	{
		CharT* accountId = pString;
		if (accountId != nullptr)
		{
			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
			MemoryManager_Deallocate(DAT_1438cc980, accountId, false);
			pString = nullptr;
		}
	}
};

// src: PDB 1.10.155
template <int N>
struct BSStaticStringT : BSStringT<char, N, FixedLengthMemoryManagementPol>
{
};

namespace BSPlatform
{
	// src: PDB 1.10.155
	class BSBizIntEventManager
	{
	public:
		enum TrackedMenuType : int { };

		BSStaticStringT<40> sSessionUuid;
		BSStaticStringT<40> sPersistentUuid;
		BSStringT<char, -1, DynamicMemoryManagementPol> sAccountId;
		TrackedMenuType eMenuTypeOn;
		bool bDidInitialDauEvent;

		~BSBizIntEventManager();
	};

	// src: PC_PDB_2019 0x142579910
	BSBizIntEventManager::~BSBizIntEventManager() {}
}
}   // namespace f4m_142579910

// @f4 0x1425799a0
// bnet::BaseCallback::~BaseCallback   basecallback.h:21
namespace f4m_1425799b0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void bnet_BaseCallback_dtor(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425799b0

// @f4 0x1425799b0
// bnet::ServerInfo::~ServerInfo
namespace f4m_1425799c0 {
void ServerInfo_UrlPort_dtor();
void eh_vector_destructor_iterator(void*, int, int, void (*)());

void bnet_ServerInfo_dtor(void* apArg1)
{
    eh_vector_destructor_iterator(apArg1, 0x230, 0x14, ServerInfo_UrlPort_dtor);
}
}   // namespace f4m_1425799c0

// @f4 0x1425799d0
// bnet::ServerInfo::UrlPort::~UrlPort
namespace f4m_1425799e0 {
struct Obj {
    char m_pad_0x0[0x228];
    unsigned char m_value;
};

void ServerInfo_UrlPort_dtor(Obj* self) { if (self->m_value) self->m_value = 0; }
}   // namespace f4m_1425799e0

// @f4 0x1425799f0
// bnet::_impl::FixedString<256,0,1,bnet::_impl::StdAllocator<char> >::operator=   fixedstring.h:78
namespace f4m_142579a00 {
struct impl_FixedString_op_assign;
void detail_FixedString_Append_2(impl_FixedString_op_assign* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct impl_FixedString_op_assign
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	impl_FixedString_op_assign();
};

impl_FixedString_op_assign::impl_FixedString_op_assign() :
	bFlag(false)
{
	detail_FixedString_Append_2(this);
}
}   // namespace f4m_142579a00

// @f4 0x142579a20
// bnet::_impl::FixedString<256,0,0,bnet::_impl::StdAllocator<char> >::operator=   fixedstring.h:94
namespace f4m_142579a30 {
struct Str_142579a30 {
    Str_142579a30(Str_142579a30& other);
    void* unknown00;
    size_t length;      // 0x08
    char buffer[1];     // 0x10
};

void detail_FixedString_Append(Str_142579a30* dest, char* source, size_t length);

Str_142579a30::Str_142579a30(Str_142579a30& other)
{
    length = 0;
    buffer[0] = 0;
    detail_FixedString_Append(this, other.buffer, other.length);
    other.length = 0;
    other.buffer[0] = 0;
}
}   // namespace f4m_142579a30

// @f4 0x142579a70
// bnet::_impl::FixedString<129,0,1,bnet::_impl::StdAllocator<char> >::operator=   fixedstring.h:78
namespace f4m_142579a80 {
struct impl_FixedString_op_assign_2;
void detail_FixedString_Append_4(impl_FixedString_op_assign_2* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct impl_FixedString_op_assign_2
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	impl_FixedString_op_assign_2();
};

impl_FixedString_op_assign_2::impl_FixedString_op_assign_2() :
	bFlag(false)
{
	detail_FixedString_Append_4(this);
}
}   // namespace f4m_142579a80

// @f4 0x142579aa0
// bnet::_impl::_detail::FixedString<char,256,0,1,bnet::_impl::StdAllocator<char> >::operator=   fixedstring.h:146
namespace f4m_142579ab0 {
struct detail_FixedString_op_assign;
void detail_FixedString_Append_2(detail_FixedString_op_assign* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct detail_FixedString_op_assign
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	detail_FixedString_op_assign();
};

detail_FixedString_op_assign::detail_FixedString_op_assign() :
	bFlag(false)
{
	detail_FixedString_Append_2(this);
}
}   // namespace f4m_142579ab0

// @f4 0x142579ad0
// bnet::_impl::_detail::FixedString<char,256,0,0,bnet::_impl::StdAllocator<char> >::operator=   fixedstring.h:170
namespace f4m_142579ae0 {
// FixedString move assignment operator // src: PDB 1.10.155
struct FixedString {
    char        pad[8];       // offset 0
    int64_t     m_length;     // offset 8
    char        m_buffer[257];// offset 0x10
};

// Append member function // src: PDB 1.10.155
void __fastcall detail_FixedString_Append(FixedString* self, const char* src, int64_t length);

FixedString* __fastcall detail_FixedString_op_assign_2(FixedString* self, FixedString* other)
{
    self->m_length = 0;
    self->m_buffer[0] = 0;
    detail_FixedString_Append(self, other->m_buffer, other->m_length);
    other->m_length = 0;
    other->m_buffer[0] = 0;
    return self;
}
}   // namespace f4m_142579ae0

// @f4 0x142579b20
// bnet::_impl::_detail::FixedString<char,129,0,1,bnet::_impl::StdAllocator<char> >::operator=   fixedstring.h:146
namespace f4m_142579b30 {
struct detail_FixedString_op_assign_3;
void detail_FixedString_Append_4(detail_FixedString_op_assign_3* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct detail_FixedString_op_assign_3
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	detail_FixedString_op_assign_3();
};

detail_FixedString_op_assign_3::detail_FixedString_op_assign_3() :
	bFlag(false)
{
	detail_FixedString_Append_4(this);
}
}   // namespace f4m_142579b30

// @f4 0x142579b50
// bnet::BNetErrorResult::operator=   bneterrorcallback.h:95
namespace f4m_142579b60 {
namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

template <class C, int N, int A, int B, class Alloc> class FixedStringBase;
template <int N, int A, int B, class Alloc> class FixedString;

namespace _detail {
template <class C, int N, int A, int B, class Alloc>
class FixedString {
public:
    FixedString() throw() : m_pad(0), m_size(0) { m_text[0] = 0; }
private:
    void Append(const C* s, size_t n) throw();
    friend class _impl::FixedString<N, A, B, Alloc>;

protected:
    void* m_pad;            // 0x00
    size_t m_size;          // 0x08
    C m_text[N];            // 0x10
};
}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc> {
public:
    FixedString& operator=(FixedString&& other) throw()
    {
        this->m_size = 0;
        this->m_text[0] = 0;
        this->Append(other.m_text, other.m_size);
        other.m_size = 0;
        other.m_text[0] = 0;
        return *this;
    }
};
}

class BNetError {
public:
    int code;
    int pad;
};

class BNetErrorResult {
public:
    BNetErrorResult& operator=(BNetErrorResult&& other);

    BNetError m_error;
    _impl::FixedString<256, 0, 0, _impl::StdAllocator<char> > m_message;
};

// src: PC_PDB_2019 0x142579b60
BNetErrorResult& BNetErrorResult::operator=(BNetErrorResult&& other)
{
    m_error = other.m_error;
    m_message = static_cast<_impl::FixedString<256, 0, 0, _impl::StdAllocator<char> >&&>(other.m_message);
    return *this;
}
}
}   // namespace f4m_142579b60

// @f4 0x142579d30
// std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> > > >::operator--   xtree:283
namespace f4m_142579d40 {
void std_Tree_unchecked_const_iterator_op_decrement(void* apThis);

void* std_Tree_const_iterator_op_decrement(void* apThis)
{
	std_Tree_unchecked_const_iterator_op_decrement(apThis);
	return apThis;
}
}   // namespace f4m_142579d40

// @f4 0x142579d50
// std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> > > >::operator--   xtree:424
namespace f4m_142579d60 {
struct TreeNode;

struct TreeIterator
{
    TreeNode* node;

    TreeIterator& std_Tree_iterator_op_decrement();
};

TreeIterator& std_Tree_unchecked_const_iterator_op_decrement(TreeIterator& iterator);

TreeIterator& TreeIterator::std_Tree_iterator_op_decrement()
{
    std_Tree_unchecked_const_iterator_op_decrement(*this);
    return *this;
}
}   // namespace f4m_142579d60

// @f4 0x142579d70
// std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> > >,std::_Iterator_base0>::operator--   xtree:84
namespace f4m_142579d80 {
// A red-black tree node of a std::map (VS2012 layout).
struct TreeNode_142579d80 {
    TreeNode_142579d80* left;
    TreeNode_142579d80* parent;
    TreeNode_142579d80* right;
    char color;
    char isNil;
};

struct TreeIterator_142579d80 {
    TreeNode_142579d80* ptr;

    TreeIterator_142579d80& operator--();
};

// src: reasoned name (std::_Tree iterator operator--: steps to the in-order predecessor)
TreeIterator_142579d80& TreeIterator_142579d80::operator--()
{
    if (ptr->isNil) {
        ptr = ptr->right;
    } else if (!ptr->left->isNil) {
        TreeNode_142579d80* node = ptr->left;
        while (!node->right->isNil)
            node = node->right;
        ptr = node;
    } else {
        TreeNode_142579d80* node;
        while (!(node = ptr->parent)->isNil && ptr == node->left)
            ptr = node;
        if (!ptr->isNil)
            ptr = node;
    }
    return *this;
}
}   // namespace f4m_142579d80

// @f4 0x142579df0
// std::default_delete<BSStorage>::operator()   memory:1149
namespace f4m_142579e00 {
class BGSProcedureRange
{
public:
    virtual ~BGSProcedureRange();
};

class BGSProcedureRangeCreator
{
public:
    void std_default_delete_op_call(BGSProcedureRange* procedure);
};

void BGSProcedureRangeCreator::std_default_delete_op_call(BGSProcedureRange* procedure)
{
    delete procedure;
}
}   // namespace f4m_142579e00

// @f4 0x142579e10
// std::less<unsigned __int64>::operator()   xstddef:179
namespace f4m_142579e20 {
// Comparator: true when the first 64-bit key is below the second (unsigned). The first argument is not read.
bool std_less_op_call(void* a_unused, const unsigned __int64& a_left, const unsigned __int64& a_right)
{
	return a_left < a_right;
}
}   // namespace f4m_142579e20

// @f4 0x142579e20
// bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>::`scalar deleting destructor'
namespace f4m_142579e30 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_143038348[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink142579e30 {
    const void* const* vftable;

    EventSink142579e30* bnet_Callback_scalar_deleting_destructor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink142579e30* EventSink142579e30::bnet_Callback_scalar_deleting_destructor(uint32_t flags)
{
    vftable = DAT_143038348;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142579e30

// @f4 0x142579e70
// bnet::Callback<enum bnet::BNetError,bnet::HttpResponseInfo>::`scalar deleting destructor'
namespace f4m_142579e80 {
extern char DAT_143038348;                 // ??_7BaseCallback@bnet@@6B@
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls142579e80 {
public:
    void* vtbl;             // +0x00

    Cls142579e80* bnet_Callback_scalar_deleting_destructor_2(uint32_t flags);
};

Cls142579e80* Cls142579e80::bnet_Callback_scalar_deleting_destructor_2(uint32_t flags)
{
    vtbl = &DAT_143038348;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_142579e80

// @f4 0x142579ec0
// bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>,void (__cdecl*)(unsigned __int64,bnet::BNetErrorResult &&,enum bnet::BNetError,bnet::EmptyStatus const &)>::`scalar deleti
namespace f4m_142579ed0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143038348[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* bnet_CallbackWrapper_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_143038348;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142579ed0

// @f4 0x142579f10
// BSPlatform::BSBNetAccountManager::`scalar deleting destructor'
namespace f4m_142579f20 {
struct CallbackOwner;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSPlatform_BSBNetAccountManager_dtor(CallbackOwner* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

CallbackOwner* BSPlatform_BSBNetAccountManager_scalar_deleting_destructor(CallbackOwner* object, unsigned flags)
{
    BSPlatform_BSBNetAccountManager_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_142579f20

// @f4 0x142579f70
// BSPlatform::BSBethesdaPlatform::`scalar deleting destructor'
namespace f4m_142579f80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSBethesdaPlatform_dtor(void*, int);

void* BSPlatform_BSBethesdaPlatform_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSPlatform_BSBethesdaPlatform_dtor(apArg1, apArg2);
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
}   // namespace f4m_142579f80

// @f4 0x142579fd0
// BSPlatform::BSCoreServicesManager::`scalar deleting destructor'
namespace f4m_142579fe0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct StorageOwner
{
    void BSPlatform_BSCoreServicesManager_dtor();
};

StorageOwner* BSPlatform_BSCoreServicesManager_scalar_deleting_destructor(StorageOwner* object, uint32_t deletionFlags)
{
    object->BSPlatform_BSCoreServicesManager_dtor();
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_142579fe0

// @f4 0x14257a030
// BSPlatform::BSCreationClubManager::`scalar deleting destructor'
namespace f4m_14257a040 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSCreationClubManager_dtor(void*, int);

void* BSPlatform_BSCreationClubManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSPlatform_BSCreationClubManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_14257a040

// @f4 0x14257a090
// BSPlatform::BSModsManager::`scalar deleting destructor'
namespace f4m_14257a0a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSModsManager_dtor(void*, int);

void* BSPlatform_BSModsManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSPlatform_BSModsManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_14257a0a0

// @f4 0x14257a0f0
// BSPlatform::BSTerminatedCallback::`scalar deleting destructor'
namespace f4m_14257a100 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

namespace bnet
{
class BaseCallback
{
public:
    virtual ~BaseCallback() {}
    BaseCallback* BSPlatform_BSTerminatedCallback_scalar_deleting_destructor(uint32_t deleteFlags);
};

BaseCallback* BaseCallback::BSPlatform_BSTerminatedCallback_scalar_deleting_destructor(uint32_t deleteFlags)
{
    this->BaseCallback::~BaseCallback();
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}
}   // namespace f4m_14257a100

// @f4 0x14257a140
// bnet::BaseCallback::`scalar deleting destructor'
namespace f4m_14257a150 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143038348[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* bnet_BaseCallback_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_143038348;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14257a150

// @f4 0x14257a1a0
// bnet::_impl::Memory::Allocate   memory.h:56
namespace f4m_14257a1b0 {
// Same code as 0x140011710 (matched). Original name unknown.
extern void (*impl_Memory_s_allocator)(void);

void impl_Memory_Allocate(void)
{
    impl_Memory_s_allocator();
    return;
}
}   // namespace f4m_14257a1b0

// @f4 0x14257a1b0
// bnet::_impl::_detail::FixedString<char,256,0,1,bnet::_impl::StdAllocator<char> >::Append   fixedstring.h:562
namespace f4m_14257a1c0 {
struct FixedString;

extern FixedString* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern unsigned char DAT_1430383c0[];

size_t impl_StringUtil_CodePointLength(const FixedString* source);
void detail_FixedString_Append_5(FixedString* object, const FixedString* source, size_t length);
void bnet_Logger_Log_2(int code, const void* location, const char* message);

void detail_FixedString_Append_2(FixedString* object, const FixedString* source)
{
    if (source == NULL)
    {
        if (bnet_Logger_s_logFct == source)
            return;
        if (bnet_Logger_s_minSeverity > 4)
            return;
        if (bnet_Logger_s_maxDetail < 0)
            return;
        bnet_Logger_Log_2(4, DAT_1430383c0, "Appending FixedString with nullptr");
        return;
    }

    size_t length = impl_StringUtil_CodePointLength(source);
    detail_FixedString_Append_5(object, source, length);
}
}   // namespace f4m_14257a1c0

// @f4 0x14257a320
// bnet::_impl::_detail::FixedString<char,256,0,0,bnet::_impl::StdAllocator<char> >::Append   fixedstring.h:573
namespace f4m_14257a330 {
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char DAT_1430383c0;

void bnet_Logger_Log_2(int level, const void* channel, const char* message);

template <class T>
inline const T& Min_14257a330(const T& a, const T& b)
{
    return a < b ? a : b;
}

struct FixedString_14257a330
{
    void* unknown00;            // 0x00
    size_t length;              // 0x08
    char text[0x100];           // 0x10

    void detail_FixedString_Append(const char* string, size_t count);
};

// Appends up to count characters, clamped to the 255-character capacity
// (src: STRING "Appending FixedString with nullptr").
void FixedString_14257a330::detail_FixedString_Append(const char* string, size_t count)
{
    if (string)
    {
        if (count)
        {
            size_t space = 0xff - length;
            size_t copied = Min_14257a330(count, space);
            memcpy(text + length, string, copied);
            length += copied;
            text[length] = 0;
        }
    }
    else if (count && bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
    {
        bnet_Logger_Log_2(4, &DAT_1430383c0, "Appending FixedString with nullptr");
    }
}
}   // namespace f4m_14257a330

// @f4 0x14257a3d0
// bnet::_impl::_detail::FixedString<char,33,0,1,bnet::_impl::StdAllocator<char> >::Append   fixedstring.h:562
namespace f4m_14257a3e0 {
extern "C" uint64_t impl_StringUtil_CodePointLength(const char* str);
extern "C" void detail_FixedString_Append_6(void* self, const char* str, uint64_t len);
extern "C" void bnet_Logger_Log_2(uint32_t level, const char* file, const char* msg);

extern "C" uint64_t bnet_Logger_s_logFct;
extern "C" int32_t bnet_Logger_s_minSeverity;
extern "C" int32_t bnet_Logger_s_maxDetail;
extern "C" const char DAT_1430383c0[];
extern "C" const char DAT_143038368[];

extern "C" void detail_FixedString_Append_3(void* self, const char* str)
{
    if (str == nullptr) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_2(4, DAT_1430383c0, DAT_143038368);
        }
        return;
    }
    uint64_t len = impl_StringUtil_CodePointLength(str);
    detail_FixedString_Append_6(self, str, len);
}
}   // namespace f4m_14257a3e0

// @f4 0x14257a550
// bnet::_impl::_detail::FixedString<char,129,0,1,bnet::_impl::StdAllocator<char> >::Append   fixedstring.h:562
namespace f4m_14257a560 {
extern "C" uint64_t impl_StringUtil_CodePointLength(const char* str);
extern "C" void detail_FixedString_Append_7(void* self, const char* str, uint64_t len);
extern "C" void bnet_Logger_Log_2(uint32_t level, const char* file, const char* msg);

extern "C" uint64_t bnet_Logger_s_logFct;
extern "C" int32_t bnet_Logger_s_minSeverity;
extern "C" int32_t bnet_Logger_s_maxDetail;
extern "C" const char DAT_1430383c0[];
extern "C" const char DAT_143038368[];

extern "C" void detail_FixedString_Append_4(void* self, const char* str)
{
    if (str == nullptr) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_2(4, DAT_1430383c0, DAT_143038368);
        }
        return;
    }
    uint64_t len = impl_StringUtil_CodePointLength(str);
    detail_FixedString_Append_7(self, str, len);
}
}   // namespace f4m_14257a560

// @f4 0x14257a7c0
// BSWideToMultiByteChar   bscoreutils_win32.inl:233
namespace f4m_14257a7d0 {
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int CodePage, unsigned long dwFlags, const wchar_t* lpWideCharStr, int cchWideChar, char* lpMultiByteStr, int cbMultiByte, const char* lpDefaultChar, int* lpUsedDefaultChar);

extern "C" int BSWideToMultiByteChar_f(const wchar_t* lpWideCharStr, char* lpMultiByteStr, int cbMultiByte)
{
    return WideCharToMultiByte(0xFDE9, 0, lpWideCharStr, -1, lpMultiByteStr, cbMultiByte, nullptr, nullptr);
}
}   // namespace f4m_14257a7d0

// @f4 0x14257a820
// bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>::BaseClone   callback.h:112
namespace f4m_14257a830 {
// src: PC_PDB_2019 0x14257a830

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

class Callback_14257a830 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_14257a830> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_14257a830::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_14257a830

// @f4 0x14257a890
// bnet::Callback<enum bnet::BNetError,bnet::HttpResponseInfo>::BaseClone   callback.h:112
namespace f4m_14257a8a0 {
// src: PC_PDB_2019 0x14257a8a0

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

class Callback_14257a8a0 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_14257a8a0> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_14257a8a0::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_14257a8a0

// @f4 0x14257a900
// bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>,void (__cdecl*)(unsigned __int64,bnet::BNetErrorResult &&,enum bnet::BNetError,bnet::EmptyStatus const &)>::Call   callbackbind.h:130
namespace f4m_14257a910 {
struct ResultText
{
    size_t capacity;
    size_t length;
    char text[256];

    void Clear()
    {
        length = 0;
        text[0] = '\0';
    }
};

struct OperationResult
{
    uint64_t status;
    ResultText message;
};

typedef void (*OperationCallback)(uint64_t operationId, const OperationResult& result,
    void* userData, const uint64_t& requestToken);

struct OnlineOperation
{
    const void* dispatch;
    uint64_t operationId;
    bool hasResult;
    OperationResult result;
    void* userData;
    struct Request
    {
        uint64_t token;
        OperationCallback callback;

        void Notify(uint64_t id, const OperationResult& result, void* context) const
        {
            return callback(id, result, context, token);
        }
    } request;

    void bnet_CallbackWrapper_Call();
};

extern const char DAT_143038710[];
bool bnet_impl_OnAssertFail(const char* expression, const char* message, const char* filename, int line);
void detail_FixedString_Append(ResultText* destination, const char* text, size_t length);

void OnlineOperation::bnet_CallbackWrapper_Call()
{
    if (operationId == static_cast<uint64_t>(-1) &&
        bnet_impl_OnAssertFail("this->GetOperationId() != INVALID_OPERATION_ID",
            "OperationId not set.", DAT_143038710, 131))
    {
        __debugbreak();
    }

    void* context = userData;
    if (!hasResult)
    {
        OperationResult empty;
        result.status = 0;
        result.message.Clear();
        empty.status = 0;
        empty.message.Clear();
        detail_FixedString_Append(&result.message, empty.message.text, empty.message.length);
    }
    return request.Notify(operationId, result, context);
}
}   // namespace f4m_14257a910

// @f4 0x14257a9b0
// BSPlatform::BSTerminatedCallback::Call   bsbethesdaplatform.cpp:92
namespace f4m_14257a9c0 {
// The part's setting at +0xa.  src: reasoned name
struct Part {
    char unknown000[0xa];
    uint8_t setting;
};

// An object with an optional part at +0x450.  src: reasoned name
struct Owner {
    char unknown000[0x450];
    Part* part;

    void BSPlatform_BSTerminatedCallback_Call();
};

// Sets the part's setting to 0, if there is a part.
void Owner::BSPlatform_BSTerminatedCallback_Call()
{
    if (part)
        part->setting = 0;
}
}   // namespace f4m_14257a9c0

// @f4 0x14257a9d0
// BSPlatform::BSAsyncRequestBase::CancelRequest   bsasyncrequest.h:103
namespace f4m_14257a9e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void bnet_AsyncOperationProxy_Cancel(void*);

void BSPlatform_BSAsyncRequestBase_CancelRequest(Object* apArg1)
{
    bnet_AsyncOperationProxy_Cancel(&apArg1->m8);
}
}   // namespace f4m_14257a9e0

// @f4 0x14257a9e0
// bnet::_impl::FixedVector<int,32,0,bnet::_impl::StdAllocator<int> >::ClearStaticBuffer   fixedvector.h:635
namespace f4m_14257a9f0 {
// Does nothing (an empty override or callback).
void impl_FixedVector_ClearStaticBuffer()
{
}
}   // namespace f4m_14257a9f0

// @f4 0x14257a9f0
// bnet::_impl::FixedVector<unsigned __int64,32,0,bnet::_impl::StdAllocator<unsigned __int64> >::ClearStaticBuffer   fixedvector.h:635
namespace f4m_14257aa00 {
// Does nothing (an empty override or callback).
void impl_FixedVector_ClearStaticBuffer_2()
{
}
}   // namespace f4m_14257aa00

// @f4 0x14257aa00
// bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>,void (__cdecl*)(unsigned __int64,bnet::BNetErrorResult &&,enum bnet::BNetError,bnet::EmptyStatus const &)>::Clone   callbackbind.h:139
namespace f4m_14257aa10 {
struct Cb_14257aa10 {};
struct bnet_UniquePtr_dtor {
    Cb_14257aa10* ptr;
    void (*deleter)(Cb_14257aa10*);
    ~bnet_UniquePtr_dtor();
};
struct Wrapper_14257aa10 {
    typedef bnet_UniquePtr_dtor UniquePtrCb;
    struct UniquePtrWrap {
        Wrapper_14257aa10* ptr;
        void (*deleter)(Wrapper_14257aa10*);
        ~UniquePtrWrap() {
            if (deleter) {
                deleter(ptr);
            }
        }
    };
    UniquePtrCb bnet_CallbackWrapper_Clone() const;
};

Wrapper_14257aa10::UniquePtrWrap bnet_CallbackFactory_Create_2(const Wrapper_14257aa10&);
Wrapper_14257aa10::UniquePtrCb impl_UniquePtrFactory_StaticCast(Wrapper_14257aa10::UniquePtrWrap&&);

// src: PC_PDB_2019 0x14257aa10
Wrapper_14257aa10::UniquePtrCb Wrapper_14257aa10::bnet_CallbackWrapper_Clone() const {
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_14257aa10

// @f4 0x14257aa60
// BSPlatform::BSTerminatedCallback::Clone   bsbethesdaplatform.cpp:87
namespace f4m_14257aa70 {
namespace BSPlatform
{
class BSBethesdaPlatform;
class BSTerminatedCallback;
}

namespace bnet
{
template <class T>
class UniquePtr
{
public:
    ~UniquePtr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    T* m_ptr;
    void (*m_deleter)(void*);
};
}

// bnet::UniquePtr<bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo>>, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    template <class U>
    bnet_UniquePtr_dtor_2(bnet::UniquePtr<U>&& other)
    {
        m_ptr = other.m_ptr;
        m_deleter = other.m_deleter;
        other.m_ptr = 0;
        other.m_deleter = 0;
    }
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

namespace bnet
{
class CallbackFactory
{
public:
    template <class CallbackType, class Arg1>
    static UniquePtr<CallbackType> Create(Arg1&& arg1);
};

enum BNetError;
class HttpResponseInfo;

template <class Result, class Status>
class Callback
{
public:
    virtual ~Callback();
    virtual bnet_UniquePtr_dtor_2 Clone() const = 0;

    unsigned char storage[1096];
};
}

namespace BSPlatform
{
class BSTerminatedCallback : public bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo>
{
public:
    virtual bnet_UniquePtr_dtor_2 Clone() const;

    BSBethesdaPlatform* pBethesdaPlatform;
};

// src: PC_PDB_2019 0x14257aa70
bnet_UniquePtr_dtor_2 BSTerminatedCallback::Clone() const
{
    return bnet::CallbackFactory::Create<BSTerminatedCallback>(pBethesdaPlatform);
}
}
}   // namespace f4m_14257aa70

// @f4 0x14257aad0
// BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>::Create   bstsingleton.h:217
namespace f4m_14257aae0 {
namespace BSPlatform {

class BSBethesdaPlatform {
public:
    BSBethesdaPlatform();
    virtual ~BSBethesdaPlatform();
    char data[384];
};

}

template <class T>
struct BSTSingletonSDMOpStaticBuffer {
    static T* Create();
};

extern unsigned char DAT_146595360[392];

// src: PC_PDB_2019 0x14257aae0
BSPlatform::BSBethesdaPlatform* BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>::Create()
{
    void* buffer = DAT_146595360;
    return ::new (buffer) BSPlatform::BSBethesdaPlatform();
}
}   // namespace f4m_14257aae0

// @f4 0x14257ab20
// bnet::_impl::Memory::Deallocate   memory.h:63
namespace f4m_14257ab30 {
// Same code as 0x140011710 (matched). Original name unknown.
extern void (*DAT_1465a34c0)(void);

void impl_Memory_Deallocate(void)
{
    DAT_1465a34c0();
    return;
}
}   // namespace f4m_14257ab30

// @f4 0x14257ab40
// bnet::detail::Optional<std::chrono::duration<__int64,std::ratio<1,1000> > >::DestroyData   optional.h:341
namespace f4m_14257ab50 {
extern "C" bool bnet_impl_OnAssertFail(const char* a, const char* b, void* c, uint32_t d);
extern "C" char DAT_1430370d0;
extern "C" char DAT_143037160;

struct Cls_14257ab50 {
    uint8_t unk00[8];
    uint8_t hasData;
};

extern "C" void detail_Optional_DestroyData(Cls_14257ab50* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &DAT_143037160, &DAT_1430370d0, 0x156)) {
            __debugbreak();
        }
    }
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &DAT_143037160, &DAT_1430370d0, 0x142)) {
            __debugbreak();
        }
    }
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &DAT_143037160, &DAT_1430370d0, 0x147)) {
            __debugbreak();
        }
    }
    self->hasData = 0;
}
}   // namespace f4m_14257ab50

// @f4 0x14257abe0
// bnet::detail::Optional<enum bnet::ServerInfo::Protocol>::DestroyData   optional.h:341
namespace f4m_14257abf0 {
extern "C" bool bnet_impl_OnAssertFail(const char* a, const char* b, void* c, uint32_t d);
extern "C" void* DAT_1430370d0;
extern "C" const char DAT_143037160[];

struct Cls_14257abf0 {
    uint8_t unk00[4];
    uint8_t hasData;
};

extern "C" void detail_Optional_DestroyData_2(Cls_14257abf0* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", DAT_143037160, &DAT_1430370d0, 0x156)) {
            __debugbreak();
        }
    }
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", DAT_143037160, &DAT_1430370d0, 0x142)) {
            __debugbreak();
        }
        if (self->hasData == 0) {
            if (bnet_impl_OnAssertFail("HasData()", DAT_143037160, &DAT_1430370d0, 0x147)) {
                __debugbreak();
            }
        }
    }
    self->hasData = 0;
}
}   // namespace f4m_14257abf0

// @f4 0x14257ac90
// bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>::GetError   callback.h:136
namespace f4m_14257aca0 {
struct Obj {
    char m_pad_0x0[0x130];
    void* m_value;
};

void* bnet_Callback_GetError(Obj* self) { return self->m_value; }
}   // namespace f4m_14257aca0

// @f4 0x14257aca0
// bnet::Callback<enum bnet::BNetError,bnet::HttpResponseInfo>::GetError   callback.h:136
namespace f4m_14257acb0 {
// A node with four leading pointers and a payload pointer at offset 0x20.
struct PayloadHolderE {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* payload;
};

// Returns the payload pointer stored in the node.
void* bnet_Callback_GetError_2(PayloadHolderE* self)
{
    return self->payload;
}
}   // namespace f4m_14257acb0

// @f4 0x14257acb0
// bnet::BaseCallback::GetError   basecallback.h:34
namespace f4m_14257acc0 {
namespace bnet {
class BaseCallback;

int bnet_BaseCallback_GetError(const BaseCallback*)
{
    return 0;
}
}
}   // namespace f4m_14257acc0

// @f4 0x14257acc0
// BSPlatform::BSBethesdaPlatform::GetLanguageCode   bsbethesdaplatform.h:311
namespace f4m_14257acd0 {
extern "C" {
    extern void* DAT_142c4bb83;
}

struct FUN_14257acd0_Struct {
    uint8_t unk00[0x90];
    void* unk90;
};

extern "C" void* BSPlatform_BSBethesdaPlatform_GetLanguageCode(FUN_14257acd0_Struct* self)
{
    void* p = self->unk90;
    void* fallback = (void*)&DAT_142c4bb83;

    if (p != nullptr)
    {
        fallback = p;
    }

    return fallback;
}
}   // namespace f4m_14257acd0

// @f4 0x14257ace0
// bnet::BdkMemoryLogT::GetName   logger.h:58
namespace f4m_14257acf0 {
// src: reasoned name

extern unsigned char DAT_143038330[];

void* bnet_BdkMemoryLogT_GetName()
{
    return DAT_143038330;
}
}   // namespace f4m_14257acf0

// @f4 0x14257acf0
// bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>::GetOperationId   callback.h:187
namespace f4m_14257ad00 {
// A node whose payload pointer sits at offset 8.
struct PayloadHolderF {
    void* unk00;
    void* payload;
};

// Returns the payload pointer stored in the node.
void* bnet_Callback_GetOperationId(PayloadHolderF* self)
{
    return self->payload;
}
}   // namespace f4m_14257ad00

// @f4 0x14257ad00
// bnet::detail::Optional<std::chrono::duration<__int64,std::ratio<1,1000> > >::GetRefData   optional.h:321
namespace f4m_14257ad10 {
extern "C" bool bnet_impl_OnAssertFail(const char* expr, const char* msg, void* file, uint32_t line);
extern "C" const char DAT_1430370d0[];
extern "C" const char DAT_143037160[];

struct FUN_14257ad10_Struct
{
    uint64_t unk00;
    uint8_t hasData;
};

extern "C" FUN_14257ad10_Struct* detail_Optional_GetRefData(FUN_14257ad10_Struct* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", DAT_143037160, (void*)DAT_1430370d0, 0x142)) {
            __debugbreak();
        }
    }
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", DAT_143037160, (void*)DAT_1430370d0, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace f4m_14257ad10

// @f4 0x14257ad70
// bnet::detail::Optional<std::chrono::duration<__int64,std::ratio<1,1000> > >::GetRefData   optional.h:326
namespace f4m_14257ad80 {
extern "C" uint8_t bnet_impl_OnAssertFail(const char* expr, const char* msg, const char* file, uint32_t line);
extern "C" char DAT_1430370d0;
extern "C" char DAT_143037160;
extern "C" char DAT_143037150;

struct FUN_14257ad80_Struct {
    uint64_t unk00;
    uint8_t hasData;
};

extern "C" FUN_14257ad80_Struct* detail_Optional_GetRefData_2(FUN_14257ad80_Struct* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &DAT_143037160, &DAT_1430370d0, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace f4m_14257ad80

// @f4 0x14257adb0
// bnet::detail::Optional<enum bnet::ServerInfo::Protocol>::GetRefData   optional.h:321
namespace f4m_14257adc0 {
extern "C" bool bnet_impl_OnAssertFail(const char* expr, const char* msg, void* file, uint32_t line);
extern "C" char DAT_1430370d0;
extern "C" char DAT_143037160;

struct Cls_14257adc0 {
    uint32_t unk00;
    uint8_t hasData;
};

extern "C" Cls_14257adc0* detail_Optional_GetRefData_3(Cls_14257adc0* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &DAT_143037160, &DAT_1430370d0, 0x142)) {
            __debugbreak();
        }
    }
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &DAT_143037160, &DAT_1430370d0, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace f4m_14257adc0

// @f4 0x14257ae20
// bnet::detail::Optional<enum bnet::ServerInfo::Protocol>::GetRefData   optional.h:326
namespace f4m_14257ae30 {
extern "C" bool bnet_impl_OnAssertFail(const char* expr, const char* msg, void* file, uint32_t line);
extern "C" char DAT_1430370d0;
extern "C" char DAT_143037160;

struct Cls_14257ae30 {
    uint8_t unk00[4];
    uint8_t hasData;
};

extern "C" Cls_14257ae30* detail_Optional_GetRefData_4(Cls_14257ae30* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &DAT_143037160, &DAT_1430370d0, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace f4m_14257ae30

// @f4 0x14257af10
// BSTSingletonSDM<BSPlatform::BSBethesdaPlatform,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_14257af20 {
namespace BSPlatform
{
class BSBethesdaPlatform
{
public:
	BSBethesdaPlatform();
};
}

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, class Buffer>
struct BSTSDMTraits
{
};

template <class Traits>
struct BSTSingletonSDMBase :
	public Traits,
	public BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>
{
	static void InitSDM();
};

extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;
extern char DAT_146595360[];

// src: PC_PDB_2019 0x14257af20
template <>
void BSTSingletonSDMBase<BSTSDMTraits<BSPlatform::BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform> > >::InitSDM()
{
	if (DAT_145a679f0 == 0) {
		void* buf = DAT_146595360;
		DAT_145a679f0 = new (buf) BSPlatform::BSBethesdaPlatform();
	}
}
}   // namespace f4m_14257af20

// @f4 0x14257af50
// BSTSingletonSDMBase<BSTSDMTraits<BSPlatform::BSBethesdaPlatform,BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform> > >::InitSDM   bstsingleton.h:101
namespace f4m_14257af60 {
namespace BSPlatform
{
    class BSBethesdaPlatform
    {
    public:
        BSBethesdaPlatform();
    };
}

template<class T0>
struct BSTSingletonSDMOpStaticBuffer
{
};

template<class T0, class T1>
struct BSTSDMTraits
{
};

template<class T0>
struct BSTSingletonSDMBase;

template<class T0, class T1>
struct BSTSingletonSDMBase<BSTSDMTraits<T0, T1> > : public BSTSDMTraits<T0, T1>, public T1
{
};

template<class T0, template<class> class T1>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T0, T1<T0> > >
{
    static void InitSDM();
};

extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;
extern BSPlatform::BSBethesdaPlatform DAT_146595360[1];

// src: twin of 0x14257af20, RTTI 0x1438ada90
template<class T0, template<class> class T1>
void BSTSingletonSDM<T0, T1>::InitSDM()
{
    if (DAT_145a679f0 == nullptr)
    {
        T0* pBuffer = DAT_146595360;
        DAT_145a679f0 = new (pBuffer) T0;
    }
}

template struct BSTSingletonSDM<BSPlatform::BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>;
}   // namespace f4m_14257af60

// @f4 0x14257b010
// BSTSingletonSDM<BSPlatform::BSBethesdaPlatform,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_14257b020 {
// BSPlatform::BSBethesdaPlatform: the singleton object (destroyed through its virtual destructor).
class BSPlatform_BSBethesdaPlatform {
public:
    virtual ~BSPlatform_BSBethesdaPlatform();
};

extern BSPlatform_BSBethesdaPlatform* g_145a679f0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSPlatform::BSBethesdaPlatform,BSTSingletonSDMOpStaticBuffer>
struct BSPlatform_BSBethesdaPlatformSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSPlatform_BSBethesdaPlatformSDM::KillSDM()
{
    if (g_145a679f0) {
        g_145a679f0->~BSPlatform_BSBethesdaPlatform();
        g_145a679f0 = nullptr;
    }
}
}   // namespace f4m_14257b020

// @f4 0x14257b040
// BSTSingletonSDMBase<BSTSDMTraits<BSPlatform::BSBethesdaPlatform,BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform> > >::KillSDM   bstsingleton.h:128
namespace f4m_14257b050 {
// BSPlatform::BSBethesdaPlatform: the singleton object (destroyed through its virtual destructor).
class BSPlatform_BSBethesdaPlatform {
public:
    virtual ~BSPlatform_BSBethesdaPlatform();
};

extern BSPlatform_BSBethesdaPlatform* g_145a679f0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSPlatform::BSBethesdaPlatform,BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>>>
struct BSPlatform_BSBethesdaPlatformSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSPlatform_BSBethesdaPlatformSDMBase::KillSDM()
{
    if (g_145a679f0) {
        g_145a679f0->~BSPlatform_BSBethesdaPlatform();
        g_145a679f0 = nullptr;
    }
}
}   // namespace f4m_14257b050

// @f4 0x14257b090
// bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>::MakePtr   callback.h:114
namespace f4m_14257b0a0 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(uint64_t value, uint64_t source, uint64_t context, uint32_t flags);
};

uint64_t bnet_Callback_MakePtr(Object* object, uint64_t value, uint64_t source, uint64_t context)
{
    object->unknown020(value, source, context, 0);
    return value;
}
}   // namespace f4m_14257b0a0

// @f4 0x14257b0b0
// bnet::Callback<enum bnet::BNetError,bnet::HttpResponseInfo>::MakePtr   callback.h:114
namespace f4m_14257b0c0 {
// bnet_Callback_MakePtr_2: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_14257b0c0 {
    Result_14257b0c0();
    Result_14257b0c0(const Result_14257b0c0& a_other);

    uint64_t unk00;  // 00
};

class Object_14257b0c0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_14257b0c0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_14257b0c0 bnet_Callback_MakePtr_2(void* a_arg1, void* a_arg2);
};

Result_14257b0c0 Object_14257b0c0::bnet_Callback_MakePtr_2(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_14257b0c0

// @f4 0x14257b0d0
// bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>,void (__cdecl*)(unsigned __int64,bnet::BNetErrorResult &&,enum bnet::BNetError,bnet::EmptyStatus const &)>::MakePtr   callbackbind.h:147
namespace f4m_14257b0e0 {
class CallbackWrapper_14257b0e0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor
{
public:
    ~bnet_UniquePtr_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_14257b0e0Ptr
{
public:
    ~CallbackWrapper_14257b0e0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_14257b0e0* m_ptr;
    void (*m_deleter)(CallbackWrapper_14257b0e0*);
};

CallbackWrapper_14257b0e0Ptr bnet_CallbackFactory_Create_3(CallbackWrapper_14257b0e0& source);
bnet_UniquePtr_dtor impl_UniquePtrFactory_StaticCast(CallbackWrapper_14257b0e0Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x14257b0e0.
class CallbackWrapper_14257b0e0
{
public:
    virtual bnet_UniquePtr_dtor MakePtr();
};

// src: PC_PDB_2019 0x14257b0e0
bnet_UniquePtr_dtor CallbackWrapper_14257b0e0::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_3(*this));
}
}   // namespace f4m_14257b0e0

// @f4 0x14257b150
// bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>::MoveData   callback.h:121
namespace f4m_14257b160 {
// bnet_Callback_MoveData: 88 bytes.
// Real name (PC_PDB_2019): bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>::MoveData
// Declaration: bnet::BNetErrorResult&& bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>::MoveData()
// Decorated: ?MoveData@?$Callback@VBNetErrorResult@bnet@@UEmptyStatus@2@@bnet@@QEAA$$QEAVBNetErrorResult@2@XZ
// Original source file: BSPlatform/BSBethesdaPlatform.cpp
// Tag it: // src: PC_PDB_2019 0x14257b160   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x14257b160` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


namespace bnet
{
	typedef __int64 BNetError;

	namespace _impl
	{
		template <class T> class StdAllocator
		{
		};

		namespace _detail
		{
			template <class C, int N, int A, int B, class Alloc> class FixedString
			{
			public:
				FixedString() : m_length(0)
				{
					m_buffer[0] = 0;
				}

				FixedString& operator=(const FixedString& rhs)
				{
					m_length = 0;
					m_buffer[0] = 0;
					Append(rhs.m_buffer, rhs.m_length);
					return *this;
				}

			private:
				void Append(const C* apString, unsigned __int64 auiLength);

				Alloc m_allocator;
				unsigned __int64 m_length;
				C m_buffer[N];
			};
		}

		template <int N, int A, int B, class Alloc> class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
		{
		};
	}

	class BNetErrorResult
	{
	public:
		BNetErrorResult() : m_error(0)
		{
		}

		BNetError m_error;
		_impl::FixedString<256, 0, 0, _impl::StdAllocator<char> > m_message;
	};

	struct EmptyStatus
	{
	};

	class BaseCallback
	{
	public:
		virtual ~BaseCallback();
	};

	template <class T, class S> class Callback : public BaseCallback
	{
	public:
		T&& MoveData()
		{
			if (!m_dataSet)
				m_data = T();
			return std::move(m_data);
		}

		unsigned __int64 m_operationId;
		bool m_dataSet;
		T m_data;
		BNetError m_error;
		S m_status;
	};

	// src: PC_PDB_2019 0x14257b160
	template BNetErrorResult&& Callback<BNetErrorResult, EmptyStatus>::MoveData();
}
}   // namespace f4m_14257b160

// @f4 0x14257b450
// std::_Tree_buy<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *>,std::allocator<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> > >::_Buynode0   xtree:897
namespace f4m_14257b460 {
namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(); }

struct TreeNode_14257b460
{
    TreeNode_14257b460* left;
    TreeNode_14257b460* parent;
    TreeNode_14257b460* right;
    char color;
    char isNil;
    uint64_t key;
    void* request;
};

struct NodeAllocator_14257b460
{
    static TreeNode_14257b460* allocate(size_t count)
    {
        void* memory = MemoryManager::Instance().Allocate(count * sizeof(TreeNode_14257b460), 0, false);
        if (memory == 0)
            std::_Xbad_alloc();
        return static_cast<TreeNode_14257b460*>(memory);
    }
    static __forceinline void deallocate(TreeNode_14257b460* node, size_t)
    {
        MemoryManager::Instance().Deallocate(node, false);
    }
    static void construct(TreeNode_14257b460** where, TreeNode_14257b460* const& value)
    {
        ::new (static_cast<void*>(where)) TreeNode_14257b460*(value);
    }
};

struct TreeBuy_14257b460 : NodeAllocator_14257b460
{
    TreeNode_14257b460* myhead;

    TreeNode_14257b460* std_Tree_buy_Buynode0();
};

TreeNode_14257b460* TreeBuy_14257b460::std_Tree_buy_Buynode0()
{
    TreeNode_14257b460* node = allocate(1);
    try
    {
        construct(&node->left, myhead);
        construct(&node->parent, myhead);
        construct(&node->right, myhead);
    }
    catch (...)
    {
        deallocate(node, 1);
        throw;
    }
    return node;
}
}   // namespace f4m_14257b460

// @f4 0x14257b510
// std::_Tree<std::_Tmap_traits<unsigned __int64,BSPlatform::BSAsyncRequestBase *,std::less<unsigned __int64>,std::allocator<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> >,0> >::_D   xtree:1651
namespace f4m_14257b520 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_Destroy_if_not_nil(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14257b520

// @f4 0x14257b550
// std::_Tree<std::_Tmap_traits<unsigned __int64,BSPlatform::BSAsyncRequestBase *,std::less<unsigned __int64>,std::allocator<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> >,0> >::_E   xtree:2060
namespace f4m_14257b560 {
struct AsyncRequestNode {
    AsyncRequestNode* Left;
    AsyncRequestNode* Parent;
    AsyncRequestNode* Right;
    uint8_t Color;
    uint8_t Isnil;
    uint8_t pad[0x16];
};

extern "C" {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
void MemoryManager_UpdateInitState(void* pool, unsigned* initState);
void MemoryManager_Deallocate(void* pool, void* block, bool releaseNode);
void std_Tree_Erase(void* map, AsyncRequestNode* root);
}

// Erases a whole subtree, freeing each node once its children are gone.
void std_Tree_Erase(void* map, AsyncRequestNode* root)
{
    AsyncRequestNode* last = root;
    AsyncRequestNode* node = root;
    if (node->Isnil == 0) {
        do {
            std_Tree_Erase(map, node->Right);
            node = node->Left;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, last, false);
            last = node;
        } while (node->Isnil == 0);
    }
}
}   // namespace f4m_14257b560

// @f4 0x14257b5d0
// std::_Tree_alloc<0,std::_Tree_base_types<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *>,std::allocator<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> > > >::_   xtree:862
namespace f4m_14257b5e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_alloc_Freeheadnode(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14257b5e0

// @f4 0x14257b610
// std::_Tree_buy<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *>,std::allocator<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> > >::_Freenode0   xtree:916
namespace f4m_14257b620 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_buy_Freenode0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14257b620

// @f4 0x14257b7e0
// std::_Tree<std::_Tmap_traits<unsigned __int64,BSPlatform::BSAsyncRequestBase *,std::less<unsigned __int64>,std::allocator<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> >,0> >::_L   xtree:2113
namespace f4m_14257b7f0 {
struct Node_14025d170 {
    Node_14025d170* left;
    Node_14025d170* parent;
    Node_14025d170* right;
    uint8_t unk18;
    uint8_t color;
};

struct Tree_14025d170 {
    Node_14025d170* root;
};

extern "C" void std_Tree_Lrotate(Tree_14025d170* self, Node_14025d170* node)
{
    Node_14025d170* successor = node->right;
    node->right = successor->left;
    Node_14025d170* child = successor->left;
    if (child->color == 0) {
        child->parent = node;
    }
    successor->parent = node->parent;
    Node_14025d170* root = self->root;
    if (node == root->parent) {
        root->parent = successor;
        successor->left = node;
        node->parent = successor;
        return;
    }
    Node_14025d170* parent = node->parent;
    if (node == parent->left) {
        parent->left = successor;
        successor->left = node;
        node->parent = successor;
        return;
    }
    parent->right = successor;
    successor->left = node;
    node->parent = successor;
}
}   // namespace f4m_14257b7f0

// @f4 0x14257b840
// std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> > >::_Max   xtree:612
namespace f4m_14257b850 {
// src: reasoned (std::_Tree node: left, parent, right, colour, isnil at +0x19)
struct Node_141b375a0 {
    Node_141b375a0* left;    // 00
    Node_141b375a0* parent;  // 08
    Node_141b375a0* right;   // 10
    char color;              // 18
    bool isnil;              // 19
};

// src: reasoned (std::_Tree::_Max); the rightmost node below the given one. Name unknown.
Node_141b375a0* std_Tree_val_Max(Node_141b375a0* node)
{
    while (!node->right->isnil) {
        node = node->right;
    }
    return node;
}
}   // namespace f4m_14257b850

// @f4 0x14257b870
// std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> > >::_Min   xtree:619
namespace f4m_14257b880 {
// src: reasoned (std::_Tree node: left, parent, right, colour, isnil at +0x19)
struct Node_141b375d0 {
    Node_141b375d0* left;    // 00
    Node_141b375d0* parent;  // 08
    Node_141b375d0* right;   // 10
    char color;              // 18
    bool isnil;              // 19
};

// src: reasoned (std::_Tree::_Min); the leftmost node below the given one. Name unknown.
Node_141b375d0* std_Tree_val_Min(Node_141b375d0* node)
{
    while (!node->left->isnil) {
        node = node->left;
    }
    return node;
}
}   // namespace f4m_14257b880

// @f4 0x14257b890
// std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> > >,std::_Iterator_base0>::_Mynode   xtree:122
namespace f4m_14257b8a0 {
__int64 std_Tree_unchecked_const_iterator_Mynode(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14257b8a0

// @f4 0x14257b8a0
// std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> > >::_Myval   xtree:607
namespace f4m_14257b8b0 {
// A node whose pointer block starts at offset 0x20.
struct PayloadHolderG {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* block;
};

// Returns the address of the node's pointer block.
void** std_Tree_val_Myval(PayloadHolderG* self)
{
    return &self->block;
}
}   // namespace f4m_14257b8b0

// @f4 0x14257b8b0
// std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> > >::_Parent   xtree:597
namespace f4m_14257b8c0 {
// A node whose pointer block starts at offset 8.
struct PayloadHolderH {
    void* unk00;
    void* block;
};

// Returns the address of the node's pointer block.
void** std_Tree_val_Parent(PayloadHolderH* self)
{
    return &self->block;
}
}   // namespace f4m_14257b8c0

// @f4 0x14257b8c0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_   functional:516
namespace f4m_14257b8d0 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace f4m_14257b8d0

// @f4 0x14257b910
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_14257b920 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_2(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace f4m_14257b920

// @f4 0x14257b960
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_14257b970 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_3(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace f4m_14257b970

// @f4 0x14257b9b0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_14257b9c0 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_4(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace f4m_14257b9c0

// @f4 0x14257ba00
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_14257ba10 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_5(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace f4m_14257ba10

// @f4 0x14257ba50
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:516
namespace f4m_14257ba60 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_6(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace f4m_14257ba60

// @f4 0x14257baa0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_14257bab0 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_7(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace f4m_14257bab0

// @f4 0x14257baf0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset   functional:516
namespace f4m_14257bb00 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_8(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace f4m_14257bb00

// @f4 0x14257bb40
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset   functional:516
namespace f4m_14257bb50 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_9(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace f4m_14257bb50

// @f4 0x14257bb90
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset   functional:516
namespace f4m_14257bba0 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_10(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace f4m_14257bba0

// @f4 0x14257bbe0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset   functional:516
namespace f4m_14257bbf0 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_11(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace f4m_14257bbf0

// @f4 0x14257bc30
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset   functional:516
namespace f4m_14257bc40 {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_12(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace f4m_14257bc40

// @f4 0x14257bcb0
// std::_Tree<std::_Tmap_traits<unsigned __int64,BSPlatform::BSAsyncRequestBase *,std::less<unsigned __int64>,std::allocator<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> >,0> >::_R   xtree:2143
namespace f4m_14257bcc0 {
struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    uint8_t color;
    bool sentinel;
};

struct OrderedTree
{
    TreeNode* header;

    void std_Tree_Rrotate(TreeNode* pivot);
};

void OrderedTree::std_Tree_Rrotate(TreeNode* pivot)
{
    TreeNode* promoted = pivot->left;
    pivot->left = promoted->right;
    if (!promoted->right->sentinel)
        promoted->right->parent = pivot;
    promoted->parent = pivot->parent;
    if (pivot == header->parent)
        header->parent = promoted;
    else if (pivot == pivot->parent->right)
        pivot->parent->right = promoted;
    else
        pivot->parent->left = promoted;
    promoted->right = pivot;
    pivot->parent = promoted;
}
}   // namespace f4m_14257bcc0

// @f4 0x14257bd10
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_   functional:516
namespace f4m_14257bd20 {
// Object that keeps a reference-counted pointer at 0x18; the leading fields are not known yet.
class RefPtrHandle14257bd20 {
public:
    void std_Func_class_Set(void* object);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Stores the object pointer without taking a reference.
void RefPtrHandle14257bd20::std_Func_class_Set(void* object) {
    unk18 = object;
}
}   // namespace f4m_14257bd20

// @f4 0x14257bd20
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_14257bd30 {
// A node whose payload pointer sits at offset 0x18.
struct PayloadHolderI {
    void* unk00;
    void* unk08;
    void* unk10;
    void* payload;
};

// Stores a new payload pointer in the node.
void std_Func_class_Set_2(PayloadHolderI* self, void* value)
{
    self->payload = value;
}
}   // namespace f4m_14257bd30

// @f4 0x14257bd30
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_14257bd40 {
// A node whose payload pointer sits at offset 0x18.
struct PayloadHolderJ {
    void* unk00;
    void* unk08;
    void* unk10;
    void* payload;
};

// Stores a new payload pointer in the node.
void std_Func_class_Set_3(PayloadHolderJ* self, void* value)
{
    self->payload = value;
}
}   // namespace f4m_14257bd40

// @f4 0x14257bd40
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_14257bd50 {
// A node whose payload pointer sits at offset 0x18.
struct PayloadHolderK {
    void* unk00;
    void* unk08;
    void* unk10;
    void* payload;
};

// Stores a new payload pointer in the node.
void std_Func_class_Set_4(PayloadHolderK* self, void* value)
{
    self->payload = value;
}
}   // namespace f4m_14257bd50

// @f4 0x14257bd50
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_14257bd60 {
struct Setter14257bd60 {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void std_Func_class_Set_5(Setter14257bd60* self, void* value) {
    self->value18 = value;
}
}   // namespace f4m_14257bd60

// @f4 0x14257bd60
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:516
namespace f4m_14257bd70 {
struct Setter14257bd70 {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void std_Func_class_Set_6(Setter14257bd70* self, void* value) {
    self->value18 = value;
}
}   // namespace f4m_14257bd70

// @f4 0x14257bd70
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_14257bd80 {
struct Setter14257bd80 {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void std_Func_class_Set_7(Setter14257bd80* self, void* value) {
    self->value18 = value;
}
}   // namespace f4m_14257bd80

// @f4 0x14257bd80
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Set   functional:516
namespace f4m_14257bd90 {
struct Setter14257bd90 {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void std_Func_class_Set_8(Setter14257bd90* self, void* value) {
    self->value18 = value;
}
}   // namespace f4m_14257bd90

// @f4 0x14257bd90
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Set   functional:516
namespace f4m_14257bda0 {
struct Setter14257bda0 {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void std_Func_class_Set_9(Setter14257bda0* self, void* value) {
    self->value18 = value;
}
}   // namespace f4m_14257bda0

// @f4 0x14257bda0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Set   functional:516
namespace f4m_14257bdb0 {
struct Setter14257bdb0 {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void std_Func_class_Set_10(Setter14257bdb0* self, void* value) {
    self->value18 = value;
}
}   // namespace f4m_14257bdb0

// @f4 0x14257bdb0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Set   functional:516
namespace f4m_14257bdc0 {
struct Setter14257bdc0 {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void std_Func_class_Set_11(Setter14257bdc0* self, void* value) {
    self->value18 = value;
}
}   // namespace f4m_14257bdc0

// @f4 0x14257bdc0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Set   functional:516
namespace f4m_14257bdd0 {
struct Setter14257bdd0 {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void std_Func_class_Set_12(Setter14257bdd0* self, void* value) {
    self->value18 = value;
}
}   // namespace f4m_14257bdd0

// @f4 0x14257bdd0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_   functional:516
namespace f4m_14257bde0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14257bde0

// @f4 0x14257be00
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_14257be10 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14257be10

// @f4 0x14257be30
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_14257be40 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_3(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14257be40

// @f4 0x14257be60
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSCreation,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:516
namespace f4m_14257be70 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_4(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14257be70

// @f4 0x14257be90
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_14257bea0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_5(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14257bea0

// @f4 0x14257bec0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:516
namespace f4m_14257bed0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_6(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14257bed0

// @f4 0x14257bef0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_14257bf00 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_7(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14257bf00

// @f4 0x14257bf20
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSCreation const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:516
namespace f4m_14257bf30 {
struct SubordinateLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void SetDetachedState(bool detached) = 0;
};

struct SubordinateHolder : SubordinateLink {
    uint64_t field_8;
    uint64_t field_10;
    SubordinateLink* subordinate;
};

void std_Func_class_Tidy_8(SubordinateHolder* object) {
    SubordinateLink* subordinate = object->subordinate;
    if (subordinate) {
        subordinate->SetDetachedState(subordinate != object);
        object->subordinate = nullptr;
    }
}
}   // namespace f4m_14257bf30

// @f4 0x14257bf50
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSUserContent const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:516
namespace f4m_14257bf60 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_9(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14257bf60

// @f4 0x14257bf80
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:516
namespace f4m_14257bf90 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_10(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14257bf90

// @f4 0x14257bfb0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:516
namespace f4m_14257bfc0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_11(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14257bfc0

// @f4 0x14257bfe0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:516
namespace f4m_14257bff0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_12(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14257bff0

// @f4 0x14257c010
// std::_Tree<std::_Tmap_traits<unsigned __int64,BSPlatform::BSAsyncRequestBase *,std::less<unsigned __int64>,std::allocator<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> >,0> >::_T   xtree:2215
namespace f4m_14257c020 {
// src: reasoned layout: a list whose head node starts with its first-node pointer
struct Node_14148edd0 {
    Node_14148edd0* next;  // 00
};

struct List_14148edd0 {
    Node_14148edd0* head;  // 00
};

void std_Tree_erase(List_14148edd0* list, void** result, Node_14148edd0* first, Node_14148edd0* last);

// src: reasoned; std_Tree_erase over [head->next, head) into a discarded result (like clear() via erase(begin, end)). Name unknown.
void std_Tree_Tidy(List_14148edd0* list)
{
    void* result;
    std_Tree_erase(list, &result, list->head->next, list->head);
}
}   // namespace f4m_14257c020

// @f4 0x14257c030
// std::_Wrap_alloc<std::allocator<std::_Tree_node<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *>,void *> > >::allocate   xmemory0:875
namespace f4m_14257c040 {
// std_Wrap_alloc_allocate: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_14257c040 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_14257c040(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_14257c040 {
    Item_14257c040* std_Wrap_alloc_allocate(size_t a_count);
};

Item_14257c040* Allocator_14257c040::std_Wrap_alloc_allocate(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_14257c040) < a_count ||
               (block = HeapAllocate_14257c040(a_count * sizeof(Item_14257c040))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_14257c040*>(block);
}
}   // namespace f4m_14257c040

// @f4 0x14257c0a0
// std::allocator<std::_Tree_node<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *>,void *> >::allocate   xmemory0:590
namespace f4m_14257c0b0 {
// std_allocator_allocate: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_14257c0b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_14257c0b0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_14257c0b0 {
    Item_14257c0b0* std_allocator_allocate(size_t a_count);
};

Item_14257c0b0* Allocator_14257c0b0::std_allocator_allocate(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_14257c0b0) < a_count ||
               (block = HeapAllocate_14257c0b0(a_count * sizeof(Item_14257c0b0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_14257c0b0*>(block);
}
}   // namespace f4m_14257c0b0

// @f4 0x14257c1d0
// std::_Tree<std::_Tmap_traits<unsigned __int64,BSPlatform::BSAsyncRequestBase *,std::less<unsigned __int64>,std::allocator<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> >,0> >::cl   xtree:1532
namespace f4m_14257c1e0 {
extern "C" void std_Tree_Erase(void* self, void* node);

struct List_1402739b0 {
    void* head;
    uint64_t count;
};

extern "C" void std_Tree_clear(List_1402739b0* self)
{
    void* node = self->head;
    std_Tree_Erase(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 8));
    void* head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 8) = head;
    head = self->head;
    *reinterpret_cast<void**>(head) = head;
    head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 0x10) = head;
    self->count = 0;
}
}   // namespace f4m_14257c1e0

// @f4 0x14257c2e0
// std::_Wrap_alloc<std::allocator<std::_Tree_node<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *>,void *> > >::deallocate   xmemory0:886
namespace f4m_14257c2f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14257c2f0

// @f4 0x14257c320
// std::allocator<std::_Tree_node<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *>,void *> >::deallocate   xmemory0:585
namespace f4m_14257c330 {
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
}   // namespace f4m_14257c330

// @f4 0x14257c3a0
// std::_Tree<std::_Tmap_traits<unsigned __int64,BSPlatform::BSAsyncRequestBase *,std::less<unsigned __int64>,std::allocator<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> >,0> >::er   xtree:1508
namespace f4m_14257c3b0 {
struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char color;
    char isNil;
};

struct TreeIterator
{
    TreeNode* node;

    TreeIterator() : node(0) {}
    TreeIterator(TreeNode* value) : node(value) {}

    bool operator==(const TreeIterator& other) const
    {
        return node == other.node;
    }

    bool operator!=(const TreeIterator& other) const
    {
        return node != other.node;
    }

    TreeIterator& operator++()
    {
        if (node->isNil)
            return *this;
        if (!node->right->isNil)
        {
            node = leftmost(node->right);
        }
        else
        {
            TreeNode* parent;
            while (!(parent = node->parent)->isNil && node == parent->right)
                node = parent;
            node = parent;
        }
        return *this;
    }

    static TreeNode* leftmost(TreeNode* start)
    {
        while (!start->left->isNil)
            start = start->left;
        return start;
    }
    TreeIterator operator++(int)
    {
        TreeIterator previous = *this;
        ++*this;
        return previous;
    }
};

struct Tree
{
    TreeNode* head;
    size_t count;

    void std_Tree_Erase(TreeNode* node);
    TreeIterator std_Tree_erase_2(TreeIterator position);
    TreeIterator std_Tree_erase(TreeIterator first, TreeIterator last);
};

// Erases the range [first, last) of a tree and returns the iterator after it.
TreeIterator Tree::std_Tree_erase(TreeIterator first, TreeIterator last)
{
    if (first.node == head->left && last.node == head)
    {
        std_Tree_Erase(head->parent);
        head->parent = head;
        head->left = head;
        head->right = head;
        count = 0;
        return TreeIterator(head->left);
    }
    while (first != last)
        std_Tree_erase_2(first++);
    return first;
}
}   // namespace f4m_14257c3b0

// @f4 0x14257c4a0
// std::_Tree<std::_Tmap_traits<unsigned __int64,BSPlatform::BSAsyncRequestBase *,std::less<unsigned __int64>,std::allocator<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> >,0> >::er   xtree:1323
namespace f4m_14257c4b0 {
namespace std {__declspec(dllimport) __declspec(noreturn) void _Xout_of_range(const char*);}
extern const char DAT_142c67fd8[];
extern int DAT_1438cce00;
struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};
extern Allocator DAT_1438cc980;
struct EraseNode{EraseNode* _Left;EraseNode* _Parent;EraseNode* _Right;char _Color;char _Isnil;};
template<class T> void SwapValue(T& a,T& b){T t=a;a=b;b=t;}
struct EraseTree{
 typedef EraseNode* _Nodeptr;
 EraseNode* _Myhead;size_t _Mysize;
 enum {_Red,_Black};
    static char& _Color(_Nodeptr _Pnode)
    {
        return _Pnode->_Color;
    }
    static char& _Isnil(_Nodeptr _Pnode)
    {
        return _Pnode->_Isnil;
    }
    static _Nodeptr& _Left(_Nodeptr _Pnode)
    {
        return _Pnode->_Left;
    }
    static _Nodeptr& _Right(_Nodeptr _Pnode)
    {
        return _Pnode->_Right;
    }
    static _Nodeptr& _Parent(_Nodeptr _Pnode)
    {
        return _Pnode->_Parent;
    }
    static _Nodeptr _Min(_Nodeptr _Pnode)
    {
        while (!_Isnil(_Left(_Pnode)))
            _Pnode = _Left(_Pnode);
        return _Pnode;
    }
    static _Nodeptr _Max(_Nodeptr _Pnode)
    {
        while (!_Isnil(_Right(_Pnode)))
            _Pnode = _Right(_Pnode);
        return _Pnode;
    }
    _Nodeptr& _Root() const
    {
        return _Parent(_Myhead);
    }
    _Nodeptr& _Lmost() const
    {
        return _Left(_Myhead);
    }
    _Nodeptr& _Rmost() const
    {
        return _Right(_Myhead);
    }

 struct const_iterator {
  _Nodeptr _Ptr;
  const_iterator():_Ptr(0){} const_iterator(_Nodeptr p,const EraseTree*):_Ptr(p){}
  _Nodeptr _Mynode()const{return _Ptr;}
  void Increment(){if(!_Isnil(_Right(_Ptr)))_Ptr=_Min(_Right(_Ptr));else{_Nodeptr p;while(!_Isnil(p=_Parent(_Ptr))&&_Ptr==_Right(p))_Ptr=p;_Ptr=p;}}
 };
 struct iterator:const_iterator{iterator(_Nodeptr p,const EraseTree* t):const_iterator(p,t){}};
 iterator _Make_iter(const_iterator p)const{return iterator(p._Ptr,this);}
 void std_Tree_Lrotate(_Nodeptr);void std_Tree_Rrotate(_Nodeptr);
 iterator std_Tree_erase_2(const_iterator);
};
EraseTree::iterator EraseTree::std_Tree_erase_2(const_iterator _Where)

{  // erase element at _Where

    if (_Isnil(_Where._Mynode()))
        std::_Xout_of_range(DAT_142c67fd8);
    _Nodeptr _Erasednode = _Where._Mynode();  // node to erase
    _Where.Increment();                       // save successor iterator for return

    _Nodeptr _Fixnode;        // the node to recolor as needed
    _Nodeptr _Fixnodeparent;  // parent of _Fixnode (which may be nil)
    _Nodeptr _Pnode = _Erasednode;

    if (_Isnil(_Left(_Pnode)))
        _Fixnode = _Right(_Pnode);  // must stitch up right subtree
    else if (_Isnil(_Right(_Pnode)))
        _Fixnode = _Left(_Pnode);  // must stitch up left subtree
    else
    {                               // two subtrees, must lift successor node to replace erased
        _Pnode = _Where._Mynode();  // _Pnode is successor node
        _Fixnode = _Right(_Pnode);  // _Fixnode is its only subtree
    }

    if (_Pnode == _Erasednode)
    {  // at most one subtree, relink it
        _Fixnodeparent = _Parent(_Erasednode);
        if (!_Isnil(_Fixnode))
            _Parent(_Fixnode) = _Fixnodeparent;  // link up

        if (_Root() == _Erasednode)
            _Root() = _Fixnode;  // link down from root
        else if (_Left(_Fixnodeparent) == _Erasednode)
            _Left(_Fixnodeparent) = _Fixnode;  // link down to left
        else
            _Right(_Fixnodeparent) = _Fixnode;  // link down to right

        if (_Lmost() == _Erasednode)
            _Lmost() = _Isnil(_Fixnode) ? _Fixnodeparent   // smallest is parent of erased node
                                        : _Min(_Fixnode);  // smallest in relinked subtree

        if (_Rmost() == _Erasednode)
            _Rmost() = _Isnil(_Fixnode) ? _Fixnodeparent   // largest is parent of erased node
                                        : _Max(_Fixnode);  // largest in relinked subtree
    }
    else
    {                                          // erased has two subtrees, _Pnode is successor to erased
        _Parent(_Left(_Erasednode)) = _Pnode;  // link left up
        _Left(_Pnode) = _Left(_Erasednode);    // link successor down

        if (_Pnode == _Right(_Erasednode))
            _Fixnodeparent = _Pnode;  // successor is next to erased
        else
        {                                      // successor further down, link in place of erased
            _Fixnodeparent = _Parent(_Pnode);  // parent is successor's
            if (!_Isnil(_Fixnode))
                _Parent(_Fixnode) = _Fixnodeparent;  // link fix up
            _Left(_Fixnodeparent) = _Fixnode;        // link fix down
            _Right(_Pnode) = _Right(_Erasednode);    // link successor down
            _Parent(_Right(_Erasednode)) = _Pnode;   // link right up
        }

        if (_Root() == _Erasednode)
            _Root() = _Pnode;  // link down from root
        else if (_Left(_Parent(_Erasednode)) == _Erasednode)
            _Left(_Parent(_Erasednode)) = _Pnode;  // link down to left
        else
            _Right(_Parent(_Erasednode)) = _Pnode;  // link down to right

        _Parent(_Pnode) = _Parent(_Erasednode);          // link successor up
        SwapValue(_Color(_Pnode), _Color(_Erasednode));  // recolor it
    }

    if (_Color(_Erasednode) == _Black)
    {  // erasing black link, must recolor/rebalance tree
        for (; _Fixnode != _Root() && _Color(_Fixnode) == _Black; _Fixnodeparent = _Parent(_Fixnode))
            if (_Fixnode == _Left(_Fixnodeparent))
            {  // fixup left subtree
                _Pnode = _Right(_Fixnodeparent);
                if (_Color(_Pnode) == _Red)
                {  // rotate red up from right subtree
                    _Color(_Pnode) = _Black;
                    _Color(_Fixnodeparent) = _Red;
                    std_Tree_Lrotate(_Fixnodeparent);
                    _Pnode = _Right(_Fixnodeparent);
                }

                if (_Isnil(_Pnode))
                    _Fixnode = _Fixnodeparent;  // shouldn't happen
                else if (_Color(_Left(_Pnode)) == _Black && _Color(_Right(_Pnode)) == _Black)
                {  // redden right subtree with black children
                    _Color(_Pnode) = _Red;
                    _Fixnode = _Fixnodeparent;
                }
                else
                {  // must rearrange right subtree
                    if (_Color(_Right(_Pnode)) == _Black)
                    {  // rotate red up from left sub-subtree
                        _Color(_Left(_Pnode)) = _Black;
                        _Color(_Pnode) = _Red;
                        std_Tree_Rrotate(_Pnode);
                        _Pnode = _Right(_Fixnodeparent);
                    }

                    _Color(_Pnode) = _Color(_Fixnodeparent);
                    _Color(_Fixnodeparent) = _Black;
                    _Color(_Right(_Pnode)) = _Black;
                    std_Tree_Lrotate(_Fixnodeparent);
                    break;  // tree now recolored/rebalanced
                }
            }
            else
            {  // fixup right subtree
                _Pnode = _Left(_Fixnodeparent);
                if (_Color(_Pnode) == _Red)
                {  // rotate red up from left subtree
                    _Color(_Pnode) = _Black;
                    _Color(_Fixnodeparent) = _Red;
                    std_Tree_Rrotate(_Fixnodeparent);
                    _Pnode = _Left(_Fixnodeparent);
                }
                if (_Isnil(_Pnode))
                    _Fixnode = _Fixnodeparent;  // shouldn't happen
                else if (_Color(_Right(_Pnode)) == _Black && _Color(_Left(_Pnode)) == _Black)
                {  // redden left subtree with black children
                    _Color(_Pnode) = _Red;
                    _Fixnode = _Fixnodeparent;
                }
                else
                {  // must rearrange left subtree
                    if (_Color(_Left(_Pnode)) == _Black)
                    {  // rotate red up from right sub-subtree
                        _Color(_Right(_Pnode)) = _Black;
                        _Color(_Pnode) = _Red;
                        std_Tree_Lrotate(_Pnode);
                        _Pnode = _Left(_Fixnodeparent);
                    }

                    _Color(_Pnode) = _Color(_Fixnodeparent);
                    _Color(_Fixnodeparent) = _Black;
                    _Color(_Left(_Pnode)) = _Black;
                    std_Tree_Rrotate(_Fixnodeparent);
                    break;  // tree now recolored/rebalanced
                }
            }

        _Color(_Fixnode) = _Black;  // ensure stopping node is black
    }

    if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
    DAT_1438cc980.MemoryManager_Deallocate(_Erasednode,false);

    if (0 < _Mysize)
        --_Mysize;

    return (_Make_iter(_Where));  // return successor iterator
}
}   // namespace f4m_14257c4b0

// @f4 0x14257c9f0
// bnet::UniquePtr<bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus> >::reset   uniqueptr.h:196
namespace f4m_14257ca00 {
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
}   // namespace f4m_14257ca00

// @f4 0x14257ca30
// bnet::UniquePtr<bnet::Callback<enum bnet::BNetError,bnet::HttpResponseInfo> >::reset   uniqueptr.h:196
namespace f4m_14257ca40 {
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
}   // namespace f4m_14257ca40

// @f4 0x14257ca70
// bnet::UniquePtr<bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>,void (__cdecl*)(unsigned __int64,bnet::BNetErrorResult &&,enum bnet::BNetError,bnet::EmptyStatus const &)>   uniqueptr.h:196
namespace f4m_14257ca80 {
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
}   // namespace f4m_14257ca80

// @f4 0x14257cab0
// bnet::UniquePtr<BSPlatform::BSTerminatedCallback>::reset   uniqueptr.h:196
namespace f4m_14257cac0 {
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
}   // namespace f4m_14257cac0

// @f4 0x14257caf0
// bnet::UniquePtr<bnet::BaseCallback>::reset   uniqueptr.h:196
namespace f4m_14257cb00 {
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
}   // namespace f4m_14257cb00

// @f4 0x142b41170
// `dynamic initializer for 'std::_Error_objects<int>::_Iostream_object''   xmemory0:627
namespace f4m_142b41180 {
void destroy_Iostream_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b41180()
{
    return atexit_f(destroy_Iostream_object);
}
}   // namespace f4m_142b41180

// @f4 0x142b41180
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142b41190 {
extern float DEG_1_f;
extern float DEG_10_f;

// Derives one global setting from another at startup.
void init_DEG_10()
{
    DEG_10_f = DEG_1_f * 10.0f;
}
}   // namespace f4m_142b41190

// @f4 0x142b411a0
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142b411b0 {
extern float DEG_1_f;
extern float DEG_120_f;

// Derives one global setting from another at startup.
void init_DEG_120()
{
    DEG_120_f = DEG_1_f * 120.0f;
}
}   // namespace f4m_142b411b0

// @f4 0x142b411c0
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142b411d0 {
extern float DEG_1_f;
extern float DEG_135_f;

// Derives one global setting from another at startup.
void init_DEG_135()
{
    DEG_135_f = DEG_1_f * 135.0f;
}
}   // namespace f4m_142b411d0

// @f4 0x142b411e0
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142b411f0 {
extern float DEG_1_f;
extern float DEG_150_f;

// Derives one global setting from another at startup.
void init_DEG_150()
{
    DEG_150_f = DEG_1_f * 150.0f;
}
}   // namespace f4m_142b411f0

// @f4 0x142b41200
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b41210 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142b41210

// @f4 0x142b41220
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142b41230 {
extern float DEG_1_f;
extern float DEG_180_f;

// Derives one global setting from another at startup.
void init_DEG_180()
{
    DEG_180_f = DEG_1_f * 180.0f;
}
}   // namespace f4m_142b41230

// @f4 0x142b41240
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b41250 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b41250

// @f4 0x142b41260
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142b41270 {
extern float DEG_1_f;
extern float DEG_270_f;

// Derives one global setting from another at startup.
void init_DEG_270()
{
    DEG_270_f = DEG_1_f * 270.0f;
}
}   // namespace f4m_142b41270

// @f4 0x142b41280
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142b41290 {
extern float DEG_1_f;
extern float DEG_30_f;

// Derives one global setting from another at startup.
void init_DEG_30()
{
    DEG_30_f = DEG_1_f * 30.0f;
}
}   // namespace f4m_142b41290

// @f4 0x142b412a0
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142b412b0 {
extern float DEG_1_f;
extern float DEG_360_f;

// Derives one global setting from another at startup.
void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 360.0f;
}
}   // namespace f4m_142b412b0

// @f4 0x142b412c0
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142b412d0 {
extern float DEG_1_f;
extern float DEG_45_f;

// Derives one global setting from another at startup.
void init_DEG_45()
{
    DEG_45_f = DEG_1_f * 45.0f;
}
}   // namespace f4m_142b412d0

// @f4 0x142b412e0
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142b412f0 {
extern float DEG_1_f;
extern float DEG_5_f;

// Derives one global setting from another at startup.
void init_DEG_5()
{
    DEG_5_f = DEG_1_f * 5.0f;
}
}   // namespace f4m_142b412f0

// @f4 0x142b41300
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142b41310 {
extern float DEG_1_f;
extern float DEG_60_f;

// Derives one global setting from another at startup.
void init_DEG_60()
{
    DEG_60_f = DEG_1_f * 60.0f;
}
}   // namespace f4m_142b41310

// @f4 0x142b41320
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142b41330 {
extern float DEG_1_f;
extern float DEG_75_f;

// Derives one global setting from another at startup.
void init_DEG_75()
{
    DEG_75_f = DEG_1_f * 75.0f;
}
}   // namespace f4m_142b41330

// @f4 0x142b41340
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142b41350 {
extern float DEG_1_f;
extern float DEG_90_f;

// Derives one global setting from another at startup.
void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 90.0f;
}
}   // namespace f4m_142b41350

// @f4 0x142b41360
// `dynamic initializer for 'bEnableBNetPlatform''   bsbethesdaplatform.cpp:38
namespace f4m_142b41370 {
// src: placeholder name init_bEnableBNetPlatform (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b41370)

extern SettingT<INISettingCollection> bEnableBNetPlatform_f;
extern void destroy_bEnableBNetPlatform();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&bEnableBNetPlatform_f);
    }
};

int init_bEnableBNetPlatform()
{
    reinterpret_cast<SettingInit &>(bEnableBNetPlatform_f).SettingInit::SettingInit();
    return atexit(destroy_bEnableBNetPlatform);
}
}   // namespace f4m_142b41370

// @f4 0x142b413d0
// `dynamic initializer for 'sBNetEnvironment''   bsbethesdaplatform.cpp:39
namespace f4m_142b413e0 {
// src: placeholder name init_sBNetEnvironment (dynamic initializer for 'sBNetEnvironment', PC_PDB_2019 0x142b413e0)

extern SettingT<INISettingCollection> sBNetEnvironment_f;
extern void destroy_sBNetEnvironment();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&sBNetEnvironment_f);
    }
};

int init_sBNetEnvironment()
{
    reinterpret_cast<SettingInit &>(sBNetEnvironment_f).SettingInit::SettingInit();
    return atexit(destroy_sBNetEnvironment);
}
}   // namespace f4m_142b413e0

// @f4 0x142c04130
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Iostream_object''
namespace f4m_142c04140 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Iostream_object;

void destroy_Iostream_object_2()
{
    std_Error_objects_Iostream_object = &DAT_142c67040;
}
}   // namespace f4m_142c04140

// @f4 0x142c04140
// `dynamic atexit destructor for 'bEnableBNetPlatform''
namespace f4m_142c04150 {
// src: placeholder name destroy_bEnableBNetPlatform (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142c04150)

extern SettingT<INISettingCollection> bEnableBNetPlatform_f;

void destroy_bEnableBNetPlatform()
{
    bEnableBNetPlatform_f.~SettingT();
}
}   // namespace f4m_142c04150

// @f4 0x142c04190
// `dynamic atexit destructor for 'sBNetEnvironment''
namespace f4m_142c041a0 {
extern SettingT<INISettingCollection> sBNetEnvironment_f;

// Atexit destructor of the INI setting sBNetEnvironment (BSBethesdaPlatform.cpp).
// src: PC_PDB_2019 0x142c041a0
void destroy_sBNetEnvironment()
{
    sBNetEnvironment_f.~SettingT();
}
}   // namespace f4m_142c041a0
