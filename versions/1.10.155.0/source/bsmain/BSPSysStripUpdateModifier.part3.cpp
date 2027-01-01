#include "f4_common.h"
#include <stdint.h>
#include "NiRefObject.h"

// @f4 0x141cfd820
// BSPSysStripUpdateModifier::BSPSysStripUpdateModifier   bspsysstripupdatemodifier.cpp:26
namespace f4m_141cfd830 {
class BSFixedString
{
public:
    const char* data;

    BSFixedString(const char* text);
    ~BSFixedString();
};

extern const void* DAT_142e34508[];

struct BSPSysStripUpdateModifier
{
    const void* const* vtable;
    uint8_t unk08[0x28];
    float updateRate;

    BSPSysStripUpdateModifier* BSPSysStripUpdateModifier_ctor(const char* name, float rate);
};

void NiPSysModifier_ctor(BSPSysStripUpdateModifier* modifier, const BSFixedString& name, uint32_t order);

BSPSysStripUpdateModifier* BSPSysStripUpdateModifier::BSPSysStripUpdateModifier_ctor(const char* name, float rate)
{
    NiPSysModifier_ctor(this, BSFixedString(name), 0x1f40);
    updateRate = rate;
    vtable = DAT_142e34508;
    return this;
}
}   // namespace f4m_141cfd830
