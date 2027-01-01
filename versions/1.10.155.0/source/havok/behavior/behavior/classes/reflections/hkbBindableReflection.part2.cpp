#include "f4_common.h"
#include <new>

// @f4 0x142ae86a0
// `dynamic initializer for 'hkbBindableTypeInfo''   hkbbindablereflection.cpp:104
namespace f4m_142ae86b0 {
// Havok's run-time type record: name, scoped name, the finish and clean-up routines for loaded objects, the vtable
// and the object size.
struct hkTypeInfo
{
	const char* m_typeName;
	const char* m_scopedName;
	void (*m_finishLoadedObject)(void* a_object, int a_finishing);
	void (*m_cleanupLoadedObject)(void* a_object);
	const void* m_vtable;
	uint64_t m_size;

	hkTypeInfo(const char* a_typeName, const char* a_scopedName, void (*a_finish)(void*, int), void (*a_cleanup)(void*), const void* a_vtable, uint64_t a_size) :
		m_typeName(a_typeName), m_scopedName(a_scopedName), m_finishLoadedObject(a_finish), m_cleanupLoadedObject(a_cleanup), m_vtable(a_vtable), m_size(a_size)
	{
	}
};

extern hkTypeInfo hkbBindableTypeInfo_f;

const void* getVtablehkbBindable();
void finishLoadedObjecthkbBindable(void* a_object, int a_finishing);
void cleanupLoadedObjecthkbBindable(void* a_object);

// Dynamic initialiser of hkbBindable's type record (the global hkbBindableTypeInfo; src: the strings it stores).
void init_hkbBindableTypeInfo()
{
	new (&hkbBindableTypeInfo_f) hkTypeInfo("hkbBindable", "!hkbBindable", finishLoadedObjecthkbBindable, cleanupLoadedObjecthkbBindable, getVtablehkbBindable(), 0x30);
}
}   // namespace f4m_142ae86b0
