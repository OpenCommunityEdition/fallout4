// The inline functions and templates of headers that the original's compiler wrote out for hclCopyVerticesOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template hkPadSpu<unsigned char *>::hkPadSpu();
template hkPadSpu<unsigned char const *>::hkPadSpu();
template void hkPadSpu<unsigned char *>::operator=(unsigned char *);
template void hkPadSpu<unsigned char const *>::operator=(unsigned char const *);
