#include <intrin.h>
#include "bsmain/bsiostream.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourcestream.h"
#include "bsresource/bsresourcestreambase.h"
#include "bssystem/bstsmartpointer.h"

unsigned int BSIOStreamTraits::Seek(int aiOffset, BSResource::SeekMode aeSeekMode) {
    unsigned __int64 uipos = 0;
    if (spStream.GetPtr() && spStream->Seek(aiOffset, aeSeekMode, uipos)) {
        bValid = true;
        return uipos;
    }
    bValid = false;
    return uipos;
}

BSIStream::~BSIStream() {
    BSResource::Stream *pstream = spStream.GetPtr();
    if (pstream)
        pstream->Close();
}
