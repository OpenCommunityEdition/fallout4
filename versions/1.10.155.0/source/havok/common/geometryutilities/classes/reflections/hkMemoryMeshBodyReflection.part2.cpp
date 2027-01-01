#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141aab1d0
// hkMemoryMeshBody::staticClass   hkmemorymeshbodyreflection.cpp:69
namespace f4m_141aab1e0 {
extern unsigned char hkMemoryMeshBodyClass_f[];

void* hkMemoryMeshBody_staticClass()
{
    return hkMemoryMeshBodyClass_f;
}
}   // namespace f4m_141aab1e0

// @f4 0x141aab1e0
// finishLoadedObjecthkMemoryMeshBody   hkmemorymeshbodyreflection.cpp:76
namespace f4m_141aab1f0 {
void hkMemoryMeshBody_ctor(void* object);

void finishLoadedObjecthkMemoryMeshBody_f(void* object)
{
    if (object != 0)
        hkMemoryMeshBody_ctor(object);
}
}   // namespace f4m_141aab1f0

// @f4 0x141aab200
// cleanupLoadedObjecthkMemoryMeshBody   hkmemorymeshbodyreflection.cpp:82
namespace f4m_141aab210 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkMemoryMeshBody_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141aab210

// @f4 0x141aab210
// getVtablehkMemoryMeshBody   hkmemorymeshbodyreflection.cpp:86
namespace f4m_141aab220 {
// src: REASONED 0x141aab220
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkMemoryMeshBody
{
public:
	hkMemoryMeshBody(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtablehkMemoryMeshBody()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkMemoryMeshBody obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141aab220

// @f4 0x142aea430
// `dynamic initializer for 'hkMemoryMeshBodyClass''   hkmemorymeshbodyreflection.cpp:66
namespace f4m_142aea440 {
extern unsigned char hkMemoryMeshBody_Members[];
extern unsigned char hkMemoryMeshBodyClass_f[];
extern unsigned char hkMeshBodyClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMemoryMeshBodyClass()
{
    hkClass_ctor(hkMemoryMeshBodyClass_f, "hkMemoryMeshBody", hkMeshBodyClass, 128, 0, 0, 0, 0, hkMemoryMeshBody_Members, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142aea440

// @f4 0x142aea4a0
// `dynamic initializer for 'hkMemoryMeshBodyTypeInfo''   hkmemorymeshbodyreflection.cpp:108
namespace f4m_142aea4b0 {
extern const char* hkMemoryMeshBodyTypeInfo_f;
extern const char* DAT_145b0c858;
extern void* DAT_145b0c860;
extern void* DAT_145b0c868;
extern void* DAT_145b0c870;
extern unsigned __int64 DAT_145b0c878;
void* getVtablehkMemoryMeshBody_f();
void finishLoadedObjecthkMemoryMeshBody_f(void* apObject);
void cleanupLoadedObjecthkMemoryMeshBody_f(void* apObject);

void init_hkMemoryMeshBodyTypeInfo()
{
	void* pType = getVtablehkMemoryMeshBody_f();
	hkMemoryMeshBodyTypeInfo_f = "hkMemoryMeshBody";
	DAT_145b0c858 = "!hkMemoryMeshBody";
	DAT_145b0c860 = finishLoadedObjecthkMemoryMeshBody_f;
	DAT_145b0c868 = cleanupLoadedObjecthkMemoryMeshBody_f;
	DAT_145b0c870 = pType;
	DAT_145b0c878 = 0x80;
}
}   // namespace f4m_142aea4b0
