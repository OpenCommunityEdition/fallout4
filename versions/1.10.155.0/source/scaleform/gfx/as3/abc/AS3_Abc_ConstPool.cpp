#include "scaleform/gfx/as3/abc/as3_abc.h"
#include "scaleform/gfx/as3/abc/as3_abc_constpool.h"

unsigned __int64 Scaleform::GFx::AS3::Abc::NamespaceSetInfo::GetSize() const {
    const unsigned char *pData = Data;
    return static_cast<unsigned int>(Abc::ReadU30(pData));
}
