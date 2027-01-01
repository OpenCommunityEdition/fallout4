#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1418fe7a0
// hknpSolverTask::process   hknpsolvertask.cpp:291
namespace f4m_1418fe7b0 {
void hknpSolverTask_process()
{
}
}   // namespace f4m_1418fe7b0

// @f4 0x1418fe7b0
// hknpSolverTask::getSpuElf   hknpsolvertask.cpp:308
namespace f4m_1418fe7c0 {
struct Obj_1418fe7c0
{
    int hknpSolverTask_getSpuElf();
};

int Obj_1418fe7c0::hknpSolverTask_getSpuElf()
{
    return 0x65;
}
}   // namespace f4m_1418fe7c0

// @f4 0x1418fe7c0
// hkArrayUtil::construct<hknpIdxRange>   hkarrayutil.inl:15
namespace f4m_1418fe7d0 {
void hkArrayUtil_construct()
{
}
}   // namespace f4m_1418fe7d0

// @f4 0x1418fe7d0
// hkArrayUtil::destruct<hknpIdxRange>   hkarrayutil.inl:66
namespace f4m_1418fe7e0 {
void hkArrayUtil_destruct()
{
}
}   // namespace f4m_1418fe7e0

// @f4 0x1418fe7e0
// hkArrayUtil::destruct<hknpSolverSchedulerTask>   hkarrayutil.inl:66
namespace f4m_1418fe7f0 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

private:
    unsigned short m_memSizeAndFlags;
    unsigned short m_referenceCount;
};

class hkTask : public hkReferencedObject
{
public:
    virtual void process() = 0;
};

class hknpSolverStepInfo;

struct hknpSolverSchedulerTaskData
{
    unsigned long long m_value;
};

struct __declspec(align(16)) hknpSolverSchedulerTask : hkTask
{
    virtual ~hknpSolverSchedulerTask();

    hknpSolverStepInfo* m_solverStepInfo;
    hknpSolverSchedulerTaskData m_data;
    unsigned char m_subStep;
    unsigned char m_microStep;
};
namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Type>
    static void destruct(Type* elements, int count, hkTrait::TraitBool<0>);

    template <class Type>
    static void constructWithCopy(Type* elements, int count, const Type& value, hkTrait::TraitBool<0>);
};


// src: PC_PDB_2019 0x1418fe7f0
template <>
void hkArrayUtil::destruct<hknpSolverSchedulerTask>(
    hknpSolverSchedulerTask* elements, int count, hkTrait::TraitBool<0>)
{
    for (int index = count - 1; index >= 0; --index)
        elements[index].~hknpSolverSchedulerTask();
}
}   // namespace f4m_1418fe7f0

// @f4 0x1418fe840
// hkAllocateChunk<unsigned int>   hkmemoryrouter.h:320
namespace f4m_1418fe850 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t hkMemoryRouter_s_memoryRouter;

class ChunkAllocator
{
public:
    virtual void unknown000();
    virtual int* unknown008(int size);
};

struct ThreadLocalStorage
{
    uint8_t unknown000[0x58];
    ChunkAllocator* unknown058;
};

int* hkAllocateChunk_f(int numberOfObjects, int cl)
{
    ThreadLocalStorage* storage = (ThreadLocalStorage*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return storage->unknown058->unknown008(numberOfObjects * 4);
}
}   // namespace f4m_1418fe850

// @f4 0x1418fe870
// hkAllocateChunk<hknpSpaceSplitterData>   hkmemoryrouter.h:320
namespace f4m_1418fe880 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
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
    hkMemoryAllocator* m_heap;   // 58
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
struct hknpSpaceSplitterData { uint8_t m_data[0x200]; };
template <typename T>
T* hkAllocateChunk(int numberOfObjects, int cl) {
    (void)cl;
    return static_cast<T*>(hkMemoryRouter::getInstance().heap().blockAlloc(numberOfObjects * static_cast<int>(sizeof(T))));
}

// src: PC_PDB_2019 0x1418fe880
template hknpSpaceSplitterData* hkAllocateChunk<hknpSpaceSplitterData>(int numberOfObjects, int cl);
}   // namespace f4m_1418fe880

// @f4 0x1418fe8a0
// hkAllocateStack<hkHandle<unsigned short,65535,hkTaskGraph::TaskIdDiscriminant> >   hkmemoryrouter.h:372
namespace f4m_1418fe8b0 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1418fe8b0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_1418fe8b0 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc_1418fe8b0* self, int size);

void* hkAllocateStack_f(int n, const char*) {
    StackAlloc_1418fe8b0* s = reinterpret_cast<StackAlloc_1418fe8b0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 2 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace f4m_1418fe8b0

// @f4 0x1418fe8f0
// hkDeallocateChunk<unsigned int>   hkmemoryrouter.h:327
namespace f4m_1418fe900 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

class Allocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(int* address, uint32_t size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    Allocator* allocator;
};

void hkDeallocateChunk_f(int* address, int count, int alignment)
{
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Allocator* allocator = data->allocator;
    allocator->unknown010(address, count * 4);
}
}   // namespace f4m_1418fe900

// @f4 0x1418fe930
// hkDeallocateChunk<hknpSpaceSplitterData>   hkmemoryrouter.h:327
namespace f4m_1418fe940 {
extern DWORD hkMemoryRouter_s_memoryRouter;

struct ThreadState_1418fe940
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
    void* table;   
};

struct Vtable_1418fe940
{
    void* unk00;
    void* unk08;
    void (*handler)(void* table, void* arg, uint32_t size);
};

void hkDeallocateChunk_2(void* arg, uint32_t index)
{
    ThreadState_1418fe940* state = (ThreadState_1418fe940*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    uint32_t size = index << 9;
    Vtable_1418fe940* vtable = *(Vtable_1418fe940**)state->table;
    vtable->handler(state->table, arg, size);
}
}   // namespace f4m_1418fe940

// @f4 0x1418fe970
// hkDeallocateStack<hkHandle<unsigned short,65535,hkTaskGraph::TaskIdDiscriminant> >   hkmemoryrouter.h:385
namespace f4m_1418fe980 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1418fe980)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_1418fe980 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc_1418fe980* self, void* ptr, int size);

void hkDeallocateStack_f(void* ptr, int n) {
    int sz = (n * 2 + 0x7f) & ~0x7f;
    StackAlloc_1418fe980* s = reinterpret_cast<StackAlloc_1418fe980*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace f4m_1418fe980

// @f4 0x1418fea70
// hkLocalArray<hkHandle<unsigned short,65535,hkTaskGraph::TaskIdDiscriminant> >::hkLocalArray<hkHandle<unsigned short,65535,hkTaskGraph::TaskIdDiscriminant> >   hklocalarray.h:35
namespace f4m_1418fea80 {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);

struct hkLifoAllocator_1418fea80 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkLocalArray_1418fea80 {
    uint16_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    uint16_t* m_localMemory;
    int32_t m_initialCapacity;

    hkLocalArray_1418fea80(int32_t capacity);
};

// Constructs a Havok LIFO-backed local array with the requested initial capacity.
// src: PC_PDB_2019 0x1418fea80
hkLocalArray_1418fea80::hkLocalArray_1418fea80(int32_t capacity)
    : m_data(nullptr)
    , m_size(0)
    , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
    , m_initialCapacity(capacity)
{
    uint16_t* mem = nullptr;
    if (capacity != 0) {
        hkLifoAllocator_1418fea80* lifo = static_cast<hkLifoAllocator_1418fea80*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(uint16_t))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<uint16_t*>(cur);
        } else {
            mem = static_cast<uint16_t*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
    }
    m_data = mem;
    m_localMemory = mem;
    m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1418fea80

// @f4 0x1418feb30
// hkArray<hknpIdxRange,hkContainerHeapAllocator>::~hkArray<hknpIdxRange,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1418feb40 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418feb40)

struct hkMemoryAllocator_1418feb40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418feb40 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418feb40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418feb40*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418feb40<Elem_1418feb40>;
}   // namespace f4m_1418feb40

// @f4 0x1418feb90
// hkArray<hknpSolverSchedulerTask,hkContainerHeapAllocator>::~hkArray<hknpSolverSchedulerTask,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1418feba0 {
// src: PC_PDB_2019 0x1418feba0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hknpSolver
{
	struct SolverTask
	{
		virtual ~SolverTask();

		char m_pad[40];
	};
}

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x1418feba0
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<hknpSolver::SolverTask, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace f4m_1418feba0

// @f4 0x1418fec50
// hkLocalArray<hkHandle<unsigned short,65535,hkTaskGraph::TaskIdDiscriminant> >::~hkLocalArray<hkHandle<unsigned short,65535,hkTaskGraph::TaskIdDiscriminant> >   hklocalarray.h:54
namespace f4m_1418fec60 {
template <typename T> class hkLocalArray;

class hkLifoAllocator
{
protected:
    void slowBlockFree(void* block, int numBytes);
    template <typename T> friend class hkLocalArray;
public:
    char pad[0x10];
    int slabSize;               // 0x10
    int pad14;
    char* current;              // 0x18
    char* end;                  // 0x20
    char* firstNonLifoEnd;      // 0x28
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

namespace hkTaskGraph { struct TaskIdDiscriminant; }

template <typename T, T N, typename D>
struct hkHandle
{
    T m_value;
};

template <typename T>
class hkLocalArray
{
public:
    ~hkLocalArray();

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
    T* m_localMemory;           // 0x10
    int m_initialCapacity;      // 0x18
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

// src: PC_PDB_2019 0x1418fec60
template <>
hkLocalArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> >::~hkLocalArray()
{
    hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>* local = m_localMemory;
    if (local == m_data)
        m_size = 0;
    int bytes = (m_initialCapacity * (int)sizeof(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>) + 127) & 0xffffff80;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (bytes + 15) & 0xfffffff0;
    if (bytes > allocator->slabSize || (char*)local + aligned != allocator->current || allocator->firstNonLifoEnd == (char*)local)
        allocator->slowBlockFree(local, aligned);
    else
        allocator->current = (char*)local;
    int flags = m_capacityAndFlags;
    m_size = 0;
    if (flags >= 0)
    {
        hkMemoryAllocator& container = hkContainerHeapAllocator_s_alloc;
        container.bufFree(m_data, (flags & 0x3fffffff) * (int)sizeof(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1418fec60

// @f4 0x1418fed10
// hknpGrid<hknpIdxRange>::~hknpGrid<hknpIdxRange>
namespace f4m_1418fed20 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
struct hknpIdxRange { int m_start; int m_numElements; };
template <class T>
class hknpGrid {
public:
    ~hknpGrid();
    hkArray<T, hkContainerHeapAllocator> m_entries;   // 00
};

// src: PC_PDB_2019 0x1418fed20
template <>
hknpGrid<hknpIdxRange>::~hknpGrid() {
}
}   // namespace f4m_1418fed20

// @f4 0x1418fed70
// hknpSolverStepInfo::operator new   hknpsolverstepinfo.h:43
namespace f4m_1418fed80 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpSolverStepInfo_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xd0));
  return;
}
}   // namespace f4m_1418fed80

// @f4 0x1418feda0
// hknpSolverStepInfo::operator delete   hknpsolverstepinfo.h:43
namespace f4m_1418fedb0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpSolverStepInfo_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0xd0));
  }
  return;
}
}   // namespace f4m_1418fedb0

// @f4 0x1418fede0
// hknpSolverTask::operator delete   hknpsolvertask.h:44
namespace f4m_1418fedf0 {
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

void hknpSolverTask_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418fedf0

// @f4 0x1418feea0
// hknpSolverTask::`scalar deleting destructor'
namespace f4m_1418feeb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpSolverTask_dtor(void* self);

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

hkObj* target_1418feeb0(hkObj* self, uint32_t flags) {
    hknpSolverTask_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418feeb0

// @f4 0x1418fef00
// hkArrayBase<hknpIdxRange>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1418fef10 {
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
}   // namespace f4m_1418fef10

// @f4 0x1418fef60
// hkArrayBase<hknpSolverSchedulerTask>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1418fef70 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x1418fef70
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkTask : public hkReferencedObject
{
};

class hknpSolverSchedulerTask : public hkTask
{
public:
    virtual ~hknpSolverSchedulerTask();

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

template void hkArrayBase<hknpSolverSchedulerTask>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_1418fef70

// @f4 0x1418ff010
// hkArrayBase<hknpIdxRange>::_reserve   hkarray.inl:76
namespace f4m_1418ff020 {
struct HashSlot_1418f6390;
struct HashTable_1418f6390;

struct HashSlot_1418ff020
{
    uint32_t value;
};

struct HashTable_1418ff020
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1418f6390*,void*,HashTable_1418f6390*,int,int);

HashSlot_1418ff020* hkArrayBase_reserve(HashTable_1418ff020* table, HashSlot_1418ff020* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1418f6390*)slot, key, (HashTable_1418f6390*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418ff020

// @f4 0x1418ff060
// hkArrayBase<hknpSolverSchedulerTask>::_reserve   hkarray.inl:76
namespace f4m_1418ff070 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hknpSolverSchedulerTask { public: uint64_t m_data[6]; };

// src: PC_PDB_2019 0x1418ff070
template <>
hkResult hkArrayBase<hknpSolverSchedulerTask>::_reserve(hkMemoryAllocator& alloc, int n) {
    const int cap = getCapacity();
    if (cap < n) {
        int cc = (n < 2 * cap) ? 2 * cap : n;
        return hkArrayUtil::_reserve(alloc, this, cc, sizeof(hknpSolverSchedulerTask));
    }
    return hkResult(0);
}
}   // namespace f4m_1418ff070

// @f4 0x1418ff0b0
// hkArrayBase<hkHandle<unsigned short,65535,hkTaskGraph::TaskIdDiscriminant> >::_setSize   hkarray.inl:319
namespace f4m_1418ff0c0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // src: PC_PDB_2019 0x1418ff0c0
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkTaskGraph
{
public:
    struct TaskIdDiscriminant;
};

typedef hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> TaskId;

template void hkArrayBase<TaskId>::_setSize(hkMemoryAllocator& alloc, int n, TaskId const& fill);
}   // namespace f4m_1418ff0c0

// @f4 0x1418ff140
// hkArrayBase<hknpIdxRange>::_setSize   hkarray.inl:310
namespace f4m_1418ff150 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1418ff150 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418ff150
template <>
void hkArrayBase<Elem_1418ff150>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1418ff150)));
    }
    m_size = n;
}
}   // namespace f4m_1418ff150

// @f4 0x1418ff1d0
// hkArrayBase<hknpSolverSchedulerTask>::clear   hkarray.inl:90
namespace f4m_1418ff1e0 {
struct Element_1418ff1e0 {
    virtual void unk00(int flags);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct ElementArray_1418ff1e0 {
    Element_1418ff1e0* data;   
    uint32_t size;             
    uint32_t capacity;         
};

void hkArrayBase_clear(ElementArray_1418ff1e0* array)
{
    Element_1418ff1e0* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        items[index].unk00(0);
    }
    array->size = 0;
}
}   // namespace f4m_1418ff1e0

// @f4 0x1418ff240
// hkArray<hknpIdxRange,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418ff250 {
struct hknpIdxRange {
    uint32_t m_a;
    uint32_t m_b;
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator {
    struct Allocator : hkMemoryAllocator {
        virtual void* blockAlloc(int numBytes);
    };

    static hkMemoryAllocator& get(const void*);
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*) {
    return hkContainerHeapAllocator_s_alloc;
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1418ff250
template <>
void hkArray<hknpIdxRange, hkContainerHeapAllocator>::clearAndDeallocate() {
    static const int CAPACITY_MASK = 0x3FFFFFFF;
    static const int DONT_DEALLOCATE_FLAG = static_cast<int>(0x80000000);

    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
        hkContainerHeapAllocator::get(this).bufFree(
            m_data,
            (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hknpIdxRange)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1418ff250

// @f4 0x1418ff2a0
// hkArray<hknpSolverSchedulerTask,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418ff2b0 {
// src: PC_PDB_2019 0x1418ff2b0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hknpSolver
{
	struct SolverTaskB
	{
		virtual ~SolverTaskB();

		char m_pad[40];
	};
}

template <typename T, typename A>
class hkArrayOutB
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOutB();
};

// src: PC_PDB_2019 0x1418ff2b0
template <typename T, typename A>
hkArrayOutB<T, A>::~hkArrayOutB()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOutB<hknpSolver::SolverTaskB, hkContainerHeapAllocator>::~hkArrayOutB();
}   // namespace f4m_1418ff2b0

// @f4 0x1418ff3c0
// hkArray<hknpSolverSchedulerTask,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_1418ff3d0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_1418ff3d0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_1418ff3d0 {
    uint8_t unk00[48];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1418ff3d0
template <>
hkResult hkArray<Elem_1418ff3d0, Alloc_1418ff3d0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1418ff3d0::get(), this, newCap, static_cast<int>(sizeof(Elem_1418ff3d0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1418ff3d0

// @f4 0x1418ff450
// hkArray<hkHandle<unsigned short,65535,hkTaskGraph::TaskIdDiscriminant>,hkContainerHeapAllocator>::setSize   hkarray.h:349
namespace f4m_1418ff460 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkTaskGraph
{
public:
    struct TaskIdDiscriminant;
};

typedef hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> TaskId;

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1418ff460
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<TaskId, hkContainerHeapAllocator>::setSize(int n, TaskId const& fill);
}   // namespace f4m_1418ff460

// @f4 0x1418ff4f0
// hkArray<hknpIdxRange,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_1418ff500 {
class hkMemoryAllocator;
extern char hkContainerHeapAllocator_s_alloc[];   // hkContainerHeapAllocator::s_alloc
struct hkResult {
    hkResult() {}
    int m_enum;
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqCapacity, int sizeElem);
};
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc); }
};
struct hknpIdxRange {
    int m_start;
    int m_numElements;
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void reserve(int n) {
        const int capacity = this->getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
    }
    void setSize(int size);
};

// src: PC_PDB_2019 0x1418ff500
template <>
void hkArray<hknpIdxRange, hkContainerHeapAllocator>::setSize(int size) {
    reserve(size);
    m_size = size;
}
}   // namespace f4m_1418ff500

// @f4 0x1418ff550
// hknpGrid<hknpIdxRange>::setSize   hknpgrid.inl:29
namespace f4m_1418ff560 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct hkResult
{
    hkResult(int result) : m_result(result) {}
    int m_result;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

template <class T>
class hkArrayBase
{
protected:
    enum { CAPACITY_MASK = 0x3fffffff };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int size)
    {
        const int capacity = m_capacityAndFlags & CAPACITY_MASK;
        if (capacity < size)
        {
            const int doubledCapacity = capacity * 2;
            hkArrayUtil::_reserve(Allocator::get(), this, size < doubledCapacity ? doubledCapacity : size, sizeof(T));
        }
        m_size = size;
    }

    int getSize() const { return m_size; }
    T& operator[](int index) { return m_data[index]; }
};

struct hknpIdxRange
{
    int m_start;
    int m_count;

    void clear()
    {
        m_start = -1;
        m_count = 0;
    }
};

template <class T>
class hknpGrid
{
public:
    void setSize(int size);

private:
    hkArray<T, hkContainerHeapAllocator> m_entries;
};

// src: PC_PDB_2019 0x1418ff560
template <>
void hknpGrid<hknpIdxRange>::setSize(int size)
{
    m_entries.setSize(size);
    for (int index = 0; index < m_entries.getSize(); ++index)
        m_entries[index].clear();
}
}   // namespace f4m_1418ff560
