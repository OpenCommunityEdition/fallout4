#include "f4_common.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <functional>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"

// @f4 0x14146c000
// GameScript::TeleportEventHandler::TeleportEventHandler   bgsgamescriptteleporteventhandler.cpp:33
namespace f4m_14146c010 {
// Intrusively reference-counted object (count at +8, deleting destructor in slot 0).
class RefCountedObject {
public:
    virtual ~RefCountedObject();
    long refCount;
};

// Smart pointer that adds a reference to the new object before releasing the old one.
template <class T>
class RefPointer {
public:
    T* object;

    RefPointer() : object(0) {}
    RefPointer& operator=(const RefPointer& other) {
        T* old = object;
        T* incoming = other.object;
        if (incoming != old) {
            if (incoming)
                _InterlockedIncrement(&incoming->refCount);
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
};

// Global script owner; only its shared object pointer at +0xb0 is read here.
struct ScriptOwner;
extern ScriptOwner* DAT_1458d3308;

// Lock plus handler array, built by its own out-of-line constructor.
struct LockedHandlerArray {
    LockedHandlerArray() { Internal_BroadcastEventManager_ctor(); }
    LockedHandlerArray* Internal_BroadcastEventManager_ctor();
};

namespace GameScript {
class TeleportEventHandler;
}
extern GameScript::TeleportEventHandler* DAT_145add3c0;

// Static singleton base: registers the derived object as the instance.
template <class T>
struct TeleportSingleton {
    uint8_t unk08;
    TeleportSingleton() { DAT_145add3c0 = static_cast<T*>(this); }
};

namespace GameScript {
class TeleportEventHandler : public TeleportSingleton<TeleportEventHandler> {
public:
    TeleportEventHandler();
    virtual ~TeleportEventHandler();
    virtual int ProcessEvent(const void* event, void* source);

    RefPointer<RefCountedObject> unk10;
    LockedHandlerArray unk18;
};

// src: RTTI (stores the vtable of GameScript::TeleportEventHandler)
TeleportEventHandler::TeleportEventHandler() {
    const uint8_t* owner = reinterpret_cast<const uint8_t*>(DAT_1458d3308);
    unk10 = *reinterpret_cast<const RefPointer<RefCountedObject>*>(owner + 0xb0);
}
}
}   // namespace f4m_14146c010

// @f4 0x14146c090
// GameScript::TeleportEventHandler::~TeleportEventHandler   bgsgamescriptteleporteventhandler.cpp:39
namespace f4m_14146c0a0 {
uint64_t BSTArray_Clear(uint64_t, uint8_t);
uint64_t BSTArrayBase_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_dtor(uint64_t);
class DispatchInterface14146c0a0_4b {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142db53b8[];
extern uint64_t DAT_145add3c0;

uint64_t GameScript_TeleportEventHandler_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142db53b8);
    BSTArray_Clear((arg1 + 0x20), 1);
    BSTArrayBase_dtor(arg1 + 0x30);
    const uint64_t callResult3 = BSTArrayHeapAllocator_dtor(arg1 + 0x20);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value5 == 0) {
        DAT_145add3c0 = 0;
        return callResult3;
    }
    const uint32_t atomicValue6 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value5 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue6 != 0) {
        DAT_145add3c0 = 0;
        return callResult3;
    }
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface14146c0a0_4b*>(value5)->Invoke(1);
    DAT_145add3c0 = 0;
    return callResult4;
}
}   // namespace f4m_14146c0a0

// @f4 0x14146c100
// GameScript::TeleportEventHandler::DropAllRunningData   bgsgamescriptteleporteventhandler.cpp:45
namespace f4m_14146c110 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void Internal_BroadcastEventManager_DropAllRunningData(void*);

void GameScript_TeleportEventHandler_DropAllRunningData(Object* apArg1)
{
    Internal_BroadcastEventManager_DropAllRunningData(&apArg1->m18);
}
}   // namespace f4m_14146c110

// @f4 0x14146c110
// GameScript::TeleportEventHandler::SaveGame   bgsgamescriptteleporteventhandler.cpp:54
namespace f4m_14146c120 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void Internal_BroadcastEventManager_SaveGame(void*);

void GameScript_TeleportEventHandler_SaveGame(Object* apArg1)
{
    Internal_BroadcastEventManager_SaveGame(&apArg1->m18);
}
}   // namespace f4m_14146c120

// @f4 0x14146c120
// GameScript::TeleportEventHandler::LoadGame   bgsgamescriptteleporteventhandler.cpp:64
namespace f4m_14146c130 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	Member18_Object k18;
};

extern char DAT_142db53d4[];
void Internal_BroadcastEventManager_LoadGame(void*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

void GameScript_TeleportEventHandler_LoadGame(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Internal_BroadcastEventManager_LoadGame(&apThis->k18, auiArg1, auiArg2, auiArg3, DAT_142db53d4, apThis->u10);
}
}   // namespace f4m_14146c130

// @f4 0x14146c150
// GameScript::TeleportEventHandler::RegisterObjForEvents   bgsgamescriptteleporteventhandler.cpp:71
namespace f4m_14146c160 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void Internal_BroadcastEventManager_Register(void*);

void GameScript_TeleportEventHandler_RegisterObjForEvents(Object* apArg1)
{
    Internal_BroadcastEventManager_Register(&apArg1->m18);
}
}   // namespace f4m_14146c160

// @f4 0x14146c160
// GameScript::TeleportEventHandler::UnregisterObjForEvents   bgsgamescriptteleporteventhandler.cpp:78
namespace f4m_14146c170 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void Internal_BroadcastEventManager_Unregister(void*);

void GameScript_TeleportEventHandler_UnregisterObjForEvents(Object* apArg1)
{
    Internal_BroadcastEventManager_Unregister(&apArg1->m18);
}
}   // namespace f4m_14146c170

// @f4 0x14146c170
// GameScript::TeleportEventHandler::PlayerTeleported   bgsgamescriptteleporteventhandler.cpp:84
namespace f4m_14146c180 {
class BSFixedString;

template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
    ~BSTThreadScrapSTLAllocator() {}

    pointer allocate(size_type n);
    void deallocate(pointer p, size_type n);
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <>
class BSTThreadScrapSTLAllocator<void>
{
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
};

template <class F>
class BSTThreadScrapFunction : public std::function<F>
{
public:
    template <class Fx>
    BSTThreadScrapFunction(Fx f) : std::function<F>(f, BSTThreadScrapSTLAllocator<void>()) {}
};

template <class T>
class BSScrapArray;

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
        {
            if (_InterlockedDecrement(&p->iRefCount) == 0)
                delete p;
        }
    }
    T* pObject;
};

namespace BSScript
{
    class Variable;
    class IVirtualMachine;
    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor();
        void DecRef()
        {
            if (_InterlockedDecrement(&iRefCount) == 0)
                delete this;
        }
        volatile long iRefCount;
    };
    bool ZeroFunctionArguments(BSScrapArray<Variable>& arArgs);
}

extern const BSFixedString sOnPlayerTeleportEventC_f;

namespace GameScript
{
    namespace Internal
    {
        class BroadcastEventManager
        {
        public:
            void Broadcast(BSScript::IVirtualMachine& arVM, const BSFixedString& arEventName,
                           const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& arArgs,
                           const BSTSmartPointer<BSScript::IStackCallbackFunctor>& arCallback) const;
        };
    }

    class TeleportEventHandler
    {
    public:
        void PlayerTeleported() const throw();

        void* unk00[2];
        BSScript::IVirtualMachine* pVM;
        Internal::BroadcastEventManager kBroadcaster;
    };

    // src: PC_PDB_2019 0x14146c180
    void TeleportEventHandler::PlayerTeleported() const throw()
    {
        kBroadcaster.Broadcast(*pVM, sOnPlayerTeleportEventC_f, &BSScript::ZeroFunctionArguments, BSTSmartPointer<BSScript::IStackCallbackFunctor>());
    }
}
}   // namespace f4m_14146c180

// @f4 0x14146c210
// GameScript::TeleportEventHandler::DumpEventInformationToLog   bgsgamescriptteleporteventhandler.cpp:94
namespace f4m_14146c220 {
// src: PC_PDB_2019 0x14146c220 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c4bb83[];
extern uint8_t DAT_142d8e0e0[];
extern uint8_t DAT_142db53e0[];
extern uint8_t DAT_142db5410[];
void BSStringT_SPrintF(uint8_t*, uint8_t*, uint8_t*);
void Internal_BroadcastEventManager_DumpEventInformationToLog(uint8_t*, uint8_t*, uint8_t*, uint64_t, uint8_t*, uint8_t*);
void BSFixedString_ctor(uint8_t*);
void BSFixedString_dtor(uint8_t*);
void BSScript_ICachedErrorMessage_ctor(uint8_t*);
void BSScript_ICachedErrorMessage_dtor(uint8_t*);
void BSScript_ErrorLogger_PostCachedError(uint8_t*, uint8_t*, int32_t);

void GameScript_TeleportEventHandler_DumpEventInformationToLog(uint8_t* self, uint8_t* a1, uint64_t a2, uint8_t* a3, uint8_t* a4)
{
    uint64_t l78[2];
    uint64_t l68[2];
    uint64_t l58[10];
    uint64_t h8;
    *(uint64_t*)((uint8_t*)l58 + 0x40) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)l58 + 0x48) = 0;
    BSStringT_SPrintF(((uint8_t*)l58), DAT_142d8e0e0, a1);
    h8 = (uint64_t)a1;
    BSScript_ICachedErrorMessage_ctor(((uint8_t*)l78));
    *(uint64_t*)((uint8_t*)l78) = (uint64_t)DAT_142db5410;
    *(uint64_t*)((uint8_t*)l78 + 0x8) = (uint64_t)(uint8_t*)&h8;
    BSFixedString_ctor(((uint8_t*)l68));
    BSScript_ErrorLogger_PostCachedError((uint8_t*)a4, ((uint8_t*)l78), 0);
    BSFixedString_dtor(((uint8_t*)l68));
    BSScript_ICachedErrorMessage_dtor(((uint8_t*)l78));
    Internal_BroadcastEventManager_DumpEventInformationToLog((self + 0x18), (uint8_t*)((*(uint64_t*)((uint8_t*)l58 + 0x40) != (uint64_t)0) ? *(uint64_t*)((uint8_t*)l58 + 0x40) : (uint64_t)DAT_142c4bb83), DAT_142db53e0, a2, (uint8_t*)a3, (uint8_t*)a4);
}
}   // namespace f4m_14146c220

// @f4 0x14146c320
// <lambda_4a19ab8e56ecd2ccca3ec0ff1b1b5039>::operator()   bgsgamescriptteleporteventhandler.cpp:100
namespace f4m_14146c330 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void BSStringT_SPrintF_2(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void lambda_4a19ab8e_op_call(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    BSStringT_SPrintF_2(&buffer, "%sTeleport Events:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace f4m_14146c330

// @f4 0x14146c380
// BSScript::ErrorLogger::PostError<<lambda_4a19ab8e56ecd2ccca3ec0ff1b1b5039> >   bsscripterrorlogger.h:236
namespace f4m_14146c390 {
extern char DAT_142db5410;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142db5410;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14146c390

// @f4 0x14146c470
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4a19ab8e56ecd2ccca3ec0ff1b1b5039> >::CachedErrorMessageImpl<<lambda_4a19ab8e56ecd2ccca3ec0ff1b1b5039> >   bsscripterrorlogger.h:159
namespace f4m_14146c480 {
extern char DAT_142db5410;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db5410;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14146c480

// @f4 0x14146c4e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4a19ab8e56ecd2ccca3ec0ff1b1b5039> >::~CachedErrorMessageImpl<<lambda_4a19ab8e56ecd2ccca3ec0ff1b1b5039> >
namespace f4m_14146c4f0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14146c4f0

// @f4 0x14146c500
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4a19ab8e56ecd2ccca3ec0ff1b1b5039> >::`scalar deleting destructor'
namespace f4m_14146c510 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_4a19ab8e {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_4a19ab8e* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_4a19ab8e* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_4a19ab8e* CachedErrorMessageImpl_4a19ab8e::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14146c510

// @f4 0x14146c570
// GameScript::TeleportEventHandler::`scalar deleting destructor'
namespace f4m_14146c580 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    unsigned char m30; // +0x30
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142db53b8[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145add3c0;
void* BSTArray_Clear(void*, unsigned char);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void* GameScript_TeleportEventHandler_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142db53b8;
    BSTArray_Clear(&apArg1->m20, 1);
    BSTArrayBase_dtor(&apArg1->m30);
    BSTArrayHeapAllocator_dtor(&apArg1->m20);
    if (apArg1->m10 != 0)
    {
        Object2* value4 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value4->vf0(1);
        }
    }
    DAT_145add3c0 = 0;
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
}   // namespace f4m_14146c580

// @f4 0x14146c620
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4a19ab8e56ecd2ccca3ec0ff1b1b5039> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14146c630 {
struct BSFixedString_14146c630 {
    const char* data;
    bool operator==(const BSFixedString_14146c630& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t DAT_1458d4178;
    extern BSFixedString_14146c630 DAT_1458d4170;
    extern const char DAT_142c4bb83[];
    extern const char DAT_142db53f0[];
    void QEmptyString_2_destroy_empty();
    int atexit(void (*fn)());
    BSFixedString_14146c630* BSFixedString_ctor_2(BSFixedString_14146c630* self, const char* s);
    void BSStringT_SPrintF_2(void* buf, const char* fmt, const char* arg);
    BSFixedString_14146c630* BSFixedString_op_shift_left(BSFixedString_14146c630* self, const char* s);
    BSFixedString_14146c630* BSFixedString_op_assign(BSFixedString_14146c630* self, const BSFixedString_14146c630& rhs);
}

struct BSStringT_14146c630 {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT_14146c630() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : DAT_142c4bb83; }
};

struct CachedErrorMessageImpl_14146c630 {
    void* vtbl;
    const char** pStr;
    BSFixedString_14146c630 cachedMsg;

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x14146c630
    void GetErrorMsg(BSFixedString_14146c630* arMessage) const;
};

void CachedErrorMessageImpl_14146c630::GetErrorMsg(BSFixedString_14146c630* arMessage) const {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
        atexit(QEmptyString_2_destroy_empty);
    }
    if (cachedMsg == DAT_1458d4170) {
        const char* s = *pStr;
        {
            BSStringT_14146c630 b;
            BSStringT_SPrintF_2(&b, DAT_142db53f0, s);
            const char* c = b.CStr();
            BSFixedString_op_shift_left(const_cast<BSFixedString_14146c630*>(&cachedMsg), c);
        }
    }
    BSFixedString_op_assign(arMessage, cachedMsg);
}
}   // namespace f4m_14146c630

// @f4 0x142ade950
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ade960 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_2(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ade960

// @f4 0x142ade980
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ade990 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_2(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ade990

// @f4 0x142ade9b0
// `anonymous namespace'::`dynamic initializer for 'sOnPlayerTeleportEventC''   bgsgamescriptteleporteventhandler.cpp:26
namespace f4m_142ade9c0 {
class BSFixedString;
extern BSFixedString sOnPlayerTeleportEventC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void destroy_sOnPlayerTeleportEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnPlayerTeleport" event literal.
void InitializeOnPlayerTeleportFixedString()
{
    BSFixedString_ctor_2(&sOnPlayerTeleportEventC_f, "OnPlayerTeleport");
    atexit_f(destroy_sOnPlayerTeleportEventC);
}
}   // namespace f4m_142ade9c0

// @f4 0x142ade9e0
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ade9f0 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_2(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ade9f0

// @f4 0x142adea10
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142adea20 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_2(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142adea20

// @f4 0x142adea40
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142adea50 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_2(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142adea50

// @f4 0x142bfb9f0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bfba00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bfba00

// @f4 0x142bfba00
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bfba10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bfba10

// @f4 0x142bfba10
// `anonymous namespace'::`dynamic atexit destructor for 'sOnPlayerTeleportEventC''
namespace f4m_142bfba20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerTeleportEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnPlayerTeleportEventC() { BSFixedString_dtor(&sOnPlayerTeleportEventC_f); }
}   // namespace f4m_142bfba20

// @f4 0x142bfba20
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bfba30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bfba30

// @f4 0x142bfba30
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bfba40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bfba40

// @f4 0x142bfba40
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bfba50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bfba50
