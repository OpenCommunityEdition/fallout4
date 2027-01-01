// The inline functions and templates of headers that the original's compiler wrote out for hclSceneDataBuffer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hclBufferDefinition;
class __declspec(dllexport) hclSceneDataBuffer;
#endif

#ifdef BETAVERSION
#include "havok/cloth/cloth/buffer/hclbufferdefinition.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/cloth/cloth/buffer/hclbufferdefinition.h"
#include "havok/source/cloth/cloth/buffer/scenedata/hclscenedatabuffer.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/scenedata/mesh/hkxindexbuffer.h"
#endif

#ifdef BETAVERSION
template hkBool hkEnum<hkxIndexBuffer::IndexType, signed char>::operator==(hkxIndexBuffer::IndexType) const;
template hkxIndexBuffer * hkRefPtr<hkxIndexBuffer>::operator->() const;
#endif
