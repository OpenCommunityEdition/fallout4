#pragma once
#include <stddef.h>

namespace Scaleform {

typedef unsigned char UByte;
typedef signed char SByte;
typedef unsigned char UInt8;
typedef signed char SInt8;
typedef unsigned short UInt16;
typedef short SInt16;
typedef unsigned long UInt32;
typedef long SInt32;
typedef unsigned __int64 UInt64;
typedef __int64 SInt64;
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

#define SF_MAX_UPINT (~(Scaleform::UPInt)0)
#define SF_UNUSED(a) (void)(a)

template <class A, class B>
struct Pair {
    typedef A FirstType;
    typedef B SecondType;

    Pair() { }
    Pair(const A &first, const B &second) : First(first), Second(second) { }

    A First;
    B Second;
};

}  // namespace Scaleform
