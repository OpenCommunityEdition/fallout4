#pragma once

namespace bnet {

namespace _impl {

// The elements of a container or of an array, and how many it has.
template <class Range>
auto data(Range &&range) -> decltype(range.data()) {
    return range.data();
}

template <class T, unsigned __int64 N>
T const *data(T const (&array)[N]) {
    return array;
}

template <class Range>
unsigned __int64 size(Range &&range) {
    return range.size();
}

template <class T, unsigned __int64 N>
unsigned __int64 size(T const (&)[N]) {
    return N;
}

}  // namespace _impl

}  // namespace bnet
