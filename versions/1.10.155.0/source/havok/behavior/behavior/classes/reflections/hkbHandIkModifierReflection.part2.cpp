#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4640
// finishLoadedObjecthkbHandIkModifierHand   hkbhandikmodifierreflection.cpp:295
namespace f4m_141de4650 {
// addr: 0x1419b5830
// src: RTTI

void hkStringPtr_ctor(void* p);

void finishLoadedObjecthkbHandIkModifierHand_f(void* obj)
{
    if (obj != 0)
        hkStringPtr_ctor((uint8_t*)obj + 0x58);
}
}   // namespace f4m_141de4650

// @f4 0x141de4660
// cleanupLoadedObjecthkbHandIkModifierHand   hkbhandikmodifierreflection.cpp:301
namespace f4m_141de4670 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void hkStringPtr_dtor(void*);

void cleanupLoadedObjecthkbHandIkModifierHand_f(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m58);
}
}   // namespace f4m_141de4670

// @f4 0x141de4670
// finishLoadedObjecthkbHandIkModifier   hkbhandikmodifierreflection.cpp:383
namespace f4m_141de4680 {
void hkbHandIkModifier_ctor(void* object);

void finishLoadedObjecthkbHandIkModifier_f(void* object)
{
    if (object != 0)
        hkbHandIkModifier_ctor(object);
}
}   // namespace f4m_141de4680

// @f4 0x141de4690
// cleanupLoadedObjecthkbHandIkModifier   hkbhandikmodifierreflection.cpp:389
namespace f4m_141de46a0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbHandIkModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de46a0

// @f4 0x141de46a0
// getVtablehkbHandIkModifier   hkbhandikmodifierreflection.cpp:393
namespace f4m_141de46b0 {
// src: PC_PDB_2019 0x141de46b0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbHandIkModifier
{
public:
	hkbHandIkModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtablehkbHandIkModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbHandIkModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de46b0

// @f4 0x141de46c0
// hkbHandIkModifier::Hand::Hand   hkbhandikmodifier.h:158
namespace f4m_141de46d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void hkStringPtr_ctor(void*);

void* hkbHandIkModifier_Hand_ctor(Object* apArg1)
{
    hkStringPtr_ctor(&apArg1->m58);
    return apArg1;
}
}   // namespace f4m_141de46d0

// @f4 0x141de4710
// hkbHandIkModifier::Hand::operator delete   hkbhandikmodifier.h:78
namespace f4m_141de4720 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbHandIkModifier_Hand_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x60));
  }
  return;
}
}   // namespace f4m_141de4720

// @f4 0x141de4750
// hkbHandIkModifier::Hand::`scalar deleting destructor'
namespace f4m_141de4760 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
void hkStringPtr_dtor(void* arg);

struct TaskData_141de4760
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* threadState;
};

struct Dispatcher_141de4760
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* data, uint32_t size);
};

struct ThreadContext_141de4760
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Dispatcher_141de4760* dispatcher;
};

TaskData_141de4760* hkbHandIkModifier_Hand_scalar_deleting_destructor(TaskData_141de4760* task, uint32_t flags)
{
    hkStringPtr_dtor(&task->threadState);

    if ((flags & 1) != 0 && task != 0)
    {
        ThreadContext_141de4760* context = (ThreadContext_141de4760*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Dispatcher_141de4760* dispatcher = context->dispatcher;
        dispatcher->unk10(task, 0x60);
    }

    return task;
}
}   // namespace f4m_141de4760

// @f4 0x142afcf40
// `dynamic initializer for 'hkbHandIkModifier::Members''   hkbhandikmodifierreflection.cpp:334
namespace f4m_142afcf50 {
extern uint64_t hkbBlendCurveUtilsBlendCurveEnum;
extern uint64_t DAT_143858228;

void init_Members()
{
    DAT_143858228 = hkbBlendCurveUtilsBlendCurveEnum;
}
}   // namespace f4m_142afcf50

// @f4 0x142afcf50
// `dynamic initializer for 'hkbHandIkModifierClass''   hkbhandikmodifierreflection.cpp:373
namespace f4m_142afcf60 {
extern unsigned char hkbHandIkModifier_Default[];
extern unsigned char hkbHandIkModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbHandIkModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbHandIkModifierClass()
{
    hkClass_ctor(hkbHandIkModifierClass_f, "hkbHandIkModifier", hkbModifierClass, 128, 0, 0, 0, 0, hkbHandIkModifier_Members, 3, hkbHandIkModifier_Default, 0, 0, 0);
}
}   // namespace f4m_142afcf60

// @f4 0x142afcfc0
// `dynamic initializer for 'hkbHandIkModifierHandClass''   hkbhandikmodifierreflection.cpp:285
namespace f4m_142afcfd0 {
extern unsigned char hkbHandIkModifier_HandClass_Members[];
extern const char hkbHandIkModifierHand_Default[];
extern unsigned char hkbHandIkModifierHandClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbHandIkModifierHandClass()
{
    hkClass_ctor(hkbHandIkModifierHandClass_f, "hkbHandIkModifierHand", 0, 96, 0, 0, 0, 0, hkbHandIkModifier_HandClass_Members, 14, hkbHandIkModifierHand_Default, 0, 0, 4);
}
}   // namespace f4m_142afcfd0

// @f4 0x142afd030
// `dynamic initializer for 'hkbHandIkModifierTypeInfo''   hkbhandikmodifierreflection.cpp:415
namespace f4m_142afd040 {
extern const void* hkbHandIkModifierTypeInfo_f;
extern const void* DAT_146567b48;
extern void (*DAT_146567b50)();
extern void (*DAT_146567b58)();
extern void* DAT_146567b60;
extern unsigned __int64 DAT_146567b68;
extern char DAT_142ddb690[];
extern char DAT_142e55728[];
void* getVtablehkbHandIkModifier_f();
void finishLoadedObjecthkbHandIkModifier_f();
void cleanupLoadedObjecthkbHandIkModifier_f();

void init_hkbHandIkModifierTypeInfo()
{
	void* pResult = getVtablehkbHandIkModifier_f();
	hkbHandIkModifierTypeInfo_f = DAT_142ddb690;
	DAT_146567b48 = DAT_142e55728;
	DAT_146567b50 = finishLoadedObjecthkbHandIkModifier_f;
	DAT_146567b58 = cleanupLoadedObjecthkbHandIkModifier_f;
	DAT_146567b60 = pResult;
	DAT_146567b68 = 0x80;
}
}   // namespace f4m_142afd040
