#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x141934df0
// hkPlatformObjectWriter::Cache::Cache   hkplatformobjectwriter.cpp:16
namespace f4m_141934e00 {
// src: PC_PDB_2019 0x141934e00 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkReferencedObject
{
public:
    hkReferencedObject() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkReferencedObject();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

struct hkPointerMap_void_const_void_hkContainerHeapAllo_3f5
{
    hkPointerMap_void_const_void_hkContainerHeapAllo_3f5() : unk00(0), unk08(0), unk0C((uint32_t)0xffffffff) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkPointerMap_hkClass_const_int_hkContainerHeapAl_e676
{
    hkPointerMap_hkClass_const_int_hkContainerHeapAl_e676() : unk00(0), unk08(0), unk0C((uint32_t)0xffffffff) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_void_hkContainerHeapAllocator
{
    hkArray_void_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

namespace hkPlatformObjectWriter {
class Cache : public hkReferencedObject
{
public:
    Cache();

    hkPointerMap_void_const_void_hkContainerHeapAllo_3f5 m_platformClassFromHostClass;   // 10 hkPointerMap<void const *,void *,hkContainerHeapAllocator>
    hkPointerMap_hkClass_const_int_hkContainerHeapAl_e676 m_platformClassComputed;   // 20 hkPointerMap<hkClass const *,int,hkContainerHeapAllocator>
    hkArray_void_hkContainerHeapAllocator m_allocations;   // 30 hkArray<void *,hkContainerHeapAllocator>
};
}


hkPlatformObjectWriter::Cache::Cache()
    : m_platformClassFromHostClass(), m_platformClassComputed(), m_allocations()
{
}
}   // namespace f4m_141934e00

// @f4 0x141934f20
// hkPlatformObjectWriter::Cache::get   hkplatformobjectwriter.cpp:28
namespace f4m_141934f30 {
// Havok 2014.1: hkObjectCopier.h
class hkObjectCopier
{
	public:
		enum ObjectCopierFlagBits
		{
			FLAG_NONE = 0,
			FLAG_APPLY_DEFAULT_IF_SERIALIZE_IGNORED = 1,
			FLAG_RESPECT_SERIALIZE_IGNORED = 2
		};
		typedef hkFlags<ObjectCopierFlagBits, hkUint32> ObjectCopierFlags;
};

class hkTypeInfoRegistry;

// Havok 2014.1: hkDeepCopier.h
namespace hkDeepCopier
{
	typedef hkPointerMap<const void*, void*> CopyFromOriginal;

	void* __cdecl deepCopy( const void* dataIn, const hkClass& klassIn, CopyFromOriginal* copyFromOriginal,
		hkVtableClassRegistry* vtableClassRegistry = 0, hkTypeInfoRegistry* loadedObjectRegistry = 0,
		hkObjectCopier::ObjectCopierFlags flags = hkObjectCopier::FLAG_NONE );
}

// Havok 2014.1: hkStructureLayout.h
class hkStructureLayout
{
	public:
		void computeMemberOffsetsInplace( hkClass& klass, hkPointerMap<const hkClass*, int>& classesDone, hkBool32 recurse = true ) const;
};

// hkClass reflection data for hkClass itself (hkClassClass)
extern "C" const hkClass hkClassClass_f;

// Havok 2014.1: hkPlatformObjectWriter.h
class hkPlatformObjectWriter
{
	public:
		class Cache : public hkReferencedObject
		{
			public:
				virtual ~Cache();

				hkClass* get( const hkClass* klass, const hkStructureLayout& layout );

				hkPointerMap<const void*, void*> m_platformClassFromHostClass;
				hkPointerMap<const hkClass*, int> m_platformClassComputed;
				hkArray<void*> m_allocations;
		};
};

// src: PC_PDB_2019 0x141934f30
hkClass* hkPlatformObjectWriter::Cache::get( const hkClass* klass, const hkStructureLayout& layout )
{
	void* platformClass;
	if ( m_platformClassFromHostClass.get( klass, &platformClass ) == HK_SUCCESS )
	{
		return static_cast<hkClass*>( platformClass );
	}
	hkClass* k = static_cast<hkClass*>( hkDeepCopier::deepCopy( klass, hkClassClass_f, &m_platformClassFromHostClass ) );
	m_allocations.pushBack( k );
	layout.computeMemberOffsetsInplace( *k, m_platformClassComputed, true );
	return k;
}
}   // namespace f4m_141934f30

// @f4 0x141935130
// hkPlatformObjectWriter::~hkPlatformObjectWriter   hkplatformobjectwriter.cpp:66
namespace f4m_141935140 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
};


extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dd7568[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkPlatformObjectWriter_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142dd7568;
    HkRemoveReference(apArg1->m10);
    if (apArg1->m18 != 0)
    {
        HkRemoveReference(apArg1->m18);
    }
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141935140

// @f4 0x1419353f0
// hkPlatformObjectWriter::writeRaw   hkplatformobjectwriter.cpp:114
namespace f4m_141935400 {
// A one-word status value; zero means success.
struct hkResult
{
    int m_enum;
};

// Stream sink: writes a run of bytes and reports how many it accepted.
class hkStreamWriter
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual int write(void const* data, int dataLen);
};

class hkPlatformObjectWriter
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    hkResult* writeRaw(hkResult* result, hkStreamWriter* writer, void const* data, int dataLen);
};

// src: PC_PDB_2019 0x141935400
hkResult* hkPlatformObjectWriter::writeRaw(hkResult* result, hkStreamWriter* writer, void const* data, int dataLen)
{
    result->m_enum = writer->write(data, dataLen) != dataLen;
    return result;
}
}   // namespace f4m_141935400

// @f4 0x141935430
// hkPlatformObjectWriter::getLayout   hkplatformobjectwriter.cpp:121
namespace f4m_141935440 {
// src: PC_PDB_2019 0x141935440

// The layout rules a structure is serialized with.
class hkStructureLayout
{
public:
    enum LayoutRules
    {
        RULES_UNKNOWN
    };

    LayoutRules m_rules; // 0x00
};

// Havok's object copier: it owns the layout the serializers ask it for.
class hkObjectCopier
{
public:
    unsigned char unknown_00[0x14]; // 0x00: copier state
    hkStructureLayout m_layout;     // 0x14
};

class hkPlatformObjectWriter
{
public:
    hkStructureLayout const& getLayout() const;

private:
    unsigned char unknown_00[0x10]; // 0x00: writer base state
    hkObjectCopier* m_copier;       // 0x10
    void* m_cache;                  // 0x18
};

// The layout rules the writer's copier carries.
hkStructureLayout const& hkPlatformObjectWriter::getLayout() const
{
    return m_copier->m_layout;
}
}   // namespace f4m_141935440

// @f4 0x141935470
// hkPlatformObjectWriter::Cache::operator new   hkplatformobjectwriter.h:26
namespace f4m_141935480 {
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

void hkPlatformObjectWriter_Cache_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141935480

// @f4 0x1419354d0
// hkPlatformObjectWriter::Cache::operator delete   hkplatformobjectwriter.h:26
namespace f4m_1419354e0 {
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

void hkPlatformObjectWriter_Cache_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419354e0

// @f4 0x1419355c0
// hkPlatformObjectWriter::Cache::`scalar deleting destructor'
namespace f4m_1419355d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkPlatformObjectWriter_Cache_dtor(void* self);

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

hkObj* target_1419355d0(hkObj* self, uint32_t flags) {
    hkPlatformObjectWriter_Cache_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419355d0
