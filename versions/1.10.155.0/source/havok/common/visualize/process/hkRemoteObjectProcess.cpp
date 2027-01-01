#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x141a8efe0
// hkRemoteObjectClientSideListener::sendObject   hkremoteobjectprocess.cpp:18
namespace f4m_141a8eff0 {
struct CallbackHolder_141a8eff0
{
    uint64_t unk00;
    void (*callback)(void* arg);
};

void hkRemoteObjectClientSideListener_sendObject(CallbackHolder_141a8eff0* holder, void* arg)
{
    if (holder->callback != 0)
        holder->callback(arg);
}
}   // namespace f4m_141a8eff0

// @f4 0x141a8f000
// hkRemoteObjectProcess::hkRemoteObjectProcess   hkremoteobjectprocess.cpp:27
namespace f4m_141a8f010 {
extern "C" {
extern uint8_t DAT_142e028f8[];
extern uint8_t DAT_142e02928[];
}

struct hkReferencedObject
{
    void* volatile m_referencedObjectVftable;
    uint32_t volatile m_memSizeAndFlags;
};

struct hkProcess
{
    void* volatile m_processVftable;
    uint8_t volatile m_deleteOnRemove;
};

struct hkArray
{
    void* volatile m_data;
    uint32_t volatile m_size;
    uint32_t volatile m_capacity;
};

struct hkRemoteObjectProcess : hkReferencedObject, hkProcess
{
    __declspec(align(64)) hkArray m_listeners;

    hkRemoteObjectProcess* hkRemoteObjectProcess_ctor();
};

hkRemoteObjectProcess* hkRemoteObjectProcess::hkRemoteObjectProcess_ctor()
{
    m_memSizeAndFlags = 0xffff0001u;
    m_deleteOnRemove = (uint8_t)1;
    m_referencedObjectVftable = DAT_142e028f8;
    m_processVftable = DAT_142e02928;
    m_listeners.m_capacity = 0x80000000u;
    m_listeners.m_data = 0;
    m_listeners.m_size = 0;
    return this;
}
}   // namespace f4m_141a8f010

// @f4 0x141a8f040
// hkRemoteObjectProcess::~hkRemoteObjectProcess   hkremoteobjectprocess.cpp:31
namespace f4m_141a8f050 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x28];
    void* m40; // +0x40
    int m48; // +0x48
    int m4c; // +0x4c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dd4048[];
extern unsigned char DAT_142e028f8[];
extern unsigned char DAT_142e02928[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hkRemoteObjectProcess_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142e028f8;
    apArg1->m10 = DAT_142e02928;
    int value = (&apArg1->m4c)[0];
    apArg1->m48 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m40, (value & 0x3fffffff) * 8);
    }
    apArg1->m40 = 0;
    apArg1->m4c = 0x80000000;
    apArg1->m10 = DAT_142dd4048;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141a8f050

// @f4 0x141a8f0c0
// hkRemoteObjectProcess::addListener   hkremoteobjectprocess.cpp:39
namespace f4m_141a8f0d0 {
// src: PC_PDB_2019 0x141a8f0d0

extern char hkContainerHeapAllocator_s_alloc;
extern void hkArrayUtil_reserveMore(void*, void*, int);

// A Havok array of pointers: data, size, and the capacity with its flag bits.
struct Array_141a8f0d0
{
    void* m_data;
    int m_size;
    int m_capacity;
};

// The listener owner: its listener array at +0x40.
struct Owner_141a8f0d0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    Array_141a8f0d0 m_listeners;  // 40
};

// Appends a listener pointer to the owner's array, growing it by one step first when it is full.
void hkRemoteObjectProcess_addListener(Owner_141a8f0d0* self, void* listener)
{
    Array_141a8f0d0& a = self->m_listeners;
    int n = a.m_capacity & 0x3fffffff;
    if (a.m_size == n)
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, &a, 8);
    ((void**)a.m_data)[a.m_size] = listener;
    ++a.m_size;
}
}   // namespace f4m_141a8f0d0

// @f4 0x141a8f180
// hkRemoteObjectProcess::sendObject   hkremoteobjectprocess.cpp:53
namespace f4m_141a8f190 {
// src: PC_PDB_2019 0x141a8f190
class hkDisplaySerializeOStream;
class hkReferencedObject;
class hkStructureLayout {
public:
  struct LayoutRules { int a; };
  hkStructureLayout(const LayoutRules& r);
  int m_rules;
};
class hkPlatformObjectWriter { public: class Cache; };
class hkObjectCopier { public: enum ObjectCopierFlagBits { FLAG_NONE = 0 }; };
template<typename T, typename S> class hkFlags { public: S m_storage; hkFlags(S s) : m_storage(s) {} };
class hkObjectSerialize {
public:
  static void writeObject(hkDisplaySerializeOStream* s, hkReferencedObject* o, bool a, bool b,
    hkStructureLayout layout, hkPlatformObjectWriter::Cache* c, hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int> f);
};
extern const hkStructureLayout::LayoutRules hkStructureLayout_MsvcWin32LayoutRules;
class hkRemoteObjectProcess {
public:
  enum SendObjectType { SEND_OBJECT_NEW };
  static void sendObject(hkDisplaySerializeOStream* stream, hkReferencedObject* object, SendObjectType objType);
};
void hkRemoteObjectProcess::sendObject(hkDisplaySerializeOStream* stream, hkReferencedObject* object, SendObjectType objType)
{
  if (stream && object) {
    hkObjectSerialize::writeObject(stream, object, true, objType == 0, hkStructureLayout(hkStructureLayout_MsvcWin32LayoutRules), 0,
      hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int>(2));
  }
}
}   // namespace f4m_141a8f190

// @f4 0x141a8f200
// hkRemoteObjectProcess::init   hkremoteobjectprocess.cpp:35
namespace f4m_141a8f210 {
struct Obj_141a8f210
{
    void hkRemoteObjectProcess_init();
};

void Obj_141a8f210::hkRemoteObjectProcess_init()
{
}
}   // namespace f4m_141a8f210

// @f4 0x141a8f210
// hkRemoteObjectProcess::getConsumableCommands   hkremoteobjectprocess.cpp:64
namespace f4m_141a8f220 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

extern unsigned char remoteObject_cmds[];

void* hkRemoteObjectProcess_getConsumableCommands(void* apArg1, Object* apArg2, Object2* apArg3)
{
    apArg2->m0 = remoteObject_cmds;
    apArg3->m0 = 1;
    return remoteObject_cmds;
}
}   // namespace f4m_141a8f220

// @f4 0x141a8f3f0
// hkRemoteObjectProcess::create   hkremoteobjectprocess.cpp:105
namespace f4m_141a8f400 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t hkRemoteObjectProcess_ctor(uint64_t);

int64_t hkRemoteObjectProcess_create(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x50));
  if (value1 != 0) {
    value1 = hkRemoteObjectProcess_ctor((uint64_t)(value1));
    if (value1 != 0) {
      return value1 + 0x10;
    }
  }
  return 0;
}
}   // namespace f4m_141a8f400

// @f4 0x141a8f440
// hkRemoteObjectProcess::registerProcess   hkremoteobjectprocess.cpp:110
namespace f4m_141a8f450 {
extern int hkRemoteObjectProcess_m_tag;
extern void* hkSingleton_s_instance;
int hkProcessFactory_registerProcess(void*, const char*, void (*)());
void hkRemoteObjectProcess_create();

void hkRemoteObjectProcess_registerProcess()
{
    hkRemoteObjectProcess_m_tag = hkProcessFactory_registerProcess(hkSingleton_s_instance, "RemoteObject", hkRemoteObjectProcess_create);
}
}   // namespace f4m_141a8f450

// @f4 0x141a8f4f0
// hkArray<hkRemoteObjectServerSideListener *,hkContainerHeapAllocator>::~hkArray<hkRemoteObjectServerSideListener *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a8f500 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a8f500)

struct hkMemoryAllocator_141a8f500 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a8f500 {
    uint64_t f;
};

template <typename T>
struct hkArray_141a8f500 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a8f500*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a8f500<Elem_141a8f500>;
}   // namespace f4m_141a8f500

// @f4 0x141a8f560
// hkRemoteObjectProcess::operator new   hkremoteobjectprocess.h:64
namespace f4m_141a8f570 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkRemoteObjectProcess_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a8f570

// @f4 0x141a8f590
// hkRemoteObjectProcess::operator delete   hkremoteobjectprocess.h:64
namespace f4m_141a8f5a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkRemoteObjectProcess_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a8f5a0

// @f4 0x141a8f610
// hkRemoteObjectProcess::`scalar deleting destructor'
namespace f4m_141a8f620 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkRemoteObjectProcess_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141a8f620(hkObj* self, uint32_t flags) {
    hkRemoteObjectProcess_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a8f620

// @f4 0x141a8f670
// hkArrayBase<hkRemoteObjectServerSideListener *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a8f680 {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

class hkRemoteObjectServerSideListener;

template <class T> class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void _clearAndDeallocate(hkMemoryAllocator& alloc);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141a8f680
template <>
void hkArrayBase<hkRemoteObjectServerSideListener*>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
		alloc.bufFree(m_data, getCapacity() * sizeof(hkRemoteObjectServerSideListener*));
	m_data = 0;
	m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141a8f680

// @f4 0x141a8f6d0
// hkArrayBase<hkRemoteObjectServerSideListener *>::_pushBack   hkarray.inl:274
namespace f4m_141a8f6e0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkRemoteObjectServerSideListener;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141a8f6e0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkRemoteObjectServerSideListener*>::_pushBack(hkMemoryAllocator& alloc, hkRemoteObjectServerSideListener* const& t);
}   // namespace f4m_141a8f6e0

// @f4 0x141a8f730
// hkArray<hkRemoteObjectServerSideListener *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141a8f740 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a8f740)

struct hkMemoryAllocator_141a8f740 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a8f740 {
    uint64_t f;
};

template <typename T>
struct hkArray_141a8f740 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a8f740*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a8f740<Elem_141a8f740>;
}   // namespace f4m_141a8f740

// @f4 0x141a8f7a0
// hkRemoteObjectProcess::getProcessTag   hkremoteobjectprocess.h:95
namespace f4m_141a8f7b0 {
extern unsigned int hkRemoteObjectProcess_m_tag;
unsigned int hkRemoteObjectProcess_getProcessTag()
{
    return hkRemoteObjectProcess_m_tag;
}
}   // namespace f4m_141a8f7b0

// @f4 0x141a8f7b0
// hkArrayBase<hkRemoteObjectServerSideListener *>::getSize   hkarray.inl:41
namespace f4m_141a8f7c0 {
// src: PC_PDB_2019 0x141a8f7c0  int hkArrayBase<hkRemoteObjectServerSideListener*>::hkArrayBase_getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize() const;
};

int hkArrayBase::hkArrayBase_getSize() const
{
    return size;
}
}   // namespace f4m_141a8f7c0

// @f4 0x141a8f7c0
// hkArrayBase<hkRemoteObjectServerSideListener *>::indexOf   hkarray.inl:236
namespace f4m_141a8f7d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkRemoteObjectServerSideListener;

template <typename T>
class hkArrayBase
{
public:
    T** m_data;
    int m_size;
    int m_capacityAndFlags;

    int indexOf(T* const& value, int startIdx, int endIdx) const;
};

int hkArrayBase_indexOf(const hkArrayBase<hkRemoteObjectServerSideListener>* object, hkRemoteObjectServerSideListener* const& value, int startIdx, int endIdx)
{
    if (endIdx < 0)
        endIdx = object->m_size;

    int index = startIdx;
    for (int i = startIdx; i < endIdx; ++i)
    {
        if (object->m_data[i] == value)
            return i;
    }
    return -1;
}
}   // namespace f4m_141a8f7d0

// @f4 0x141a8f800
// hkArray<hkRemoteObjectServerSideListener *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141a8f810 {
// hkArray_pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack(const uint64_t& t);
}   // namespace f4m_141a8f810
