#pragma once
#include "havok/common/base/container/localarray/hklocalarray.h"

// The containers that the queries can use for the nodes still to be visited.
struct hkcdTreeQueriesStacks {
    template <int SIZE, class ITEM>
    struct Dynamic {
        typedef ITEM ItemType;

        Dynamic(int reserve) : m_stack(reserve > SIZE ? reserve : SIZE) {}
        __forceinline ~Dynamic() {}
        ITEM &push() { return m_stack.expandOne(); }
        const ITEM &pop() {
            const ITEM &item = m_stack.back();
            m_stack.popBack();
            return item;
        }

        unsigned int hasSpaceFor(int) const;
        int getSize() const { return m_stack.getSize(); }
        unsigned int isNotEmpty() const { return !m_stack.isEmpty(); }

    private:
        hkLocalArray<ITEM> m_stack;
    };
};
