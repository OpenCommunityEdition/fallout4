#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141a8f890
// hkStatisticsProcess::create   hkstatisticsprocess.cpp:25
namespace f4m_141a8f8a0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t hkStatisticsProcess_ctor(uint64_t, uint64_t);

int64_t hkStatisticsProcess_create(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x70));
  if (value1 != 0) {
    value1 = hkStatisticsProcess_ctor((uint64_t)(value1), (uint64_t)(argument1));
    if (value1 != 0) {
      return value1 + 0x10;
    }
  }
  return 0;
}
}   // namespace f4m_141a8f8a0

// @f4 0x141a8f8f0
// hkStatisticsProcess::registerProcess   hkstatisticsprocess.cpp:30
namespace f4m_141a8f900 {
extern int hkStatisticsProcess_m_tag;
extern void* hkSingleton_s_instance;
int hkProcessFactory_registerProcess(void*, const char*, void (*)());
void hkStatisticsProcess_create();

void hkStatisticsProcess_registerProcess()
{
    hkStatisticsProcess_m_tag = hkProcessFactory_registerProcess(hkSingleton_s_instance, "Statistics", hkStatisticsProcess_create);
}
}   // namespace f4m_141a8f900

// @f4 0x141a905f0
// hkMonitorStreamStringMap::~hkMonitorStreamStringMap
namespace f4m_141a90600 {
// src: PC_PDB_2019 0x141a90600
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

struct Elem_141a90600
{
public:
	char m_head[8];
	hkStringPtr m_member;

	~Elem_141a90600() {}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141a90600
template <typename T, typename A>
hkArray<T, A>::~hkArray()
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

template hkArray<Elem_141a90600, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141a90600

// @f4 0x141a90850
// hkStatisticsProcess::`scalar deleting destructor'
namespace f4m_141a90860 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkStatisticsProcess_dtor(void* self);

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

hkObj* target_141a90860(hkObj* self, uint32_t flags) {
    hkStatisticsProcess_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a90860
