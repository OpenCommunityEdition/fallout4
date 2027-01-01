#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "BSFixedString.h"
#include <string.h>
#include <atomic>
#include "TESForm.h"

// @f4 0x1406a9cc0
// BGSPackageDataLocation::GetDescription   bgspackagedata.cpp:714
namespace f4m_1406a9cd0 {
struct Part;
void PackageLocation_GetDescription(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void BGSPackageDataLocation_GetDescription();
};

// Hands the part on when there is one.
void Owner::BGSPackageDataLocation_GetDescription()
{
    if (part)
        PackageLocation_GetDescription(part);
}
}   // namespace f4m_1406a9cd0
