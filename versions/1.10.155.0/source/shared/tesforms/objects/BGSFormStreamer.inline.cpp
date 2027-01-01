// The inline functions and templates of headers that the original's compiler wrote out for BGSFormStreamer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsbasicstreamer.h"
#include "shared/fileio/tesfile.h"

template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>>(char *) const;
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator<<(char const *);

#ifdef BETAVERSION
template unsigned int const BSStreamer::BaseT<BSStreamer::ScrapAllocator>::InBuffer() const;
#endif
