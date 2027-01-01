// The inline functions and templates of headers that the original's compiler wrote out for hclBufferLayout.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/hclbufferlayout.h"
#include "havok/source/cloth/cloth/operator/convert/hclruntimeconversioninfo.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template hkEnum<hclBufferLayout::TriangleFormat, unsigned char>::hkEnum(hclBufferLayout::TriangleFormat);
template hkBool hkEnum<hclRuntimeConversionInfo::VectorConversion, unsigned char>::operator==(hclRuntimeConversionInfo::VectorConversion) const;
