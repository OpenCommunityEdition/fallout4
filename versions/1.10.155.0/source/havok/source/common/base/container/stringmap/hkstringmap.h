#pragma once

struct hkStringMapOperations {
    unsigned int equal(unsigned __int64, unsigned __int64) const;
    unsigned __int64 hash(unsigned __int64) const;
};
