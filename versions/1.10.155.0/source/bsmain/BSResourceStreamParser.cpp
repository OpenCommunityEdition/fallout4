#include "bsmain/bsresourcestreamparser.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

BSResourceStreamParser::~BSResourceStreamParser() {}

void BSResourceStreamParser::End() {}

NiBinaryStream *BSResourceStreamParser::GetStream() const {
    return const_cast<BSResourceStreamParser *>(this);
}
