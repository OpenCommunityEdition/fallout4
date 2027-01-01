#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "NiPoint3.h"
#include <math.h>
#include "NiExtraData.h"
#include "NiObject.h"
#include "NiPoint3A.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include <DirectXMath.h>
#include <DirectXPackedVector.h>
#include <stddef.h>
#include "BSTArray.h"
#include <float.h>
#include <new>
#include "Setting.h"

// @f4 0x141c58a40
// NiPSysMeshEmitter::LoadBinary   nipsysmeshemitter.cpp:640
namespace f4m_141c58a50 {
// NiPSysMeshEmitter::LoadBinary (vtable slot 27): loads the base emitter
// data, the mesh link array, the initial velocity and emission types and the
// emission axis.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void NiStream_ReadLinkID(NiStream* stream);
void NiPoint3_LoadBinary(NiPoint3* point, NiStream* stream);
struct NiPSysMeshEmitter
{
	char pad00[0xE0];
	uint32_t velocityType;   // +0xE0
	uint32_t emissionType;   // +0xE4
	char padE8[8];
	NiPoint3 emissionAxis;   // +0xF0
};

void NiPSysEmitter_LoadBinary(NiPSysMeshEmitter* self, NiStream* stream);
void NiStream_ReadMultipleLinkIDs(NiStream* stream);

void NiPSysMeshEmitter_LoadBinary(NiPSysMeshEmitter* self, NiStream* stream)
{
	NiPSysEmitter_LoadBinary(self, stream);
	NiStream_ReadMultipleLinkIDs(stream);
	StreamRead(stream, &self->velocityType, 4);
	StreamRead(stream, &self->emissionType, 4);
	NiPoint3_LoadBinary(&self->emissionAxis, stream);
}
}   // namespace f4m_141c58a50
