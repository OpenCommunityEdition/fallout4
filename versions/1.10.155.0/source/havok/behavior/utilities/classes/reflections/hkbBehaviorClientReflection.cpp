#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141deddd0
// finishLoadedObjecthkbClientCharacterState   hkbbehaviorclientreflection.cpp:98
namespace f4m_141dedde0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbClientCharacterState_ctor(void* apThis);

void finishLoadedObjecthkbClientCharacterState_f(void* apThis)
{
	if (apThis)
		hkbClientCharacterState_ctor(apThis);
}
}   // namespace f4m_141dedde0

// @f4 0x141deddf0
// cleanupLoadedObjecthkbClientCharacterState   hkbbehaviorclientreflection.cpp:104
namespace f4m_141dede00 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbClientCharacterState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dede00

// @f4 0x141dede00
// getVtablehkbClientCharacterState   hkbbehaviorclientreflection.cpp:108
namespace f4m_141dede10 {
// src: REASONED 0x141dede10
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbClientCharacterState
{
public:
	hkbClientCharacterState(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x118];
};

void* getVtablehkbClientCharacterState()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbClientCharacterState obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141dede10

// @f4 0x142b03d30
// `dynamic initializer for 'hkbClientCharacterStateClass''   hkbbehaviorclientreflection.cpp:88
namespace f4m_142b03d40 {
extern unsigned char hkbClientCharacterStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbClientCharacterStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbClientCharacterStateClass()
{
    hkClass_ctor(hkbClientCharacterStateClass_f, "hkbClientCharacterState", hkReferencedObjectClass_f, 288, 0, 0, 0, 0, hkbClientCharacterStateClass_Members, 21, 0, 0, 0, 2);
}
}   // namespace f4m_142b03d40

// @f4 0x142b03da0
// `dynamic initializer for 'hkbClientCharacterStateTypeInfo''   hkbbehaviorclientreflection.cpp:130
namespace f4m_142b03db0 {
extern const char* hkbClientCharacterStateTypeInfo_f;
extern const char* DAT_14656c2c8;
extern void* DAT_14656c2d0;
extern void* DAT_14656c2d8;
extern void* DAT_14656c2e0;
extern unsigned __int64 DAT_14656c2e8;
void* getVtablehkbClientCharacterState_f();
void finishLoadedObjecthkbClientCharacterState_f(void* apObject);
void cleanupLoadedObjecthkbClientCharacterState_f(void* apObject);

void init_hkbClientCharacterStateTypeInfo()
{
	void* pType = getVtablehkbClientCharacterState_f();
	hkbClientCharacterStateTypeInfo_f = "hkbClientCharacterState";
	DAT_14656c2c8 = "!hkbClientCharacterState";
	DAT_14656c2d0 = finishLoadedObjecthkbClientCharacterState_f;
	DAT_14656c2d8 = cleanupLoadedObjecthkbClientCharacterState_f;
	DAT_14656c2e0 = pType;
	DAT_14656c2e8 = 0x120;
}
}   // namespace f4m_142b03db0
