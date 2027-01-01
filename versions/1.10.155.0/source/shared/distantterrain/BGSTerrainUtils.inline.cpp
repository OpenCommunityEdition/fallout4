// The inline functions and templates of headers that the original's compiler wrote out for BGSTerrainUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsiostream.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstiostream.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"

template BSTIOStream::TIStream<BSIOStreamTraits> & BSTIOStream::TIStream<BSIOStreamTraits>::operator>>(short &);
