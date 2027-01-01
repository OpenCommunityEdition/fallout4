// The inline functions and templates of headers that the original's compiler wrote out for hclOperatorDispatcherCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclOperator;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/hclbuffer.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/operator/hcloperatortype.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template hclBuffer *& hkArrayBase<hclBuffer *>::operator[](int);
template hkEnum<hclOperatorType, unsigned int>::operator hclOperatorType() const;
