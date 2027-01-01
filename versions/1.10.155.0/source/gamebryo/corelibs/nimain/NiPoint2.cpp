#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

void NiPoint2::SaveBinary(NiStream &stream) {
    stream.Ostr().Write(this, 4);
    NiStreamSaveBinary(stream, y);
}
