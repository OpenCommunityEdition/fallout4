#pragma once
#include "gamebryo/corelibs/nimain/nitstringmap.h"

template <class T>
class BSTCaseInsensitiveStringMap : public NiTStringMap<T> {
    // TODO BSTCaseInsensitiveStringMap: DEPENDENT BSTCaseInsensitiveStringMap(DEPENDENT, DEPENDENT)
    // TODO ~BSTCaseInsensitiveStringMap: DEPENDENT ~BSTCaseInsensitiveStringMap()
    // TODO KeyToHashIndex: DEPENDENT KeyToHashIndex(const DEPENDENT *)
    // TODO IsKeysEqual: DEPENDENT IsKeysEqual(const DEPENDENT *, const DEPENDENT *)
};
