#pragma once

namespace hkbInternal { struct lua_State; }

namespace hkbInternal {

namespace hks {

class HeapAssertions {
    void run();
public:
    HeapAssertions(hkbInternal::lua_State *);
    ~HeapAssertions();
private:
    hkbInternal::lua_State * state;  // 0x0
};

}  // namespace hks

}  // namespace hkbInternal
