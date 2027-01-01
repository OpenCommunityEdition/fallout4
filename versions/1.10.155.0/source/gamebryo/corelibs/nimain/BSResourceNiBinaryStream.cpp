#include "bsresource/bsresourcestream.h"
#include "bsresource/bsresourcestreambase.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bsresourcenibinarystream.h"

BSResourceNiBinaryStream::operator bool() const {
    return spStream.GetPtr() != 0;
}

unsigned __int64 BSResourceNiBinaryStream::GetPosition() const {
    return uiStreamPos;
}

unsigned int BSResourceNiBinaryStream::GetSize() const {
    return spStream.GetPtr() ? spStream.GetPtr()->QTotalSize() : 0;
}
