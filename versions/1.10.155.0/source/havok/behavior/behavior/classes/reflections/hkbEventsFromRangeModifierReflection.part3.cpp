#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141de29c0
// finishLoadedObjecthkbEventRangeData   hkbeventsfromrangemodifierreflection.cpp:141
namespace f4m_141de29d0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbEventRangeData_f() {
}
}   // namespace f4m_141de29d0

// @f4 0x141de29d0
// cleanupLoadedObjecthkbEventRangeData   hkbeventsfromrangemodifierreflection.cpp:147
namespace f4m_141de29e0 {
// src: PC_PDB_2019 0x141de29e0

struct hkRefObj_141de29e0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkbClipTrigger_141de29e0 {
    uint8_t unk00[0x10];
    hkRefObj_141de29e0* m_pntr;
};

void target_141de29e0(hkbClipTrigger_141de29e0* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace f4m_141de29e0

// @f4 0x141de2a40
// finishLoadedObjecthkbEventRangeDataArray   hkbeventsfromrangemodifierreflection.cpp:205
namespace f4m_141de2a50 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e50ab0;

void finishLoadedObjecthkbEventRangeDataArray_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e50ab0;
    }
}
}   // namespace f4m_141de2a50

// @f4 0x141de2a60
// cleanupLoadedObjecthkbEventRangeDataArray   hkbeventsfromrangemodifierreflection.cpp:211
namespace f4m_141de2a70 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbEventRangeDataArray_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de2a70

// @f4 0x141de2a70
// getVtablehkbEventRangeDataArray   hkbeventsfromrangemodifierreflection.cpp:215
namespace f4m_141de2a80 {
extern unsigned char DAT_142e50ab0[];

void* getVtablehkbEventRangeDataArray_f()
{
    return DAT_142e50ab0;
}
}   // namespace f4m_141de2a80

// @f4 0x141de2a80
// finishLoadedObjecthkbEventsFromRangeModifier   hkbeventsfromrangemodifierreflection.cpp:314
namespace f4m_141de2a90 {
void hkbEventsFromRangeModifier_ctor(void* object);

void finishLoadedObjecthkbEventsFromRangeModifier_f(void* object)
{
    if (object != 0)
        hkbEventsFromRangeModifier_ctor(object);
}
}   // namespace f4m_141de2a90

// @f4 0x141de2aa0
// cleanupLoadedObjecthkbEventsFromRangeModifier   hkbeventsfromrangemodifierreflection.cpp:320
namespace f4m_141de2ab0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbEventsFromRangeModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de2ab0

// @f4 0x141de2ab0
// getVtablehkbEventsFromRangeModifier   hkbeventsfromrangemodifierreflection.cpp:324
namespace f4m_141de2ac0 {
// src: REASONED 0x141de2ac0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbEventsFromRangeModifier
{
public:
    hkbEventsFromRangeModifier(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[120];
};

void* getDefaulthkbEventsFromRangeModifierName()
{
    hkbEventsFromRangeModifier data(hkFinishLoadedObjectFlag(false));
    return data.m_name;
}
}   // namespace f4m_141de2ac0

// @f4 0x142afbd30
// `dynamic initializer for 'hkbEventRangeDataArrayClass''   hkbeventsfromrangemodifierreflection.cpp:195
namespace f4m_142afbd40 {
extern unsigned char hkbEventRangeDataArrayClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbEventRangeDataArrayClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEventRangeDataArrayClass()
{
    hkClass_ctor(hkbEventRangeDataArrayClass_f, "hkbEventRangeDataArray", hkReferencedObjectClass_f, 32, 0, 0, 0, 0, hkbEventRangeDataArrayClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afbd40

// @f4 0x142afbda0
// `dynamic initializer for 'hkbEventRangeDataArrayTypeInfo''   hkbeventsfromrangemodifierreflection.cpp:237
namespace f4m_142afbdb0 {
void finishLoadedObjecthkbEventRangeDataArray_f(void* object);
void cleanupLoadedObjecthkbEventRangeDataArray_f(void* object);
void* getVtablehkbEventRangeDataArray_f();

struct TypeInfo_142afbdb0
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142afbdb0 hkbEventRangeDataArrayTypeInfo_f;

// Registers the Havok type info for hkbEventRangeDataArray (src: STRING "hkbEventRangeDataArray").
void init_hkbEventRangeDataArrayTypeInfo()
{
    void* classInfo = getVtablehkbEventRangeDataArray_f();
    hkbEventRangeDataArrayTypeInfo_f.name = "hkbEventRangeDataArray";
    hkbEventRangeDataArrayTypeInfo_f.scopedName = "!hkbEventRangeDataArray";
    hkbEventRangeDataArrayTypeInfo_f.finishLoaded = finishLoadedObjecthkbEventRangeDataArray_f;
    hkbEventRangeDataArrayTypeInfo_f.cleanupLoaded = cleanupLoadedObjecthkbEventRangeDataArray_f;
    hkbEventRangeDataArrayTypeInfo_f.classInfo = classInfo;
    hkbEventRangeDataArrayTypeInfo_f.size = 0x20;
}
}   // namespace f4m_142afbdb0

// @f4 0x142afbe00
// `dynamic initializer for 'hkbEventRangeDataClass''   hkbeventsfromrangemodifierreflection.cpp:131
namespace f4m_142afbe10 {
extern unsigned char hkbEventRangeDataEnums[];
extern unsigned char hkbEventRangeData_Default[];
extern unsigned char hkbEventRangeDataClass_Members_f[];
extern unsigned char hkbEventRangeDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbEventRangeDataClass()
{
    hkClass_ctor(hkbEventRangeDataClass_f, "hkbEventRangeData", 0, 32, 0, 0, hkbEventRangeDataEnums, 1, hkbEventRangeDataClass_Members_f, 3, hkbEventRangeData_Default, 0, 0, 0);
}
}   // namespace f4m_142afbe10

// @f4 0x142afbe70
// `dynamic initializer for 'hkbEventRangeDataClass_Members''   hkbeventsfromrangemodifierreflection.cpp:94
namespace f4m_142afbe80 {
extern uint64_t hkbEventRangeDataEventRangeModeEnum;
extern uint64_t DAT_1438576f0;

void init_hkbEventRangeDataClass_Members()
{
    DAT_1438576f0 = hkbEventRangeDataEventRangeModeEnum;
}
}   // namespace f4m_142afbe80

// @f4 0x142afbe80
// `dynamic initializer for 'hkbEventsFromRangeModifierClass''   hkbeventsfromrangemodifierreflection.cpp:304
namespace f4m_142afbe90 {
extern unsigned char hkbEventsFromRangeModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbEventsFromRangeModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEventsFromRangeModifierClass()
{
    hkClass_ctor(hkbEventsFromRangeModifierClass_f, "hkbEventsFromRangeModifier", hkbModifierClass, 120, 0, 0, 0, 0, hkbEventsFromRangeModifier_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142afbe90

// @f4 0x142afbef0
// `dynamic initializer for 'hkbEventsFromRangeModifierTypeInfo''   hkbeventsfromrangemodifierreflection.cpp:346
namespace f4m_142afbf00 {
extern const char* hkbEventsFromRangeModifierTypeInfo_f;
extern const char* DAT_146567098;
extern void* DAT_1465670a0;
extern void* DAT_1465670a8;
extern void* DAT_1465670b0;
extern unsigned __int64 DAT_1465670b8;
void* getVtablehkbEventsFromRangeModifier_f();
void finishLoadedObjecthkbEventsFromRangeModifier_f(void* apObject);
void cleanupLoadedObjecthkbEventsFromRangeModifier_f(void* apObject);

void init_hkbEventsFromRangeModifierTypeInfo()
{
	void* pType = getVtablehkbEventsFromRangeModifier_f();
	hkbEventsFromRangeModifierTypeInfo_f = "hkbEventsFromRangeModifier";
	DAT_146567098 = "!hkbEventsFromRangeModifier";
	DAT_1465670a0 = finishLoadedObjecthkbEventsFromRangeModifier_f;
	DAT_1465670a8 = cleanupLoadedObjecthkbEventsFromRangeModifier_f;
	DAT_1465670b0 = pType;
	DAT_1465670b8 = 0x78;
}
}   // namespace f4m_142afbf00
