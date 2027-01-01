#include "f4_common.h"
#include <string.h>
#include <algorithm>
#include <assert.h>
#include <new>
#include <bitset>
#include <intrin.h>
#include <vector>
#include <atomic>
#include <type_traits>
#include <utility>
#include <stdexcept>
#include <memory>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142645d90
// ??$PlacementDelete@UConnection@NetworkLoop@bnet@@@Memory@_impl@bnet@@SAXPEAUConnection@NetworkLoop@2@@Z
namespace f4m_142645da0 {
struct ServiceState;
struct RequestState;
void bnet_HttpConnection_dtor(RequestState*);
void ConnectionInfo_Server_dtor(ServiceState*);
struct ServiceState {
    char serviceData[0xa68];
    ~ServiceState() { ConnectionInfo_Server_dtor(this); }
};
struct RequestState {
    void* request;
    ~RequestState() { bnet_HttpConnection_dtor(this); }
};
struct ServiceRequest {
    ServiceState service;
    RequestState request;
};
void impl_Memory_PlacementDelete(ServiceRequest* item) {
    if (item) item->~ServiceRequest();
}
}   // namespace f4m_142645da0

// @f4 0x142645dd0
// ??$PlacementNew@UConnection@NetworkLoop@bnet@@U123@@Memory@_impl@bnet@@SAPEAUConnection@NetworkLoop@2@PEAX$$QEAU342@@Z
namespace f4m_142645de0 {
void ConnectionInfo_Server_ctor(void*, void*);
void bnet_HttpConnection_ctor(void*, void*);
void FUN_cleanup_base(void*);
void FUN_cleanup_member(void*);

struct Base
{
    Base(void* source) { ConnectionInfo_Server_ctor(this, source); }
    ~Base() { FUN_cleanup_base(this); }
};

struct Member
{
    Member(void* target, void* source) { bnet_HttpConnection_ctor(target, source); }
    ~Member() { FUN_cleanup_member(this); }
};

struct Connection
{
    Base base;
    uint8_t pad[0xa67];
    Member member;

    Connection(Connection* target, Connection* source) : base(source), member(&target->member, &source->member) {}
};

int64_t impl_Memory_PlacementNew(int64_t a1, int64_t a2)
{
    return (int64_t)::new ((void*)a1) Connection((Connection*)a1, (Connection*)a2);
}
}   // namespace f4m_142645de0

// @f4 0x142645e30
// ??$_Destroy_range@U?$_Wrap_alloc@V?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAUConnection@NetworkLoop@bnet@@0AEAU?$_Wrap_alloc@V?$StdAllocator@UConnection@NetworkLoop@b
namespace f4m_142645e40 {
void bnet_HttpConnection_dtor(void*);
void ConnectionInfo_Server_dtor(void*);

struct ConnectionPart0 {
	char data[0xa68];
	~ConnectionPart0() { ConnectionInfo_Server_dtor(this); }
};

struct ConnectionPart1 {
	char data[0x18];
	~ConnectionPart1() { bnet_HttpConnection_dtor(this); }
};

struct Connection_142645e40 {
	ConnectionPart0 part0;
	ConnectionPart1 part1;
};

void std_Destroy_range(Connection_142645e40* first, Connection_142645e40* last)
{
	for (Connection_142645e40* current = first; current != last; ++current) {
		if (current)
			current->~Connection_142645e40();
	}
}
}   // namespace f4m_142645e40

// @f4 0x142645e90
// ??$_Destroy_range@U?$_Wrap_alloc@V?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAUConnection@NetworkLoop@bnet@@0AEAU?$_Wrap_alloc@V?$StdAllocator@UConnection@NetworkLoop@b
namespace f4m_142645ea0 {
void bnet_HttpConnection_dtor(void* part);
void ConnectionInfo_Server_dtor(void* base);

struct Base_142645ea0
{
    uint64_t unk00[0x14d];

    ~Base_142645ea0()
    {
        ConnectionInfo_Server_dtor(this);
    }
};

struct Part_142645ea0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;

    ~Part_142645ea0()
    {
        bnet_HttpConnection_dtor(this);
    }
};

struct Element_142645ea0 : Base_142645ea0
{
    Part_142645ea0 part;
};

// src: reasoned name 0x142645ea0
void std_Destroy_range_2(Element_142645ea0* first, Element_142645ea0* last)
{
    for (; first != last; ++first)
    {
        if (first != 0)
        {
            first->~Element_142645ea0();
        }
    }
}
}   // namespace f4m_142645ea0

// @f4 0x142645f00
// ??$_Fn@V?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@bnet@@UConnection@NetworkLoop@3@@_Alloc_destroy@std@@SAXHAEAV?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@bnet@@PEAUConnection@Networ
namespace f4m_142645f10 {
class Member_FUN_14267d1d0
{
public:
    ~Member_FUN_14267d1d0();
    char data[0x10];
};

class Base_FUN_1425f24f0
{
public:
    ~Base_FUN_1425f24f0();
    char data[0xa68];
};

class Derived : public Base_FUN_1425f24f0
{
public:
    Member_FUN_14267d1d0 member;
};

void std_Alloc_destroy_Fn(void* unused1, void* unused2, Derived* p)
{
    if (p)
        p->~Derived();
}
}   // namespace f4m_142645f10

// @f4 0x142645f40
// ??$_Fn@V?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@bnet@@UConnection@NetworkLoop@3@U453@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@bnet@@PEAUConnection
namespace f4m_142645f50 {
void ConnectionInfo_Server_ctor(void*, void*);
void bnet_HttpConnection_ctor(void*, void*);
void FUN_cleanup_base(void*);
void FUN_cleanup_member(void*);

struct Base
{
    Base(void* source) { ConnectionInfo_Server_ctor(this, source); }
    ~Base() { FUN_cleanup_base(this); }
};

struct Member
{
    Member(void* target, void* source) { bnet_HttpConnection_ctor(target, source); }
    ~Member() { FUN_cleanup_member(this); }
};

struct Connection
{
    Base base; // +0x0
    uint8_t pad[0xa67]; // +0x8
    Member member; // +0xa68

    Connection(Connection* target, Connection* source) : base(source), member(&target->member, &source->member) {}
};

void std_Alloc_construct_Fn(int, void*, Connection* target, Connection* source)
{
    ::new (target) Connection(target, source);
}
}   // namespace f4m_142645f50

// @f4 0x142645fb0
// ??$_Umove@PEAUConnection@NetworkLoop@bnet@@@?$vector@UConnection@NetworkLoop@bnet@@V?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@3@@std@@IEAAPEAUConnection@NetworkLoop@bnet@@PEAU234@00@Z
namespace f4m_142645fc0 {
struct Tag
{
};
void std_Uninit_move(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_142645fc0

// @f4 0x142645ff0
// ??$_Uninit_move@PEAUConnection@NetworkLoop@bnet@@PEAU123@V?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@3@U123@@std@@YAPEAUConnection@NetworkLoop@bnet@@PEAU123@00AEAU?$_Wrap_alloc@V?$StdAllocato
namespace f4m_142646000 {
// std::_Uninit_move<bnet::NetworkLoop::Connection *, bnet::NetworkLoop::Connection *,
//     bnet::_impl::StdAllocator<bnet::NetworkLoop::Connection>,
//     bnet::NetworkLoop::Connection>(...)  // src: PDB 1.10.155
//
// Copies a range of Connection objects into raw storage. A Connection is a
// 0xa68-byte ConnectionInfo::Server followed by an 0x18-byte HttpConnection, and
// both members own resources, so an element is copy-constructed member by member
// and the members already standing are torn down if a later one cannot be built.
//
// Each member type is named after the constructor that builds it, so a copy of
// one member is a call to that address.

// bnet::ConnectionInfo::Server  // src: PDB 1.10.155
struct _FUN_142643f80_Server
{
    unsigned char bytes[0xa68];

    _FUN_142643f80_Server(const _FUN_142643f80_Server &);
    ~_FUN_142643f80_Server();
};

// bnet::HttpConnection  // src: PDB 1.10.155
struct _FUN_14267d190_HttpConnection
{
    unsigned char bytes[0x18];

    _FUN_14267d190_HttpConnection(const _FUN_14267d190_HttpConnection &);
    ~_FUN_14267d190_HttpConnection();
};

struct Connection
{
    _FUN_142643f80_Server server;
    _FUN_14267d190_HttpConnection http;
};

// the allocator's destroy of one element that is already built
void std_Wrap_alloc_destroy(void *allocator, Connection *element);

Connection *std_Uninit_move(Connection *first, Connection *last, Connection *dest, void *allocator)
{
    Connection *next = dest;   // first element not yet built, for the cleanup below

    try
    {
        for (; first != last; ++dest, ++first)
            ::new ((void *)dest) Connection(*first);
    }
    catch (...)
    {
        for (; next != dest; ++next)
            std_Wrap_alloc_destroy(allocator, next);
        throw;
    }

    return dest;
}
}   // namespace f4m_142646000

// @f4 0x142646070
// ??$_Uninitialized_move@PEAUConnection@NetworkLoop@bnet@@PEAU123@U?$_Wrap_alloc@V?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@bnet@@@std@@@std@@YAPEAUConnection@NetworkLoop@bnet@@PEAU123@00AEAU?
namespace f4m_142646080 {
// std_Uninitialized_move: passes its four arguments on to std_Uninit_move with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_142646080 {
};

void std_Uninit_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_142646080 a_tag);

void std_Uninitialized_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_142646080 tag;
    std_Uninit_move(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_142646080

// @f4 0x1426460b0
// ??$construct@UConnection@NetworkLoop@bnet@@U123@@?$_Wrap_alloc@V?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@bnet@@@std@@QEAAXPEAUConnection@NetworkLoop@bnet@@$$QEAU234@@Z
namespace f4m_1426460c0 {
struct _FUN_142643f80 {
    _FUN_142643f80(const _FUN_142643f80& other);
    ~_FUN_142643f80();
    uint8_t data[0xa68];
};

struct _FUN_14267d190 {
    _FUN_14267d190(const _FUN_14267d190& other);
    uint8_t data[8];
};

struct CompositeRecord {
    _FUN_142643f80 head;
    _FUN_14267d190 tail;
};

// src: reasoned name 0x1426460c0
void ConstructCompositeRecord(void* /*allocator*/, CompositeRecord* dst, const CompositeRecord& src) {
    new (dst) CompositeRecord(src);
}
}   // namespace f4m_1426460c0

// @f4 0x142646110
// ??$construct@UConnection@NetworkLoop@bnet@@U123@@?$allocator_traits@V?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@bnet@@PE
namespace f4m_142646120 {
class Base_FUN_142643f80
{
public:
    Base_FUN_142643f80(const Base_FUN_142643f80& other);
    ~Base_FUN_142643f80();
    char data[0xa68];
};

class Member_FUN_14267d190
{
public:
    Member_FUN_14267d190(const Member_FUN_14267d190& other);
    char data[0x20];
};

class Object_1426477e0 : public Base_FUN_142643f80
{
public:
    Object_1426477e0(const Object_1426477e0& other) : Base_FUN_142643f80(other), member(other.member) {}
    Member_FUN_14267d190 member;    // 0xa68
};

void std_allocator_traits_construct(void* unused, Object_1426477e0* dest, const Object_1426477e0& source)
{
    ::new ((void*)dest) Object_1426477e0(source);
}
}   // namespace f4m_142646120

// @f4 0x142646170
// ??$destroy@UConnection@NetworkLoop@bnet@@@?$_Wrap_alloc@V?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@bnet@@@std@@QEAAXPEAUConnection@NetworkLoop@bnet@@@Z
namespace f4m_142646180 {
// Destroys a NetworkLoop::Connection; the server part is a member at offset 0.

void bnet_HttpConnection_dtor(void* self);
void ConnectionInfo_Server_dtor(void* self);

namespace bnet
{
namespace ConnectionInfo
{
class Server
{
public:
    ~Server()
    {
        ConnectionInfo_Server_dtor(this);
    }
};
}

class HttpConnection
{
public:
    ~HttpConnection()
    {
        bnet_HttpConnection_dtor(this);
    }
};

namespace NetworkLoop
{
struct Connection
{
    ConnectionInfo::Server server;
    uint8_t unk_0000[0xa67];
    HttpConnection httpConnection;
};
}
}

void std_Wrap_alloc_destroy(void* self, bnet::NetworkLoop::Connection* connection)
{
    if (connection)
        connection->~Connection();
}
}   // namespace f4m_142646180

// @f4 0x1426461b0
// ??$destroy@UConnection@NetworkLoop@bnet@@@?$allocator_traits@V?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@bnet@@PEAUConne
namespace f4m_1426461c0 {
extern void bnet_HttpConnection_dtor(void*);
extern void ConnectionInfo_Server_dtor(void*);

struct SubObject
{
    ~SubObject() { bnet_HttpConnection_dtor(this); }
};

struct BaseObject
{
    ~BaseObject() { ConnectionInfo_Server_dtor(this); }
};

struct Object : BaseObject
{
    uint8_t pad0[0xa68];
    SubObject sub;
    ~Object() { }
};

void std_allocator_traits_destroy(void* apFirst, Object* apObject)
{
    if (apObject == 0)
        return;
    apObject->~Object();
}
}   // namespace f4m_1426461c0

// @f4 0x1426462e0
// ??0Connection@NetworkLoop@bnet@@QEAA@$$QEAU012@@Z
namespace f4m_1426462f0 {
namespace bnet
{
    // First member (0xA68 bytes), moved by its own move constructor.
    struct Payload_1426462f0
    {
        Payload_1426462f0(Payload_1426462f0&& arOther) { ConnectionInfo_Server_ctor(this, &arOther); }
        ~Payload_1426462f0();

        static Payload_1426462f0* ConnectionInfo_Server_ctor(Payload_1426462f0* apThis, Payload_1426462f0* apOther);

        char m_data[0xA68];
    };

    // Second member: an owned buffer {begin, end, flag} whose move leaves the source empty.
    namespace bnet_HttpConnection_ctor
    {
        struct OwnedBuffer
        {
            OwnedBuffer(OwnedBuffer&& arOther);
            ~OwnedBuffer();

            void* m_begin;      // 00
            void* m_end;        // 08
            bool m_owned;       // 10
        };
    }
    typedef bnet_HttpConnection_ctor::OwnedBuffer OwnedBuffer_1426462f0;

    // src: reasoned name (unknown bnet record: move constructor of its two members)
    struct Record_1426462f0
    {
        Record_1426462f0(Record_1426462f0&& arOther);

        Payload_1426462f0 m_payload;        // 000
        OwnedBuffer_1426462f0 m_buffer;     // A68
    };

    Record_1426462f0::Record_1426462f0(Record_1426462f0&& arOther)
        : m_payload(static_cast<Payload_1426462f0&&>(arOther.m_payload)),
          m_buffer(static_cast<OwnedBuffer_1426462f0&&>(arOther.m_buffer))
    {
    }
}
}   // namespace f4m_1426462f0

// @f4 0x142646330
// ??0Connection@NetworkLoop@bnet@@QEAA@AEBUServer@ConnectionInfo@2@@Z
namespace f4m_142646340 {
unsigned char* InitializeFields0And8And10_14267d1c0(unsigned char* p);

struct Base_FUN_142644040
{
    Base_FUN_142644040();
    ~Base_FUN_142644040();
    char pad[0xa68];
};

struct Derived_FUN_142646340 : Base_FUN_142644040
{
    Derived_FUN_142646340();
    unsigned char fields[0x20];
};

Derived_FUN_142646340::Derived_FUN_142646340()
{
    InitializeFields0And8And10_14267d1c0(fields);
}
}   // namespace f4m_142646340

// @f4 0x142646370
// ??0NetworkLoop@bnet@@QEAA@AEBVConnectionInfo@1@HAEBV?$bitset@$0BE@@std@@PEAV?$IDispenser@VJob@bnet@@@1@AEBVOnInternalError@1@AEBVOnInternalTermination@1@@Z
namespace f4m_142646380 {
namespace bnet
{
namespace ta
{
struct ThreadSafe;
struct ErrorPropagation;
}

class Job
{
public:
    virtual ~Job();
private:
    unsigned char state[0x10];
};

class IJobCollection
{
public:
    virtual void CancelJobs() = 0;
};

namespace _detail
{
class Composite : public Job, public IJobCollection
{
private:
    unsigned char collectionState[0x158];
};

template <class ThreadPolicy>
class implComposite : public Composite
{
};
}

template <class ThreadPolicy>
class Composite : public _detail::implComposite<ThreadPolicy>
{
public:
    Composite();
    ~Composite();
    void CancelJobs();
};

template <class ThreadPolicy, class ErrorPolicy>
class Sequence : public Composite<ThreadPolicy>
{
};

class IHttpConnectionProvider
{
public:
    virtual void* GetConnection() = 0;
    ~IHttpConnectionProvider();
};

class ConnectionSettings;
class ConnectionSettingsTable;
const ConnectionSettings* bnet_ConnectionInfo_GetServer(const ConnectionSettingsTable* settings, int index);

struct ConnectionStorage
{
    void* first;
    void* last;
    void* limit;
    size_t count;
    unsigned char inlineStorage[0xd200];

    ConnectionStorage() : first(0), last(0), limit(0), count(0) {}
    ~ConnectionStorage();
};

// src: RTTI bnet::NetworkLoop
class NetworkLoop : public Sequence<ta::ThreadSafe, ta::ErrorPropagation>,
                    public IHttpConnectionProvider
{
public:
    NetworkLoop(const ConnectionSettingsTable& settings, uint32_t workerCount,
                const std::bitset<20>& enabled, void* context,
                void* const& onConnect, void* const& onDisconnect);
    ~NetworkLoop();
    void* GetConnection();

private:
    size_t bnet_NetworkLoop_FetchOrAdd(const ConnectionSettings* settings);

    ConnectionStorage connections;
    std::bitset<20> enabledConnections;
    size_t connectionIndices[20];
    uint32_t workerCount;
    void* context;
    void* onConnect;
    void* onDisconnect;
    // LoopState and StopFlag names/grouping are inferred from the constructor cleanup; bnet::NetworkLoop layout is not in the PDB.
    struct LoopState {
        long pending;
        void* activeConnection;
        unsigned char connectionState[8];
        void* waitingConnection;
        bool stopping;
        LoopState() {
            _InterlockedExchange(&pending, 0);
            activeConnection = 0;
            waitingConnection = 0;
            stopping = false;
        }
    } loopState;
    unsigned char networkState[0xf8];
    struct StopFlag {
        unsigned char pad[4];
        bool stopped;
        StopFlag() : stopped(false) {}
        ~StopFlag();
    } stopFlag;
};

NetworkLoop::NetworkLoop(const ConnectionSettingsTable& settings, uint32_t workerCount,
                         const std::bitset<20>& enabled, void* context,
                         void* const& onConnect, void* const& onDisconnect)
    : enabledConnections(enabled), workerCount(workerCount), context(context),
      onConnect(onConnect), onDisconnect(onDisconnect)
{
    _InterlockedExchange(&loopState.pending, 0);

    size_t* connection = connectionIndices;
    size_t index = 0;
    do
    {
        if (enabled.test(index))
            *connection = bnet_NetworkLoop_FetchOrAdd(bnet_ConnectionInfo_GetServer(&settings, static_cast<int>(index)));
        else
            *connection = static_cast<size_t>(-1);
        // Q14: Advance the index before the corresponding output slot.
        ++index;
        ++connection;
    } while (index < enabled.size());
}
}
}   // namespace f4m_142646380

// @f4 0x1426464d0
// ??1?$FixedVector@UConnection@NetworkLoop@bnet@@$0BE@$00V?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@3@@_impl@bnet@@QEAA@XZ
namespace f4m_1426464e0 {
struct CompositeEntryStorage;
void std_vector_Tidy(CompositeEntryStorage*);
struct CompositeEntryStorage {
    void* begin;
    void* end;
    void* capacityEnd;
    ~CompositeEntryStorage() { std_vector_Tidy(this); }
};

struct CompositeEntryList {
    CompositeEntryStorage heap;
    size_t inlineSize;
    ~CompositeEntryList();
};
void impl_FixedVector_ClearStaticBuffer(CompositeEntryList*);
void std_vector_clear(CompositeEntryList*);

// src: reasoned from inline and heap element destruction followed by storage release
CompositeEntryList::~CompositeEntryList() {
    if (heap.begin == heap.end)
        impl_FixedVector_ClearStaticBuffer(this);
    else
        std_vector_clear(this);
    inlineSize = 0;
}
}   // namespace f4m_1426464e0

// @f4 0x142646510
// ??1?$vector@UConnection@NetworkLoop@bnet@@V?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@3@@std@@QEAA@XZ
namespace f4m_142646520 {
void std_vector_Tidy();

void std_vector_dtor(void)
{
    std_vector_Tidy();
    return;
}
}   // namespace f4m_142646520

// @f4 0x142646520
// ??1Connection@NetworkLoop@bnet@@QEAA@XZ
namespace f4m_142646530 {
void bnet_HttpConnection_dtor(void*);
void ConnectionInfo_Server_dtor(void*);

struct Base
{
    ~Base()
    {
        ConnectionInfo_Server_dtor(this);
    }
};

struct Member
{
    ~Member()
    {
        bnet_HttpConnection_dtor(this);
    }
};

struct Connection
{
    Base base;
    unsigned char pad[0xa67];
    Member fieldA68;

    ~Connection()
    {
    }
};

void NetworkLoop_Connection_dtor(Connection* connection)
{
    connection->~Connection();
}
}   // namespace f4m_142646530

// @f4 0x142646550
// ??1NetworkLoop@bnet@@UEAA@XZ
namespace f4m_142646560 {
// src: RTTI 0x142646560 (vtables in the code)
// The destructor of a bnet job that is also a bnet::IHttpConnectionProvider: clears its active flag, destroys its
// connection container, resets the provider interface, destroys the job queue, then runs the base destructor.

// bnet::IHttpConnectionProvider vftable
extern const void* const DAT_14304cb18[];
// bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>> vftable
extern const void* const DAT_143043068[];

// `eh vector destructor iterator'
void eh_vector_destructor_iterator(void* apArray, unsigned __int64 auiSize, int aiCount, void (*apDtor)(void*));
// the destructor of one queue slot
void ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor(void* apSlot);
// the base destructor
void detail_Composite_dtor(void* apThis);

namespace bnet {

// src: RTTI (the job base part, destroyed out of line)
struct HttpJobBase {
    ~HttpJobBase() { detail_Composite_dtor(this); }

    char unk000[0xe8];
};

// src: RTTI (bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>>, vftable only)
struct IProducerConsumerQueueJob {
    ~IProducerConsumerQueueJob() { pVftable = DAT_143043068; }

    const void* const* pVftable;   // 00
};

// One slot of the queue (0x40 bytes).
struct JobQueueSlot {
    char Storage[0x40];
};

// src: RTTI (the fixed two-slot producer/consumer job queue)
struct JobQueue : public IProducerConsumerQueueJob {
    ~JobQueue() { eh_vector_destructor_iterator(Slots, sizeof(JobQueueSlot), 2, ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor); }

    void* pHead;              // 08
    JobQueueSlot Slots[2];    // 10
};

struct CompositeJobBase : public HttpJobBase, public JobQueue {
};

// src: RTTI (bnet::IHttpConnectionProvider, vftable only)
struct IHttpConnectionProvider {
    ~IHttpConnectionProvider() { pVftable = DAT_14304cb18; }

    const void* const* pVftable;   // 00
};

struct ConnectionListBase;
struct ConnectionList;
void std_vector_Tidy(ConnectionListBase* apList);   // the list's base destructor
void impl_FixedVector_ClearStaticBuffer(ConnectionList* apList);   // clear when empty
void std_vector_clear(ConnectionList* apList);   // clear when not empty

// src: RTTI (the list's storage, destroyed out of line)
struct ConnectionListBase {
    ~ConnectionListBase() { std_vector_Tidy(this); }

    void* pBegin;   // 00
    void* pEnd;     // 08
    void* pLast;    // 10
    void* pExtra;   // 18
};

// src: RTTI (the provider's connection list)
struct ConnectionList : public ConnectionListBase {
    ~ConnectionList()
    {
        if (pBegin == pEnd)
            impl_FixedVector_ClearStaticBuffer(this);
        else
            std_vector_clear(this);
        pExtra = 0;
    }
};

// src: RTTI (the job that provides HTTP connections)
class HttpConnectionJob : public CompositeJobBase, public IHttpConnectionProvider {
public:
    __forceinline ~HttpConnectionJob()
    {
        if (bActive)
            bActive = false;
    }

    void bnet_NetworkLoop_dtor();

    ConnectionList Connections;           // 180
    char unk1a0[0xd58c - 0x1a0];
    bool bActive;                         // d58c
};

// The destructor body (the target has no symbol of its own).
void HttpConnectionJob::bnet_NetworkLoop_dtor()
{
    this->HttpConnectionJob::~HttpConnectionJob();
}

}
}   // namespace f4m_142646560

// @f4 0x142646600
// ??4?$FixedString@$0BAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@PEBD@Z
namespace f4m_142646610 {
struct impl_FixedString_op_assign;
void detail_FixedString_Append(impl_FixedString_op_assign* apThis);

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
	detail_FixedString_Append(this);
}
}   // namespace f4m_142646610

// @f4 0x142646630
// ??4?$FixedString@D$0BAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@PEBD@Z
namespace f4m_142646640 {
struct detail_FixedString_op_assign;
void detail_FixedString_Append(detail_FixedString_op_assign* apThis);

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
	detail_FixedString_Append(this);
}
}   // namespace f4m_142646640

// @f4 0x1426466a0
// ??Y?$FixedString@D$0BAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@AEBV0123@@Z
namespace f4m_1426466b0 {
struct BnetBuffer_1426466b0;
void detail_FixedString_Append_2(BnetBuffer_1426466b0* self, const char* data, size_t size);
struct BnetBuffer_1426466b0 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_1426466b0& Append(const BnetBuffer_1426466b0& o);
};
BnetBuffer_1426466b0& BnetBuffer_1426466b0::Append(const BnetBuffer_1426466b0& o) { size_t n = o.size; detail_FixedString_Append_2(this, o.Data(), n); return *this; }
}   // namespace f4m_1426466b0

// @f4 0x1426466d0
// ??Y?$FixedString@D$0BAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@PEBD@Z
namespace f4m_1426466e0 {
void detail_FixedString_Append_3(void* apThis);

void* detail_FixedString_op_add(void* apThis)
{
	detail_FixedString_Append_3(apThis);
	return apThis;
}
}   // namespace f4m_1426466e0

// @f4 0x142646700
// ??_GConnection@NetworkLoop@bnet@@QEAAPEAXI@Z
namespace f4m_142646710 {
extern void bnet_HttpConnection_dtor(void*);
extern void ConnectionInfo_Server_dtor(void*);
extern void FreeDefaultAlignedAllocation(void*);

struct Member_FUN_142646710 {
    ~Member_FUN_142646710() { bnet_HttpConnection_dtor(this); }
};
struct Base_FUN_142646710 {
    ~Base_FUN_142646710() { ConnectionInfo_Server_dtor(this); }
};
struct Object_FUN_142646710 : Base_FUN_142646710 {
    char pad[0xa68];
    Member_FUN_142646710 member;
    ~Object_FUN_142646710() {}
};

void* FUN_142646700(Object_FUN_142646710* obj, int flags)
{
    obj->~Object_FUN_142646710();
    if (flags & 1)
        FreeDefaultAlignedAllocation(obj);
    return obj;
}
}   // namespace f4m_142646710

// @f4 0x142646750
// ??_GNetworkLoop@bnet@@UEAAPEAXI@Z
namespace f4m_142646760 {
void bnet_NetworkLoop_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142646750(void* apArg1, int apArg2)
{
    bnet_NetworkLoop_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142646760

// @f4 0x142646780
// ?ClearStaticBuffer@?$FixedVector@UConnection@NetworkLoop@bnet@@$0BE@$00V?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@3@@_impl@bnet@@AEAAXXZ
namespace f4m_142646790 {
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

struct FixedString256
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[256];
};

struct FixedString260
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[260];
};

struct FixedString2048
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[2048];
};
}

extern void (*DAT_1465a34c0)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    DAT_1465a34c0(ptr);
}

struct ConnectionList
{
    void* m_first;
    void* m_last;
    void* m_end;

    void bnet_HttpConnection_dtor();

    ~ConnectionList() { bnet_HttpConnection_dtor(); }
};

struct ConnectionServer
{
    bnet::FixedString256 m_first;
    bnet::FixedString260 m_second;
    bnet::FixedString2048 m_third;
};

struct Connection
{
    ConnectionServer m_server;
    ConnectionList m_list;
};

typedef std::vector<Connection, bnet::_impl::StdAllocator<Connection> > ConnectionVec;

struct ConnectionVector : ConnectionVec
{
    unsigned __int64 m_size;
    unsigned char m_buffer[53760];

    void impl_FixedVector_ClearStaticBuffer();
};

void ConnectionVector::impl_FixedVector_ClearStaticBuffer()
{
    for (size_t i = 0; i < m_size; ++i)
        ((Connection*)m_buffer)[i].~Connection();
}
}   // namespace f4m_142646790

// @f4 0x142646860
// ?CopyStaticToDynamic@?$FixedVector@UConnection@NetworkLoop@bnet@@$0BE@$00V?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@3@@_impl@bnet@@AEAAX_K@Z
namespace f4m_142646870 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem_142646870 {
    uint8_t raw[0xa80];
};

struct DynArray_142646870;
extern void std_vector_Reallocate(DynArray_142646870* self, size_t count);
extern void std_vector_push_back(DynArray_142646870* self, const Elem_142646870& val);
extern void impl_FixedVector_ClearStaticBuffer(DynArray_142646870* self);

struct DynArray_142646870 {
    Elem_142646870* m_first;
    Elem_142646870* m_last;
    Elem_142646870* m_end;
    size_t m_inlineSize;
    Elem_142646870 m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_142646870::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x18618618618618ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back(this, m_inlineBuf[i]);
    }
    impl_FixedVector_ClearStaticBuffer(this);
}
}   // namespace f4m_142646870

// @f4 0x142646910
// ?DoIsCompleted@NetworkLoop@bnet@@MEBA_NXZ
namespace f4m_142646920 {
struct Guard;
struct Record { unsigned __int64 field00; unsigned __int64 field08; unsigned int field10; long count; };
extern void detail_implComposite_JobSharedLock(Record*,Guard*);
extern bool detail_Composite_DoIsCompleted(Record*);
extern void impl_WinSRWMutex_unlock_shared(void*);
struct Guard { void* lock; Guard(Record* object) { detail_implComposite_JobSharedLock(object,this); } ~Guard() { if(lock) impl_WinSRWMutex_unlock_shared(lock); } };
bool bnet_JobProcessorCollection_DoIsCompleted(Record* object) {
 bool result;
 { Guard guard(object); result=detail_Composite_DoIsCompleted(object); }
 return result && _InterlockedOr(&object->count,0) != 0;
}
}   // namespace f4m_142646920

// @f4 0x142646980
// ?DoPump@NetworkLoop@bnet@@MEAAXXZ
namespace f4m_142646990 {
extern "C"
{
    extern const char DAT_142c4bb83[];
    size_t impl_StringUtil_CodePointLength(const char* apStr);
}

namespace bnet
{
    namespace _impl
    {
        template <typename T>
        class StdAllocator
        {
        };

        namespace _detail
        {
            struct NoHeapPolicy
            {
            };

            template <typename CharT, size_t CAPACITY, int UNK1, int UNK2, typename AllocT>
            class FixedString
            {
            public:
                void Clear()
                {
                    m_length = 0;
                    m_buffer[0] = '\0';
                }

                void Assign(const CharT* apStr)
                {
                    Clear();
                    Append(apStr, impl_StringUtil_CodePointLength(apStr));
                }

                NoHeapPolicy m_policy;
                size_t m_length;
                CharT m_buffer[CAPACITY];

            private:
                void Append(const CharT* apStr, size_t aLen);
            };
        }
    }

    class ITimer
    {
    public:
        virtual ~ITimer();
        virtual void vfunc_08();
        virtual void vfunc_10();
        virtual void vfunc_18();
        virtual void vfunc_20();
        virtual int64_t GetTime();
    };

    struct TaskHandle
    {
        typedef void (*DeleterFn)(void*);

        void* m_pObject;
        DeleterFn m_pDeleter;

        TaskHandle(TaskHandle& arOther)
            : m_pObject(arOther.m_pObject)
            , m_pDeleter(arOther.m_pDeleter)
        {
            arOther.m_pObject = 0;
            arOther.m_pDeleter = 0;
        }

        ~TaskHandle()
        {
            if (m_pDeleter)
            {
                m_pDeleter(m_pObject);
            }
        }
    };

    class ITaskQueue
    {
    public:
        virtual TaskHandle Pop();
    };

    class ITaskDispatcher
    {
    public:
        virtual void Dispatch(TaskHandle aTask);
    };

    struct ChannelSub
    {
        uint64_t m_field00;
        uint64_t m_field08;
        uint64_t m_field10;
    };

    struct TransportChunk
    {
        uint64_t m_w0;
        uint64_t m_w1;
        uint64_t m_w2;
        uint64_t m_w3;
        uint64_t m_w4;
        uint64_t m_w5;
        uint64_t m_w6;
        uint64_t m_w7;
    };

    struct ChannelEntry
    {
        TransportChunk m_chunks[41];
        uint64_t m_tail0;
        uint64_t m_tail1;
        uint64_t m_tail2;
        uint64_t m_tail3;
        uint64_t m_tail4;
        ChannelSub m_sub;
    };

    struct ChannelVector
    {
        ChannelEntry* Begin()
        {
            return (m_pHeapBegin != m_pHeapEnd) ? m_pHeapBegin : m_inline;
        }

        ChannelEntry* End()
        {
            return (m_pHeapBegin != m_pHeapEnd) ? (m_pHeapBegin + m_count) : (m_inline + m_count);
        }

        ChannelEntry* m_pHeapBegin;
        ChannelEntry* m_pHeapEnd;
        ChannelEntry* m_pHeapCapacity;
        size_t m_count;
        ChannelEntry m_inline[20];
    };

    struct PendingStatus
    {
        uint64_t m_code;
        _impl::_detail::FixedString<char, 256, 0, 0, _impl::StdAllocator<char> > m_message;
    };

    class NetworkLoop
    {
    public:
        virtual void vfunc_00();
        virtual void vfunc_08();
        virtual void bnet_NetworkLoop_DoPump();
        virtual void vfunc_18();
        virtual void vfunc_20();
        virtual bool IsRunning();
        virtual void vfunc_30();
        virtual ITimer* GetTimer();

        uint64_t m_unk08;
        uint32_t m_unk10;
        std::atomic<int32_t> m_pauseState;
        ITaskDispatcher m_dispatcher;
        uint64_t m_unk20;
        uint64_t m_unk28;
        uint64_t m_unk30;
        int64_t m_timeOffset;
        TransportChunk m_headerChunks[5];
        ChannelVector m_channels;
        TransportChunk m_tailChunks[2];
        uint64_t m_tailA;
        uint64_t m_tailB;
        uint64_t m_tailC;
        uint64_t m_tailD;
        uint64_t m_tailE;
        uint64_t m_tailF;
        ITaskQueue* m_pQueue;
        uint64_t m_statusSink;
        uint64_t m_eventSink;
        std::atomic<int32_t> m_flushFlag;
        uint32_t m_padD46C;
        PendingStatus m_pendingStatus;
    };
}

extern "C"
{
    void bnet_Sequence_DoPump(bnet::NetworkLoop* apLoop);
    void bnet_Job_Abort(bnet::NetworkLoop* apLoop);
    void bnet_OnInternalError_operator(void* apSink, bnet::PendingStatus* apStatus);
    void bnet_HttpConnection_Close(bnet::ChannelSub* apSub);
    void bnet_OnInternalTermination_operator(void* apEventSink);
}

void bnet::NetworkLoop::bnet_NetworkLoop_DoPump()
{
    if (m_pauseState.load() == 0)
    {
        ITimer* pTimer = GetTimer();
        int64_t timeOffset = m_timeOffset;
        if (pTimer->GetTime() + timeOffset == 0)
        {
            TaskHandle task = m_pQueue->Pop();
            if (task.m_pObject)
            {
                m_dispatcher.Dispatch(task);
            }
        }
    }

    bnet_Sequence_DoPump(this);

    if (m_flushFlag.load() != 0)
    {
        bnet_Job_Abort(this);
    }

    PendingStatus& rStatus = m_pendingStatus;
    if (rStatus.m_code != 0)
    {
        bnet_OnInternalError_operator(&m_statusSink, &rStatus);
        rStatus.m_code = 0;
        rStatus.m_message.Assign(DAT_142c4bb83);
    }

    if (IsRunning())
    {
        for (ChannelEntry* pIt = m_channels.Begin(), *pEnd = m_channels.End(); pIt != pEnd; ++pIt)
        {
            bnet_HttpConnection_Close(&pIt->m_sub);
        }
        bnet_OnInternalTermination_operator(&m_eventSink);
    }
}
}   // namespace f4m_142646990

// @f4 0x142646b40
// ?DoSetError@NetworkLoop@bnet@@MEAAX_K@Z
namespace f4m_142646b50 {
// Does nothing (an empty override or callback).
void bnet_NetworkLoop_DoSetError()
{
}
}   // namespace f4m_142646b50

// @f4 0x142647070
// ?GetServerInfo@NetworkLoop@bnet@@UEBAAEBUServer@ConnectionInfo@2@W4BNetServer@2@@Z
namespace f4m_142647080 {
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;

void bnet_Logger_Log(int level, const char* message);

namespace bnet {

struct Server {
    char data[0xa80];
};

class NetworkLoop {
public:
    virtual bool IsActive(int index);

    Server* first;              // 0x08
    Server* last;               // 0x10
    char pad18[0x28 - 0x18];
    Server inlineServer;        // 0x28
    char pad[0xd230 - 0x28 - sizeof(Server)];
    int64_t serverIndex[8];     // 0xd230

    Server* Begin() { return first == last ? &inlineServer : first; }

    Server* bnet_NetworkLoop_GetServerInfo(int index);
};

Server* NetworkLoop::bnet_NetworkLoop_GetServerInfo(int index)
{
    if (!IsActive(index)) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5 && bnet_Logger_s_maxDetail >= 0)
            bnet_Logger_Log(5, "Server not activated");
        return Begin();
    }
    int64_t slot = serverIndex[index];
    Server* base = first;
    return base != last ? base + slot : &inlineServer + slot;
}
}
}   // namespace f4m_142647080

// @f4 0x142647120
// ?IsSystemActive@NetworkLoop@bnet@@UEBA_NW4BNetServer@2@@Z
namespace f4m_142647130 {
struct Object_142647130
{
    bool bnet_NetworkLoop_IsSystemActive(int position) const;

    uint8_t        unk00[0xd228];
    std::bitset<20> flags; // 0xd228
};

// Tests one of the object's 20 flags (throws out_of_range past the end).
bool Object_142647130::bnet_NetworkLoop_IsSystemActive(int position) const
{
    return flags.test(position);
}
}   // namespace f4m_142647130

// @f4 0x142647170
// ?OnConnectionFailure@NetworkLoop@bnet@@UEBA?AW4BNetError@2@KW4BNetServer@2@@Z
namespace f4m_142647180 {
namespace bnet
{
// src: reasoned names from the connection reset and setup calls.
struct ConnectionSlot;

struct HttpConnectionState
{
    void* session;
    void* connection;
    bool secure;

    void bnet_HttpConnection_Close();
    bool bnet_HttpConnection_Connect(ConnectionSlot& slot, const uint32_t* settings);
};

struct ConnectionSlot
{
    std::aligned_storage<0xa68, 8>::type connectionData;
    HttpConnectionState state;
};

struct ConnectionSlots
{
    std::vector<ConnectionSlot> heapSlots;
    size_t inlineSlotCount;
    ConnectionSlot inlineSlots[20];

    ConnectionSlot& operator[](size_t slot)
    {
        return !heapSlots.empty() ? heapSlots[slot] : inlineSlots[slot];
    }
};

// src: RTTI for NetworkLoop; reasoned name for its connection provider interface.
class NetworkLoopConnectionProvider
{
public:
    virtual bool bnet_NetworkLoop_OnConnectionFailure(void* request, int index);

private:
    ConnectionSlots slots;
    uint32_t activeSlots;
    int64_t slotIndices[20];
    std::aligned_storage<0x24, 4>::type connectionPolicy;
    uint32_t settings;
};
}

bool bnet::NetworkLoopConnectionProvider::bnet_NetworkLoop_OnConnectionFailure(void*, int index)
{
    ConnectionSlot& connection = slots[slotIndices[index]];
    HttpConnectionState& state = slots[slotIndices[index]].state;
    state.bnet_HttpConnection_Close();
    return state.bnet_HttpConnection_Connect(connection, &settings);
}
}   // namespace f4m_142647180

// @f4 0x142647210
// ?Push@NetworkLoop@bnet@@MEAAXV?$UniquePtr@VJob@bnet@@@2@@Z
namespace f4m_142647220 {
struct OwnedPayload
{
    void* pObject;
    void (*pDeleter)(void*);

    OwnedPayload(OwnedPayload&& arOther)
        : pObject(arOther.pObject)
        , pDeleter(arOther.pDeleter)
    {
        arOther.pObject = nullptr;
        arOther.pDeleter = nullptr;
    }

    ~OwnedPayload()
    {
        if (pDeleter)
            pDeleter(pObject);
        pObject = nullptr;
    }

private:
    OwnedPayload(const OwnedPayload&);
};

void detail_Composite_Push(void* apSelf, OwnedPayload aPayload);

void bnet_NetworkLoop_Push(void* apSelf, OwnedPayload aPayload)
{
    std::atomic<int>* pState = reinterpret_cast<std::atomic<int>*>(reinterpret_cast<char*>(apSelf) - 4);
    if (pState->load() != 0)
        return;
    detail_Composite_Push(apSelf, std::move(aPayload));
}
}   // namespace f4m_142647220

// @f4 0x1426472d0
// ?_Destroy@?$vector@UConnection@NetworkLoop@bnet@@V?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@3@@std@@IEAAXPEAUConnection@NetworkLoop@bnet@@0@Z
namespace f4m_1426472e0 {
void bnet_HttpConnection_dtor(void* handles);
void ConnectionInfo_Server_dtor(void* request);

struct RequestBase
{
    char m_requestData[0xa68];   // three buffers at 0x0, 0x120 and 0x248, freed by its dtor
    ~RequestBase() { ConnectionInfo_Server_dtor(this); }
};

// WinHTTP handles, closed by its dtor
struct HttpHandles
{
    void* m_connection;
    void* m_request;
    void* m_session;
    ~HttpHandles() { bnet_HttpConnection_dtor(this); }
};

struct Request : RequestBase
{
    HttpHandles m_handles;
};

// Destroys the elements in [first, last) of an allocator-owned array (std _Destroy_range shape).
void std_vector_Destroy(void* allocator, Request* first, Request* last)
{
    for (Request* p = first; p != last; ++p)
        if (p)
            p->~Request();
}
}   // namespace f4m_1426472e0

// @f4 0x1426473d0
// ?_Reallocate@?$vector@UConnection@NetworkLoop@bnet@@V?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@3@@std@@IEAAX_K@Z
namespace f4m_1426473e0 {
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);



namespace bnet {
struct ConnectionSettings {
    unsigned long long storage[333];
    void ConnectionInfo_Server_dtor();
    ~ConnectionSettings() { ConnectionInfo_Server_dtor(); }
};
struct ConnectionHandle {
    void* object;
    void* owner;
    bool active;
    void bnet_HttpConnection_dtor();
    ~ConnectionHandle() { bnet_HttpConnection_dtor(); }
};
struct NetworkLoop {
    struct Connection {
        ConnectionSettings settings;
        ConnectionHandle handle;
    };
};
}
typedef bnet::NetworkLoop::Connection Element;
static_assert(sizeof(Element) == 0xa80, "object stride");
struct ElementAllocator {};
struct MoveTag {};
Element* std_Uninit_move(Element* first, Element* last,
    Element* destination, ElementAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    ElementAllocator alloc;
    MoveTag tag;
    return std_Uninit_move(begin, end, out, alloc, nullptr, tag);
}
struct Vector_1426473e0 {
    Element* first;
    Element* last;
    Element* limit;
    void std_vector_Reallocate(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector_1426473e0::std_vector_Reallocate(size_t count) {
    Element* replacement = static_cast<Element*>(impl_Memory_s_allocator(count * sizeof(Element)));
    try {
        MoveRange(first, last, replacement);
    } catch (...) {
        DAT_1465a34c0(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        DAT_1465a34c0(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace f4m_1426473e0

// @f4 0x1426474e0
// ?_Reserve@?$vector@UConnection@NetworkLoop@bnet@@V?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@3@@std@@IEAAX_K@Z
namespace f4m_1426474f0 {
// std::vector<bnet::NetworkLoop::Connection,bnet::_impl::StdAllocator<bnet::NetworkLoop::Connection>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_NetworkLoop_Connection_bnet_impl_StdAllocator_bnet_NetworkLoop_Connection_Vector {
    // bnet::NetworkLoop::Connection,bnet::_impl::StdAllocator<bnet::NetworkLoop::Connection>: 2688 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[2688];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t std_vector_Grow_to(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_NetworkLoop_Connection_bnet_impl_StdAllocator_bnet_NetworkLoop_Connection_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate(std_vector_Grow_to(size() + count));
    }
}
}   // namespace f4m_1426474f0

// @f4 0x142647580
// ?_Tidy@?$vector@UConnection@NetworkLoop@bnet@@V?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@3@@std@@IEAAXXZ
namespace f4m_142647590 {
extern "C" extern void (*DAT_1465a34c0)(void*);

void ConnectionInfo_Server_dtor(void*);
void bnet_HttpConnection_dtor(void*);

struct HttpHandles {
    void* handles[3];
    ~HttpHandles() {
        bnet_HttpConnection_dtor(this);
    }
};

struct HttpRequestItemBase {
    uint8_t data[0xa68];
    ~HttpRequestItemBase() {
        ConnectionInfo_Server_dtor(this);
    }
};

struct HttpRequestItem : HttpRequestItemBase {
    HttpHandles httpHandles;
};

struct HttpRequestArray {
    HttpRequestItem* first;
    HttpRequestItem* last;
    HttpRequestItem* end;
};

// src: reasoned name 0x142647590
void ClearHttpRequestArray(HttpRequestArray* arr) {
    if (arr->first) {
        HttpRequestItem* end = arr->last;
        for (HttpRequestItem* it = arr->first; it != end; ++it) {
            if (it) {
                it->~HttpRequestItem();
            }
        }
        DAT_1465a34c0(arr->first);
        arr->first = 0;
        arr->last = 0;
        arr->end = 0;
    }
}
}   // namespace f4m_142647590

// @f4 0x142647640
// ?_Xlen@?$vector@UConnection@NetworkLoop@bnet@@V?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@3@@std@@IEBAXXZ
namespace f4m_142647650 {
// std_vector_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142647650

// @f4 0x142647720
// ?clear@?$FixedVector@UConnection@NetworkLoop@bnet@@$0BE@$00V?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@3@@_impl@bnet@@QEAAXXZ
namespace f4m_142647730 {
void impl_FixedVector_ClearStaticBuffer();
void std_vector_clear(void* a1);

void impl_FixedVector_clear(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        impl_FixedVector_ClearStaticBuffer();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        std_vector_clear(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}
}   // namespace f4m_142647730

// @f4 0x142647760
// ?clear@?$vector@UConnection@NetworkLoop@bnet@@V?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@3@@std@@QEAAXXZ
namespace f4m_142647770 {
struct EntryDetails {
    uint64_t detailState[3];
    void bnet_HttpConnection_dtor();
};

struct Entry {
    std::aligned_storage<0xa68, 8>::type entryState;
    EntryDetails details;

    void ConnectionInfo_Server_dtor();
};

struct EntryArray {
    Entry* begin;
    Entry* end;
    Entry* allocationEnd;

    void std_vector_clear();
};

void EntryArray::std_vector_clear()
{
    Entry* last = end;
    Entry* entry = begin;
    while (entry != last) {
        if (entry) {
            entry->details.bnet_HttpConnection_dtor();
            entry->ConnectionInfo_Server_dtor();
        }
        ++entry;
    }
    end = begin;
}
}   // namespace f4m_142647770

// @f4 0x1426477d0
// ?construct@?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@bnet@@QEAAXPEAUConnection@NetworkLoop@3@$$QEAU453@@Z
namespace f4m_1426477e0 {
class Base_FUN_142643f80
{
public:
    Base_FUN_142643f80(const Base_FUN_142643f80& other);
    ~Base_FUN_142643f80();
    char data[0xa68];
};

class Member_FUN_14267d190
{
public:
    Member_FUN_14267d190(const Member_FUN_14267d190& other);
    char data[0x20];
};

class Object_1426477e0 : public Base_FUN_142643f80
{
public:
    Object_1426477e0(const Object_1426477e0& other) : Base_FUN_142643f80(other), member(other.member) {}
    Member_FUN_14267d190 member;    // 0xa68
};

void impl_StdAllocator_construct(void* unused, Object_1426477e0* dest, const Object_1426477e0& source)
{
    ::new ((void*)dest) Object_1426477e0(source);
}
}   // namespace f4m_1426477e0

// @f4 0x142647860
// ?destroy@?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@bnet@@QEAAXPEAUConnection@NetworkLoop@3@@Z
namespace f4m_142647870 {

struct RequestBase
{
	~RequestBase();

	char data[0xa68];
};

struct RequestOptions
{
	~RequestOptions();
};

struct Request : RequestBase
{
	RequestOptions options; // +0xa68
};

void impl_StdAllocator_destroy(void* arg1, Request* arg2)
{
	if (arg2)
		arg2->~Request();
}

}   // namespace f4m_142647870

// @f4 0x142647910
// ?push_back@?$FixedVector@UConnection@NetworkLoop@bnet@@$0BE@$00V?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@3@@_impl@bnet@@QEAAX$$QEAUConnection@NetworkLoop@3@@Z
namespace f4m_142647920 {
namespace bnet {
struct ConnectionSettings;
void ConnectionInfo_Server_ctor(ConnectionSettings*, const ConnectionSettings*);
struct ConnectionSettings {
    unsigned char storage[0xa68];
    ConnectionSettings(const ConnectionSettings& source) { ConnectionInfo_Server_ctor(this, &source); }
    ~ConnectionSettings();
};
struct ConnectionHandle;
void bnet_HttpConnection_ctor(ConnectionHandle*, const ConnectionHandle*);
struct ConnectionHandle {
    ConnectionHandle() {}
    void* object;
    void* owner;
    bool active;
    ConnectionHandle(const ConnectionHandle& source) { bnet_HttpConnection_ctor(this, &source); }
};
struct NetworkLoop {
    struct Connection {
        ConnectionSettings settings;
        ConnectionHandle handle;
        Connection(Connection&& source)
            : settings(source.settings)
        {
            const ConnectionHandle* srcHandle = &source.handle;
            ConnectionHandle* dstHandle = &handle;
            bnet_HttpConnection_ctor(dstHandle, srcHandle);
        }
    };
};
}
static_assert(sizeof(bnet::NetworkLoop::Connection) == 0xa80, "connection stride");

typedef bnet::NetworkLoop::Connection Element;

template<class T> static void ConstructAt(T* destination, Element&& item) {
    new (destination) T(std::move(item));
}
class DynamicVector {
public:
    void std_vector_push_back(Element&& item);
    Element* first;
    Element* last;
    Element* limit;
};
class DynArray_142646870 {
public:
    void MigrateToDynamic(size_t capacity);
    void impl_FixedVector_push_back(Element&& item);
private:
    DynamicVector dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[20];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void DynArray_142646870::impl_FixedVector_push_back(Element&& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.std_vector_push_back(std::move(item));
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 20) {
            MigrateToDynamic(required);
            dynamic.std_vector_push_back(std::move(item));
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), std::move(item));
            ++count;
        }
    }
}
}   // namespace f4m_142647920

// @f4 0x1426479f0
// ?push_back@?$vector@UConnection@NetworkLoop@bnet@@V?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@3@@std@@QEAAX$$QEAUConnection@NetworkLoop@bnet@@@Z
namespace f4m_142647a00 {
// src: vector reserve symbol and element constructors in the target.

namespace bnet {
struct ConnectionSettings {
    unsigned char storage[0xa68];
    void ConnectionInfo_Server_ctor(const ConnectionSettings& source);
    ConnectionSettings(const ConnectionSettings& source) { ConnectionInfo_Server_ctor(source); }
    void ConnectionInfo_Server_dtor();
    ~ConnectionSettings() { ConnectionInfo_Server_dtor(); }
};
struct ConnectionHandle {
    void* object;
    void* owner;
    bool active;
    void bnet_HttpConnection_ctor(ConnectionHandle& source);

};
struct NetworkLoop {
    struct Connection {
        ConnectionSettings settings;
        ConnectionHandle handle;
        Connection(Connection&& source)
            : settings(source.settings) { handle.bnet_HttpConnection_ctor(source.handle); }
    };
};
}
static_assert(sizeof(bnet::NetworkLoop::Connection) == 0xa80, "connection stride");

class bnet_NetworkLoop_Connection_bnet_impl_StdAllocator_bnet_NetworkLoop_Connection_Vector {
public:
    bnet::NetworkLoop::Connection* first;
    bnet::NetworkLoop::Connection* last;
    bnet::NetworkLoop::Connection* limit;

    void _Reserve(size_t extra);
    void push_back(bnet::NetworkLoop::Connection&& entry);
};

// src: vector storage, reserve call, alias handling and placement construction verified against the target.
void bnet_NetworkLoop_Connection_bnet_impl_StdAllocator_bnet_NetworkLoop_Connection_Vector::push_back(bnet::NetworkLoop::Connection&& entry)
{
    std::allocator<bnet::NetworkLoop::Connection> allocator;
    if (&entry < last && first <= &entry) {
        size_t index = &entry - first;
        if (last == limit)
            _Reserve(1);
        std::allocator_traits<std::allocator<bnet::NetworkLoop::Connection> >::construct(allocator, last, std::move(first[index]));
    } else {
        if (last == limit)
            _Reserve(1);
        std::allocator_traits<std::allocator<bnet::NetworkLoop::Connection> >::construct(allocator, last, std::move(entry));
    }
    ++last;
}
}   // namespace f4m_142647a00

// @f4 0x142647b00
// ?reserve@?$vector@UConnection@NetworkLoop@bnet@@V?$StdAllocator@UConnection@NetworkLoop@bnet@@@_impl@3@@std@@QEAAX_K@Z
namespace f4m_142647b10 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

// Element size 2688 (0xa80): the span is divided by sizeof(T).
struct T179 {
    char pad1[2688];        // Q4 debt (element)
};

// Holder: element pointers at +0x00 and +0x10.
struct H179 {
    T179* f00;              // +0x00
    char pad1[8];           // Q4 debt (0x08-0x0f)
    T179* f10;              // +0x10
};

extern void std_vector_Reallocate(void*, uint64_t);

void std_vector_reserve(H179* p1, uint64_t count)
{
    uint64_t n = (uint64_t)(p1->f10 - p1->f00);
    if (n >= count) {
        return;
    }
    if (count > 0x18618618618618ull) {
        std::_Xlength_error("vector<T> too long");
    }
    std_vector_Reallocate(p1, count);
}
}   // namespace f4m_142647b10
