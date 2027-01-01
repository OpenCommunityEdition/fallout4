#pragma once

namespace hkTrait {

namespace Detail {

struct IsConstPointerHelper {
    static long result(void *);
    static char result(const void *);
};

}  // namespace Detail

}  // namespace hkTrait
