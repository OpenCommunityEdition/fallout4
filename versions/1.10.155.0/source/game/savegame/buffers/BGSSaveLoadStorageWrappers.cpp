#include "bssystem/bsstorage.h"
#include "bssystem/bssystemenums.h"
#include "game/savegame/buffers/bgssaveloadstoragewrappers.h"

unsigned __int64 SaveStorageWrapper::GetSize() const {
    return 0xFFFFFFFFFFFFFFFF;
}

BSStorageDefs::ErrorCode SaveStorageWrapper::Seek(__int64 aiValue, BSStorageDefs::SeekMode aeSeekMode) const {
    return BSStorageDefs::NOTSUPPORTED;
}

unsigned __int64 LoadStorageWrapper::GetSize() const {
    return 0xFFFFFFFFFFFFFFFF;
}

BSStorageDefs::ErrorCode LoadStorageWrapper::Seek(__int64 aiValue, BSStorageDefs::SeekMode aeSeekMode) const {
    return BSStorageDefs::NOTSUPPORTED;
}
