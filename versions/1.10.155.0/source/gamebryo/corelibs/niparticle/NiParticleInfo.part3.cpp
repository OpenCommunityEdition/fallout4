#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141c7fca0
// NiParticleInfo::LoadBinary   niparticleinfo.cpp:28
namespace f4m_141c7fcb0 {
extern "C" void NiPoint3_LoadBinary(void* self, void* arg);

struct Cls_141c7fcb0 {
    uint8_t unk00[0xc];
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint16_t unk1a;
};

struct Writer_141c7fcb0 {
    uint8_t unk00[8];
    uint64_t unk08;
};

struct Ctx_141c7fcb0 {
    uint8_t unk00[0x200];
    uint32_t unk200;
    uint8_t unk204[0x194];
    Writer_141c7fcb0* unk398;
};

extern "C" void NiParticleInfo_LoadBinary(Cls_141c7fcb0* self, Ctx_141c7fcb0* ctx)
{
    NiPoint3_LoadBinary(self, ctx);
    if (ctx->unk200 < 0xa030005U) {
        uint8_t tmp[0x10];
        NiPoint3_LoadBinary(tmp, ctx);
    }

    Writer_141c7fcb0* w = ctx->unk398;
    void** vtbl = *reinterpret_cast<void***>(w);
    uint64_t r = reinterpret_cast<uint64_t(*)(Writer_141c7fcb0*, uint32_t*, uint32_t)>(vtbl[5])(w, &self->unk0c, 4);
    w->unk08 += r;

    w = ctx->unk398;
    vtbl = *reinterpret_cast<void***>(w);
    r = reinterpret_cast<uint64_t(*)(Writer_141c7fcb0*, uint32_t*, uint32_t)>(vtbl[5])(w, &self->unk10, 4);
    w->unk08 += r;

    w = ctx->unk398;
    vtbl = *reinterpret_cast<void***>(w);
    r = reinterpret_cast<uint64_t(*)(Writer_141c7fcb0*, uint32_t*, uint32_t)>(vtbl[5])(w, &self->unk14, 4);
    w->unk08 += r;

    w = ctx->unk398;
    vtbl = *reinterpret_cast<void***>(w);
    r = reinterpret_cast<uint64_t(*)(Writer_141c7fcb0*, uint16_t*, uint32_t)>(vtbl[5])(w, &self->unk18, 2);
    w->unk08 += r;

    w = ctx->unk398;
    vtbl = *reinterpret_cast<void***>(w);
    r = reinterpret_cast<uint64_t(*)(Writer_141c7fcb0*, uint16_t*, uint32_t)>(vtbl[5])(w, &self->unk1a, 2);
    w->unk08 += r;
}
}   // namespace f4m_141c7fcb0
