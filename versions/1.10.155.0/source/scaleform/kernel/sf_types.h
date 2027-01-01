#pragma once

namespace Scaleform {

template <class T, class U>
struct Pair {
    typedef T FirstType;
    typedef U SecondType;
    // TODO Pair: its parameters differ between instantiations
    T First;
    U Second;
};

}  // namespace Scaleform
