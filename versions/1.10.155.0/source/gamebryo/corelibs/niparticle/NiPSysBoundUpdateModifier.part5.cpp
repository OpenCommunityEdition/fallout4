#include "f4_common.h"
#include <stddef.h>
#include <type_traits>
#include "NiObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>

// @f4 0x141c6b660
// NiPSysBoundUpdateModifier::LoadBinary   nipsysboundupdatemodifier.cpp:381
namespace f4m_141c6b670 {
// NiPSysBoundUpdateModifier::LoadBinary (vtable slot 27): loads the base
// modifier data, then the update skip count and applies it.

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
struct NiPSysBoundUpdateModifier
{
	char pad00[0x30];
	uint16_t updateSkip;  // +0x30
};

void NiPSysModifier_LoadBinary(NiPSysBoundUpdateModifier* self, NiStream* stream);
void NiPSysBoundUpdateModifier_SetUpdateSkip(NiPSysBoundUpdateModifier* self, uint16_t skip);

void NiPSysBoundUpdateModifier_LoadBinary(NiPSysBoundUpdateModifier* self, NiStream* stream)
{
	NiPSysModifier_LoadBinary(self, stream);
	if (stream->fileVersion <= 0x0A010064) {
		uint16_t skip;
		StreamRead(stream, &skip, 2);
		NiPSysBoundUpdateModifier_SetUpdateSkip(self, skip);
	} else {
		StreamRead(stream, &self->updateSkip, 2);
		NiPSysBoundUpdateModifier_SetUpdateSkip(self, self->updateSkip);
	}
}
}   // namespace f4m_141c6b670

// @f4 0x141c6b760
// NiPSysBoundUpdateModifier::IsEqual   nipsysboundupdatemodifier.cpp:417
namespace f4m_141c6b770 {
// NiPSysBoundUpdateModifier::IsEqual (vtable slot 31): equal when the base
// modifier data matches and both use the same update skip count.

struct NiPSysBoundUpdateModifier
{
	char pad00[0x30];
	uint16_t updateSkip;  // +0x30
};

bool NiPSysModifier_IsEqual(NiPSysBoundUpdateModifier* self, NiPSysBoundUpdateModifier* other);

bool NiPSysBoundUpdateModifier_IsEqual(NiPSysBoundUpdateModifier* self, NiPSysBoundUpdateModifier* other)
{
	if (!NiPSysModifier_IsEqual(self, other))
		return false;
	if (other->updateSkip != self->updateSkip)
		return false;
	return true;
}
}   // namespace f4m_141c6b770
