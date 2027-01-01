#include "bsdevices/bsinputdevice.h"
#include "gamebryo/corelibs/nimain/bsresourcenibinarystream.h"

bool BSInputDevice::LoadButtonInfoFromFile(const char *apFilenameA) {
    if (apFilenameA) {
        BSResourceNiBinaryStream kResourceNiBinaryStream(apFilenameA, false, 0, false);
        return LoadButtonInfoFromStream(kResourceNiBinaryStream);
    }
    return false;
}
