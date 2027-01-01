#include "f4_common.h"
#include <stdarg.h>
#include <new>


// 1.10.163: 0x1422fcdb4
namespace f4m_1422fcdb4 {
namespace Scaleform {
namespace GFx {

struct ImageFileHandlerRegistryPrimaryBase_1422fcdb4 {
    virtual ~ImageFileHandlerRegistryPrimaryBase_1422fcdb4();
    char pad[0x10];
};

struct ImageFileHandlerRegistrySecondaryBase_1422fcdb4 {
    virtual ~ImageFileHandlerRegistrySecondaryBase_1422fcdb4();
};

class ImageFileHandlerRegistry : public ImageFileHandlerRegistryPrimaryBase_1422fcdb4, public ImageFileHandlerRegistrySecondaryBase_1422fcdb4 {
public:
    // src: RTTI 0x1422fcdb4
    virtual ~ImageFileHandlerRegistry();
};

} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1422fcdb4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1422fcdb4<Scaleform::GFx::ImageFileHandlerRegistry>();
}   // namespace f4m_1422fcdb4
