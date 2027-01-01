#pragma once
#include "havok/common/base/types/hkbasetypes.h"

namespace hkMemUtil {

// The largest integer that can be read at this alignment.
template <int ALIGNMENT>
struct TypeFromAlign {
    typedef typename hkTrait::UnsignedFor<(ALIGNMENT < 8 ? ALIGNMENT : 8)>::Type Type;
};

void memCpy(void *dst, const void *src, int numBytes);
void memCpyBackwards(void *dst, const void *src, int numBytes);
void memMove(void *dst, const void *src, int numBytes);
void memSet(void *dst, int value, int numBytes);

// An object of SIZE bytes, without a call.
template <int SIZE, int ALIGNMENT>
void memCpyOneAligned(void *dst, const void *src);

template <int ALIGNMENT>
void memCpy(void *dst, const void *src, int numBytes);

}  // namespace hkMemUtil

#include "havok/common/base/memory/util/hkmemutil.inl"
