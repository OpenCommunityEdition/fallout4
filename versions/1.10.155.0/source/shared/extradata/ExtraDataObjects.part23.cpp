#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <new>
#include "BSSimpleList.h"
#include <stddef.h>
#include "BSExtraData.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include <string.h>
#include "BSSpinLock.h"
#include <atomic>
#include "BSHandleRefObject.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <pshpack1.h>
#include <poppack.h>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "ENUM_FORM_ID.h"
#include <ctype.h>
#include "NiObject.h"
#include <cstdint>
#include <Windows.h>
#include <type_traits>
#include <float.h>

// @f4 0x1400de610
// hknpWorld::getMotion   hknpworld.inl:228
namespace f4m_1400de610 {
// addr: 0x1400de610
// src: reasoned name -- read-locked motion lookup by motion id

struct Motion_1400de610 {
    char pad[0x80];
};

struct MotionId_1400de610 {
    int32_t value;
};

struct ThreadSafetyCheck_1400de610 {
    char pad[1];
};

extern "C" {
void hknpThreadSafetyCheck_acquireReadAccess(ThreadSafetyCheck_1400de610* check) throw();
void hknpThreadSafetyCheck_releaseReadAccess(ThreadSafetyCheck_1400de610* check) throw();
}

struct ReadAccessGuard_1400de610 {
    ThreadSafetyCheck_1400de610& check;

    ReadAccessGuard_1400de610(ThreadSafetyCheck_1400de610& c) : check(c)
    {
        hknpThreadSafetyCheck_acquireReadAccess(&check);
    }

    ~ReadAccessGuard_1400de610()
    {
        hknpThreadSafetyCheck_releaseReadAccess(&check);
    }

private:
    ReadAccessGuard_1400de610& operator=(const ReadAccessGuard_1400de610&);
};

struct World_1400de610 {
    char pad000[0xe0];
    Motion_1400de610* motions;
    char pad0e8[0x690 - 0xe8];
    mutable ThreadSafetyCheck_1400de610 safetyCheck;

    const Motion_1400de610& hknpWorld_getMotion(MotionId_1400de610 id) const;
};

const Motion_1400de610& World_1400de610::hknpWorld_getMotion(MotionId_1400de610 id) const
{
    ReadAccessGuard_1400de610 guard(safetyCheck);
    return motions[id.value];
}
}   // namespace f4m_1400de610
