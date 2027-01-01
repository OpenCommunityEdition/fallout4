#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <stdint.h>
#include <new>
#include <windows.h>
#include "havok_base.h"
#include "BSTArray.h"

// @f4 0x1417e2b10
// hkBinaryTagfileReader::hkBinaryTagfileReader   hkbinarytagfilereader.cpp:962
namespace f4m_1417e2b20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142dc9c30[];

Object* hkBinaryTagfileReader_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142dc9c30;
    return apArg1;
}
}   // namespace f4m_1417e2b20

// @f4 0x1417e2b30
// hkBinaryTagfileReader::load   hkbinarytagfilereader.cpp:966
namespace f4m_1417e2b40 {
struct WorkItem_1417e2b40
{
    uint64_t unk00;               
    uint64_t unk08;               
    uint64_t unk10;               
    uint64_t unk18;               
    uint64_t unk20;               
    uint64_t unk28;               
    uint64_t unk30;               
    uint64_t unk38;               
    uint64_t unk40;               
    uint64_t unk48;               
    uint64_t unk50;               
    uint64_t unk58;               
    uint64_t unk60;               
    uint64_t unk68;               
    uint64_t unk70;               
    uint64_t unk78;               
};

void Reader_ctor(WorkItem_1417e2b40* item, void* a, void* b);
void Reader_readObjectTree(WorkItem_1417e2b40* item, void* value);
void Reader_dtor(WorkItem_1417e2b40* item);

void* hkBinaryTagfileReader_load(void* unused, void* value, void* a, void* b)
{
    WorkItem_1417e2b40 item;
    Reader_ctor(&item, a, b);
    Reader_readObjectTree(&item, value);
    Reader_dtor(&item);
    return value;
}
}   // namespace f4m_1417e2b40

// @f4 0x1417e2b80
// hkBinaryTagfileReader::readHeader   hkbinarytagfilereader.cpp:972
namespace f4m_1417e2b90 {
extern void Reader_ctor(uint64_t, uint64_t, uint64_t);
extern void Reader_dtor(uint64_t);
extern void Reader_readHeader(uint64_t, uint64_t, uint64_t);

uint64_t hkBinaryTagfileReader_readHeader(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  uint8_t buffer88 [128];

  Reader_ctor((uint64_t)(buffer88), (uint64_t)(argument3), (uint64_t)(0));
  Reader_readHeader((uint64_t)(buffer88), (uint64_t)(argument2), (uint64_t)(argument4));
  Reader_dtor((uint64_t)(buffer88));
  return argument2;
}
}   // namespace f4m_1417e2b90

// @f4 0x1417e2e90
// `anonymous namespace'::Reader::readInt<int>   hkbinarytagfilereader.cpp:240
namespace f4m_1417e2ea0 {
class hkStreamReader;

class hkIArchive
{
public:
    virtual ~hkIArchive();

    // src: PC_PDB_2019 0x1419413e0
    void readArrayGeneric(void* buf, int elemSize, int numElems);

    unsigned char read8u()
    {
        unsigned char value;
        readArrayGeneric(&value, 1, 1);
        return value;
    }

    uint32_t memSizeAndFlags;
    hkStreamReader* streamReader;
    bool byteSwap;
};

// src: reasoned name
class BinaryTagfileReader
{
public:
    int Reader_readInt();

    void* unk00;
    hkIArchive stream;
};

// Reads a variable-length signed integer: bit 0 of the first byte is the sign,
// the top bit of each byte says another byte follows.
int BinaryTagfileReader::Reader_readInt()
{
    unsigned char b = stream.read8u();
    int negative = b & 1;
    int value = (unsigned int)(b & ~0x80) >> 1;
    int shift = 6;
    while (b & 0x80)
    {
        b = stream.read8u();
        value |= (b & ~0x80) << shift;
        shift += 7;
    }
    if (negative)
    {
        value = -value;
    }
    return value;
}
}   // namespace f4m_1417e2ea0

// @f4 0x1417e2f30
// `anonymous namespace'::Reader::readInt<enum hkBinaryTagfile::TagType>   hkbinarytagfilereader.cpp:240
namespace f4m_1417e2f40 {
// src: PC_PDB_2019 0x1419413e0
class hkIArchive
{
public:
    void readArrayGeneric(void* buf, int elemSize, int numElems);

    uint64_t unk00;  // src: reasoned name
};

// Reader that owns an archive and decodes zig-zag style variable-length integers.
// src: reasoned name
struct UnkVarIntReader
{
    uint64_t   unk00;    // src: reasoned name
    hkIArchive archive;  // src: reasoned name

    int ReadVarInt();
};

// Reads a signed variable-length integer: bit 0 of the first byte is the sign, bit 7 of each
// byte says another byte follows, and the remaining bits hold the magnitude (6 bits, then 7 per byte).
// src: reasoned name
int UnkVarIntReader::ReadVarInt()
{
    uint8_t byte;
    archive.readArrayGeneric(&byte, 1, 1);
    uint32_t value = (byte & ~0x80u) >> 1;
    int negative = byte & 1;
    int shift = 6;
    while (byte & 0x80)
    {
        archive.readArrayGeneric(&byte, 1, 1);
        value |= (byte & ~0x80u) << shift;
        shift += 7;
    }
    return negative ? -(int)value : (int)value;
}
}   // namespace f4m_1417e2f40

// @f4 0x1417e2fd0
// `anonymous namespace'::Reader::readInt<enum hkLegacyType::Type>   hkbinarytagfilereader.cpp:240
namespace f4m_1417e2fe0 {
// `anonymous namespace'::Reader::readInt<hkLegacyType::Type>
// src: PC_PDB_2019 0x1417e2fe0
namespace hkLegacyType { enum Type { TYPE_VOID = 0 }; }

class hkIArchive
{
public:
    void readArrayGeneric(void* buf, int elemSize, int arraySize);
};

struct Reader_1417e2fe0
{
    void* m_pad;
    hkIArchive m_archive; // +0x08

    template <class T> T Reader_readInt_2();
};

template <class T> T Reader_1417e2fe0::Reader_readInt_2()
{
    unsigned char b;
    m_archive.readArrayGeneric(&b, 1, 1);
    int neg = b & 1;
    unsigned int value = (b >> 1) & ~0x40u;
    int shift = 6;
    while (b & 0x80)
    {
        m_archive.readArrayGeneric(&b, 1, 1);
        value |= (b & ~0x80) << shift;
        shift += 7;
    }
    return (T)(neg ? 0 - value : value);
}

template hkLegacyType::Type Reader_1417e2fe0::Reader_readInt_2<hkLegacyType::Type>();
}   // namespace f4m_1417e2fe0

// @f4 0x1417e3070
// `anonymous namespace'::Reader::readObjectIntoValue<hkDataArray_Value>   hkbinarytagfilereader.cpp:639
namespace f4m_1417e3080 {
class hkDataObjectImpl {
public:
    virtual ~hkDataObjectImpl();
    unsigned short m_externalCount, m_memSize;
    int m_count;
    void addExternalReference() { ++m_externalCount; ++m_count; }
    void removeExternalReference() {
        --m_externalCount;
        if (!--m_count) delete this;
    }
};
class hkDataObject {
public:
    hkDataObjectImpl* m_impl;
    hkDataObject(const hkDataObject& rhs) : m_impl(rhs.m_impl) { if (m_impl) m_impl->addExternalReference(); }
    ~hkDataObject() throw() { if (m_impl) m_impl->removeExternalReference(); }
};
class hkDataArrayImpl;
struct ArrayMethods {
    void* accessors[22];
    void (*setObject)(hkDataArrayImpl*, int, hkDataObjectImpl*);
};
class hkDataArrayImpl { public: const ArrayMethods* methods; };
class hkDataArray_Value {
public:
    hkDataArrayImpl* m_impl;
    int m_index;
    void operator=(const hkDataObject& obj) const {
        m_impl->methods->setObject(m_impl, m_index, obj.m_impl);
    }
};
class hkDataObject_Value { public: hkDataObjectImpl* m_impl; const void* m_handle; };
class hkDataClassImpl;
class hkIArchive {
public:
    void readArrayGeneric(void*, int, int);
    unsigned char read8() {
        unsigned char byte;
        readArrayGeneric(&byte, 1, 1);
        return byte;
    }
    void* m_stream;
    char archiveState[0x10];
};
namespace {
struct PendingReferences {
    hkArray<hkDataArray_Value> m_arrayValues;
    hkArray<hkDataObject_Value> m_objectValues;
    void add(hkDataArray_Value value) { m_arrayValues.pushBack(value); }
    static void* operator new(size_t size) {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
};
class Reader {
public:
    int m_version;
    hkIArchive m_archive;
    char stringAndClassTables[0x60 - 0x20];
    hkArray<hkDataObject> m_rememberedObjects;
    hkPointerMap<int,PendingReferences*> m_pending;
    hkDataObject Reader_readObjectTopLevel(int, const hkDataClassImpl*) throw();
    __forceinline int readInt() {
        unsigned byte = m_archive.read8();
        int negative = byte & 1;
        unsigned magnitude = (byte & ~128u) >> 1;
        int shift = 6;
        while (byte & 128) {
            byte = m_archive.read8();
            magnitude |= (byte & ~128u) << shift;
            shift += 7;
        }
        return negative ? -static_cast<int>(magnitude) : static_cast<int>(magnitude);
    }
    template<class Value> void readObjectIntoValue(Value value) throw();
};
// src: PC_PDB_2019 0x1417e3080
template<> void Reader::readObjectIntoValue<hkDataArray_Value>(hkDataArray_Value value) throw() {
    if (m_version >= 2) {
        int id = readInt();
        if (id < m_rememberedObjects.getSize()) {
            hkDataObject found = m_rememberedObjects[id];
            value = found;
        } else {
            hkPointerMap<int, PendingReferences*>::Iterator where = m_pending.findOrInsertKey(id, 0);
            PendingReferences* pending = m_pending.getValue(where);
            if (!pending) {
                pending = new PendingReferences;
                m_pending.setValue(where, pending);
            }
            pending->add(value);
        }
    } else {
        hkDataObject obj = Reader_readObjectTopLevel(0, 0);
        value = obj;
    }
}
}
}   // namespace f4m_1417e3080

// @f4 0x1417e3550
// hkArray<float,hkContainerTempAllocator>::hkArray<float,hkContainerTempAllocator>   hkarray.inl:540
namespace f4m_1417e3560 {
// The heap every buffer's block comes from.
class Allocator;

extern uint32_t hkContainerTempAllocator_s_alloc;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class BufferHeap_1417e3560 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray_1417e3560 {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(BufferHeap_1417e3560& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.unk18(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray_1417e3560* hkArray_ctor(ItemArray_1417e3560* array, int count)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray_1417e3560::kNotOwned);
    int size = count;
    uint32_t* block = count != 0
        ? ItemArray_1417e3560::Allocate(*reinterpret_cast<BufferHeap_1417e3560*>(reinterpret_cast<Allocator*>(&hkContainerTempAllocator_s_alloc)), count)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = count != 0 ? count : static_cast<int>(ItemArray_1417e3560::kNotOwned);
    return array;
}
}   // namespace f4m_1417e3560

// @f4 0x1417e37a0
// hkLocalArray<hkDataClass_MemberInfo>::hkLocalArray<hkDataClass_MemberInfo>   hklocalarray.h:35
namespace f4m_1417e37b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkLifoAllocator {
public:
    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* object = m_cur;
        void* nextObject = static_cast<char*>(object) + numBytes;
        if (numBytes <= m_slabSize && nextObject <= m_end) {
            m_cur = nextObject;
            return object;
        }
        return allocateFromNewSlab(numBytes);
    }
protected:
    void* allocateFromNewSlab(int numBytes);
public:
    uint64_t unk00;
    uint64_t unk08;
    int m_slabSize;   // 10
    int unk14;
    void* m_cur;      // 18
    void* m_end;      // 20
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;   // 00
};
struct hkContainerHeapAllocator {};
template <typename T>
class hkArrayBase {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
};
struct hkDataClass_MemberInfo {
    uint64_t a, b, c, d;
};
template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
    hkLocalArray(int capacity);
    T* m_localMemory;          // 10
    int m_initialCapacity;     // 18
};

// src: PC_PDB_2019 0x1417e37b0
template <>
hkLocalArray<hkDataClass_MemberInfo>::hkLocalArray(int capacity) : m_initialCapacity(capacity) {
    hkDataClass_MemberInfo* p = capacity ? static_cast<hkDataClass_MemberInfo*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc(capacity * sizeof(hkDataClass_MemberInfo))) : 0;
    this->m_data = p;
    m_localMemory = p;
    this->m_capacityAndFlags = capacity | hkArrayBase<hkDataClass_MemberInfo>::DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1417e37b0

// @f4 0x1417e3ef0
// hkPointerMap<int,`anonymous namespace'::Reader::ForwardReferences *,hkContainerHeapAllocator>::~hkPointerMap<int,`anonymous namespace'::Reader::ForwardReferences *,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_1417e3f00 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_1417e3f00

// @f4 0x1417e3f20
// `anonymous namespace'::Reader::ForwardReferences::~ForwardReferences
namespace f4m_1417e3f30 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];

class hkMemoryAllocator
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void bufFree(void* p, int numBytes);
};

struct ForwardReferenceEntry
{
    uint8_t data[0x10];
};

template <typename T>
struct hkInplaceArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate()
    {
        int capacityAndFlags = m_capacityAndFlags;
        m_size = 0;
        if (capacityAndFlags >= 0)
        {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->bufFree(m_data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct ForwardReferences
{
    hkInplaceArray<ForwardReferenceEntry> m0;
    hkInplaceArray<ForwardReferenceEntry> m10;

    ~ForwardReferences();
};

// src: PC_PDB_2019 0x1417e3f30
ForwardReferences::~ForwardReferences()
{
    m10.clearAndDeallocate();
    m0.clearAndDeallocate();
}
}   // namespace f4m_1417e3f30

// @f4 0x1417e3fb0
// `anonymous namespace'::IntReader::~IntReader
namespace f4m_1417e3fc0 {
extern unsigned __int64 hkContainerTempAllocator_s_alloc;

// hkArray<unsigned char, hkContainerTempAllocator>: buffer pointer, element
// count, and a capacity/flags word.  // src: PDB 1.10.155
struct HkArrayBuffer
{
    unsigned char* m_data;    // 0x0
    int m_size;               // 0x8
    int m_capacityAndFlags;   // 0xc
};

struct HkContainerTempAllocatorVtable
{
    void* reserved[4];        // 0x00 .. 0x1f
    void (*bufFree)(void* allocator, void* data, unsigned int byteCount); // 0x20
};

struct hkIArchive;

// IntReader reads tagged integers from an hkIArchive; m_buffer holds the bytes
// it has read ahead.  // src: PDB 1.10.155
namespace {
struct IntReader
{
    int m_remaining;                    // 0x0
    hkIArchive* m_archive;              // 0x8
    const unsigned __int8* m_cur;       // 0x10
    const unsigned __int8* m_end;       // 0x18
    HkArrayBuffer m_buffer;             // 0x20
    ~IntReader();
};
}

// `anonymous namespace'::IntReader::~IntReader  // src: PC_PDB_2019 0x1417e3fc0
IntReader::~IntReader()
{
    int capacityAndFlags = m_buffer.m_capacityAndFlags;
    m_buffer.m_size = 0;
    if (capacityAndFlags >= 0)
    {
        ((HkContainerTempAllocatorVtable*)hkContainerTempAllocator_s_alloc)->bufFree(
            &hkContainerTempAllocator_s_alloc, m_buffer.m_data, capacityAndFlags & 0x3fffffff);
        m_buffer.m_data = nullptr;
        m_buffer.m_capacityAndFlags = 0x80000000;
    }
    else
    {
        m_buffer.m_data = nullptr;
        m_buffer.m_capacityAndFlags = 0x80000000;
    }
}
}   // namespace f4m_1417e3fc0

// @f4 0x1417e4150
// `anonymous namespace'::Reader::ForwardReferences::operator new   hkbinarytagfilereader.cpp:931
namespace f4m_1417e4160 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void Reader_ForwardReferences_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x20));
  return;
}
}   // namespace f4m_1417e4160

// @f4 0x1417e4180
// `anonymous namespace'::Reader::ForwardReferences::operator delete   hkbinarytagfilereader.cpp:931
namespace f4m_1417e4190 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void Reader_ForwardReferences_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace f4m_1417e4190

// @f4 0x1417e41c0
// hkBinaryTagfileReader::operator delete   hkbinarytagfilereader.h:18
namespace f4m_1417e41d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

struct hkReferencedObject {
    uint8_t pad00[0x0a];
    uint16_t m_memSizeAndFlags;
};

class hkBinaryTagfileReader {
public:
    static void operator delete(void* p, unsigned __int64 nbytes);
};

// src: PC_PDB_2019 0x1417e41d0
void hkBinaryTagfileReader::operator delete(void* p, unsigned __int64 nbytes) {
    hkReferencedObject* obj = static_cast<hkReferencedObject*>(p);
    if (obj->m_memSizeAndFlags != 0xffff) {
        nbytes = obj->m_memSizeAndFlags;
    }
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    router->m_heap->blockFree(p, static_cast<int>(nbytes));
}
}   // namespace f4m_1417e41d0

// @f4 0x1417e4390
// `anonymous namespace'::Reader::ForwardReferences::`scalar deleting destructor'
namespace f4m_1417e43a0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void Reader_ForwardReferences_dtor(void* object);

struct TlsContext_1417e43a0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsBlock_1417e43a0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    TlsContext_1417e43a0* context;
};

void* Reader_ForwardReferences_scalar_deleting_destructor(void* object, uint32_t flags)
{
    Reader_ForwardReferences_dtor(object);

    if ((flags & 1) != 0 && object != 0)
    {
        TlsBlock_1417e43a0* tls = (TlsBlock_1417e43a0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->context->unk10(object, 0x20);
    }

    return object;
}
}   // namespace f4m_1417e43a0

// @f4 0x1417e43e0
// hkBinaryTagfileReader::`scalar deleting destructor'
namespace f4m_1417e43f0 {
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

hkObj* target_1417e43f0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1417e43f0

// @f4 0x1417e4620
// `anonymous namespace'::IntReader::_fillBuffer   hkbinarytagfilereader.cpp:63
namespace f4m_1417e4630 {
struct Reader_1417e4630 {
    int32_t count;               
    uint32_t unk04;              
    void* source;                
    uint8_t* cursor;             
    uint8_t* end;                
    uint8_t* base;               
    int32_t storedCount;         
};
void hkIArchive_readArrayGeneric(void*,float*,int,int);

uint8_t IntReader_fillBuffer(Reader_1417e4630* reader)
{
    int32_t count = reader->count;
    reader->storedCount = count;
    hkIArchive_readArrayGeneric(reader->source, (float*)reader->base, 1, count);
    uint8_t* base = reader->base;
    (&reader->cursor)[0] = base;
    reader->end = base + reader->storedCount;
    uint8_t result = *base;
    reader->cursor = base + 1;
    return result;
}
}   // namespace f4m_1417e4630

// @f4 0x1417e5500
// hkDataArray_Value::asArray   hkdataobject.inl:412
namespace f4m_1417e5510 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);

int64_t * hkDataArray_Value_asArray(uint64_t *argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(*(int64_t *)*argument1 + 0xb8)))((uint64_t)((int64_t *)*argument1), (uint64_t)(*(uint32_t *)(argument1 + 1)));
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}
}   // namespace f4m_1417e5510

// @f4 0x1417e5530
// hkDataArray::asStridedBasicArray   hkdataobject.inl:491
namespace f4m_1417e5540 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8(void*);
};


void* hkDataArray_asStridedBasicArray(Object* apArg1, void* apArg2)
{
    apArg1->m0->vf8(apArg2);
    return apArg2;
}
}   // namespace f4m_1417e5540

// @f4 0x1417e5550
// `anonymous namespace'::Reader::ForwardReferences::assign   hkbinarytagfilereader.cpp:941
namespace f4m_1417e5560 {
struct EntryA_1417e5560 {
    void* object;
    uint32_t value;
    uint32_t unk0c;
};

struct EntryB_1417e5560 {
    void* object;
    void* data;
};

struct Vtable_1417e5560 {
    void* slot00;
    void* slot08;
    void* slot10;
    void* slot18;
    void* slot20;
    void* slot28;
    void* slot30;
    void* slot38;
    void* slot40;
    void* slot48;
    void* slot50;
    void* slot58;
    void* slot60;
    void* slot68;
    void* slot70;
    void* slot78;
    void* slot80;
    void* slot88;
    void* slot90;
    void* slot98;
    void* slotA0;
    void* slotA8;
    void (*unkb0)(void* self, uint32_t value, void* arg);
    void (*unkb8)(void* self, void* data, void* arg);
};

struct Object_1417e5560 {
    Vtable_1417e5560* vtable;
};

struct Container_1417e5560 {
    EntryA_1417e5560* entriesA;
    uint32_t countA;
    uint32_t unk0c;
    EntryB_1417e5560* entriesB;
    uint32_t countB;
    uint32_t unk1c;
};

void Reader_ForwardReferences_assign(Container_1417e5560* container, void** arg)
{
    for (int i = 0; i < (int)container->countA; ++i) {
        EntryA_1417e5560* entry = &container->entriesA[i];
        Object_1417e5560* object = (Object_1417e5560*)entry->object;
        object->vtable->unkb0(object, entry->value, *arg);
    }

    for (int i = 0; i < (int)container->countB; ++i) {
        EntryB_1417e5560* entry = &container->entriesB[i];
        Object_1417e5560* object = (Object_1417e5560*)entry->object;
        object->vtable->unkb8(object, entry->data, *arg);
    }
}
}   // namespace f4m_1417e5560

// @f4 0x1417e59b0
// hkDataArray::getClass   hkdataobject.inl:377
namespace f4m_1417e59c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6(void*);
};

struct Object3
{
    void* m0; // +0x0
};


void* hkDataArray_getClass(Object* apArg1, Object3* apArg2)
{
    apArg2->m0 = apArg1->m0->vf6(apArg2);
    return apArg2;
}
}   // namespace f4m_1417e59c0

// @f4 0x1417e5bf0
// hkIArchive::read16u   hkiarchive.inl:27
namespace f4m_1417e5c00 {
// Havok archive types. The shared headers do not declare them.
// src: PC_PDB_2019 0x1417e5c00

class hkIArchive
{
public:
    unsigned short read16u();
    void readArrayGeneric(void* array, int elemSize, int arraySize);
};

unsigned short hkIArchive::read16u()
{
    unsigned short value;
    readArrayGeneric(&value, 2, 1);
    return value;
}
}   // namespace f4m_1417e5c00

// @f4 0x1417e5c20
// hkIArchive::read32   hkiarchive.inl:32
namespace f4m_1417e5c30 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkIArchive
{
public:
    uint8_t unknown000[0x18];
    uint8_t m_byteSwap;

    void readArrayGeneric(void* data, int count, int elementSize);
};

int hkIArchive_read32(hkIArchive* archive)
{
    int t;
    archive->readArrayGeneric(&t, 4, 1);
    return t;
}
}   // namespace f4m_1417e5c30

// @f4 0x1417e5c50
// hkIArchive::read8u   hkiarchive.inl:17
namespace f4m_1417e5c60 {
void hkIArchive_readArrayGeneric(void*, void*, int, int);

int hkIArchive_read8u(void* apArg1)
{
    unsigned char tmp;
    hkIArchive_readArrayGeneric(apArg1, &tmp, 1, 1);
    return tmp;
}
}   // namespace f4m_1417e5c60

// @f4 0x1417e63a0
// `anonymous namespace'::Reader::readBitfield   hkbinarytagfilereader.cpp:290
namespace f4m_1417e63b0 {
struct HkArrU8 {
    uint8_t* data;
    int32_t size;
    uint32_t capAndFlags;
};

struct HkResult_17E63B0 {
    int32_t e;
};

struct BitStream_17E63B0 {
    uint8_t unk0[8];
    uint8_t reader8;
};

extern "C" {
    extern uint8_t hkContainerHeapAllocator_s_alloc;
    void hkArrayUtil_reserve(HkResult_17E63B0* res, void* alloc, HkArrU8* arr, int32_t newCap, int32_t elemSize);
    void hkIArchive_readArrayGeneric(void* reader, uint8_t* buf, int32_t elemSize, int32_t count);
}

// src: PC_PDB_2019 0x1417e63b0
void ReadBits17E63B0(BitStream_17E63B0* bs, int32_t numBits, HkArrU8* out) {
    int32_t aligned = (numBits + 7) & ~7;
    int32_t numBytes = aligned / 8;
    int32_t cap = (int32_t)(out->capAndFlags & 0x3fffffffU);
    if (cap < aligned) {
        int32_t doubled = cap * 2;
        int32_t req = (aligned < doubled) ? doubled : aligned;
        HkResult_17E63B0 res;
        hkArrayUtil_reserve(&res, &hkContainerHeapAllocator_s_alloc, out, req, 1);
    }
    uint8_t buf[64];
    out->size = aligned;
    hkIArchive_readArrayGeneric(&bs->reader8, buf, 1, numBytes);
    for (int64_t i = 0; i < numBytes; ++i) {
        uint32_t b = buf[i];
        out->data[i * 8 + 0] = b & 1;
        b >>= 1;
        out->data[i * 8 + 1] = b & 1;
        b >>= 1;
        out->data[i * 8 + 2] = b & 1;
        b >>= 1;
        out->data[i * 8 + 3] = b & 1;
        b >>= 1;
        out->data[i * 8 + 4] = b & 1;
        b >>= 1;
        out->data[i * 8 + 5] = b & 1;
        b >>= 1;
        out->data[i * 8 + 6] = b & 1;
        b >>= 1;
        out->data[i * 8 + 7] = b & 1;
    }
    int32_t cap2 = (int32_t)(out->capAndFlags & 0x3fffffffU);
    if (cap2 < numBits) {
        int32_t doubled2 = cap2 * 2;
        int32_t req2 = (numBits < doubled2) ? doubled2 : numBits;
        HkResult_17E63B0 res2;
        hkArrayUtil_reserve(&res2, &hkContainerHeapAllocator_s_alloc, out, req2, 1);
    }
    out->size = numBits;
}
}   // namespace f4m_1417e63b0

// @f4 0x1417e6920
// hkIArchive::readFloat32   hkiarchive.inl:52
namespace f4m_1417e6930 {
void hkIArchive_readArrayGeneric(void* owner, float* out, int count, int flags);

float hkIArchive_readFloat32(void* owner)
{
    float value;
    hkIArchive_readArrayGeneric(owner, &value, 4, 1);
    return value;
}
}   // namespace f4m_1417e6930

// @f4 0x1417e6950
// `anonymous namespace'::Reader::readFloat   hkbinarytagfilereader.cpp:285
namespace f4m_1417e6960 {
void hkIArchive_readArrayGeneric(void* owner, float* out, int count, int stride);

float Reader_readFloat(void* owner)
{
    float value;
    hkIArchive_readArrayGeneric((char*)owner + 8, &value, 4, 1);
    return value;
}
}   // namespace f4m_1417e6960

// @f4 0x1417e6de0
// `anonymous namespace'::Reader::readInt64   hkbinarytagfilereader.cpp:220
namespace f4m_1417e6df0 {
class hkIArchive {
public:
    void readArrayGeneric(void* buf, int elemsize, int nelem);
    void* m_streamReader;
};

namespace {
class Reader {
public:
    uint8_t read8u() {
        uint8_t b;
        m_archive.readArrayGeneric(&b, 1, 1);
        return b;
    }
    uint64_t readInt64();
    void* m_unk00;
    hkIArchive m_archive;   // 08
};

// src: PC_PDB_2019 0x1417e6df0
uint64_t Reader::readInt64() {
    uint8_t b = read8u();
    uint64_t value = (static_cast<uint64_t>(b) & ~0x80ull) >> 1;
    int negative = b & 1;
    int shift = 6;
    while (b & 0x80) {
        b = read8u();
        value |= (static_cast<uint64_t>(b) & ~0x80ull) << shift;
        shift += 7;
    }
    if (negative)
        value = 0 - value;
    return value;
}
}

uint64_t (Reader::*ForceEmit)() = &Reader::readInt64;
}   // namespace f4m_1417e6df0

// @f4 0x1417e6e90
// `anonymous namespace'::IntReader::readInt   hkbinarytagfilereader.cpp:77
namespace f4m_1417e6ea0 {
// src: PC_PDB_2019 0x1417e6ea0
// int `anonymous namespace'::IntReader::readInt() (Havok/Common/Serialize/Tagfile/Binary/hkBinaryTagfileReader.cpp):
// reads one variable-length integer (sign in bit 0, 6 bits in the first byte, 7 per continuation byte) from a
// buffered archive.

typedef unsigned char hkUint8;
typedef unsigned int hkUint32;

// src: Havok (hkArray<T>, reduced)
template <class T>
class hkArray
{
public:
    T* begin() { return m_data; }
    T* end() { return m_data + m_size; }
    void setSizeUnchecked(int n) { m_size = n; }

    T* m_data;                  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0c
};

// src: PC_PDB_2019 (hkIArchive, reduced)
class hkIArchive
{
public:
    void readArrayGeneric(void* buf, int elemsize, int nelem);
};

namespace
{
    // src: PC_PDB_2019
    struct IntReader
    {
        int readInt();

        hkUint8 readByte()
        {
            if (m_cur < m_end)
                return *m_cur++;
            m_buffer.setSizeUnchecked(m_numLeft);
            m_archive->readArrayGeneric(m_buffer.begin(), 1, m_numLeft);
            m_cur = m_buffer.begin();
            m_end = m_buffer.end();
            return *m_cur++;
        }

        int m_numLeft;              // 00: integers still to read; each takes at least one byte
        hkIArchive* m_archive;      // 08
        hkUint8* m_cur;             // 10
        hkUint8* m_end;             // 18
        hkArray<hkUint8> m_buffer;  // 20
    };

    int IntReader::readInt()
    {
        hkUint32 b = readByte();
        int neg = b & 1;
        hkUint32 u = (b & ~0x80) >> 1;
        int shift = 6;
        while (b & 0x80) {
            b = readByte();
            u |= (b & ~0x80) << shift;
            shift += 7;
        }
        m_numLeft -= 1;
        return neg ? -int(u) : int(u);
    }
}
}   // namespace f4m_1417e6ea0

// @f4 0x1417e7c70
// `anonymous namespace'::Reader::readString   hkbinarytagfilereader.cpp:268
namespace f4m_1417e7c80 {
class hkIArchive {
public:
    char pad[0x40];
    void readArrayGeneric(void* array, int elemSize, int count);
    int readRaw(void* buf, int nbytes);
};

struct Obj_1417e7c80 {
    char pad[8];
    hkIArchive m_ar;
    hkArray<char*> m_strings;

    const char* Reader_readString();
};

const char* Obj_1417e7c80::Reader_readString() {
    hkUint8 b;
    m_ar.readArrayGeneric(&b, 1, 1);
    int neg = b & 1;
    hkUint32 uval = ((hkUint32)b & ~0x80u) >> 1;
    int shift = 6;
    if (b & 0x80) {
        hkUint8 b2;
        do {
            m_ar.readArrayGeneric(&b2, 1, 1);
            uval |= ((hkUint32)b2 & ~0x80u) << shift;
            shift += 7;
        } while (b2 & 0x80);
    }
    int val = neg ? -(int)uval : (int)uval;
    if (val > 0) {
        char* s = (char*)hkMemoryRouter::easyAlloc(hkMemoryRouter::getInstance().heap(), val + 1);
        m_ar.readRaw(s, val);
        s[val] = 0;
        m_strings.pushBack(s);
        return s;
    } else {
        return m_strings[-val];
    }
}
}   // namespace f4m_1417e7c80

// @f4 0x1417e7d90
// `anonymous namespace'::IntReader::readUint8   hkbinarytagfilereader.cpp:73
namespace f4m_1417e7da0 {
class hkIArchive {
public:
    void readArrayGeneric(void* buffer, int count, int size);
};

struct hkByteArray {
    uint8_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    uint8_t* begin() {
        return m_data;
    }

    uint8_t* end() {
        return m_data + m_size;
    }

    void setSizeUnchecked(int32_t size) {
        m_size = size;
    }
};

struct IntReader {
    int32_t blockSize;
    hkIArchive* archive;
    uint8_t* current;
    uint8_t* end;
    hkByteArray buf;

    uint8_t IntReader_readUint8();
};

uint8_t IntReader::IntReader_readUint8() {
    if (current < end) {
        return *current++;
    }
    buf.setSizeUnchecked(blockSize);
    archive->readArrayGeneric(buf.begin(), 1, blockSize);
    current = buf.begin();
    end = buf.end();
    return *current++;
}
}   // namespace f4m_1417e7da0

// @f4 0x1417e7e00
// `anonymous namespace'::Reader::ForwardReferences::remember   hkbinarytagfilereader.cpp:937
namespace f4m_1417e7e10 {
struct Entry
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(unsigned char* allocator, Array* array, int entrySize);

void Reader_ForwardReferences_remember(Array* array, const Entry* source)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
    {
        entry->unknown000 = source->unknown000;
        entry->unknown008 = source->unknown008;
    }
    array->count++;
}
}   // namespace f4m_1417e7e10

// @f4 0x1417e7e60
// `anonymous namespace'::Reader::ForwardReferences::remember   hkbinarytagfilereader.cpp:933
namespace f4m_1417e7e70 {
struct QwordArray_1417ea3e0;

struct PairEntry_1417e7e70
{
    uint64_t unk00;
    uint64_t unk08;
};

struct PairArray_1417e7e70
{
    PairEntry_1417e7e70* data;
    int32_t size;
    uint32_t capacityBits;
};

struct PairArrayOwner_1417e7e70
{
    uint64_t unk00;
    uint64_t unk08;
    PairArray_1417e7e70 array;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray_1417ea3e0*,uint32_t);

void Reader_ForwardReferences_remember_2(PairArrayOwner_1417e7e70* owner, const PairEntry_1417e7e70* entry)
{
    PairArray_1417e7e70* array = &owner->array;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray_1417ea3e0*)array, 0x10);

    PairEntry_1417e7e70* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_1417e7e70

// @f4 0x1417e8150
// hkDataArray::swizzleObjectMember   hkdataobject.inl:486
namespace f4m_1417e8160 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);

int64_t * hkDataArray_swizzleObjectMember(uint64_t *argument1,int64_t *argument2,uint64_t argument3)
{
  int64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(*(int64_t *)*argument1 + 0x50)))((uint64_t)((int64_t *)*argument1), (uint64_t)(argument3));
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}
}   // namespace f4m_1417e8160
