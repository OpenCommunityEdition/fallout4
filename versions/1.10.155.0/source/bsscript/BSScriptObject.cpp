#include <windows.h>
#include "bsscript/bsscriptobject.h"

bool BSScript::Object::GetInUse(unsigned int aExtraRefs) const {
    unsigned int uioldValue = 0;
    bool binUse = false;
    bool inUse = false;
    while (!binUse) {
        unsigned int count = uiRefCountAndHandleLock;
        if (count & 0x80000000) {
            if (uioldValue < 10000) {
                ++uioldValue;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            inUse = count > aExtraRefs + 1;
            binUse = true;
        }
    }
    return inUse;
}

namespace BSScript {

IHandleReaderWriter::~IHandleReaderWriter() {}

}  // namespace BSScript
