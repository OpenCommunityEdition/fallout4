#include "f4_common.h"
#include <new>

// @f4 0x141de41d0
// getVtablehkbGetHandleOnBoneModifier   hkbgethandleonbonemodifierreflection.cpp:158
namespace f4m_141de41e0 {
class hkFinishLoadedObjectFlag
{
public:
	hkFinishLoadedObjectFlag() : m_finishing(0) {}
	int m_finishing;
};

class hkbGetHandleOnBoneModifier
{
public:
	hkbGetHandleOnBoneModifier(hkFinishLoadedObjectFlag flag);
	uint8_t raw[0x70];
};

void* getVtablehkbGetHandleOnBoneModifier();

// src: PC_PDB_2019 0x141de41e0
void* getVtablehkbGetHandleOnBoneModifier()
{
	union
	{
		__declspec(align(16)) void* ptr;
		char buf[sizeof(hkbGetHandleOnBoneModifier)];
	} u;
	hkFinishLoadedObjectFlag f;
	new (u.buf) hkbGetHandleOnBoneModifier(f);
	return u.ptr;
}
}   // namespace f4m_141de41e0
