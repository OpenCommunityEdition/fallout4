#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x1419ccea0
// finishLoadedObjecthkbSequenceStringData   hkbsequencestringdatareflection.cpp:70
namespace f4m_1419cceb0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142def528;

void finishLoadedObjecthkbSequenceStringData_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142def528;
    }
}
}   // namespace f4m_1419cceb0

// @f4 0x1419ccec0
// cleanupLoadedObjecthkbSequenceStringData   hkbsequencestringdatareflection.cpp:76
namespace f4m_1419cced0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbSequenceStringData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419cced0

// @f4 0x1419cced0
// getVtablehkbSequenceStringData   hkbsequencestringdatareflection.cpp:80
namespace f4m_1419ccee0 {
extern unsigned char DAT_142def528[];

void* getVtablehkbSequenceStringData_f()
{
    return DAT_142def528;
}
}   // namespace f4m_1419ccee0

// @f4 0x142ae6700
// `dynamic initializer for 'hkbSequenceStringDataClass''   hkbsequencestringdatareflection.cpp:60
namespace f4m_142ae6710 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkbSequenceStringDataClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbSequenceStringDataClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkbSequenceStringDataClass()
{
    hkClass_ctor(hkbSequenceStringDataClass_f, "hkbSequenceStringData", hkReferencedObjectClass_f, 48,
                  0, 0, 0, 0, hkbSequenceStringDataClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae6710

// @f4 0x142ae6770
// `dynamic initializer for 'hkbSequenceStringDataTypeInfo''   hkbsequencestringdatareflection.cpp:102
namespace f4m_142ae6780 {
extern const char* hkbSequenceStringDataTypeInfo_f;
extern const char* DAT_145b0a0e8;
extern void* DAT_145b0a0f0;
extern void* DAT_145b0a0f8;
extern void* DAT_145b0a100;
extern unsigned __int64 DAT_145b0a108;
void* getVtablehkbSequenceStringData_f();
void finishLoadedObjecthkbSequenceStringData_f(void* apObject);
void cleanupLoadedObjecthkbSequenceStringData_f(void* apObject);

void init_hkbSequenceStringDataTypeInfo()
{
	void* pType = getVtablehkbSequenceStringData_f();
	hkbSequenceStringDataTypeInfo_f = "hkbSequenceStringData";
	DAT_145b0a0e8 = "!hkbSequenceStringData";
	DAT_145b0a0f0 = finishLoadedObjecthkbSequenceStringData_f;
	DAT_145b0a0f8 = cleanupLoadedObjecthkbSequenceStringData_f;
	DAT_145b0a100 = pType;
	DAT_145b0a108 = 0x30;
}
}   // namespace f4m_142ae6780
