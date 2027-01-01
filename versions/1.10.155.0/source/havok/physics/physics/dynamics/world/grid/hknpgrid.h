#pragma once
#include "havok/source/common/base/types/hkbasetypes.h"

template <class T>
class hknpGridEntries {
    // TODO operator new: DEPENDENT * operator new(DEPENDENT, DEPENDENT *)
    // TODO operator new: DEPENDENT * operator new(DEPENDENT)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT *)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT)
    // TODO operator new[]: DEPENDENT * operator new[](DEPENDENT, DEPENDENT *)
    // TODO operator delete[]: DEPENDENT operator delete[](DEPENDENT *, DEPENDENT *)
    // TODO hknpGridEntries: DEPENDENT hknpGridEntries()
    // TODO set: DEPENDENT set(hknpGrid<T> *)
public:
    hkPadSpu<T *> m_entries;
};
