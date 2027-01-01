#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <utility>
#include <string.h>
#include "Setting.h"
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include <intrin.h>

// @f4 0x140b92f10
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b92f20 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b92f20

// @f4 0x140b92f60
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b92f70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b92f70

// @f4 0x140b96c80
// <lambda_84c130ccef5502fd1ac39a283025ba90>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b96c90 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_84c130cc_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b96c90

// @f4 0x140b96d00
// <lambda_00bb7fc2560da92b8c3028ed54d78e2f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b96d10 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_00bb7fc2_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b96d10

// @f4 0x140b96d80
// <lambda_74acd47f0770730921264bc517b19c10>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b96d90 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_74acd47f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b96d90

// @f4 0x140b96f30
// <lambda_75c29e4f17f14910ff3f6554041ef2a5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b96f40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_75c29e4f_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b96f40

// @f4 0x140b96f80
// <lambda_75c29e4f17f14910ff3f6554041ef2a5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b96f90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_75c29e4f(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b96f90

// @f4 0x140b97030
// <lambda_1f3f880762a1dfadf60c315d5fe67f5d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b97040 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_1f3f8807_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140b97040

// @f4 0x140b97050
// <lambda_1f3f880762a1dfadf60c315d5fe67f5d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b97060 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void BSResource_EntryDB_Force_3(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_1f3f8807(EventSink* sink)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140b97060

// @f4 0x140b97d10
// PipboyManager::QPipboyExamineMode   pipboymanager.h:90
namespace f4m_140b97d20 {
// movzx eax, byte ptr [rcx + 0x1c4]. // src: reasoned name

unsigned char PipboyManager_QPipboyExamineMode(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x1c4);
}
}   // namespace f4m_140b97d20

// @f4 0x140b97d20
// PipboyManager::QPipboyLowered   pipboymanager.h:88
namespace f4m_140b97d30 {
// PipboyManager_QPipboyLowered: whether the 32-bit value at +0x1A8 is not zero.
// src: reasoned (name unknown)
struct Object_140b97d30 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint32_t value;  // 1A8

    bool PipboyManager_QPipboyLowered();
};

bool Object_140b97d30::PipboyManager_QPipboyLowered()
{
    return value != 0;
}
}   // namespace f4m_140b97d30

// @f4 0x142a88370
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a88380 {
// src: reasoned - static-init thunk: hands the object at destroy_MaxKeyValue_4 to atexit_f.
extern "C" char destroy_MaxKeyValue_4;
void atexit_f(void*);

void init_MaxKeyValue_4()
{
    atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a88380

// @f4 0x142a88380
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a88390 {
// src: reasoned - static-init thunk: hands the object at destroy_MaxKeyValue_5 to atexit_f.
extern "C" char destroy_MaxKeyValue_5;
void atexit_f(void*);

void init_MaxKeyValue_5()
{
    atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a88390

// @f4 0x142a883e0
// `anonymous namespace'::`dynamic initializer for 'PipboyTutorialEventMap''   pipboymenu.cpp:138
namespace f4m_142a883f0 {
// src: reasoned - static-init thunk: hands the object at destroy_PipboyTutorialEventMap to atexit_f.
extern "C" char destroy_PipboyTutorialEventMap;
void atexit_f(void*);

void init_PipboyTutorialEventMap()
{
    atexit_f(&destroy_PipboyTutorialEventMap);
}
}   // namespace f4m_142a883f0

// @f4 0x142bcf100
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bcf110 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bcf110

// @f4 0x142bcf110
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bcf120 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bcf120

// @f4 0x142bcf120
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bcf130 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bcf130
