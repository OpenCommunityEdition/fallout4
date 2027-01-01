#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141e12ae0
// finishLoadedObjecthkaDirectionalReferenceFrame   hkadirectionalreferenceframereflection.cpp:66
namespace f4m_141e12af0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkaDirectionalReferenceFrame_ctor(void* apThis);

void finishLoadedObjecthkaDirectionalReferenceFrame_f(void* apThis)
{
	if (apThis)
		hkaDirectionalReferenceFrame_ctor(apThis);
}
}   // namespace f4m_141e12af0

// @f4 0x141e12b00
// cleanupLoadedObjecthkaDirectionalReferenceFrame   hkadirectionalreferenceframereflection.cpp:72
namespace f4m_141e12b10 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaDirectionalReferenceFrame_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e12b10

// @f4 0x141e12b10
// getVtablehkaDirectionalReferenceFrame   hkadirectionalreferenceframereflection.cpp:76
namespace f4m_141e12b20 {
// src: REASONED 0x141e12b20
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkaDirectionalReferenceFrame
{
public:
	hkaDirectionalReferenceFrame(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x68];
};

void* getVtablehkaDirectionalReferenceFrame()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkaDirectionalReferenceFrame obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141e12b20

// @f4 0x142b13ea0
// `dynamic initializer for 'hkaDirectionalReferenceFrameClass''   hkadirectionalreferenceframereflection.cpp:56
namespace f4m_142b13eb0 {
extern unsigned char hkaDirectionalReferenceFrameClass_Members[];
extern unsigned char hkaParameterizedReferenceFrameClass[];
extern unsigned char hkaDirectionalReferenceFrameClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkaDirectionalReferenceFrameClass()
{
    hkClass_ctor(hkaDirectionalReferenceFrameClass_f, "hkaDirectionalReferenceFrame", hkaParameterizedReferenceFrameClass, 112, 0, 0, 0, 0, hkaDirectionalReferenceFrameClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b13eb0

// @f4 0x142b13f10
// `dynamic initializer for 'hkaDirectionalReferenceFrameTypeInfo''   hkadirectionalreferenceframereflection.cpp:98
namespace f4m_142b13f20 {
// Havok's per-class type information record.
struct hkTypeInfo
{
    const char* typeName;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    unsigned __int64 size;
};

extern hkTypeInfo hkaDirectionalReferenceFrameTypeInfo_f;
const void* getVtablehkaDirectionalReferenceFrame_f();
void finishLoadedObjecthkaDirectionalReferenceFrame_2(void* object, int finishing);
void cleanupLoadedObjecthkaDirectionalReferenceFrame_2(void* object);

// src: string ("hkaDirectionalReferenceFrame" type info registration)
void InitTypeInfo_hkaDirectionalReferenceFrame()
{
    const void* vtable = getVtablehkaDirectionalReferenceFrame_f();
    hkaDirectionalReferenceFrameTypeInfo_f.typeName = "hkaDirectionalReferenceFrame";
    hkaDirectionalReferenceFrameTypeInfo_f.scopedName = "!hkaDirectionalReferenceFrame";
    hkaDirectionalReferenceFrameTypeInfo_f.finishLoadedObject = finishLoadedObjecthkaDirectionalReferenceFrame_2;
    hkaDirectionalReferenceFrameTypeInfo_f.cleanupLoadedObject = cleanupLoadedObjecthkaDirectionalReferenceFrame_2;
    hkaDirectionalReferenceFrameTypeInfo_f.vtable = vtable;
    hkaDirectionalReferenceFrameTypeInfo_f.size = 0x70;
}
}   // namespace f4m_142b13f20
