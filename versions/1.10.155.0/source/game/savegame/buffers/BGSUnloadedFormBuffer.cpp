#include "game/savegame/buffers/bgsunloadedformbuffer.h"

bool BGSUnloadedFormBuffer::PageBuffer() {
    return false;
}

unsigned int BGSUnloadedFormBuffer::QBufferOffset() const {
    return 0xFFFFFFFF;
}
