#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141c80cc0
// NiPSysCollider::LoadBinary   nipsyscollider.cpp:147
namespace f4m_141c80cd0 {
// NiPSysCollider::LoadBinary (vtable slot 27): loads the base object data,
// the bounce factor, the spawn/die flags and three links.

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
struct NiPSysCollider
{
	char pad00[0x10];
	float bounce;         // +0x10
	bool spawnOnCollide;  // +0x14
	bool dieOnCollide;    // +0x15
};

void NiObject_LoadBinary(NiPSysCollider* self, NiStream* stream);

void NiPSysCollider_LoadBinary(NiPSysCollider* self, NiStream* stream)
{
	NiObject_LoadBinary(self, stream);
	StreamRead(stream, &self->bounce, 4);
	char spawn;
	StreamRead(stream, &spawn, 1);
	self->spawnOnCollide = spawn != 0;
	char die;
	StreamRead(stream, &die, 1);
	self->dieOnCollide = die != 0;
	NiStream_ReadLinkID(stream);
	NiStream_ReadLinkID(stream);
	NiStream_ReadLinkID(stream);
}
}   // namespace f4m_141c80cd0
