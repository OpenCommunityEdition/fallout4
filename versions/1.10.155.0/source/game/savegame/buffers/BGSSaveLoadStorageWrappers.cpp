#include <memory>
#include "bssystem/bsstorage.h"
#include "bssystem/bssystemenums.h"
#include "bssystem/bstsmartpointer.h"
#include "game/savegame/bgssaveloadfile.h"
#include "game/savegame/buffers/bgssaveloadstoragewrappers.h"

unsigned __int64 SaveStorageWrapper::GetSize() const {
    return 0xFFFFFFFFFFFFFFFF;
}

BSStorageDefs::ErrorCode SaveStorageWrapper::Seek(__int64 aiValue, BSStorageDefs::SeekMode aeSeekMode) const {
    return BSStorageDefs::NOTSUPPORTED;
}

LoadStorageWrapper::LoadStorageWrapper(BGSSaveLoadFile &arFile) : rFile(arFile), uiStartingFilePosition(arFile.GetFilePosition()) {
}

unsigned __int64 LoadStorageWrapper::GetSize() const {
    return 0xFFFFFFFFFFFFFFFF;
}

unsigned __int64 LoadStorageWrapper::GetPosition() const {
    return rFile.GetFilePosition() - uiStartingFilePosition;
}

BSStorageDefs::ErrorCode LoadStorageWrapper::Seek(__int64 aiValue, BSStorageDefs::SeekMode aeSeekMode) const {
    return BSStorageDefs::NOTSUPPORTED;
}
