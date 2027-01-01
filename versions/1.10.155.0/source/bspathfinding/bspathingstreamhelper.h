#pragma once

class BSPathingStreamRead;

namespace BSPathingStream {

template <class T>
struct Trait {
    // TODO Write: bool Write(BSPathingStreamWrite &, DEPENDENT)
    static bool Read(BSPathingStreamRead & arStream, T & arVal);
    // TODO GetDefault: its parameters differ between instantiations
};

}  // namespace BSPathingStream
