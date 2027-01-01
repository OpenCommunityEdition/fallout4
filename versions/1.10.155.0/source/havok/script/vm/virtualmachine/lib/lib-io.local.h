#pragma once

namespace hkbInternal { struct HksFile; }

namespace hkbInternal {

namespace hks {

enum file_type {
    REGULAR,
    POPEN,
    NOCLOSE,
    TMPFILE,
};

struct io_file_handle {
    hkbInternal::HksFile * f;  // 0x0
    int type;  // 0x8
};

}  // namespace hks

}  // namespace hkbInternal
