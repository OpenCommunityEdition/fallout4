#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>

// @f4 0x141c622a0
// NiPSysCylinderEmitter::LoadBinary   nipsyscylinderemitter.cpp:92
namespace f4m_141c622b0 {
// NiPSysCylinderEmitter::LoadBinary (vtable slot 27): loads the base volume
// emitter data, then the radius and height.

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
struct NiPSysCylinderEmitter
{
	char pad00[0x78];
	float radius;  // +0x78
	float height;  // +0x7C
};

void NiPSysVolumeEmitter_LoadBinary(NiPSysCylinderEmitter* self, NiStream* stream);

void NiPSysCylinderEmitter_LoadBinary(NiPSysCylinderEmitter* self, NiStream* stream)
{
	NiPSysVolumeEmitter_LoadBinary(self, stream);
	StreamRead(stream, &self->radius, 4);
	StreamRead(stream, &self->height, 4);
}
}   // namespace f4m_141c622b0
