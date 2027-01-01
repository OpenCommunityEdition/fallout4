#include "f4_common.h"
#include <cstdint>

// @f4 0x141a9c9d0
// hkResource::getContents<hkReferencedObject>   hkresource.inl:16
namespace f4m_141a9c9e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4();
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};

extern Object* hkSingleton_s_instance;
void* hkClass_getName(void*);
void* hkReferencedObject_staticClass();

void hkResource_getContents(Object2* apArg1)
{
    void* result = hkSingleton_s_instance->vf4();
    Object3* value2 = apArg1->m0;
    void* result2 = hkReferencedObject_staticClass();
    void* result3 = hkClass_getName(result2);
    ((void (*)(void*, void*, void*))value2->m38)(apArg1, result3, result);
}
}   // namespace f4m_141a9c9e0

// @f4 0x141a9ca70
// hkPackfileWriter::Options::Options   hkpackfilewriter.h:61
namespace f4m_141a9ca80 {
// src: PC_PDB_2019 0x141a9ca80

typedef unsigned char hkBool;

// A serialized-object layout rule set, stored as one packed 32-bit word. Only the default
// constructor is needed here; it is defined in its own translation unit.
class hkStructureLayout
{
public:
	hkStructureLayout();

	unsigned int m_rules;
};

struct hkContainerHeapAllocator
{
};

// A growable array. The capacity sits in the low bits of m_capacityAndFlags; the high bit
// marks an array whose storage is not owned by the array itself.
template <typename T, typename Allocator>
class hkArray
{
public:
	enum { DONT_DEALLOCATE = 0x80000000 };

	hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE) {}

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

namespace hkPackfileWriter
{

struct Options
{
	Options();

	unsigned int m_userTag;
	hkStructureLayout m_layout;
	hkBool m_writeMetaInfo;
	hkBool m_writeSerializedFalse;
	const char* m_contentsVersion;
	hkArray<unsigned short, hkContainerHeapAllocator> m_truePredicates;
};

Options::Options()
	: m_userTag(0)
	, m_layout()
	, m_writeMetaInfo(false)
	, m_writeSerializedFalse(false)
	, m_contentsVersion(0)
	, m_truePredicates()
{
}

}
}   // namespace f4m_141a9ca80
