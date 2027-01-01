#pragma once

namespace BSStorageDefs {

enum SeekMode {
    BEGIN,
    CUR,
    END,
};

}  // namespace BSStorageDefs

enum ARCHIVE_TYPE {
    ARCHIVE_TYPE_ALL = 0xffff,
    ARCHIVE_TYPE_MESHES = 1,
    ARCHIVE_TYPE_TEXTURES,
    ARCHIVE_TYPE_MENUS = 4,
    ARCHIVE_TYPE_SOUNDS = 8,
    ARCHIVE_TYPE_VOICES = 16,
    ARCHIVE_TYPE_SHADERS = 32,
    ARCHIVE_TYPE_TREES = 64,
    ARCHIVE_TYPE_FONTS = 128,
    ARCHIVE_TYPE_MISC = 256,
    ARCHIVE_TYPE_COUNT = 9,
};
