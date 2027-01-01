#pragma once

namespace hkAlgorithm {

template <class T>
class less {
    // TODO operator(): unsigned int operator()(const DEPENDENT &, const DEPENDENT &)
};

template <class T>
class greater {
    // TODO operator(): DEPENDENT operator()(const T &, const T &)
};

template <class T>
class eq {
public:
    unsigned int operator()(const T & a, const T & b);
};

}  // namespace hkAlgorithm
