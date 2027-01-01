#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de7060
// finishLoadedObjecthkbSequenceInternalState   hkbsequenceinternalstatereflection.cpp:71
namespace f4m_141de7070 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e005c0;

void finishLoadedObjecthkbSequenceInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e005c0;
    }
}
}   // namespace f4m_141de7070

// @f4 0x141de7080
// cleanupLoadedObjecthkbSequenceInternalState   hkbsequenceinternalstatereflection.cpp:77
namespace f4m_141de7090 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbSequenceInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de7090

// @f4 0x141de7090
// getVtablehkbSequenceInternalState   hkbsequenceinternalstatereflection.cpp:81
namespace f4m_141de70a0 {
extern unsigned char DAT_142e005c0[];

void* getVtablehkbSequenceInternalState_f()
{
    return DAT_142e005c0;
}
}   // namespace f4m_141de70a0

// @f4 0x141de70a0
// hkbSequenceInternalState::hkbSequenceInternalState   hkbsequenceinternalstate.h:33
namespace f4m_141de70b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e005c0[];

Object* hkbSequenceInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e005c0;
    return apArg1;
}
}   // namespace f4m_141de70b0

// @f4 0x141de70b0
// hkbSequenceInternalState::operator new   hkbsequenceinternalstate.h:24
namespace f4m_141de70c0 {
class hkbSequenceInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbSequenceInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de70c0

// @f4 0x142aff1f0
// `dynamic initializer for 'hkbSequenceInternalStateClass''   hkbsequenceinternalstatereflection.cpp:61
namespace f4m_142aff200 {
extern unsigned char hkbSequenceInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbSequenceInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbSequenceInternalStateClass()
{
    hkClass_ctor(hkbSequenceInternalStateClass_f, "hkbSequenceInternalState", hkReferencedObjectClass_f, 88, 0, 0, 0, 0, hkbSequenceInternalStateClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142aff200

// @f4 0x142aff260
// `dynamic initializer for 'hkbSequenceInternalStateTypeInfo''   hkbsequenceinternalstatereflection.cpp:103
namespace f4m_142aff270 {
extern const void* hkbSequenceInternalStateTypeInfo_f;
extern const void* DAT_1465690f8;
extern void (*DAT_146569100)();
extern void (*DAT_146569108)();
extern void* DAT_146569110;
extern unsigned __int64 DAT_146569118;
extern char DAT_142e5c4c0[];
extern char DAT_142e5c4e0[];
void* getVtablehkbSequenceInternalState_f();
void finishLoadedObjecthkbSequenceInternalState_f();
void cleanupLoadedObjecthkbSequenceInternalState_f();

void init_hkbSequenceInternalStateTypeInfo()
{
	void* pResult = getVtablehkbSequenceInternalState_f();
	hkbSequenceInternalStateTypeInfo_f = DAT_142e5c4c0;
	DAT_1465690f8 = DAT_142e5c4e0;
	DAT_146569100 = finishLoadedObjecthkbSequenceInternalState_f;
	DAT_146569108 = cleanupLoadedObjecthkbSequenceInternalState_f;
	DAT_146569110 = pResult;
	DAT_146569118 = 0x58;
}
}   // namespace f4m_142aff270
