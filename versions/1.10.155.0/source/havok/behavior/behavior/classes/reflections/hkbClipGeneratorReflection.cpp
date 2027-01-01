#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1418e1c50
// finishLoadedObjecthkbClipGeneratorEcho   hkbclipgeneratorreflection.cpp:107
namespace f4m_1418e1c60 {
void finishLoadedObjecthkbClipGeneratorEcho_f()
{
}
}   // namespace f4m_1418e1c60

// @f4 0x1418e1c60
// cleanupLoadedObjecthkbClipGeneratorEcho   hkbclipgeneratorreflection.cpp:113
namespace f4m_1418e1c70 {
void cleanupLoadedObjecthkbClipGeneratorEcho_f()
{
}
}   // namespace f4m_1418e1c70

// @f4 0x1418e1c70
// finishLoadedObjecthkbClipGenerator   hkbclipgeneratorreflection.cpp:223
namespace f4m_1418e1c80 {
void hkbClipGenerator_ctor(void* object);

void finishLoadedObjecthkbClipGenerator_f(void* object)
{
    if (object != 0)
        hkbClipGenerator_ctor(object);
}
}   // namespace f4m_1418e1c80

// @f4 0x1418e1c90
// cleanupLoadedObjecthkbClipGenerator   hkbclipgeneratorreflection.cpp:229
namespace f4m_1418e1ca0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbClipGenerator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418e1ca0

// @f4 0x1418e1ca0
// getVtablehkbClipGenerator   hkbclipgeneratorreflection.cpp:233
namespace f4m_1418e1cb0 {
void hkbClipGenerator_ctor(void* pObject, int flag);

void* getVtablehkbClipGenerator_f()
{
    char object[0x160];
    hkbClipGenerator_ctor(object, 0);
    return *(void**)object;
}
}   // namespace f4m_1418e1cb0

// @f4 0x1418e1cd0
// finishLoadedObjecthkbClipTrigger   hkbclipgeneratorreflection.cpp:313
namespace f4m_1418e1ce0 {
void hkbClipTrigger_ctor(void* object);

void finishLoadedObjecthkbClipTrigger_f(void* object)
{
    if (object != 0)
        hkbClipTrigger_ctor(object);
}
}   // namespace f4m_1418e1ce0

// @f4 0x1418e1cf0
// cleanupLoadedObjecthkbClipTrigger   hkbclipgeneratorreflection.cpp:319
namespace f4m_1418e1d00 {
// src: PC_PDB_2019 0x1418e1d00

struct hkRefObj_1418e1d00 {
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

struct hkbClipTrigger_1418e1d00 {
    uint8_t unk00[0x10];
    hkRefObj_1418e1d00* m_pntr;
};

void target_1418e1d00(hkbClipTrigger_1418e1d00* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace f4m_1418e1d00

// @f4 0x1418e1d60
// finishLoadedObjecthkbClipTriggerArray   hkbclipgeneratorreflection.cpp:366
namespace f4m_1418e1d70 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142dce260;

void finishLoadedObjecthkbClipTriggerArray_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dce260;
    }
}
}   // namespace f4m_1418e1d70

// @f4 0x1418e1d80
// cleanupLoadedObjecthkbClipTriggerArray   hkbclipgeneratorreflection.cpp:372
namespace f4m_1418e1d90 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbClipTriggerArray_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418e1d90

// @f4 0x1418e1d90
// getVtablehkbClipTriggerArray   hkbclipgeneratorreflection.cpp:376
namespace f4m_1418e1da0 {
extern unsigned char DAT_142dce260[];

void* getVtablehkbClipTriggerArray_f()
{
    return DAT_142dce260;
}
}   // namespace f4m_1418e1da0

// @f4 0x1418e1da0
// hkArray<hkbClipTrigger,hkContainerHeapAllocator>::hkArray<hkbClipTrigger,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_1418e1db0 {
// src: PC_PDB_2019 0x1418e1db0  hkbClipGenerator::Echo::Echo(hkFinishLoadedObjectFlag flag)
struct hkArray_ctor
{
    hkArray_ctor();
};

hkArray_ctor::hkArray_ctor()
{
}
}   // namespace f4m_1418e1db0

// @f4 0x1418e1db0
// hkArrayBase<hkbClipTrigger>::hkArrayBase<hkbClipTrigger>   hkarray.h:291
namespace f4m_1418e1dc0 {
// src: PC_PDB_2019 0x1418e1dc0  hkArrayBase<hkbClipTrigger>::hkArrayBase<hkbClipTrigger>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_ctor
{
    hkArrayBase_ctor();
};

hkArrayBase_ctor::hkArrayBase_ctor()
{
}
}   // namespace f4m_1418e1dc0

// @f4 0x1418e1dc0
// hkbClipGenerator::Echo::Echo   hkbclipgenerator.h:182
namespace f4m_1418e1dd0 {
// src: PC_PDB_2019 0x1418e1dd0  
struct hkbClipGenerator_Echo_ctor
{
    hkbClipGenerator_Echo_ctor();
};

hkbClipGenerator_Echo_ctor::hkbClipGenerator_Echo_ctor()
{
}
}   // namespace f4m_1418e1dd0

// @f4 0x1418e1dd0
// hkbClipTriggerArray::hkbClipTriggerArray   hkbclipgenerator.h:101
namespace f4m_1418e1de0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dce260[];

Object* hkbClipTriggerArray_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142dce260;
    return apArg1;
}
}   // namespace f4m_1418e1de0

// @f4 0x1418e1de0
// hkbClipGenerator::Echo::operator new   hkbclipgenerator.h:177
namespace f4m_1418e1df0 {
// src: PC_PDB_2019 0x1418e1df0  static void* hkbClipTrigger::operator new(unsigned __int64, void* p)
void* hkbClipGenerator_Echo_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1418e1df0

// @f4 0x1418e1df0
// hkbClipGenerator::operator new   hkbclipgenerator.h:110
namespace f4m_1418e1e00 {
// src: PC_PDB_2019 0x1418e1e00  static void* hkbClipGenerator::operator new(unsigned __int64, void* p)
void* hkbClipGenerator_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1418e1e00

// @f4 0x1418e1e00
// hkbClipTrigger::operator new   hkbclipgenerator.h:34
namespace f4m_1418e1e10 {
// src: PC_PDB_2019 0x1418e1e10  static void* hkbClipTriggerArray::operator new(unsigned __int64, void* p)
void* hkbClipTrigger_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1418e1e10

// @f4 0x1418e1e10
// hkbClipTriggerArray::operator new   hkbclipgenerator.h:90
namespace f4m_1418e1e20 {
// src: PC_PDB_2019 0x1418e1e20  static void* hkbClipTriggerArray::operator new(unsigned __int64, void* p)
void* hkbClipTriggerArray_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1418e1e20

// @f4 0x142ae2b30
// `dynamic initializer for 'hkbClipGenerator::Members''   hkbclipgeneratorreflection.cpp:159
namespace f4m_142ae2b40 {
extern uint64_t hkbClipGeneratorPlaybackModeEnum;
extern uint64_t DAT_1438335a8;

void init_Members()
{
    DAT_1438335a8 = hkbClipGeneratorPlaybackModeEnum;
}
}   // namespace f4m_142ae2b40

// @f4 0x142ae2b40
// `dynamic initializer for 'hkbClipGeneratorClass''   hkbclipgeneratorreflection.cpp:213
namespace f4m_142ae2b50 {
// init_hkbClipGeneratorClass: static initialiser for the reflection class record of "hkbClipGenerator".

struct hkClassRecord
{
    unsigned char pad00[0x50];
};

extern unsigned char hkbClipGeneratorEnums[];
extern unsigned char hkbClipGenerator_Default[];
extern unsigned char hkbClipGenerator_Members[];
extern hkClassRecord hkbGeneratorClass;
extern hkClassRecord hkbClipGeneratorClass_f;

void hkClass_ctor(hkClassRecord* a_class, const char* a_name, const hkClassRecord* a_parent, int a_objectSize,
                   const void* a_interfaces, int a_numInterfaces, const void* a_enums, int a_numEnums,
                   const void* a_members, int a_numMembers, const void* a_defaults, const void* a_attributes,
                   uint32_t a_flags, int a_version);

void init_hkbClipGeneratorClass()
{
    hkClass_ctor(&hkbClipGeneratorClass_f, "hkbClipGenerator", &hkbGeneratorClass, 0x160, 0, 0, hkbClipGeneratorEnums, 2, hkbClipGenerator_Members, 0x1c, hkbClipGenerator_Default, 0, 0, 4);
}
}   // namespace f4m_142ae2b50

// @f4 0x142ae2bc0
// `dynamic initializer for 'hkbClipGeneratorEchoClass''   hkbclipgeneratorreflection.cpp:97
namespace f4m_142ae2bd0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkbClipGenerator_EchoClass_Members[];
extern unsigned char hkbClipGeneratorEchoClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkbClipGeneratorEchoClass()
{
    hkClass_ctor(hkbClipGeneratorEchoClass_f, "hkbClipGeneratorEcho", 0, 16,
                  0, 0, 0, 0, hkbClipGenerator_EchoClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae2bd0

// @f4 0x142ae2c20
// `dynamic initializer for 'hkbClipGeneratorTypeInfo''   hkbclipgeneratorreflection.cpp:255
namespace f4m_142ae2c30 {
extern const char* hkbClipGeneratorTypeInfo_f;
extern const char* DAT_145b07918;
extern void* DAT_145b07920;
extern void* DAT_145b07928;
extern void* DAT_145b07930;
extern unsigned __int64 DAT_145b07938;
void* getVtablehkbClipGenerator_f();
void finishLoadedObjecthkbClipGenerator_f(void* apObject);
void cleanupLoadedObjecthkbClipGenerator_f(void* apObject);

void init_hkbClipGeneratorTypeInfo()
{
	void* pType = getVtablehkbClipGenerator_f();
	hkbClipGeneratorTypeInfo_f = "hkbClipGenerator";
	DAT_145b07918 = "!hkbClipGenerator";
	DAT_145b07920 = finishLoadedObjecthkbClipGenerator_f;
	DAT_145b07928 = cleanupLoadedObjecthkbClipGenerator_f;
	DAT_145b07930 = pType;
	DAT_145b07938 = 0x160;
}
}   // namespace f4m_142ae2c30

// @f4 0x142ae2c80
// `dynamic initializer for 'hkbClipTriggerArrayClass''   hkbclipgeneratorreflection.cpp:356
namespace f4m_142ae2c90 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkbClipTriggerArrayClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbClipTriggerArrayClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkbClipTriggerArrayClass()
{
    hkClass_ctor(hkbClipTriggerArrayClass_f, "hkbClipTriggerArray", hkReferencedObjectClass_f, 32,
                  0, 0, 0, 0, hkbClipTriggerArrayClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae2c90

// @f4 0x142ae2cf0
// `dynamic initializer for 'hkbClipTriggerArrayTypeInfo''   hkbclipgeneratorreflection.cpp:398
namespace f4m_142ae2d00 {
extern const char* hkbClipTriggerArrayTypeInfo_f;
extern const char* DAT_145b079e8;
extern void* DAT_145b079f0;
extern void* DAT_145b079f8;
extern void* DAT_145b07a00;
extern unsigned __int64 DAT_145b07a08;
void* getVtablehkbClipTriggerArray_f();
void finishLoadedObjecthkbClipTriggerArray_f(void* apObject);
void cleanupLoadedObjecthkbClipTriggerArray_f(void* apObject);

void init_hkbClipTriggerArrayTypeInfo()
{
	void* pType = getVtablehkbClipTriggerArray_f();
	hkbClipTriggerArrayTypeInfo_f = "hkbClipTriggerArray";
	DAT_145b079e8 = "!hkbClipTriggerArray";
	DAT_145b079f0 = finishLoadedObjecthkbClipTriggerArray_f;
	DAT_145b079f8 = cleanupLoadedObjecthkbClipTriggerArray_f;
	DAT_145b07a00 = pType;
	DAT_145b07a08 = 0x20;
}
}   // namespace f4m_142ae2d00

// @f4 0x142ae2d50
// `dynamic initializer for 'hkbClipTriggerClass''   hkbclipgeneratorreflection.cpp:303
namespace f4m_142ae2d60 {
extern unsigned char hkbClipTrigger_Default[];
extern unsigned char hkbClipTriggerClass_Members[];
extern unsigned char hkbClipTriggerClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbClipTriggerClass()
{
    hkClass_ctor(hkbClipTriggerClass_f, "hkbClipTrigger", 0, 32, 0, 0, 0, 0, hkbClipTriggerClass_Members, 5, hkbClipTrigger_Default, 0, 0, 1);
}
}   // namespace f4m_142ae2d60
