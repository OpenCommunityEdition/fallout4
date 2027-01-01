#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include "NiObject.h"
#include <stddef.h>
#include "BSTArray.h"

// @f4 0x141c6f080
// NiPSysDragModifier::LoadBinary   nipsysdragmodifier.cpp:173
namespace f4m_141c6f090 {
// NiPSysDragModifier::LoadBinary (vtable slot 27): loads the base modifier
// data, the drag object link, the drag axis, percentage, range and falloff.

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
struct NiPSysDragModifier
{
	char pad00[0x38];
	NiPoint3 dragAxis;  // +0x38
	float percentage;   // +0x44
	float range;        // +0x48
	float rangeFalloff; // +0x4C
};

void NiPSysModifier_LoadBinary(NiPSysDragModifier* self, NiStream* stream);

void NiPSysDragModifier_LoadBinary(NiPSysDragModifier* self, NiStream* stream)
{
	NiPSysModifier_LoadBinary(self, stream);
	NiStream_ReadLinkID(stream);
	NiPoint3_LoadBinary(&self->dragAxis, stream);
	StreamRead(stream, &self->percentage, 4);
	StreamRead(stream, &self->range, 4);
	StreamRead(stream, &self->rangeFalloff, 4);
}
}   // namespace f4m_141c6f090
