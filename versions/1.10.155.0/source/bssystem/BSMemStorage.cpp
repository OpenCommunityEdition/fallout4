#include "bssystem/bsmemstorage.h"

unsigned __int64 BSMemStorage::GetSize() const {
    return uiBufferSize;
}

unsigned __int64 BSMemStorage::GetPosition() const {
    return uiCurrentPos;
}

unsigned __int64 BSCounterStorage::GetSize() const {
    return uiBufferSize;
}

unsigned __int64 BSCounterStorage::GetPosition() const {
    return uiCurrentPos;
}
