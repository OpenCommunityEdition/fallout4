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
