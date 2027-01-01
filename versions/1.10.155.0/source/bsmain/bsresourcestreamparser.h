#pragma once
#include "bssystem/bsstreamparser.h"
#include "gamebryo/corelibs/nimain/bsresourcenibinarystream.h"

class NiBinaryStream;

class BSResourceStreamParser : protected BSResourceNiBinaryStream, public BSStreamParserData {
public:
    BSResourceStreamParser(const char *apFileName) : BSResourceNiBinaryStream(apFileName, false, 0, false) {}
    virtual ~BSResourceStreamParser();
    virtual bool Begin();
    virtual void End();
    virtual NiBinaryStream *GetStream() const;
};
