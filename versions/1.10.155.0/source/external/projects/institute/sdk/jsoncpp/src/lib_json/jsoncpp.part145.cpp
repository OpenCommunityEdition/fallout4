// @f4 0x141497820
// std::hex   ios:237
#include "f4_common.h"
#include <xiosbase>

namespace std {

// src: LIBRARY <ios> (the hex manipulator, passed to the stream in Json::valueToQuotedString)
ios_base& hex(ios_base& arStream)
{
    arStream.setf(ios_base::hex, ios_base::basefield);
    return arStream;
}

}
