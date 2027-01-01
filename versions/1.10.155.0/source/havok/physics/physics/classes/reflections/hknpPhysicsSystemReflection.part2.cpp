#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x1419b5f20
// hknpPhysicsSystemData::staticClass   hknpphysicssystemreflection.cpp:75
namespace f4m_1419b5f30 {
extern unsigned char hknpPhysicsSystemDataClass_f[];

void* hknpPhysicsSystemData_staticClass()
{
    return hknpPhysicsSystemDataClass_f;
}
}   // namespace f4m_1419b5f30

// @f4 0x1419b5f30
// finishLoadedObjecthknpPhysicsSystemData   hknpphysicssystemreflection.cpp:82
namespace f4m_1419b5f40 {
void hknpPhysicsSystemData_ctor(void* object);

void finishLoadedObjecthknpPhysicsSystemData_f(void* object)
{
    if (object != 0)
        hknpPhysicsSystemData_ctor(object);
}
}   // namespace f4m_1419b5f40

// @f4 0x1419b5f50
// cleanupLoadedObjecthknpPhysicsSystemData   hknpphysicssystemreflection.cpp:88
namespace f4m_1419b5f60 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpPhysicsSystemData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b5f60

// @f4 0x1419b5f60
// getVtablehknpPhysicsSystemData   hknpphysicssystemreflection.cpp:92
namespace f4m_1419b5f70 {
// src: REASONED 0x1419b5f70
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hknpPhysicsSystemData
{
public:
	hknpPhysicsSystemData(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtablehknpPhysicsSystemData()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hknpPhysicsSystemData obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_1419b5f70

// @f4 0x142ae5830
// `dynamic initializer for 'hknpPhysicsSystemDataClass''   hknpphysicssystemreflection.cpp:72
namespace f4m_142ae5840 {
extern unsigned char hknpPhysicsSystemDataClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpPhysicsSystemDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpPhysicsSystemDataClass()
{
    hkClass_ctor(hknpPhysicsSystemDataClass_f, "hknpPhysicsSystemData", hkReferencedObjectClass_f, 120, 0, 0, 0, 0, hknpPhysicsSystemDataClass_Members, 7, 0, 0, 0, 0);
}
}   // namespace f4m_142ae5840

// @f4 0x142ae58a0
// `dynamic initializer for 'hknpPhysicsSystemDataTypeInfo''   hknpphysicssystemreflection.cpp:114
namespace f4m_142ae58b0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehknpPhysicsSystemData_f();
void finishLoadedObjecthknpPhysicsSystemData_f();
void cleanupLoadedObjecthknpPhysicsSystemData_f();

extern const char* hknpPhysicsSystemDataTypeInfo_f;
extern const char* DAT_145b09728;
extern void (*DAT_145b09730)();
extern void (*DAT_145b09738)();
extern void* DAT_145b09740;
extern uint64_t DAT_145b09748;

void init_hknpPhysicsSystemDataTypeInfo()
{
    void* parent = getVtablehknpPhysicsSystemData_f();
    DAT_145b09748 = 0x78;
    hknpPhysicsSystemDataTypeInfo_f = "hknpPhysicsSystemData";
    DAT_145b09728 = "!hknpPhysicsSystemData";
    DAT_145b09730 = finishLoadedObjecthknpPhysicsSystemData_f;
    DAT_145b09738 = cleanupLoadedObjecthknpPhysicsSystemData_f;
    DAT_145b09740 = parent;
}
}   // namespace f4m_142ae58b0
