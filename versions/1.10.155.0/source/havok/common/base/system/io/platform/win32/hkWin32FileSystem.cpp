#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>

// @f4 0x1416dcfd0
// hkWin32FileSystem::openReader   hkwin32filesystem.cpp:126
namespace f4m_1416dcfe0 {
struct Data_1416dcfe0 {
    void* payload;                    
    uint32_t unk08;                   
    int32_t code;                     
    uint8_t unk10[0x80];              
};

struct Context_1416dcfe0;
struct Object_1416dcfe0;

struct Container_1416dcfe0 {
    Object_1416dcfe0* object;         
};

class Manager_1416dcfe0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* data, uint32_t code);
};

extern Manager_1416dcfe0 hkContainerTempAllocator_s_alloc;

void hkStringBuf_ctor(Data_1416dcfe0* data, void* source);
void s_convertFileNameToNative_f(Data_1416dcfe0* data);
void* hkStdioStreamReader_open(void* ptr);
Object_1416dcfe0* hkFileSystem_handleFlags(Context_1416dcfe0* context, void* allocated, uint32_t flags);

Container_1416dcfe0* hkWin32FileSystem_openReader(Context_1416dcfe0* context, Container_1416dcfe0* container, void* source, uint32_t flags)
{
    Data_1416dcfe0 data;
    hkStringBuf_ctor(&data, source);
    s_convertFileNameToNative_f(&data);
    Object_1416dcfe0* object = hkFileSystem_handleFlags(context, hkStdioStreamReader_open(data.payload), flags & 0xFFFFFFFEu);
    int32_t code = data.code;
    data.unk08 = 0;
    container->object = object;
    if (code >= 0)
    {
        Manager_1416dcfe0* manager = &hkContainerTempAllocator_s_alloc;
        manager->unk20(data.payload, static_cast<uint32_t>(code) & 0x3fffffffu);
    }
    return container;
}
}   // namespace f4m_1416dcfe0

// @f4 0x1416dd120
// hkWin32FileSystem::remove   hkwin32filesystem.cpp:144
namespace f4m_1416dd130 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct StackObj20
{
    void* m0;
    int m8;
    int mc;
};

struct StackObj30
{
    void* m0;
    int m8;
    int mc;
    char m10[0x80];
};

extern "C" unsigned char hkContainerTempAllocator_s_alloc[];
extern "C" void hkStringBuf_ctor(void*);
extern "C" void s_convertFileNameToNative_f(void*);
extern "C" Object* hkUtf8_WideFromUtf8_ctor(void*, void*);
extern "C" __declspec(dllimport) int __stdcall DeleteFileW(void*);

int hkWin32FileSystem_remove()
{
    StackObj30 sb;
    StackObj20 wide;
    hkStringBuf_ctor(&sb);
    s_convertFileNameToNative_f(&sb);
    Object* result3 = hkUtf8_WideFromUtf8_ctor(&wide, sb.m0);
    int result4 = DeleteFileW(result3->m0);
    wide.m8 = 0;
    int result5 = result4 == 0;
    if (wide.mc >= 0)
    {
        ((Object2*)hkContainerTempAllocator_s_alloc)->vf4(wide.m0, (wide.mc & 0x3fffffff) + (wide.mc & 0x3fffffff));
    }
    wide.m0 = 0;
    wide.mc = (int32_t)0x80000000;
    sb.m8 = 0;
    if (sb.mc >= 0)
    {
        ((Object2*)hkContainerTempAllocator_s_alloc)->vf4(sb.m0, sb.mc & 0x3fffffff);
    }
    return result5;
}
}   // namespace f4m_1416dd130

// @f4 0x1416dd1e0
// hkWin32FileSystem::mkdir   hkwin32filesystem.cpp:149
namespace f4m_1416dd1f0 {
struct StackObj20
{
    void* m0;
    int m8;
    int mc;
};

struct StackObj30
{
    void* m0;
    int m8;
    int mc;
    char m10[0x80];
};

struct Object;
struct Object2;

struct Object
{
    void* m0;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkContainerTempAllocator_s_alloc[];
extern "C" __declspec(dllimport) int __stdcall CreateDirectoryW(void*, int);
void s_convertFileNameToNative_f(void*);
void hkStringBuf_ctor(void*);
Object* hkUtf8_WideFromUtf8_ctor(void*, void*);

int hkWin32FileSystem_mkdir()
{
    StackObj30 tmp;
    StackObj20 tmp2;
    hkStringBuf_ctor(&tmp);
    s_convertFileNameToNative_f(&tmp);
    Object* result3 = hkUtf8_WideFromUtf8_ctor(&tmp2, tmp.m0);
    int result4 = CreateDirectoryW(result3->m0, 0) == 0;
    tmp2.m8 = 0;
    if (tmp2.mc >= 0)
    {
        ((Object2*)hkContainerTempAllocator_s_alloc)->vf4(tmp2.m0, (tmp2.mc & 0x3fffffff) + (tmp2.mc & 0x3fffffff));
    }
    tmp2.m0 = 0;
    tmp2.mc = 0x80000000;
    tmp.m8 = 0;
    if (tmp.mc >= 0)
    {
        ((Object2*)hkContainerTempAllocator_s_alloc)->vf4(tmp.m0, tmp.mc & 0x3fffffff);
    }
    return result4;
}
}   // namespace f4m_1416dd1f0

// @f4 0x1416dd510
// hkWin32FileSystem::createIterator   hkwin32filesystem.cpp:265
namespace f4m_1416dd520 {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern const char DAT_142dc0df0;
extern "C" void* (*imp_TlsGetValue)(uint32_t index);

struct ThreadContext_1416dd520 {
    uint8_t unk00[0x58];
    void* allocator;
};

struct AllocatorVtable_1416dd520 {
    void* unk00;
    void* (*unk08)(void* allocator, uint32_t size);
};

struct Allocator_1416dd520 {
    AllocatorVtable_1416dd520* vtable;
};

struct Win32Impl_1416dd520 {
    void* vtable;
    uint32_t status;
    uint8_t unk0c[4];
    void* owner;
    void* unk18;
    void* unk20;
    void* unk28;
};

void hkStringPtr_ctor(void* dest, const void* source);

void* hkWin32FileSystem_createIterator(void* owner, Win32Impl_1416dd520** out, const void* source1, const void* source2)
{
    ThreadContext_1416dd520* context = (ThreadContext_1416dd520*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Allocator_1416dd520* allocator = (Allocator_1416dd520*)context->allocator;
    Win32Impl_1416dd520* impl = (Win32Impl_1416dd520*)allocator->vtable->unk08(allocator, 0x30);

    if (impl)
    {
        impl->status = 0xffff0001;
        impl->vtable = (void*)&DAT_142dc0df0;
        impl->owner = owner;
        hkStringPtr_ctor(&impl->unk18, source1);
        hkStringPtr_ctor(&impl->unk20, source2);
        impl->unk28 = 0;
        *out = impl;
    }
    else
    {
        *out = 0;
    }

    return out;
}
}   // namespace f4m_1416dd520

// @f4 0x1416dd5c0
// s_convertFileNameToNative   hkwin32filesystem.cpp:85
namespace f4m_1416dd5d0 {
void hkStringBuf_replace(void*, unsigned char, unsigned char, int);

void s_convertFileNameToNative_f(void* apArg1)
{
    hkStringBuf_replace(apArg1, 0x2f, 0x5c, 1);
}
}   // namespace f4m_1416dd5d0

// @f4 0x1416dd5e0
// s_combineHiLoDwords   hkwin32filesystem.cpp:102
namespace f4m_1416dd5f0 {
uint64_t s_combineHiLoDwords_f(uint32_t high, uint32_t low)
{
    return ((uint64_t)high << 32) + low;
}
}   // namespace f4m_1416dd5f0

// @f4 0x1416dd600
// s_convertWindowsFiletimeToUnixTime   hkwin32filesystem.cpp:107
namespace f4m_1416dd610 {
uint64_t s_convertWindowsFiletimeToUnixTime_f(uint32_t high, uint32_t low)
{
    uint64_t value = ((uint64_t)high << 32) + 0xfe624e212ac18000ull + low;
    return value * 100;
}
}   // namespace f4m_1416dd610

// @f4 0x1416dd7f0
// `anonymous namespace'::Win32Impl::Win32Impl   hkwin32filesystem.cpp:206
namespace f4m_1416dd800 {
extern uint8_t DAT_142dc0df0[];
extern void hkStringPtr_ctor(uint64_t, uint64_t);

uint64_t * Win32Impl_ctor(uint64_t *argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  argument1[2] = argument2;
  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142dc0df0);
  hkStringPtr_ctor((uint64_t)(argument1 + 3), (uint64_t)(argument3));
  hkStringPtr_ctor((uint64_t)(argument1 + 4), (uint64_t)(argument4));
  argument1[5] = 0;
  return argument1;
}
}   // namespace f4m_1416dd800

// @f4 0x1416dd850
// hkArray<wchar_t,hkContainerTempAllocator>::~hkArray<wchar_t,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_1416dd860 {
// src: PC_PDB_2019 0x1416dd860
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;


template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1416dd860
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1416dd860
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<wchar_t, hkContainerTempAllocator>::~hkArray();
}   // namespace f4m_1416dd860

// @f4 0x1416dd8d0
// hkUtf8::Utf8FromWide::~Utf8FromWide
namespace f4m_1416dd8e0 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 hkContainerTempAllocator_s_alloc;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkUtf8_Utf8FromWide_dtor(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1416dd8e0

// @f4 0x1416dd930
// hkUtf8::WideFromUtf8::~WideFromUtf8
namespace f4m_1416dd940 {
// src: PC_PDB_2019 0x1416dd940
class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

namespace hkUtf8
{
	class WideFromUtf8
	{
	public:
		void* m_data;
		int m_size;
		int m_capacityAndFlags;

		~WideFromUtf8();
	};
}

hkUtf8::WideFromUtf8::~WideFromUtf8()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1416dd940

// @f4 0x1416dd990
// `anonymous namespace'::Win32Impl::~Win32Impl   hkwin32filesystem.cpp:250
namespace f4m_1416dd9a0 {
struct Object_1416dd9a0
{
    const void* vtable;      
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint64_t unk20;          
    void* handle;            
};

extern const char DAT_142dc0df0;
extern const char DAT_142c4a7c0;
extern void (*imp_FindClose)(void* handle);

void hkStringPtr_dtor(void* object);

void Win32Impl_dtor(Object_1416dd9a0* object)
{
    object->vtable = &DAT_142dc0df0;

    void* handle = object->handle;
    if (handle != 0 && handle != INVALID_HANDLE_VALUE)
        imp_FindClose(handle);

    hkStringPtr_dtor(&object->unk20);
    hkStringPtr_dtor(&object->unk18);

    object->vtable = &DAT_142c4a7c0;
}
}   // namespace f4m_1416dd9a0

// @f4 0x1416dd9e0
// hkFileSystem::Iterator::Impl::operator new   hkfilesystem.h:180
namespace f4m_1416dd9f0 {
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

void Iterator_Impl_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1416dd9f0

// @f4 0x1416dda10
// hkFileSystem::Iterator::Impl::operator delete   hkfilesystem.h:180
namespace f4m_1416dda20 {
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

void Iterator_Impl_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1416dda20

// @f4 0x1416dda90
// hkFileSystem::Iterator::Impl::`scalar deleting destructor'
namespace f4m_1416ddaa0 {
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

hkObj* target_1416ddaa0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1416ddaa0

// @f4 0x1416ddaf0
// `anonymous namespace'::Win32Impl::`scalar deleting destructor'
namespace f4m_1416ddb00 {
extern "C" __declspec(dllimport) int __stdcall FindClose(void*);extern void* DAT_142dc0df0[];struct Part{void* field0;void hkStringPtr_dtor();};
extern unsigned hkMemoryRouter_s_memoryRouter;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void v0();virtual void v1();virtual void Notify(void*,unsigned);};struct ThreadData{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;Callback* callback;};extern void* DAT_142c4a7c0[];struct Owner{void* vtable;unsigned short field08,size;unsigned field0c;void* field10;Part a;Part b;void* handle;Owner* Win32Impl_scalar_deleting_destructor(unsigned);};Owner* Owner::Win32Impl_scalar_deleting_destructor(unsigned flags){vtable=DAT_142dc0df0;if((size_t)handle-1<=(size_t)-3)FindClose(handle);b.hkStringPtr_dtor();a.hkStringPtr_dtor();vtable=DAT_142c4a7c0;if(flags&1){unsigned bytes=size==0xffff?0x30:size;ThreadData* thread=(ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);thread->callback->Notify(this,bytes);}return this;}
}   // namespace f4m_1416ddb00

// @f4 0x1416ddb80
// hkArrayBase<wchar_t>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1416ddb90 {
typedef unsigned short Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, unsigned);
};
struct Array
{
    Element* data;
    int count;
    unsigned capacity;
    void hkArrayBase_clearAndDeallocate(Allocator* allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate(Allocator* allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator->ReturnMemory(data, (capacity & 0x3fffffff) * 2);
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1416ddb90

// @f4 0x1416ddee0
// hkArray<wchar_t,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1416ddef0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerTempAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerTempAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 2);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1416ddef0
