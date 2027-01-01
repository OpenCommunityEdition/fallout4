#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141e01100
// finishLoadedObjecthclSimpleWindAction   hclsimplewindactionreflection.cpp:73
namespace f4m_141e01110 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e8c3a8;

void finishLoadedObjecthclSimpleWindAction_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e8c3a8;
    }
}
}   // namespace f4m_141e01110

// @f4 0x141e01120
// cleanupLoadedObjecthclSimpleWindAction   hclsimplewindactionreflection.cpp:79
namespace f4m_141e01130 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclSimpleWindAction_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e01130

// @f4 0x141e01130
// getVtablehclSimpleWindAction   hclsimplewindactionreflection.cpp:83
namespace f4m_141e01140 {
// src: reasoned name

extern unsigned char DAT_142e8c3a8[];

void* getVtablehclSimpleWindAction_f()
{
    return DAT_142e8c3a8;
}
}   // namespace f4m_141e01140

// @f4 0x141e01150
// hclSimpleWindAction::hclSimpleWindAction   hclsimplewindaction.h:85
namespace f4m_141e01160 {
struct DispatchObject141e01160 { const void* dispatch; };
extern const char DAT_142e8c3a8[];

DispatchObject141e01160* hclSimpleWindAction_ctor(DispatchObject141e01160* self)
{
    self->dispatch = DAT_142e8c3a8;
    return self;
}
}   // namespace f4m_141e01160

// @f4 0x142b0e4e0
// `dynamic initializer for 'hclSimpleWindActionClass''   hclsimplewindactionreflection.cpp:63
namespace f4m_142b0e4f0 {
extern unsigned char hclSimpleWindAction_Members[];
extern unsigned char hclActionClass[];
extern unsigned char hclSimpleWindActionClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclSimpleWindActionClass()
{
    hkClass_ctor(hclSimpleWindActionClass_f, "hclSimpleWindAction", hclActionClass, 80, 0, 0, 0, 0, hclSimpleWindAction_Members, 7, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e4f0

// @f4 0x142b0e550
// `dynamic initializer for 'hclSimpleWindActionTypeInfo''   hclsimplewindactionreflection.cpp:105
namespace f4m_142b0e560 {
extern const void* hclSimpleWindActionTypeInfo_f;
extern const void* DAT_146573068;
extern void (*DAT_146573070)();
extern void (*DAT_146573078)();
extern void* DAT_146573080;
extern unsigned __int64 DAT_146573088;
extern char DAT_142e8c3e8[];
extern char DAT_142e8c400[];
void* getVtablehclSimpleWindAction_f();
void finishLoadedObjecthclSimpleWindAction_f();
void cleanupLoadedObjecthclSimpleWindAction_f();

void init_hclSimpleWindActionTypeInfo()
{
	void* pResult = getVtablehclSimpleWindAction_f();
	hclSimpleWindActionTypeInfo_f = DAT_142e8c3e8;
	DAT_146573068 = DAT_142e8c400;
	DAT_146573070 = finishLoadedObjecthclSimpleWindAction_f;
	DAT_146573078 = cleanupLoadedObjecthclSimpleWindAction_f;
	DAT_146573080 = pResult;
	DAT_146573088 = 0x50;
}
}   // namespace f4m_142b0e560
