#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141e077d0
// cleanupLoadedObjecthknpVehicleDataWheelComponentParams   hknpvehicledatareflection.cpp:77
namespace f4m_141e077e0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpVehicleDataWheelComponentParams_f() {
}
}   // namespace f4m_141e077e0

// @f4 0x141e077e0
// finishLoadedObjecthknpVehicleData   hknpvehicledatareflection.cpp:164
namespace f4m_141e077f0 {
extern uint8_t DAT_142e89f08[];
extern uint8_t DAT_142e92d50[];

void finishLoadedObjecthknpVehicleData_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e92d50);
    argument1[0x16] = reinterpret_cast<uint64_t>(DAT_142e89f08);
  }
  return;
}
}   // namespace f4m_141e077f0

// @f4 0x141e07810
// cleanupLoadedObjecthknpVehicleData   hknpvehicledatareflection.cpp:170
namespace f4m_141e07820 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpVehicleData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e07820

// @f4 0x141e07820
// getVtablehknpVehicleData   hknpvehicledatareflection.cpp:174
namespace f4m_141e07830 {
extern unsigned char DAT_142e92d50[];

void* getVtablehknpVehicleData_f()
{
    return DAT_142e92d50;
}
}   // namespace f4m_141e07830

// @f4 0x141e07830
// hkArrayUtil::destruct<signed char>   hkarrayutil.inl:61
namespace f4m_141e07840 {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct() {
}
}   // namespace f4m_141e07840

// @f4 0x141e07840
// hkArrayUtil::destruct<hknpVehicleData::WheelComponentParams>   hkarrayutil.inl:66
namespace f4m_141e07850 {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_2() {
}
}   // namespace f4m_141e07850

// @f4 0x141e07850
// hkArray<signed char,hkContainerHeapAllocator>::hkArray<signed char,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141e07860 {
struct Obj_141e07860
{
    void* hkArray_ctor();
};

void* Obj_141e07860::hkArray_ctor()
{
    return this;
}
}   // namespace f4m_141e07860

// @f4 0x141e07860
// hkArray<hknpVehicleData::WheelComponentParams,hkContainerHeapAllocator>::hkArray<hknpVehicleData::WheelComponentParams,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141e07870 {
struct Obj_141e07870
{
    void* hkArray_ctor_2();
};

void* Obj_141e07870::hkArray_ctor_2()
{
    return this;
}
}   // namespace f4m_141e07870

// @f4 0x141e07870
// hkArrayBase<signed char>::hkArrayBase<signed char>   hkarray.h:291
namespace f4m_141e07880 {
struct Obj_141e07880
{
    void* hkArrayBase_ctor();
};

void* Obj_141e07880::hkArrayBase_ctor()
{
    return this;
}
}   // namespace f4m_141e07880

// @f4 0x141e07880
// hkArrayBase<hknpVehicleData::WheelComponentParams>::hkArrayBase<hknpVehicleData::WheelComponentParams>   hkarray.h:291
namespace f4m_141e07890 {
struct Obj_141e07890
{
    void* hkArrayBase_ctor_2();
};

void* Obj_141e07890::hkArrayBase_ctor_2()
{
    return this;
}
}   // namespace f4m_141e07890

// @f4 0x141e07890
// hknpVehicleData::hknpVehicleData   hknpvehicledata.h:82
namespace f4m_141e078a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xa8];
    void* mb0; // +0xb0
};

extern unsigned char DAT_142e89f08[];
extern unsigned char DAT_142e92d50[];

Object* hknpVehicleData_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e92d50;
    apArg1->mb0 = DAT_142e89f08;
    return apArg1;
}
}   // namespace f4m_141e078a0

// @f4 0x141e078b0
// hkArray<signed char,hkContainerHeapAllocator>::~hkArray<signed char,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e078c0 {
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

extern Allocator_1416dd8e0 hkContainerHeapAllocator_s_alloc;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArray_dtor(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141e078c0

// @f4 0x141e07910
// hkArray<hknpVehicleData::WheelComponentParams,hkContainerHeapAllocator>::~hkArray<hknpVehicleData::WheelComponentParams,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e07920 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e07920)

struct hkMemoryAllocator_141e07920 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141e07920 {
    uint64_t f[5];
};

template <typename T>
struct hkArray_141e07920 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141e07920() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e07920*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e07920<Elem_141e07920>;
}   // namespace f4m_141e07920

// @f4 0x141e07a60
// hknpVehicleData::operator delete   hknpvehicledata.h:75
namespace f4m_141e07a70 {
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

void hknpVehicleData_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e07a70

// @f4 0x141e07ab0
// hknpVehicleData::`scalar deleting destructor'
namespace f4m_141e07ac0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpVehicleData_dtor(void* self);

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

hkObj* target_141e07ac0(hkObj* self, uint32_t flags) {
    hknpVehicleData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x1b0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e07ac0

// @f4 0x141e07b10
// hkArrayBase<signed char>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e07b20 {
// src: PC_PDB_2019 0x141e07b20
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct FlagByte_141e07b20
{
	char m_pad[1];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<FlagByte_141e07b20>;
}   // namespace f4m_141e07b20

// @f4 0x141e07b70
// hkArrayBase<hknpVehicleData::WheelComponentParams>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e07b80 {
class Allocator_141e07b80 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct Buffer_141e07b80 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(Buffer_141e07b80* buffer, Allocator_141e07b80* allocator)
{
    buffer->field08 = 0;
    int32_t count = buffer->count;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 40;
        allocator->unk20(buffer->data, bytes);
    }
    int32_t* countSlot = &buffer->count;
    void** dataSlot = &buffer->data;
    *countSlot = static_cast<int32_t>(0x80000000u);
    *dataSlot = 0;
}
}   // namespace f4m_141e07b80

// @f4 0x141e07be0
// hkArray<signed char,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e07bf0 {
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

extern Allocator_1416dd8e0 hkContainerHeapAllocator_s_alloc;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArray_clearAndDeallocate(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141e07bf0

// @f4 0x141e07c40
// hkArray<hknpVehicleData::WheelComponentParams,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e07c50 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e07c50)

struct hkMemoryAllocator_141e07c50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141e07c50 {
    uint64_t f[5];
};

template <typename T>
struct hkArray_141e07c50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141e07c50() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e07c50*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e07c50<Elem_141e07c50>;
}   // namespace f4m_141e07c50

// @f4 0x142b11d50
// `dynamic initializer for 'hknpVehicleDataClass''   hknpvehicledatareflection.cpp:154
namespace f4m_142b11d60 {
extern unsigned char hknpVehicleDataClass_Members[];
extern unsigned char hknpVehicleData_Default[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpVehicleDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hknpVehicleDataClass()
{
    hkClass_ctor(hknpVehicleDataClass_f, "hknpVehicleData", hkReferencedObjectClass_f, 432, 0, 0, 0, 0, hknpVehicleDataClass_Members, 19, hknpVehicleData_Default, 0, 0, 0);
}
}   // namespace f4m_142b11d60

// @f4 0x142b11dc0
// `dynamic initializer for 'hknpVehicleDataTypeInfo''   hknpvehicledatareflection.cpp:196
namespace f4m_142b11dd0 {
// Havok's description of a serializable class.  src: Havok SDK naming (reasoned from the fields this code fills)
struct hkTypeInfo {
    const char* m_typeName;
    const char* m_scopedName;
    void (*m_finishLoadedObjectFunction)(void* object, int finishing);
    void (*m_cleanupLoadedObjectFunction)(void* object);
    const void* m_vtable;
    size_t m_size;
};

extern hkTypeInfo hknpVehicleDataTypeInfo_f;

void finishLoadedObjecthknpVehicleData_f(void* object, int finishing);
void cleanupLoadedObjecthknpVehicleData_f(void* object);
const void* getVtablehknpVehicleData_f();

// Start-up construction of the type description of hknpVehicleData.
// src: STRING "hknpVehicleData"
void init_hknpVehicleDataTypeInfo()
{
    const void* vtable = getVtablehknpVehicleData_f();
    hknpVehicleDataTypeInfo_f.m_typeName = "hknpVehicleData";
    hknpVehicleDataTypeInfo_f.m_scopedName = "!hknpVehicleData";
    hknpVehicleDataTypeInfo_f.m_finishLoadedObjectFunction = finishLoadedObjecthknpVehicleData_f;
    hknpVehicleDataTypeInfo_f.m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpVehicleData_f;
    hknpVehicleDataTypeInfo_f.m_vtable = vtable;
    hknpVehicleDataTypeInfo_f.m_size = 0x1B0;
}
}   // namespace f4m_142b11dd0

// @f4 0x142b11e20
// `dynamic initializer for 'hknpVehicleDataWheelComponentParamsClass''   hknpvehicledatareflection.cpp:67
namespace f4m_142b11e30 {
extern unsigned char hknpVehicleData_WheelComponentParamsClass_Members[];
extern unsigned char hknpVehicleDataWheelComponentParamsClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDataWheelComponentParamsClass()
{
    hkClass_ctor(hknpVehicleDataWheelComponentParamsClass_f, "hknpVehicleDataWheelComponentParams", 0, 40, 0, 0, 0, 0, hknpVehicleData_WheelComponentParamsClass_Members, 10, 0, 0, 0, 0);
}
}   // namespace f4m_142b11e30
