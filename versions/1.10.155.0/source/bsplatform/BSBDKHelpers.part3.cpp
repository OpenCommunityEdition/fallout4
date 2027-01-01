#include "f4_common.h"
#include <vector>
#include <new>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>
#include <string>
#include <algorithm>
#include <wchar.h>
#include <stdio.h>
#include <assert.h>
#include <ctype.h>
#include <windows.h>
#include <intrin.h>
#include <utility>
#include "Setting.h"
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1425a5cf0
// std::make_pair<enum bnet::BNetError,enum BSPlatform::BNetResult>   utility:270
namespace f4m_1425a5d00 {
// A pointer and a 32-bit value, as a pair.
struct PointerAndValue_1425a5d00 : public std::pair<void*, unsigned int>
{
	PointerAndValue_1425a5d00* std_make_pair(void* const& a_pointer, const unsigned int& a_value);
};

// Sets both members from the arguments; returns this.
PointerAndValue_1425a5d00* PointerAndValue_1425a5d00::std_make_pair(void* const& a_pointer, const unsigned int& a_value)
{
	std::pair<void*, unsigned int>::operator=(std::pair<void*, unsigned int>(a_pointer, a_value));
	return this;
}
}   // namespace f4m_1425a5d00

// @f4 0x1425a5d00
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[5]>   utility:270
namespace f4m_1425a5d10 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_52(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5d10

// @f4 0x1425a5d10
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[8]>   utility:270
namespace f4m_1425a5d20 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_48(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5d20

// @f4 0x1425a5d20
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[9]>   utility:270
namespace f4m_1425a5d30 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_53(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5d30

// @f4 0x1425a5d30
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[10]>   utility:270
namespace f4m_1425a5d40 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_42(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5d40

// @f4 0x1425a5d40
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[16]>   utility:270
namespace f4m_1425a5d50 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_37(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5d50

// @f4 0x1425a5d50
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[17]>   utility:270
namespace f4m_1425a5d60 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_44(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5d60

// @f4 0x1425a5d60
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[18]>   utility:270
namespace f4m_1425a5d70 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_46(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5d70

// @f4 0x1425a5d70
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[19]>   utility:270
namespace f4m_1425a5d80 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_39(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5d80

// @f4 0x1425a5d80
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[20]>   utility:270
namespace f4m_1425a5d90 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_34(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5d90

// @f4 0x1425a5d90
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[21]>   utility:270
namespace f4m_1425a5da0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_4(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5da0

// @f4 0x1425a5da0
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[22]>   utility:270
namespace f4m_1425a5db0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_38(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5db0

// @f4 0x1425a5db0
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[23]>   utility:270
namespace f4m_1425a5dc0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_9(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5dc0

// @f4 0x1425a5dc0
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[24]>   utility:270
namespace f4m_1425a5dd0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_32(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5dd0

// @f4 0x1425a5dd0
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[25]>   utility:270
namespace f4m_1425a5de0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_8(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5de0

// @f4 0x1425a5de0
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[26]>   utility:270
namespace f4m_1425a5df0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_14(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5df0

// @f4 0x1425a5df0
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[27]>   utility:270
namespace f4m_1425a5e00 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_31(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5e00

// @f4 0x1425a5e00
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[28]>   utility:270
namespace f4m_1425a5e10 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_6(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5e10

// @f4 0x1425a5e10
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[29]>   utility:270
namespace f4m_1425a5e20 {
// std_make_pair_20: fills an (ID, pointer) pair and returns it.

struct IDPointerPair
{
    IDPointerPair* std_make_pair_20(const unsigned int& a_id, void* a_pointer);

    unsigned int id;
    void* pointer;
};

IDPointerPair* IDPointerPair::std_make_pair_20(const unsigned int& a_id, void* a_pointer)
{
    unsigned int id = a_id;
    pointer = a_pointer;
    this->id = id;
    return this;
}
}   // namespace f4m_1425a5e20

// @f4 0x1425a5e20
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[30]>   utility:270
namespace f4m_1425a5e30 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_3(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5e30

// @f4 0x1425a5e30
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[31]>   utility:270
namespace f4m_1425a5e40 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_5(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5e40

// @f4 0x1425a5e40
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[32]>   utility:270
namespace f4m_1425a5e50 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_2(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5e50

// @f4 0x1425a5e50
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[33]>   utility:270
namespace f4m_1425a5e60 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_26(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5e60

// @f4 0x1425a5e60
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[34]>   utility:270
namespace f4m_1425a5e70 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_27(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5e70

// @f4 0x1425a5e70
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[35]>   utility:270
namespace f4m_1425a5e80 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_29(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5e80

// @f4 0x1425a5e80
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[36]>   utility:270
namespace f4m_1425a5e90 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_17(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5e90

// @f4 0x1425a5e90
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[37]>   utility:270
namespace f4m_1425a5ea0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_25(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5ea0

// @f4 0x1425a5ea0
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[38]>   utility:270
namespace f4m_1425a5eb0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_22(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5eb0

// @f4 0x1425a5eb0
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[39]>   utility:270
namespace f4m_1425a5ec0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_16(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5ec0

// @f4 0x1425a5ec0
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[40]>   utility:270
namespace f4m_1425a5ed0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_12(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5ed0

// @f4 0x1425a5ed0
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[41]>   utility:270
namespace f4m_1425a5ee0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_7(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5ee0

// @f4 0x1425a5ee0
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[42]>   utility:270
namespace f4m_1425a5ef0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_30(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5ef0

// @f4 0x1425a5ef0
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[43]>   utility:270
namespace f4m_1425a5f00 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_28(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5f00

// @f4 0x1425a5f00
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[44]>   utility:270
namespace f4m_1425a5f10 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_18(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5f10

// @f4 0x1425a5f10
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[45]>   utility:270
namespace f4m_1425a5f20 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_15(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5f20

// @f4 0x1425a5f20
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[46]>   utility:270
namespace f4m_1425a5f30 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_19(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5f30

// @f4 0x1425a5f30
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[47]>   utility:270
namespace f4m_1425a5f40 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_24(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5f40

// @f4 0x1425a5f40
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[48]>   utility:270
namespace f4m_1425a5f50 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_11(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5f50

// @f4 0x1425a5f50
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[49]>   utility:270
namespace f4m_1425a5f60 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_33(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5f60

// @f4 0x1425a5f60
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[50]>   utility:270
namespace f4m_1425a5f70 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_21(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5f70

// @f4 0x1425a5f70
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[51]>   utility:270
namespace f4m_1425a5f80 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_54(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5f80

// @f4 0x1425a5f80
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[52]>   utility:270
namespace f4m_1425a5f90 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_55(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5f90

// @f4 0x1425a5f90
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[54]>   utility:270
namespace f4m_1425a5fa0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_13(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5fa0

// @f4 0x1425a5fa0
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[55]>   utility:270
namespace f4m_1425a5fb0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_10(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5fb0

// @f4 0x1425a5fb0
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[56]>   utility:270
namespace f4m_1425a5fc0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_45(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5fc0

// @f4 0x1425a5fc0
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[57]>   utility:270
namespace f4m_1425a5fd0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_50(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5fd0

// @f4 0x1425a5fd0
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[60]>   utility:270
namespace f4m_1425a5fe0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_47(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5fe0

// @f4 0x1425a5fe0
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[61]>   utility:270
namespace f4m_1425a5ff0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_40(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5ff0

// @f4 0x1425a5ff0
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[62]>   utility:270
namespace f4m_1425a6000 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_51(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a6000

// @f4 0x1425a6000
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[65]>   utility:270
namespace f4m_1425a6010 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_23(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a6010

// @f4 0x1425a6010
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[11]>   utility:270
namespace f4m_1425a6020 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_49(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a6020

// @f4 0x1425a6020
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[12]>   utility:270
namespace f4m_1425a6030 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_43(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a6030

// @f4 0x1425a6030
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[13]>   utility:270
namespace f4m_1425a6040 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_35(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a6040

// @f4 0x1425a6040
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[14]>   utility:270
namespace f4m_1425a6050 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_41(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a6050

// @f4 0x1425a6050
// std::make_pair<enum BSPlatform::BNetResult,char const (&)[15]>   utility:270
namespace f4m_1425a6060 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_36(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a6060

// @f4 0x1425a6620
// BSTHashMapBase<BSTHashMapTraits<enum bnet::BNetError,enum BSPlatform::BNetResult,BSTStaticHashMapBase<enum bnet::BNetError,enum BSPlatform::BNetResult,317,BSTScatterTableDefaultHashPolicy>::ScatterTab   bsthashmap.h:211
namespace f4m_1425a6630 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl(void*);

void BSTHashMapBase_GetAt(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl(&apArg1->m8);
}
}   // namespace f4m_1425a6630

// @f4 0x1425a6630
// BSTHashMapBase<BSTHashMapTraits<enum BSPlatform::BNetResult,char const *,BSTStaticHashMapBase<enum BSPlatform::BNetResult,char const *,324,BSTScatterTableDefaultHashPolicy>::ScatterTableType<enum BSPl   bsthashmap.h:211
namespace f4m_1425a6640 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_2(void*);

void BSTHashMapBase_GetAt_2(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_2(&apArg1->m8);
}
}   // namespace f4m_1425a6640

// @f4 0x1425a6700
// BSTScatterTableBase<BSTScatterTableTraits<enum bnet::BNetError,enum BSPlatform::BNetResult,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum bnet::BNetError>,BSTStaticHashMapBase<e   bstscattertable.h:1133
namespace f4m_1425a6710 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_1425a6710 { uint64_t key; uint32_t value; Entry_1425a6710* next; };

struct Table_1425a6710 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1425a6710* sentinel;
    uint8_t pad18[0x3000];
    Entry_1425a6710* entries;

    __forceinline Entry_1425a6710* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_1425a6710* result = 0;
        if (entries) {
            Entry_1425a6710* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table get: copies the mapped value out when the key is present)
bool ScatterTableGet_1425a6710(Table_1425a6710* table, const uint64_t& key, uint32_t& value)
{
    Entry_1425a6710* entry = table->find(key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_1425a6710
