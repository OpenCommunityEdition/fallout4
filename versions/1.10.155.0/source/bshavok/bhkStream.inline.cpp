// The inline functions and templates of headers that the original's compiler wrote out for bhkStream.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/serialize/util/hkrootlevelcontainer.h"

template void NiBinaryStreamSave<hkVector4f>(NiBinaryStream &, hkVector4f const *, unsigned int);
template void NiStreamSaveBinary<hkVector4f>(NiStream &, hkVector4f const &);
template hkBool hkArrayBase<hkRootLevelContainer::NamedVariant>::isEmpty() const;
