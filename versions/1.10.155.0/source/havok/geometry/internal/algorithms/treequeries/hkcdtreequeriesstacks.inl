#pragma once
#include "havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"

namespace hkcdDynamicTree { class DefaultTree48Storage; }

struct hkcdTreeQueriesStacks {
    template <int T, class U>
    struct Dynamic {
        typedef U ItemType;
        Dynamic(int reserve);
        ~Dynamic();
        U & push();
        const U & pop();
        unsigned int hasSpaceFor(int) const;
        int getSize() const;
        unsigned int isNotEmpty() const;
    private:
        hkLocalArray<U> m_stack;
    };
    typedef hkcdTreeQueriesStacks::Dynamic<64, unsigned int> ?$Dynamic@$0EA@I;
    typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hkcdDynamicTree::DefaultTree48Storage, hkcdDynamicTree::DefaultTree48Storage> > ?$Dynamic@$0EA@U?$SlotPair@VDefaultTree48Storage@hkcdDynamicTree@@V12@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@;
};
