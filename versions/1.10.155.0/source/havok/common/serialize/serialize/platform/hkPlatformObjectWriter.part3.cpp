#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <windows.h>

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
