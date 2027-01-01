// The inline functions and templates of headers that the original's compiler wrote out for BSShaderTextureSet.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsshaderproperty.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template void NiBinaryStreamSave<BSShaderProperty::TextureTypeEnum>(NiBinaryStream &, BSShaderProperty::TextureTypeEnum const *, unsigned int);
template void NiStreamSaveBinary<BSShaderProperty::TextureTypeEnum>(NiStream &, BSShaderProperty::TextureTypeEnum const &);
