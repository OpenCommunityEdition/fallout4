// @f4 0x141dd3dc0
// hkArrayBase<hknpCharacterProxy::ObjectInteraction>::_append   hkarray.inl:406
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#define _append hkArrayBase_append
#include "hkPlanarPrelude.h"

namespace hknpCharacterProxy
{
struct ObjectInteraction
{
	int m_bodyId;
	hkVector4f m_impulse;
	hkVector4f m_impulsePosition;
};
}

// src: PC_PDB_2019 0x141dd3dd0
void (hkArrayBase<hknpCharacterProxy::ObjectInteraction>::*g_target)(hkMemoryAllocator&, hknpCharacterProxy::ObjectInteraction const*, int) = &hkArrayBase<hknpCharacterProxy::ObjectInteraction>::hkArrayBase_append;
