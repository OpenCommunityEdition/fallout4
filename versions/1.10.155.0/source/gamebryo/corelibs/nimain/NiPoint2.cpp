#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

void NiPoint2::LoadBinary(NiStream &stream) {
    NiBinaryStream *pBinaryStream = &stream.Istr();
    pBinaryStream->Read(this, 4);
    NiBinaryStream *pBinaryStream2 = &stream.Istr();
    pBinaryStream2->Read(&y, 4);
}

void NiPoint2::SaveBinary(NiStream &stream) {
    stream.Ostr().Write(this, 4);
    NiStreamSaveBinary(stream, y);
}
