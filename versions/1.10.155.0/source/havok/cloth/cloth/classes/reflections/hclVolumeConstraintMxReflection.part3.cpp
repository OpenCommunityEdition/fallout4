#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <stddef.h>

// @f4 0x141e05140
// cleanupLoadedObjecthclVolumeConstraintMx   hclvolumeconstraintmxreflection.cpp:270
namespace f4m_141e05150 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclVolumeConstraintMx_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e05150

// @f4 0x141e05240
// hclVolumeConstraintMx::hclVolumeConstraintMx   hclvolumeconstraintmx.h:148
namespace f4m_141e05250 {
// The default constructor of hclVolumeConstraintMx: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (17).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e05250 {
    NameString_141e05250() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141e05250   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclVolumeConstraintMx : public hclConstraintSet {
public:
    hclVolumeConstraintMx();
    virtual ~hclVolumeConstraintMx();
};

hclVolumeConstraintMx::hclVolumeConstraintMx()
{
    type = 17;
}
}   // namespace f4m_141e05250

// @f4 0x142b102f0
// `dynamic initializer for 'hclVolumeConstraintMxTypeInfo''   hclvolumeconstraintmxreflection.cpp:296
namespace f4m_142b10300 {
extern const char* hclVolumeConstraintMxTypeInfo_f;
extern const char* DAT_146574488;
extern void* DAT_146574490;
extern void* DAT_146574498;
extern void* DAT_1465744a0;
extern unsigned __int64 DAT_1465744a8;
void* getVtablehclVolumeConstraintMx();
void finishLoadedObjecthclVolumeConstraintMx(void* apObject);
void cleanupLoadedObjecthclVolumeConstraintMx_f(void* apObject);

void init_hclVolumeConstraintMxTypeInfo()
{
	void* pType = getVtablehclVolumeConstraintMx();
	hclVolumeConstraintMxTypeInfo_f = "hclVolumeConstraintMx";
	DAT_146574488 = "!hclVolumeConstraintMx";
	DAT_146574490 = finishLoadedObjecthclVolumeConstraintMx;
	DAT_146574498 = cleanupLoadedObjecthclVolumeConstraintMx_f;
	DAT_1465744a0 = pType;
	DAT_1465744a8 = 0x60;
}
}   // namespace f4m_142b10300
