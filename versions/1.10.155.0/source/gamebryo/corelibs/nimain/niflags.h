#pragma once

// Flags of a class. Parent only makes the flags of different classes different types.
template <class T, class Parent>
class NiTFlags {
public:
    NiTFlags(const T &arValue) : Flags(arValue) {}
    NiTFlags() : Flags(0) {}

    operator T() const { return Flags; }
    NiTFlags<T, Parent> &operator=(const T &arValue) {
        Flags = arValue;
        return *this;
    }
    const T &QFlags() const { return Flags; }

    void SetField(T aVal, T aMask, T aPos) {
        Flags &= ~aMask;
        Flags |= aVal << aPos;
    }
    T GetField(T aMask, T aPos) const { return (Flags & aMask) >> aPos; }

    void SetBit(bool abTF, T aMask) {
        if (abTF)
            Flags |= aMask;
        else
            Flags &= ~aMask;
    }
    bool GetBit(T aMask) const { return (Flags & aMask) != 0; }

private:
    T Flags;
};
