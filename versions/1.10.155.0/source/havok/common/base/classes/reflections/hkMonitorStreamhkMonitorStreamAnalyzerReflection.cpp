#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141aa9180
// finishLoadedObjecthkMonitorStreamColorTableColorPair   hkmonitorstreamhkmonitorstreamanalyzerreflection.cpp:75
namespace f4m_141aa9190 {
void hkStringPtr_ctor(void* object);

void finishLoadedObjecthkMonitorStreamColorTableColorPair_f(void* object)
{
    if (object != 0)
        hkStringPtr_ctor(object);
}
}   // namespace f4m_141aa9190

// @f4 0x141aa91a0
// cleanupLoadedObjecthkMonitorStreamColorTableColorPair   hkmonitorstreamhkmonitorstreamanalyzerreflection.cpp:81
namespace f4m_141aa91b0 {
void hkStringPtr_dtor();

void cleanupLoadedObjecthkMonitorStreamColorTableColorPair_f(void)
{
    hkStringPtr_dtor();
    return;
}
}   // namespace f4m_141aa91b0

// @f4 0x141aa91b0
// finishLoadedObjecthkMonitorStreamColorTable   hkmonitorstreamhkmonitorstreamanalyzerreflection.cpp:130
namespace f4m_141aa91c0 {
extern uint8_t DAT_142e06408;

void finishLoadedObjecthkMonitorStreamColorTable_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e06408;
    }
}
}   // namespace f4m_141aa91c0

// @f4 0x141aa91d0
// cleanupLoadedObjecthkMonitorStreamColorTable   hkmonitorstreamhkmonitorstreamanalyzerreflection.cpp:136
namespace f4m_141aa91e0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkMonitorStreamColorTable_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141aa91e0

// @f4 0x141aa91e0
// getVtablehkMonitorStreamColorTable   hkmonitorstreamhkmonitorstreamanalyzerreflection.cpp:140
namespace f4m_141aa91f0 {
extern unsigned char DAT_142e06408[];

void* getVtablehkMonitorStreamColorTable_f()
{
    return DAT_142e06408;
}
}   // namespace f4m_141aa91f0

// @f4 0x141aa91f0
// finishLoadedObjecthkMonitorStreamFrameInfo   hkmonitorstreamhkmonitorstreamanalyzerreflection.cpp:219
namespace f4m_141aa9200 {
extern void hkStringPtr_ctor(void* obj);

void finishLoadedObjecthkMonitorStreamFrameInfo_f(void* obj) {
    if (obj) {
        hkStringPtr_ctor(obj);
    }
}
}   // namespace f4m_141aa9200

// @f4 0x141aa9210
// cleanupLoadedObjecthkMonitorStreamFrameInfo   hkmonitorstreamhkmonitorstreamanalyzerreflection.cpp:225
namespace f4m_141aa9220 {
void hkStringPtr_dtor();

void cleanupLoadedObjecthkMonitorStreamFrameInfo_f(void)
{
    hkStringPtr_dtor();
    return;
}
}   // namespace f4m_141aa9220

// @f4 0x141aa9220
// finishLoadedObjecthkMonitorStreamStringMapStringMap   hkmonitorstreamhkmonitorstreamanalyzerreflection.cpp:271
namespace f4m_141aa9230 {
void hkMonitorStreamStringMap_StringMap_ctor(void* object);

void finishLoadedObjecthkMonitorStreamStringMapStringMap_f(void* object)
{
    if (object != 0)
        hkMonitorStreamStringMap_StringMap_ctor(object);
}
}   // namespace f4m_141aa9230

// @f4 0x141aa9240
// cleanupLoadedObjecthkMonitorStreamStringMapStringMap   hkmonitorstreamhkmonitorstreamanalyzerreflection.cpp:277
namespace f4m_141aa9250 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_dtor(void*);

void cleanupLoadedObjecthkMonitorStreamStringMapStringMap_f(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m8);
}
}   // namespace f4m_141aa9250

// @f4 0x141aa9250
// finishLoadedObjecthkMonitorStreamStringMap   hkmonitorstreamhkmonitorstreamanalyzerreflection.cpp:324
namespace f4m_141aa9260 {
void hkMonitorStreamStringMap_ctor(void* object);

void finishLoadedObjecthkMonitorStreamStringMap_f(void* object)
{
    if (object != 0)
        hkMonitorStreamStringMap_ctor(object);
}
}   // namespace f4m_141aa9260

// @f4 0x141aa9270
// cleanupLoadedObjecthkMonitorStreamStringMap   hkmonitorstreamhkmonitorstreamanalyzerreflection.cpp:330
namespace f4m_141aa9280 {
void hkMonitorStreamStringMap_dtor();

void cleanupLoadedObjecthkMonitorStreamStringMap_f(void)
{
    hkMonitorStreamStringMap_dtor();
    return;
}
}   // namespace f4m_141aa9280

// @f4 0x141aa9280
// hkArrayUtil::destruct<hkMonitorStreamColorTable::ColorPair>   hkarrayutil.inl:66
namespace f4m_141aa9290 {
// src: PC_PDB_2019 0x141aa9290
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkMonitorStreamColorTable
{
	class ColorPair
	{
	public:
		hkStringPtr m_name;
		unsigned __int64 m_rest;
	};

}

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~ColorPair();
}

template void hkArrayUtil::destruct<hkMonitorStreamColorTable::ColorPair>(hkMonitorStreamColorTable::ColorPair* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_141aa9290

// @f4 0x141aa92f0
// hkMonitorStreamColorTable::ColorPair::ColorPair   hkmonitorstreamanalyzer.h:155
namespace f4m_141aa9300 {
void hkStringPtr_ctor(void*);

void* hkMonitorStreamColorTable_ColorPair_ctor(void* apArg1)
{
    hkStringPtr_ctor(apArg1);
    return apArg1;
}
}   // namespace f4m_141aa9300

// @f4 0x141aa9320
// hkMonitorStreamFrameInfo::hkMonitorStreamFrameInfo   hkmonitorstreamanalyzer.h:122
namespace f4m_141aa9330 {
void hkStringPtr_ctor(void*);

void* hkMonitorStreamFrameInfo_ctor(void* apArg1)
{
    hkStringPtr_ctor(apArg1);
    return apArg1;
}
}   // namespace f4m_141aa9330

// @f4 0x141aa94b0
// hkMonitorStreamColorTable::ColorPair::operator delete   hkmonitorstreamanalyzer.h:144
namespace f4m_141aa94c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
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
    uint32_t m_refObjLocalStore;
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
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkMonitorStreamColorTable_ColorPair_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141aa94c0

// @f4 0x141aa94f0
// hkMonitorStreamColorTable::operator delete   hkmonitorstreamanalyzer.h:133
namespace f4m_141aa9500 {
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

void hkMonitorStreamColorTable_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141aa9500

// @f4 0x141aa9540
// hkMonitorStreamStringMap::operator delete   hkmonitorstreamanalyzer.h:25
namespace f4m_141aa9550 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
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
    uint32_t m_refObjLocalStore;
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
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkMonitorStreamStringMap_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141aa9550

// @f4 0x141aa9580
// hkMonitorStreamColorTable::ColorPair::`scalar deleting destructor'
namespace f4m_141aa9590 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkStringPtr_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141aa9590(void* self, uint32_t flags) {
    hkStringPtr_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_141aa9590

// @f4 0x141aa95d0
// hkMonitorStreamColorTable::`scalar deleting destructor'
namespace f4m_141aa95e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMonitorStreamColorTable_dtor(void* self);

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

hkObj* target_141aa95e0(hkObj* self, uint32_t flags) {
    hkMonitorStreamColorTable_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141aa95e0

// @f4 0x141aa9630
// hkMonitorStreamStringMap::`scalar deleting destructor'
namespace f4m_141aa9640 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMonitorStreamStringMap_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141aa9640(void* self, uint32_t flags) {
    hkMonitorStreamStringMap_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_141aa9640

// @f4 0x141aa9680
// hkArrayBase<hkMonitorStreamColorTable::ColorPair>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141aa9690 {
// src: PC_PDB_2019 0x141aa9690
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkMonitorStreamColorTable
{
	struct ColorPair
	{
		hkStringPtr m_name;
		unsigned __int64 m_rest;
	};

	void hknpShapeScalingUtil_ShapePair_dtor(void* apElement);

}

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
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

template class hkArrayBase<hkMonitorStreamColorTable::ColorPair>;
}   // namespace f4m_141aa9690

// @f4 0x141aa9710
// hkArrayBase<hkMonitorStreamColorTable::ColorPair>::clear   hkarray.inl:90
namespace f4m_141aa9720 {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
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
    // src: PC_PDB_2019 0x141aa9720
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkMonitorStreamColorTable
{
    struct ColorPair
    {
        hkStringPtr m_colorName;
        uint32_t    m_color;
    };
}

template void hkArrayBase<hkMonitorStreamColorTable::ColorPair>::clear();
}   // namespace f4m_141aa9720

// @f4 0x142aea1c0
// `dynamic initializer for 'hkMonitorStreamColorTableClass''   hkmonitorstreamhkmonitorstreamanalyzerreflection.cpp:120
namespace f4m_142aea1d0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkMonitorStreamColorTableClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkMonitorStreamColorTableClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkMonitorStreamColorTableClass()
{
    hkClass_ctor(hkMonitorStreamColorTableClass_f, "hkMonitorStreamColorTable", hkReferencedObjectClass_f, 40,
                  0, 0, 0, 0, hkMonitorStreamColorTableClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142aea1d0

// @f4 0x142aea230
// `dynamic initializer for 'hkMonitorStreamColorTableColorPairClass''   hkmonitorstreamhkmonitorstreamanalyzerreflection.cpp:65
namespace f4m_142aea240 {
extern unsigned char hkMonitorStreamColorTable_ColorPairClass_Members[];
extern unsigned char hkMonitorStreamColorTableColorPairClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMonitorStreamColorTableColorPairClass()
{
    hkClass_ctor(hkMonitorStreamColorTableColorPairClass_f, "hkMonitorStreamColorTableColorPair", 0, 16, 0, 0, 0, 0, hkMonitorStreamColorTable_ColorPairClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142aea240

// @f4 0x142aea290
// `dynamic initializer for 'hkMonitorStreamColorTableTypeInfo''   hkmonitorstreamhkmonitorstreamanalyzerreflection.cpp:162
namespace f4m_142aea2a0 {
// Havok's description of a serializable class.  src: Havok SDK naming (reasoned from the fields this code fills)
struct hkTypeInfo {
    const char* m_typeName;
    const char* m_scopedName;
    void (*m_finishLoadedObjectFunction)(void* object, int finishing);
    void (*m_cleanupLoadedObjectFunction)(void* object);
    const void* m_vtable;
    size_t m_size;
};

extern hkTypeInfo hkMonitorStreamColorTableTypeInfo_f;

void finishLoadedObjecthkMonitorStreamColorTable_f(void* object, int finishing);
void cleanupLoadedObjecthkMonitorStreamColorTable_f(void* object);
const void* getVtablehkMonitorStreamColorTable_f();

// Start-up construction of the type description of hkMonitorStreamColorTable.
// src: STRING "hkMonitorStreamColorTable"
void init_hkMonitorStreamColorTableTypeInfo()
{
    const void* vtable = getVtablehkMonitorStreamColorTable_f();
    hkMonitorStreamColorTableTypeInfo_f.m_typeName = "hkMonitorStreamColorTable";
    hkMonitorStreamColorTableTypeInfo_f.m_scopedName = "!hkMonitorStreamColorTable";
    hkMonitorStreamColorTableTypeInfo_f.m_finishLoadedObjectFunction = finishLoadedObjecthkMonitorStreamColorTable_f;
    hkMonitorStreamColorTableTypeInfo_f.m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkMonitorStreamColorTable_f;
    hkMonitorStreamColorTableTypeInfo_f.m_vtable = vtable;
    hkMonitorStreamColorTableTypeInfo_f.m_size = 0x28;
}
}   // namespace f4m_142aea2a0

// @f4 0x142aea2f0
// `dynamic initializer for 'hkMonitorStreamFrameInfoClass''   hkmonitorstreamhkmonitorstreamanalyzerreflection.cpp:209
namespace f4m_142aea300 {
extern unsigned char hkMonitorStreamFrameInfoEnums[];
extern unsigned char hkMonitorStreamFrameInfoClass_Members_f[];
extern unsigned char hkMonitorStreamFrameInfoClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMonitorStreamFrameInfoClass()
{
    hkClass_ctor(hkMonitorStreamFrameInfoClass_f, "hkMonitorStreamFrameInfo", 0, 40, 0, 0, hkMonitorStreamFrameInfoEnums, 1, hkMonitorStreamFrameInfoClass_Members_f, 9, 0, 0, 0, 0);
}
}   // namespace f4m_142aea300

// @f4 0x142aea360
// `dynamic initializer for 'hkMonitorStreamFrameInfoClass_Members''   hkmonitorstreamhkmonitorstreamanalyzerreflection.cpp:188
namespace f4m_142aea370 {
extern uint64_t hkMonitorStreamFrameInfoAbsoluteTimeCounterEnum;
extern uint64_t DAT_143840938;

void init_hkMonitorStreamFrameInfoClass_Members()
{
    DAT_143840938 = hkMonitorStreamFrameInfoAbsoluteTimeCounterEnum;
}
}   // namespace f4m_142aea370

// @f4 0x142aea370
// `dynamic initializer for 'hkMonitorStreamStringMapClass''   hkmonitorstreamhkmonitorstreamanalyzerreflection.cpp:314
namespace f4m_142aea380 {
extern unsigned char hkMonitorStreamStringMapClass_Members[];
extern unsigned char hkMonitorStreamStringMapClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMonitorStreamStringMapClass()
{
    hkClass_ctor(hkMonitorStreamStringMapClass_f, "hkMonitorStreamStringMap", 0, 16, 0, 0, 0, 0, hkMonitorStreamStringMapClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142aea380

// @f4 0x142aea3d0
// `dynamic initializer for 'hkMonitorStreamStringMapStringMapClass''   hkmonitorstreamhkmonitorstreamanalyzerreflection.cpp:261
namespace f4m_142aea3e0 {
extern unsigned char hkMonitorStreamStringMap_StringMapClass_Members[];
extern unsigned char hkMonitorStreamStringMapStringMapClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMonitorStreamStringMapStringMapClass()
{
    hkClass_ctor(hkMonitorStreamStringMapStringMapClass_f, "hkMonitorStreamStringMapStringMap", 0, 16, 0, 0, 0, 0, hkMonitorStreamStringMap_StringMapClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142aea3e0
