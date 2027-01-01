#pragma once

namespace BSResource {

enum ErrorCode {
    EC_NONE,
    EC_NOT_EXIST,
    EC_INVALID_PATH,
    EC_FILE_ERROR,
    EC_INVALID_TYPE,
    EC_MEMORY_ERROR,
    EC_BUSY,
    EC_INVALID_PARAM,
    EC_UNSUPPORTED
};

enum StreamFlags {
    SF_NONE,
    SF_WRITEABLE,
    SF_BUFFERED,
    SF_FULL_READ_HINT = 4,
    SF_OPENED = 8,
    SF_MASK = 15,
    SF_REFCOUNT_MASK = 0xfffff000,
    SF_REFCOUNT_INCR = 0x1000,
    SF_NON_USER_FLAGS_MASK = 0xfffff00f,
    SF_USER_FLAGS_MASK = 0xff0
};

enum ResourceState {
    RS_NON_EXISTENT,
    RS_SEARCHING = 0x10000000,
    RS_LOADING = 0x20000000,
    RS_AVAILABLE = 0x30000000,
    RS_RELEASING = 0x40000000,
    RS_FAILED = 0x50000000,
    RS_NOT_SEEN = 0x60000000,
    RS_DESTROYING = 0x70000000,
    RS_MASK = 0x70000000,
    RS_DATA_LOCKED = 0x80000000,
    RS_REQUEST_COUNT_MASK = 0x7ffffff
};

enum SeekMode {
    SM_SET,
    SM_CUR,
    SM_END
};

enum CreateResult {
    CR_NO_FIXUP,
    CR_DO_FIXUP
};

}  // namespace BSResource
