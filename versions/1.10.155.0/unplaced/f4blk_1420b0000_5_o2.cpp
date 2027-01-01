#include "f4_common.h"
#include <string.h>
#include <float.h>


// 1.10.163: 0x1420b5838
namespace f4m_1420b5838 {
namespace Scaleform {

namespace GFx {
namespace AS3 {

struct AvmSpritePrimaryBase_1420b5838 {
    virtual ~AvmSpritePrimaryBase_1420b5838();
    virtual bool IsTabable() const;
    char pad[0x8];
};

struct AvmSpriteSecondaryBase_1420b5838 {
    virtual bool IsTabable() const;
};

class AvmSprite : public AvmSpritePrimaryBase_1420b5838, public AvmSpriteSecondaryBase_1420b5838 {
public:
    // src: RTTI 0x1420b5838
    virtual bool IsTabable() const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420b5838() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420b5838<Scaleform::GFx::AS3::AvmSprite>();
}   // namespace f4m_1420b5838
