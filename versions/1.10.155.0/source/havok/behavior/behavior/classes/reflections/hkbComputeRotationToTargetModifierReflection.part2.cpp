#include "f4_common.h"
#include <new>

// @f4 0x141de1530
// getVtablehkbComputeRotationToTargetModifier   hkbcomputerotationtotargetmodifierreflection.cpp:189
namespace f4m_141de1540 {
class hkFinishLoadedObjectFlag
{
public:
	hkFinishLoadedObjectFlag() : m_finishing(0) {}
	int m_finishing;
};

class hkbComputeRotationToTargetModifier
{
public:
	hkbComputeRotationToTargetModifier(hkFinishLoadedObjectFlag flag);
	char pad[0xd0];
};

// src: PC_PDB_2019 0x141de1540
void* getVtablehkbComputeRotationToTargetModifier()
{
	union { void* ptr; char buf[sizeof(hkbComputeRotationToTargetModifier)]; } u;
	hkFinishLoadedObjectFlag f;
	new (u.buf) hkbComputeRotationToTargetModifier(f);
	return u.ptr;
}
}   // namespace f4m_141de1540
