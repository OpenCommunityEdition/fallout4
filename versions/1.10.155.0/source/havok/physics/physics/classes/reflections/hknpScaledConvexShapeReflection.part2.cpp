#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>

// @f4 0x141defc10
// finishLoadedObjecthknpScaledConvexShape   hknpscaledconvexshapereflection.cpp:70
namespace f4m_141defc20 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpScaledConvexShape_ctor(void* apThis);

void finishLoadedObjecthknpScaledConvexShape_f(void* apThis)
{
	if (apThis)
		hknpScaledConvexShape_ctor(apThis);
}
}   // namespace f4m_141defc20

// @f4 0x141defc30
// cleanupLoadedObjecthknpScaledConvexShape   hknpscaledconvexshapereflection.cpp:76
namespace f4m_141defc40 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpScaledConvexShape_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141defc40

// @f4 0x141defc40
// getVtablehknpScaledConvexShape   hknpscaledconvexshapereflection.cpp:80
namespace f4m_141defc50 {
// src: PC_PDB_2019 0x141defc50
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hknpScaledConvexShape
{
public:
	hknpScaledConvexShape(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x68];
};

void* getVtablehknpScaledConvexShape()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hknpScaledConvexShape obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141defc50

// @f4 0x141defc70
// finishLoadedObjecthknpScaledConvexShapeBase   hknpscaledconvexshapereflection.cpp:139
namespace f4m_141defc80 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpScaledConvexShapeBase_ctor(void* apThis);

void finishLoadedObjecthknpScaledConvexShapeBase_f(void* apThis)
{
	if (apThis)
		hknpScaledConvexShapeBase_ctor(apThis);
}
}   // namespace f4m_141defc80

// @f4 0x141defc90
// cleanupLoadedObjecthknpScaledConvexShapeBase   hknpscaledconvexshapereflection.cpp:145
namespace f4m_141defca0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpScaledConvexShapeBase_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141defca0

// @f4 0x141defca0
// getVtablehknpScaledConvexShapeBase   hknpscaledconvexshapereflection.cpp:149
namespace f4m_141defcb0 {
// src: PC_PDB_2019 0x141defcb0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hknpScaledConvexShapeBase
{
public:
    hknpScaledConvexShapeBase(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x60];
};

void* getVtablehknpScaledConvexShapeBase()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hknpScaledConvexShapeBase shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141defcb0

// @f4 0x142b05620
// `dynamic initializer for 'hknpScaledConvexShapeBaseClass''   hknpscaledconvexshapereflection.cpp:129
namespace f4m_142b05630 {
extern unsigned char hknpScaledConvexShapeBase_Members[];
extern unsigned char hknpScaledConvexShapeBaseClass_f[];
extern unsigned char hknpDecoratorShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpScaledConvexShapeBaseClass()
{
    hkClass_ctor(hknpScaledConvexShapeBaseClass_f, "hknpScaledConvexShapeBase", hknpDecoratorShapeClass, 96, 0, 0, 0, 0, hknpScaledConvexShapeBase_Members, 2, 0, 0, 0, 2);
}
}   // namespace f4m_142b05630

// @f4 0x142b05690
// `dynamic initializer for 'hknpScaledConvexShapeBaseTypeInfo''   hknpscaledconvexshapereflection.cpp:171
namespace f4m_142b056a0 {
extern const char* hknpScaledConvexShapeBaseTypeInfo_f;
extern const char* DAT_14656d378;
extern void* DAT_14656d380;
extern void* DAT_14656d388;
extern void* DAT_14656d390;
extern unsigned __int64 DAT_14656d398;
void* getVtablehknpScaledConvexShapeBase_f();
void finishLoadedObjecthknpScaledConvexShapeBase_f(void* apObject);
void cleanupLoadedObjecthknpScaledConvexShapeBase_f(void* apObject);

void init_hknpScaledConvexShapeBaseTypeInfo()
{
	void* pType = getVtablehknpScaledConvexShapeBase_f();
	hknpScaledConvexShapeBaseTypeInfo_f = "hknpScaledConvexShapeBase";
	DAT_14656d378 = "!hknpScaledConvexShapeBase";
	DAT_14656d380 = finishLoadedObjecthknpScaledConvexShapeBase_f;
	DAT_14656d388 = cleanupLoadedObjecthknpScaledConvexShapeBase_f;
	DAT_14656d390 = pType;
	DAT_14656d398 = 0x60;
}
}   // namespace f4m_142b056a0

// @f4 0x142b056f0
// `dynamic initializer for 'hknpScaledConvexShapeClass''   hknpscaledconvexshapereflection.cpp:60
namespace f4m_142b05700 {
struct HavokClass;
struct HavokMember;
struct HavokEnum;
struct HavokInterface;
struct HavokAttribute;

extern HavokClass hknpScaledConvexShapeClass_f;
extern HavokClass hknpScaledConvexShapeBaseClass_f;
extern const HavokMember hknpScaledConvexShape_Members;

void hkClass_ctor(HavokClass* descriptor, const char* name, const HavokClass* parent,
                   uint32_t objectSize, const HavokInterface* interfaces, uint32_t interfaceCount,
                   const HavokEnum* enums, uint32_t enumCount, const HavokMember* members,
                   uint32_t memberCount, const void* defaults, const HavokAttribute* attributes,
                   uint32_t flags, uint32_t version);

void init_hknpScaledConvexShapeClass()
{
    hkClass_ctor(&hknpScaledConvexShapeClass_f, "hknpScaledConvexShape", &hknpScaledConvexShapeBaseClass_f,
                   0x70, 0, 0, 0, 0, &hknpScaledConvexShape_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b05700

// @f4 0x142b05760
// `dynamic initializer for 'hknpScaledConvexShapeTypeInfo''   hknpscaledconvexshapereflection.cpp:102
namespace f4m_142b05770 {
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

extern hkTypeInfo hknpScaledConvexShapeTypeInfo_f;
const void* getVtablehknpScaledConvexShape_f();
void finishLoadedObjecthknpScaledConvexShape_2(void* object, int finishing);
void cleanupLoadedObjecthknpScaledConvexShape_2(void* object);

// src: string ("hknpScaledConvexShape" type info registration)
void InitTypeInfo_hknpScaledConvexShape()
{
    const void* vtable = getVtablehknpScaledConvexShape_f();
    hknpScaledConvexShapeTypeInfo_f.typeName = "hknpScaledConvexShape";
    hknpScaledConvexShapeTypeInfo_f.scopedName = "!hknpScaledConvexShape";
    hknpScaledConvexShapeTypeInfo_f.finishLoadedObject = finishLoadedObjecthknpScaledConvexShape_2;
    hknpScaledConvexShapeTypeInfo_f.cleanupLoadedObject = cleanupLoadedObjecthknpScaledConvexShape_2;
    hknpScaledConvexShapeTypeInfo_f.vtable = vtable;
    hknpScaledConvexShapeTypeInfo_f.size = 0x70;
}
}   // namespace f4m_142b05770
