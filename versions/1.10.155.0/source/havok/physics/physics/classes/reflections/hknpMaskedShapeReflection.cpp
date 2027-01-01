#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141e06580
// finishLoadedObjecthknpMaskedShapeMaskWrapper   hknpmaskedshapereflection.cpp:71
namespace f4m_141e06590 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpMaskedShape_MaskWrapper_ctor(void* apThis);

void finishLoadedObjecthknpMaskedShapeMaskWrapper_f(void* apThis)
{
	if (apThis)
		hknpMaskedShape_MaskWrapper_ctor(apThis);
}
}   // namespace f4m_141e06590

// @f4 0x141e065a0
// cleanupLoadedObjecthknpMaskedShapeMaskWrapper   hknpmaskedshapereflection.cpp:77
namespace f4m_141e065b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpMaskedShapeMaskWrapper_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e065b0

// @f4 0x141e065b0
// getVtablehknpMaskedShapeMaskWrapper   hknpmaskedshapereflection.cpp:81
namespace f4m_141e065c0 {
// src: PC_PDB_2019 0x141e065c0
// getVtablehknpMaskedShapeMaskWrapper
// Returns the vtable pointer a freshly constructed masked shape wrapper carries in
// its first word.

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_finishLoadedObject(0) {}

    int m_finishLoadedObject;
};

class hknpMaskedShape
{
public:
    class MaskWrapper
    {
    public:
        void* m_vtable;              // 0x00, set by the constructor
        unsigned char m_data[0x8];   // 0x08
    };
};

void hknpMaskedShape_MaskWrapper_ctor(hknpMaskedShape::MaskWrapper* wrapper, hkFinishLoadedObjectFlag flag);

void* getVtablehknpMaskedShapeMaskWrapper()
{
    hknpMaskedShape::MaskWrapper u;
    hknpMaskedShape_MaskWrapper_ctor(&u, hkFinishLoadedObjectFlag());
    return u.m_vtable;
}
}   // namespace f4m_141e065c0

// @f4 0x141e065d0
// finishLoadedObjecthknpMaskedShape   hknpmaskedshapereflection.cpp:149
namespace f4m_141e065e0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpMaskedShape_ctor(void* apThis);

void finishLoadedObjecthknpMaskedShape_f(void* apThis)
{
	if (apThis)
		hknpMaskedShape_ctor(apThis);
}
}   // namespace f4m_141e065e0

// @f4 0x141e065f0
// cleanupLoadedObjecthknpMaskedShape   hknpmaskedshapereflection.cpp:155
namespace f4m_141e06600 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpMaskedShape_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e06600

// @f4 0x141e06600
// getVtablehknpMaskedShape   hknpmaskedshapereflection.cpp:159
namespace f4m_141e06610 {
// src: REASONED 0x141e06610
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hknpMaskedShape
{
public:
	hknpMaskedShape(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x68];
};

void* getVtablehknpMaskedShape()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hknpMaskedShape obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141e06610

// @f4 0x142b11220
// `dynamic initializer for 'hknpMaskedShapeClass''   hknpmaskedshapereflection.cpp:139
namespace f4m_142b11230 {
extern unsigned char hknpMaskedShape_Attributes[];
extern unsigned char hknpMaskedShape_Members[];
extern unsigned char hknpDecoratorShapeClass[];
extern unsigned char hknpMaskedShapeClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, void*, int, int);

void init_hknpMaskedShapeClass()
{
    hkClass_ctor(hknpMaskedShapeClass_f, "hknpMaskedShape", hknpDecoratorShapeClass, 112, 0, 0, 0, 0, hknpMaskedShape_Members, 4, 0, hknpMaskedShape_Attributes, 0, 0);
}
}   // namespace f4m_142b11230

// @f4 0x142b11290
// `dynamic initializer for 'hknpMaskedShapeMaskWrapperClass''   hknpmaskedshapereflection.cpp:61
namespace f4m_142b112a0 {
extern unsigned char hknpMaskedShape_MaskWrapperClass_Members[];
extern unsigned char hknpMaskedShapeMaskWrapperClass_f[];
extern unsigned char hknpShapeKeyMaskClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpMaskedShapeMaskWrapperClass()
{
    hkClass_ctor(hknpMaskedShapeMaskWrapperClass_f, "hknpMaskedShapeMaskWrapper", hknpShapeKeyMaskClass, 16, 0, 0, 0, 0, hknpMaskedShape_MaskWrapperClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b112a0

// @f4 0x142b11300
// `dynamic initializer for 'hknpMaskedShapeMaskWrapperTypeInfo''   hknpmaskedshapereflection.cpp:103
namespace f4m_142b11310 {
extern const void* hknpMaskedShapeMaskWrapperTypeInfo_f;
extern const void* DAT_146574f38;
extern void (*DAT_146574f40)();
extern void (*DAT_146574f48)();
extern void* DAT_146574f50;
extern unsigned __int64 DAT_146574f58;
extern char DAT_142e91740[];
extern char DAT_142e91760[];
void* getVtablehknpMaskedShapeMaskWrapper_f();
void finishLoadedObjecthknpMaskedShapeMaskWrapper_f();
void cleanupLoadedObjecthknpMaskedShapeMaskWrapper_f();

void init_hknpMaskedShapeMaskWrapperTypeInfo()
{
	void* pResult = getVtablehknpMaskedShapeMaskWrapper_f();
	hknpMaskedShapeMaskWrapperTypeInfo_f = DAT_142e91740;
	DAT_146574f38 = DAT_142e91760;
	DAT_146574f40 = finishLoadedObjecthknpMaskedShapeMaskWrapper_f;
	DAT_146574f48 = cleanupLoadedObjecthknpMaskedShapeMaskWrapper_f;
	DAT_146574f50 = pResult;
	DAT_146574f58 = 0x10;
}
}   // namespace f4m_142b11310

// @f4 0x142b11360
// `dynamic initializer for 'hknpMaskedShapeTypeInfo''   hknpmaskedshapereflection.cpp:181
namespace f4m_142b11370 {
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

extern hkTypeInfo hknpMaskedShapeTypeInfo_f;
const void* getVtablehknpMaskedShape_f();
void finishLoadedObjecthknpMaskedShape_2(void* object, int finishing);
void cleanupLoadedObjecthknpMaskedShape_2(void* object);

// src: string ("hknpMaskedShape" type info registration)
void InitTypeInfo_hknpMaskedShape()
{
    const void* vtable = getVtablehknpMaskedShape_f();
    hknpMaskedShapeTypeInfo_f.typeName = "hknpMaskedShape";
    hknpMaskedShapeTypeInfo_f.scopedName = "!hknpMaskedShape";
    hknpMaskedShapeTypeInfo_f.finishLoadedObject = finishLoadedObjecthknpMaskedShape_2;
    hknpMaskedShapeTypeInfo_f.cleanupLoadedObject = cleanupLoadedObjecthknpMaskedShape_2;
    hknpMaskedShapeTypeInfo_f.vtable = vtable;
    hknpMaskedShapeTypeInfo_f.size = 0x70;
}
}   // namespace f4m_142b11370
