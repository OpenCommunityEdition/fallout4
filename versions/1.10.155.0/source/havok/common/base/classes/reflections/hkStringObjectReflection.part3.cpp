#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5e50
// finishLoadedObjecthkStringObject   hkstringobjectreflection.cpp:67
namespace f4m_141de5e60 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkStringPtr_ctor(uint64_t);

extern unsigned char DAT_142e5a198[];

void finishLoadedObjecthkStringObject_f(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e5a198);
        hkStringPtr_ctor((arg1 + 16));
    }
}
}   // namespace f4m_141de5e60

// @f4 0x141de5e80
// cleanupLoadedObjecthkStringObject   hkstringobjectreflection.cpp:73
namespace f4m_141de5e90 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkStringObject_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5e90

// @f4 0x141de5e90
// getVtablehkStringObject   hkstringobjectreflection.cpp:77
namespace f4m_141de5ea0 {
// src: PC_PDB_2019 0x141de5ea0
//
// A generated vtable getter for a type whose constructor is inline: the object is
// built with the finish-loaded flag clear and its first word is the table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkStringPtr
{
public:
	hkStringPtr(hkFinishLoadedObjectFlag flag);

	void* m_pString;   // +0
};

class hkStringObject
{
public:
	hkStringObject(hkFinishLoadedObjectFlag flag) : m_name(flag)
	{
	}

	virtual void ReservedVfunc();
	void* m_pUnused08;   // +8
	hkStringPtr m_name;  // +0x10
};

void* getVtablehkStringObject()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkStringObject obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de5ea0

// @f4 0x141de5ec0
// hkStringObject::hkStringObject   hkstringobject.h:36
namespace f4m_141de5ed0 {
// src: PC_PDB_2019 0x141de5ed0
// hkStringObject constructor: installs the vtable and starts the string member empty.

class hkFinishLoadedObjectFlag
{
public:
	int m_finishing;
};

class __declspec(align(16)) hkStringPtr
{
public:
	hkStringPtr(hkFinishLoadedObjectFlag flag);
};

class hkStringObject
{
public:
	hkStringObject(hkFinishLoadedObjectFlag flag);

	virtual ~hkStringObject();

	hkStringPtr m_string;   // 0x10
};

hkStringObject::hkStringObject(hkFinishLoadedObjectFlag flag)
	: m_string(flag)
{
}
}   // namespace f4m_141de5ed0

// @f4 0x142afe770
// `dynamic initializer for 'hkStringObjectClass''   hkstringobjectreflection.cpp:57
namespace f4m_142afe780 {
extern unsigned char hkStringObjectClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkStringObjectClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkStringObjectClass()
{
    hkClass_ctor(hkStringObjectClass_f, "hkStringObject", hkReferencedObjectClass_f, 24, 0, 0, 0, 0, hkStringObjectClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afe780

// @f4 0x142afe7e0
// `dynamic initializer for 'hkStringObjectTypeInfo''   hkstringobjectreflection.cpp:99
namespace f4m_142afe7f0 {
extern const char* hkStringObjectTypeInfo_f;
extern const char* DAT_1465689c8;
extern void* DAT_1465689d0;
extern void* DAT_1465689d8;
extern void* DAT_1465689e0;
extern unsigned __int64 DAT_1465689e8;
void* getVtablehkStringObject_f();
void finishLoadedObjecthkStringObject_f(void* apObject);
void cleanupLoadedObjecthkStringObject_f(void* apObject);

void init_hkStringObjectTypeInfo()
{
	void* pType = getVtablehkStringObject_f();
	hkStringObjectTypeInfo_f = "hkStringObject";
	DAT_1465689c8 = "!hkStringObject";
	DAT_1465689d0 = finishLoadedObjecthkStringObject_f;
	DAT_1465689d8 = cleanupLoadedObjecthkStringObject_f;
	DAT_1465689e0 = pType;
	DAT_1465689e8 = 0x18;
}
}   // namespace f4m_142afe7f0
