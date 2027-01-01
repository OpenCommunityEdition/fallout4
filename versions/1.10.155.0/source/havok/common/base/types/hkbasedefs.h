#pragma once

namespace BSHavokErrorStuff {

inline bool BSHavokErrorIsTrue() {
    return true;
}

}  // namespace BSHavokErrorStuff

// Has its value only in the builds that check it.
template <class T>
struct hkDebugOnlyMember {
    hkDebugOnlyMember() : member() {}

private:
    T member;
};
