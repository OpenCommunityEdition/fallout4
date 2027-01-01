#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include <new>

// @f4 0x141deeab0
// finishLoadedObjecthkbPoseStoringGeneratorOutputListenerStoredPose   hkbposestoringgeneratoroutputlistenerreflection.cpp:73
namespace f4m_141deeac0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e6f1c8;

void finishLoadedObjecthkbPoseStoringGeneratorOutputListenerStoredPose_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e6f1c8;
    }
}
}   // namespace f4m_141deeac0

// @f4 0x141deead0
// cleanupLoadedObjecthkbPoseStoringGeneratorOutputListenerStoredPose   hkbposestoringgeneratoroutputlistenerreflection.cpp:79
namespace f4m_141deeae0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbPoseStoringGeneratorOutputListenerStoredPose_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141deeae0

// @f4 0x141deeae0
// getVtablehkbPoseStoringGeneratorOutputListenerStoredPose   hkbposestoringgeneratoroutputlistenerreflection.cpp:83
namespace f4m_141deeaf0 {
extern unsigned char DAT_142e6f1c8[];

void* getVtablehkbPoseStoringGeneratorOutputListenerStoredPose_f()
{
    return DAT_142e6f1c8;
}
}   // namespace f4m_141deeaf0

// @f4 0x141deeaf0
// finishLoadedObjecthkbPoseStoringGeneratorOutputListener   hkbposestoringgeneratoroutputlistenerreflection.cpp:146
namespace f4m_141deeb00 {
void hkbPoseStoringGeneratorOutputListener_ctor(void* object);

void finishLoadedObjecthkbPoseStoringGeneratorOutputListener_f(void* object)
{
    if (object != 0)
        hkbPoseStoringGeneratorOutputListener_ctor(object);
}
}   // namespace f4m_141deeb00

// @f4 0x141deeb10
// cleanupLoadedObjecthkbPoseStoringGeneratorOutputListener   hkbposestoringgeneratoroutputlistenerreflection.cpp:152
namespace f4m_141deeb20 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbPoseStoringGeneratorOutputListener_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141deeb20

// @f4 0x141deeb20
// getVtablehkbPoseStoringGeneratorOutputListener   hkbposestoringgeneratoroutputlistenerreflection.cpp:156
namespace f4m_141deeb30 {
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
};

class hkbPoseStoringGeneratorOutputListener {
public:
    hkbPoseStoringGeneratorOutputListener(hkFinishLoadedObjectFlag flag) throw();
    uint8_t pad[0x30];
};

// src: PC_PDB_2019 0x141deeb30
const void* getVtablehkbPoseStoringGeneratorOutputListener() {
    union {
        void* ptr;
        char buf[sizeof(hkbPoseStoringGeneratorOutputListener)];
    } u;
    hkFinishLoadedObjectFlag flag;
    new (u.buf) hkbPoseStoringGeneratorOutputListener(flag);
    return u.ptr;
}
}   // namespace f4m_141deeb30

// @f4 0x141deeb90
// hkbPoseStoringGeneratorOutputListener::hkbPoseStoringGeneratorOutputListener   hkbposestoringgeneratoroutputlistener.h:102
namespace f4m_141deeba0 {
// src: PC_PDB_2019 0x141deeba0

extern "C" DWORD hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual void* allocateFromNewSlab(int size);
    virtual void* allocate(int size);
};

struct hkThreadTls
{
    char m_padding[0x58];
    hkMemoryAllocator* m_heapAllocator;
};

class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbGeneratorOutputListener
{
public:
    virtual ~hkbGeneratorOutputListener();
    hkbGeneratorOutputListener(hkFinishLoadedObjectFlag flag) {}
    char m_padBase[8];
};

class hkbNode;
class hkContainerHeapAllocator;

template <typename K, typename V, typename Allocator = hkContainerHeapAllocator>
class hkPointerMap
{
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;

    hkPointerMap() : m_elem(0), m_numElems(0), m_hashMod(-1) {}

    static void* operator new(size_t size)
    {
        hkThreadTls* tls = (hkThreadTls*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        return tls->m_heapAllocator->allocate((int)size);
    }
};

class hkbPoseStoringGeneratorOutputListener : public hkbGeneratorOutputListener
{
public:
    virtual ~hkbPoseStoringGeneratorOutputListener();
    hkbPoseStoringGeneratorOutputListener(hkFinishLoadedObjectFlag flag) throw();

    char m_pad10[0x18];
    hkPointerMap<const hkbNode*, int, hkContainerHeapAllocator>* m_nodeToIndexMap;
};

hkbPoseStoringGeneratorOutputListener::hkbPoseStoringGeneratorOutputListener(hkFinishLoadedObjectFlag flag) throw()
    : hkbGeneratorOutputListener(flag)
{
    if (flag.m_finishing)
    {
        m_nodeToIndexMap = new hkPointerMap<const hkbNode*, int, hkContainerHeapAllocator>();
    }
}
}   // namespace f4m_141deeba0

// @f4 0x141deec00
// hkArray<hkbPoseStoringGeneratorOutputListener::StoredPose *,hkContainerHeapAllocator>::~hkArray<hkbPoseStoringGeneratorOutputListener::StoredPose *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141deec10 {
// src: PC_PDB_2019 0x140060630 (twin 0x141deec10)

struct hkMemoryAllocator_141deec10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141deec10 {
    uint64_t f;
};

template <typename T>
struct hkArray_141deec10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141deec10*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141deec10<Elem_141deec10>;
}   // namespace f4m_141deec10

// @f4 0x141deec70
// hkbPoseStoringGeneratorOutputListener::StoredPose::~StoredPose
namespace f4m_141deec80 {
class Object_141de0800;

class Allocator_141deec80 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_141de0800 hkContainerHeapAllocator_s_alloc;
extern char DAT_142c4a7c0;

struct EntryBuffer_141deec80 {
    uint8_t unk00[48];
};

struct BufferEntry_141deec80 {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    EntryBuffer_141deec80* entries;
    uint32_t unk20;
    int32_t count;
};

void hkbPoseStoringGeneratorOutputListener_StoredPose_dtor(BufferEntry_141deec80* object)
{
    object->unk20 = 0;
    if (object->count >= 0)
    {
        uint32_t entryCount = static_cast<uint32_t>(object->count) & 0x3fffffffu;
        uint32_t bytes = entryCount * 48;
        Allocator_141deec80* allocator = reinterpret_cast<Allocator_141deec80*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(object->entries, bytes);
    }
    object->entries = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    object->vtable = reinterpret_cast<const void* const*>(&DAT_142c4a7c0);
}
}   // namespace f4m_141deec80

// @f4 0x141deece0
// hkPointerMap<hkbNode const *,int,hkContainerHeapAllocator>::operator new   hkpointermap.h:85
namespace f4m_141deecf0 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* hkPointerMap_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_141deecf0

// @f4 0x141deed30
// hkbPoseStoringGeneratorOutputListener::StoredPose::operator delete   hkbposestoringgeneratoroutputlistener.h:41
namespace f4m_141deed40 {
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

void hkbPoseStoringGeneratorOutputListener_StoredPose_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141deed40

// @f4 0x141deed80
// hkbGeneratorOutputListener::operator delete   hkbgeneratoroutputlistener.h:25
namespace f4m_141deed90 {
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

void hkbGeneratorOutputListener_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141deed90

// @f4 0x141deedd0
// hkbPoseStoringGeneratorOutputListener::operator delete   hkbposestoringgeneratoroutputlistener.h:23
namespace f4m_141deede0 {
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

void hkbPoseStoringGeneratorOutputListener_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141deede0

// @f4 0x141deeec0
// hkbGeneratorOutputListener::`scalar deleting destructor'
namespace f4m_141deeed0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_141deeed0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141deeed0

// @f4 0x141deef20
// hkbPoseStoringGeneratorOutputListener::`scalar deleting destructor'
namespace f4m_141deef30 {
// src: PC_PDB_2019 0x141deef30
// Deleting destructor: tears the listener down, frees it through the thread's Havok memory router unless the
// caller only wants the destructor to run, and hands the object pointer back.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int numBytes);                 // +0x08
    virtual void blockFree(void* memory, unsigned int numBytes);      // +0x10
};

struct hkMemoryRouter
{
    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkMemoryAllocator& heap() { return *m_heap; }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

class hkbGeneratorOutputListener
{
public:
    virtual ~hkbGeneratorOutputListener();

    short m_referenceCount;             // 0x08
    unsigned short m_memSizeAndFlags;   // 0x0a
    int m_pad0c;                        // 0x0c
};

class hkbPoseStoringGeneratorOutputListener : public hkbGeneratorOutputListener
{
public:
    virtual ~hkbPoseStoringGeneratorOutputListener();

    struct StoredPoseArray
    {
        void* m_data;       // 0x10
        int m_size;         // 0x18
        int m_capacity;     // 0x1c
    };

    StoredPoseArray m_storedPoses;      // 0x10
    bool m_dirty;                       // 0x20
    uint8_t m_pad21[7];                 // 0x21
    void* m_nodeToIndexMap;             // 0x28
};

void* hkbPoseStoringGeneratorOutputListener_scalar_deleting_destructor(hkbPoseStoringGeneratorOutputListener* pThis, unsigned int auiFlags)
{
    pThis->hkbPoseStoringGeneratorOutputListener::~hkbPoseStoringGeneratorOutputListener();

    if (auiFlags & 1)
    {
        unsigned short memSizeAndFlags = pThis->m_memSizeAndFlags;
        unsigned int size = sizeof(hkbPoseStoringGeneratorOutputListener);
        if (memSizeAndFlags != 0xffff)
            size = memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(pThis, size);
    }

    return pThis;
}
}   // namespace f4m_141deef30

// @f4 0x141deef80
// hkArrayBase<hkbPoseStoringGeneratorOutputListener::StoredPose *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141deef90 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141deef90

// @f4 0x141deeff0
// hkArray<hkbPoseStoringGeneratorOutputListener::StoredPose *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141def000 {
// src: PC_PDB_2019 0x140060630 (twin 0x141def000)

struct hkMemoryAllocator_141def000 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141def000 {
    uint64_t f;
};

template <typename T>
struct hkArray_141def000 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141def000*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141def000<Elem_141def000>;
}   // namespace f4m_141def000

// @f4 0x142b04e90
// `dynamic initializer for 'hkbPoseStoringGeneratorOutputListenerClass''   hkbposestoringgeneratoroutputlistenerreflection.cpp:136
namespace f4m_142b04ea0 {
extern unsigned char hkbPoseStoringGeneratorOutputListener_Members[];
extern unsigned char hkbGeneratorOutputListenerClass[];
extern unsigned char hkbPoseStoringGeneratorOutputListenerClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbPoseStoringGeneratorOutputListenerClass()
{
    hkClass_ctor(hkbPoseStoringGeneratorOutputListenerClass_f, "hkbPoseStoringGeneratorOutputListener", hkbGeneratorOutputListenerClass, 48, 0, 0, 0, 0, hkbPoseStoringGeneratorOutputListener_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b04ea0

// @f4 0x142b04f00
// `dynamic initializer for 'hkbPoseStoringGeneratorOutputListenerStoredPoseClass''   hkbposestoringgeneratoroutputlistenerreflection.cpp:63
namespace f4m_142b04f10 {
extern unsigned char hkbPoseStoringGeneratorOutputListener_StoredPoseClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbPoseStoringGeneratorOutputListenerStoredPoseClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbPoseStoringGeneratorOutputListenerStoredPoseClass()
{
    hkClass_ctor(hkbPoseStoringGeneratorOutputListenerStoredPoseClass_f, "hkbPoseStoringGeneratorOutputListenerStoredPose", hkReferencedObjectClass_f, 112, 0, 0, 0, 0, hkbPoseStoringGeneratorOutputListener_StoredPoseClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b04f10

// @f4 0x142b04f70
// `dynamic initializer for 'hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo''   hkbposestoringgeneratoroutputlistenerreflection.cpp:105
namespace f4m_142b04f80 {
extern const void* hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo_f;
extern const void* DAT_14656cda8;
extern void (*DAT_14656cdb0)();
extern void (*DAT_14656cdb8)();
extern void* DAT_14656cdc0;
extern unsigned __int64 DAT_14656cdc8;
extern char DAT_142e6f218[];
extern char DAT_142e6f248[];
void* getVtablehkbPoseStoringGeneratorOutputListenerStoredPose_f();
void finishLoadedObjecthkbPoseStoringGeneratorOutputListenerStoredPose_f();
void cleanupLoadedObjecthkbPoseStoringGeneratorOutputListenerStoredPose_f();

void init_hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo()
{
	void* pResult = getVtablehkbPoseStoringGeneratorOutputListenerStoredPose_f();
	hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo_f = DAT_142e6f218;
	DAT_14656cda8 = DAT_142e6f248;
	DAT_14656cdb0 = finishLoadedObjecthkbPoseStoringGeneratorOutputListenerStoredPose_f;
	DAT_14656cdb8 = cleanupLoadedObjecthkbPoseStoringGeneratorOutputListenerStoredPose_f;
	DAT_14656cdc0 = pResult;
	DAT_14656cdc8 = 0x70;
}
}   // namespace f4m_142b04f80

// @f4 0x142b04fd0
// `dynamic initializer for 'hkbPoseStoringGeneratorOutputListenerTypeInfo''   hkbposestoringgeneratoroutputlistenerreflection.cpp:178
namespace f4m_142b04fe0 {
// src: modding community (Havok hkTypeInfo)
struct hkTypeInfo_142b04fe0
{
    const char* typeName;       // 0x00
    const char* scopedName;     // 0x08
    void (*finishLoaded)();     // 0x10
    void (*cleanupLoaded)();    // 0x18
    const void* vtable;         // 0x20
    uint64_t    size;           // 0x28
};

extern hkTypeInfo_142b04fe0 hkbPoseStoringGeneratorOutputListenerTypeInfo_f;

const void* getVtablehkbPoseStoringGeneratorOutputListener_f(); // the class's vtable
void        finishLoadedObjecthkbPoseStoringGeneratorOutputListener_f(); // finishes a loaded object
void        cleanupLoadedObjecthkbPoseStoringGeneratorOutputListener_f(); // cleans up a loaded object

// Static initialiser: the type info of hkbPoseStoringGeneratorOutputListener.
void init_hkbPoseStoringGeneratorOutputListenerTypeInfo()
{
    const void* vtable = getVtablehkbPoseStoringGeneratorOutputListener_f();
    hkbPoseStoringGeneratorOutputListenerTypeInfo_f.typeName = "hkbPoseStoringGeneratorOutputListener";
    hkbPoseStoringGeneratorOutputListenerTypeInfo_f.scopedName = "!hkbPoseStoringGeneratorOutputListener";
    hkbPoseStoringGeneratorOutputListenerTypeInfo_f.finishLoaded = finishLoadedObjecthkbPoseStoringGeneratorOutputListener_f;
    hkbPoseStoringGeneratorOutputListenerTypeInfo_f.cleanupLoaded = cleanupLoadedObjecthkbPoseStoringGeneratorOutputListener_f;
    hkbPoseStoringGeneratorOutputListenerTypeInfo_f.vtable = vtable;
    hkbPoseStoringGeneratorOutputListenerTypeInfo_f.size = 0x30;
}
}   // namespace f4m_142b04fe0
