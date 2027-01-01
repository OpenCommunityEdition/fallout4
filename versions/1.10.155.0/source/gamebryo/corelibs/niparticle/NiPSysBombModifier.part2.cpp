#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <type_traits>

// @f4 0x141c6a7d0
// NiPSysBombModifier::LoadBinary   nipsysbombmodifier.cpp:189
namespace f4m_141c6a7e0 {
// NiPSysBombModifier::LoadBinary (vtable slot 27): loads the base modifier
// data, the bomb object link, the axis, decay, delta-v and decay/symmetry types.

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
struct NiPSysBombModifier
{
	char pad00[0x38];
	NiPoint3 bombAxis;      // +0x38
	float decay;            // +0x44
	float deltaV;           // +0x48
	uint32_t decayType;     // +0x4C
	uint32_t symmetryType;  // +0x50
};

void NiPSysModifier_LoadBinary(NiPSysBombModifier* self, NiStream* stream);

void NiPSysBombModifier_LoadBinary(NiPSysBombModifier* self, NiStream* stream)
{
	NiPSysModifier_LoadBinary(self, stream);
	NiStream_ReadLinkID(stream);
	NiPoint3_LoadBinary(&self->bombAxis, stream);
	StreamRead(stream, &self->decay, 4);
	StreamRead(stream, &self->deltaV, 4);
	StreamRead(stream, &self->decayType, 4);
	StreamRead(stream, &self->symmetryType, 4);
}
}   // namespace f4m_141c6a7e0
