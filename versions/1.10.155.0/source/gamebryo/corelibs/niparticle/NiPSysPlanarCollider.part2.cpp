#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x141c75380
// NiPSysPlanarCollider::LoadBinary   nipsysplanarcollider.cpp:281
namespace f4m_141c75390 {
// NiPSysPlanarCollider::LoadBinary (vtable slot 27): loads the base
// collider data and the collider object link, then the width, height and axes.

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
struct NiPSysPlanarCollider
{
	char pad00[0x48];
	float width;     // +0x48
	float height;    // +0x4C
	NiPoint3 xAxis;  // +0x50
	NiPoint3 yAxis;  // +0x5C
};

void NiPSysCollider_LoadBinary(NiPSysPlanarCollider* self, NiStream* stream);

void NiPSysPlanarCollider_LoadBinary(NiPSysPlanarCollider* self, NiStream* stream)
{
	NiPSysCollider_LoadBinary(self, stream);
	NiStream_ReadLinkID(stream);
	StreamRead(stream, &self->width, 4);
	StreamRead(stream, &self->height, 4);
	NiPoint3_LoadBinary(&self->xAxis, stream);
	NiPoint3_LoadBinary(&self->yAxis, stream);
}
}   // namespace f4m_141c75390
