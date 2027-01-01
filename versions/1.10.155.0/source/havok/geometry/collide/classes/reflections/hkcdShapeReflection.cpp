#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de9f70
// finishLoadedObjecthkcdShape   hkcdshapereflection.cpp:75
namespace f4m_141de9f80 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkcdShape_ctor(void* apThis);

void finishLoadedObjecthkcdShape_f(void* apThis)
{
	if (apThis)
		hkcdShape_ctor(apThis);
}
}   // namespace f4m_141de9f80

// @f4 0x141de9f90
// cleanupLoadedObjecthkcdShape   hkcdshapereflection.cpp:81
namespace f4m_141de9fa0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkcdShape_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de9fa0

// @f4 0x141de9fa0
// getVtablehkcdShape   hkcdshapereflection.cpp:85
namespace f4m_141de9fb0 {
// src: PC_PDB_2019 0x141de9fb0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkcdShape
{
public:
    hkcdShape(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x20];
};

void* getVtablehkcdShape()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkcdShape shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141de9fb0

// @f4 0x141de9fc0
// cleanupLoadedObjecthkcdShapeDispatchType   hkcdshapereflection.cpp:155
namespace f4m_141de9fd0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdShapeDispatchType_f() {
}
}   // namespace f4m_141de9fd0

// @f4 0x141de9fd0
// cleanupLoadedObjecthkcdShapeInfoCodecType   hkcdshapereflection.cpp:211
namespace f4m_141de9fe0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdShapeInfoCodecType_f() {
}
}   // namespace f4m_141de9fe0

// @f4 0x141de9fe0
// cleanupLoadedObjecthkcdShapeType   hkcdshapereflection.cpp:303
namespace f4m_141de9ff0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdShapeType_f() {
}
}   // namespace f4m_141de9ff0

// @f4 0x141de9ff0
// hkcdShape::operator new   hkcdshape.h:113
namespace f4m_141dea000 {
class hkcdShape {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkcdShape::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141dea000

// @f4 0x142b01c80
// `dynamic initializer for 'hkcdShapeClass''   hkcdshapereflection.cpp:65
namespace f4m_142b01c90 {
extern unsigned char hkcdShapeClass_Members_f[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkcdShapeClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdShapeClass()
{
    hkClass_ctor(hkcdShapeClass_f, "hkcdShape", hkReferencedObjectClass_f, 24, 0, 0, 0, 0, hkcdShapeClass_Members_f, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b01c90

// @f4 0x142b01cf0
// `dynamic initializer for 'hkcdShapeClass_Members''   hkcdshapereflection.cpp:46
namespace f4m_142b01d00 {
extern uint64_t hkcdShapeDispatchTypeShapeDispatchTypeEnumEnum;
extern uint64_t DAT_14385aa98;
extern uint64_t hkcdShapeInfoCodecTypeShapeInfoCodecTypeEnumEnum;
extern uint64_t DAT_14385aae8;

// src: REASONED; Copies two static values in order.
void init_hkcdShapeClass_Members() {
    DAT_14385aa98 = hkcdShapeDispatchTypeShapeDispatchTypeEnumEnum;
    DAT_14385aae8 = hkcdShapeInfoCodecTypeShapeInfoCodecTypeEnumEnum;
}
}   // namespace f4m_142b01d00

// @f4 0x142b01d10
// `dynamic initializer for 'hkcdShapeDispatchTypeClass''   hkcdshapereflection.cpp:145
namespace f4m_142b01d20 {
extern char hkcdShapeDispatchTypeEnums[];
extern char hkcdShapeDispatchTypeClass_f[];
void hkClass_ctor(void* klass, const char* name, void* parent, int size, void* interfaces, int numInterfaces, void* enums, int numEnums, void* members, int numMembers, void* defaults, void* attributes, uint32_t flags, uint32_t version);

// Registers the reflection class hkcdShapeDispatchType (hkClass_ctor).
void init_hkcdShapeDispatchTypeClass()
{
    hkClass_ctor(hkcdShapeDispatchTypeClass_f, "hkcdShapeDispatchType", 0, 1, 0, 0, hkcdShapeDispatchTypeEnums, 1, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b01d20

// @f4 0x142b01d70
// `dynamic initializer for 'hkcdShapeInfoCodecTypeClass''   hkcdshapereflection.cpp:201
namespace f4m_142b01d80 {
extern char hkcdShapeInfoCodecTypeEnums[];
extern char hkcdShapeInfoCodecTypeClass_f[];
void hkClass_ctor(void* klass, const char* name, void* parent, int size, void* interfaces, int numInterfaces, void* enums, int numEnums, void* members, int numMembers, void* defaults, void* attributes, uint32_t flags, uint32_t version);

// Registers the reflection class hkcdShapeInfoCodecType (hkClass_ctor).
void init_hkcdShapeInfoCodecTypeClass()
{
    hkClass_ctor(hkcdShapeInfoCodecTypeClass_f, "hkcdShapeInfoCodecType", 0, 1, 0, 0, hkcdShapeInfoCodecTypeEnums, 1, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b01d80

// @f4 0x142b01dd0
// `dynamic initializer for 'hkcdShapeTypeClass''   hkcdshapereflection.cpp:293
namespace f4m_142b01de0 {
extern char hkcdShapeTypeEnums[];
extern char hkcdShapeTypeClass_f[];
void hkClass_ctor(void* klass, const char* name, void* parent, int size, void* interfaces, int numInterfaces, void* enums, int numEnums, void* members, int numMembers, void* defaults, void* attributes, uint32_t flags, uint32_t version);

// Registers the reflection class hkcdShapeType (hkClass_ctor).
void init_hkcdShapeTypeClass()
{
    hkClass_ctor(hkcdShapeTypeClass_f, "hkcdShapeType", 0, 1, 0, 0, hkcdShapeTypeEnums, 1, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b01de0

// @f4 0x142b01e30
// `dynamic initializer for 'hkcdShapeTypeInfo''   hkcdshapereflection.cpp:107
namespace f4m_142b01e40 {
extern const char* hkcdShapeTypeInfo_f;
extern const char* DAT_14656ae38;
extern void* DAT_14656ae40;
extern void* DAT_14656ae48;
extern void* DAT_14656ae50;
extern unsigned __int64 DAT_14656ae58;
void* getVtablehkcdShape_f();
void finishLoadedObjecthkcdShape_f(void* apObject);
void cleanupLoadedObjecthkcdShape_f(void* apObject);

void init_hkcdShapeTypeInfo()
{
	void* pType = getVtablehkcdShape_f();
	hkcdShapeTypeInfo_f = "hkcdShape";
	DAT_14656ae38 = "!hkcdShape";
	DAT_14656ae40 = finishLoadedObjecthkcdShape_f;
	DAT_14656ae48 = cleanupLoadedObjecthkcdShape_f;
	DAT_14656ae50 = pType;
	DAT_14656ae58 = 0x18;
}
}   // namespace f4m_142b01e40
