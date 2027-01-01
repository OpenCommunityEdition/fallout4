#include "f4_common.h"
#include <stddef.h>
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "NiRefObject.h"
#include "MemoryManager.h"

// @f4 0x141c6cab0
// NiPSysBoxEmitter::LoadBinary   nipsysboxemitter.cpp:88
namespace f4m_141c6cac0 {
// NiPSysBoxEmitter::LoadBinary (vtable slot 27): loads the base volume
// emitter data, then the width, height and depth.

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
struct NiPSysBoxEmitter
{
	char pad00[0x78];
	float width;   // +0x78
	float height;  // +0x7C
	float depth;   // +0x80
};

void NiPSysVolumeEmitter_LoadBinary(NiPSysBoxEmitter* self, NiStream* stream);

void NiPSysBoxEmitter_LoadBinary(NiPSysBoxEmitter* self, NiStream* stream)
{
	NiPSysVolumeEmitter_LoadBinary(self, stream);
	StreamRead(stream, &self->width, 4);
	StreamRead(stream, &self->height, 4);
	StreamRead(stream, &self->depth, 4);
}
}   // namespace f4m_141c6cac0
