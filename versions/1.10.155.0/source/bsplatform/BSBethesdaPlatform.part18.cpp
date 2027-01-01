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

// @f4 0x14257a7c0
// BSWideToMultiByteChar   bscoreutils_win32.inl:233
namespace f4m_14257a7d0 {
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int CodePage, unsigned long dwFlags, const wchar_t* lpWideCharStr, int cchWideChar, char* lpMultiByteStr, int cbMultiByte, const char* lpDefaultChar, int* lpUsedDefaultChar);

extern "C" int BSWideToMultiByteChar_f(const wchar_t* lpWideCharStr, char* lpMultiByteStr, int cbMultiByte)
{
    return WideCharToMultiByte(0xFDE9, 0, lpWideCharStr, -1, lpMultiByteStr, cbMultiByte, nullptr, nullptr);
}
}   // namespace f4m_14257a7d0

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
