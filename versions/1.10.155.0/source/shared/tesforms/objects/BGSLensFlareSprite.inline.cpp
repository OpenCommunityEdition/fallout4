// The inline functions and templates of headers that the original's compiler wrote out for BGSLensFlareSprite.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BSLensFlareSpriteData;
class __declspec(dllexport) BSLensFlareSpriteRenderData;

#include "bsmain/bstexturedb.h"
#include "bsshader/shaders/bsimagespaceshaderlensflare.h"
#include "bssystem/bsbasicstreamer.h"
#include "shared/fileio/tesfile.h"
#include "shared/tesforms/objects/bgslensflaresprite.h"

template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><BSLensFlareSpriteData::Flags>(BSLensFlareSpriteData::Flags &) const;
template bool TESFile::GetChunkDataStructStream<BGSLensFlareSpriteData>(BGSLensFlareSpriteData &);
