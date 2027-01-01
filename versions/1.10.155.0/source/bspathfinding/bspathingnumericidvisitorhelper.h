#pragma once

class BSPathingNumericIDVisitor;

namespace BSPathingNumericIDVisitorHelper {

template <class T>
struct ArrayTrait {
    static void FixupNumericID(BSPathingNumericIDVisitor & arVisitor, T & arVal);
};

}  // namespace BSPathingNumericIDVisitorHelper
