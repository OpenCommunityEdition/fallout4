#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141c73a00
// NiPSysGrowFadeModifier::LoadBinary   nipsysgrowfademodifier.cpp:120
namespace f4m_141c73a10 {
// NiPSysGrowFadeModifier::LoadBinary (vtable slot 27): loads the base
// modifier data, then the grow/fade times and generations and the base scale.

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
struct NiPSysGrowFadeModifier
{
	char pad00[0x30];
	float growTime;           // +0x30
	uint16_t growGeneration;  // +0x34
	char pad36[2];
	float fadeTime;           // +0x38
	uint16_t fadeGeneration;  // +0x3C
	char pad3E[2];
	float baseScale;          // +0x40
};

void NiPSysModifier_LoadBinary(NiPSysGrowFadeModifier* self, NiStream* stream);

void NiPSysGrowFadeModifier_LoadBinary(NiPSysGrowFadeModifier* self, NiStream* stream)
{
	NiPSysModifier_LoadBinary(self, stream);
	StreamRead(stream, &self->growTime, 4);
	StreamRead(stream, &self->growGeneration, 2);
	StreamRead(stream, &self->fadeTime, 4);
	StreamRead(stream, &self->fadeGeneration, 2);
	StreamRead(stream, &self->baseScale, 4);
}
}   // namespace f4m_141c73a10
