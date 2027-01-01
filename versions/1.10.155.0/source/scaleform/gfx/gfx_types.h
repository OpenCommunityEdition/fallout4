#pragma once

namespace Scaleform { namespace GFx { class Bool3W; }}

namespace Scaleform {

namespace GFx {

class Bool3W {
public:
    Bool3W(const Bool3W &other) : Value(other.Value) { }
    Bool3W(bool v) : Value(v ? 1 : 2) { }
    Bool3W() : Value(0) { }
    Bool3W &operator=(bool v) {
        Value = v ? 1 : 2;
        return *this;
    }
    Bool3W &operator=(const Bool3W &other) {
        Value = other.Value;
        return *this;
    }
    bool operator==(bool v) const { return v ? IsTrue() : IsFalse(); }
    bool operator==(const Bool3W &other) const { return Value == other.Value; }
    bool operator!=(bool v) const { return !(*this == v); }
    bool operator!=(const Bool3W &other) const { return !(*this == other); }
    bool IsDefined() const { return Value != 0; }
    bool IsTrue() const { return Value == 1; }
    bool IsFalse() const { return Value == 2; }
private:
    unsigned char Value;
};

enum PlayState {
    State_Playing,
    State_Stopped,
};

enum FocusMovedType {
    GFx_FocusMovedByMouse = 1,
    GFx_FocusMovedByKeyboard,
    GFx_FocusMovedByAS,
};

template <unsigned Flag>
inline void G_SetFlag(unsigned long &flags, bool state) {
    if (state)
        flags |= Flag;
    else
        flags &= ~Flag;
}

template <unsigned Flag>
inline bool G_IsFlagSet(unsigned long flags) {
    return (flags & Flag) != 0;
}

// A flag of two bits: 0 not set, 1 true, -1 false.
template <unsigned Shift>
inline void G_Set3WayFlag(unsigned long &flags, int state) {
    flags &= ~(3U << Shift);
    flags |= (state & 3) << Shift;
}

template <unsigned Shift>
inline int G_Get3WayFlag(unsigned long flags) {
    int state = (flags >> Shift) & 3;
    return state == 3 ? -1 : state;
}

template <unsigned Shift>
inline bool G_Is3WayFlagTrue(unsigned long flags) {
    return G_Get3WayFlag<Shift>(flags) == 1;
}

template <unsigned Shift>
inline bool G_Is3WayFlagSet(unsigned long flags) {
    return G_Get3WayFlag<Shift>(flags) != 0;
}

}  // namespace GFx

}  // namespace Scaleform
