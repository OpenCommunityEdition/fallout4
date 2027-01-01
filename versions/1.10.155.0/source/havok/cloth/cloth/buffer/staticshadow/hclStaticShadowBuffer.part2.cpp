#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fae270
// hclStaticShadowBuffer::hclStaticShadowBuffer   hclstaticshadowbuffer.cpp:17
namespace f4m_141fae280 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned int u18;
	unsigned char u1c;
	char pad1d[0x3];
	unsigned int u20;
	char pad24[0x4];
	unsigned __int64 u28;
	unsigned int u30;
	unsigned char u34;
	unsigned char u35;
	char pad36[0x2];
	unsigned __int64 u38;
	unsigned int u40;
	unsigned char u44;
	char pad45[0x3];
	unsigned int u48;
	char pad4c[0x4];
	unsigned __int64 u50;
	unsigned int u58;
	unsigned char u5c;
	char pad5d[0x3];
	unsigned int u60;
	char pad64[0x4];
	unsigned __int64 u68;
	unsigned int u70;
	unsigned char u74;
	char pad75[0x3];
	unsigned int u78;
};

struct Arg1
{
	char pad00[0x24];
	unsigned int u24;
	char pad28[0x20];
	unsigned __int64 u48;
	unsigned int u50;
	char pad54[0x4];
	unsigned __int64 u58;
	unsigned int u60;
	char pad64[0x4];
	unsigned __int64 u68;
	unsigned int u70;
	char pad74[0x4];
	unsigned __int64 u78;
	unsigned int u80;
	char pad84[0x4];
	unsigned __int64 u88;
};

extern void* DAT_142eaa888[];
void hclBuffer_ctor();

Object* hclStaticShadowBuffer_ctor(Object* apThis, Arg1* apArg1)
{
	hclBuffer_ctor();
	apThis->pVtable = DAT_142eaa888;
	apThis->u18 = apArg1->u50;
	unsigned __int64 v0 = apArg1->u48;
	apThis->u1c = 0x10;
	apThis->u10 = v0;
	apThis->u20 = 1;
	apThis->u40 = apArg1->u60;
	unsigned __int64 v1 = apArg1->u58;
	apThis->u44 = 0x10;
	apThis->u38 = v1;
	apThis->u48 = 1;
	apThis->u58 = apArg1->u70;
	unsigned __int64 v2 = apArg1->u68;
	apThis->u5c = 0x10;
	apThis->u50 = v2;
	apThis->u60 = 1;
	apThis->u70 = apArg1->u80;
	unsigned __int64 v3 = apArg1->u78;
	apThis->u74 = 0x10;
	apThis->u68 = v3;
	apThis->u78 = 1;
	apThis->u28 = apArg1->u88;
	apThis->u34 = 6;
	apThis->u30 = apArg1->u24;
	apThis->u35 = 1;
	return apThis;
}
}   // namespace f4m_141fae280

// @f4 0x141fae330
// hclStaticShadowBuffer::~hclStaticShadowBuffer   hclstaticshadowbuffer.cpp:47
namespace f4m_141fae340 {
struct DispatchObject141fae340 { const void* dispatch; };
extern const char DAT_142eaa888[];
void hclBuffer_dtor(DispatchObject141fae340* self);

void hclStaticShadowBuffer_dtor(DispatchObject141fae340* self)
{
    self->dispatch = DAT_142eaa888;
    hclBuffer_dtor(self);
}
}   // namespace f4m_141fae340
