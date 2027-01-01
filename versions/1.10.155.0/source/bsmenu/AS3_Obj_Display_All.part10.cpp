#include "f4_common.h"
#include <new>
#include <cstdint>
#include <stdint.h>
#include <algorithm>
#include <string.h>

// @f4 0x142240ea0
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl::Object *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl::Object *>   as3_marshalling.h:937
namespace f4m_142240eb0 {
struct Variant_142245810;

struct ResultHolder_142240eb0 {
    uint32_t flags;      
    uint32_t unk04;
    uint64_t value;      
    uint64_t unk10;
};

struct Provider_142240eb0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual bool unk58(void* arg, ResultHolder_142240eb0* result);
};

struct Owner_142240eb0 {
    uint8_t unk000[0x1d8];
    Provider_142240eb0* provider;   
};
void AS3_Value_ReleaseWeakRef(Variant_142245810*);
void AS3_Value_ReleaseInternal(Variant_142245810*);

Owner_142240eb0* Impl_Coerce_ctor(Owner_142240eb0* owner, Owner_142240eb0* source, uint64_t* outValue, void* arg)
{
    ResultHolder_142240eb0 result;
    result.flags = 0;
    result.value = 0;

    if (source->provider->unk58(arg, &result))
        *outValue = result.unk10;

    uint32_t flags = result.flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        if ((uint8_t)((flags >> 9) & 1))
            AS3_Value_ReleaseWeakRef((Variant_142245810*)&result);
        else
            AS3_Value_ReleaseInternal((Variant_142245810*)&result);
    }

    return owner;
}
}   // namespace f4m_142240eb0
