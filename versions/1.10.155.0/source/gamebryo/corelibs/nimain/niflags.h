#pragma once

template <class T, class U>
class NiTFlags {
public:
    NiTFlags();
    NiTFlags(const T & arValue);
    operator T() const;
    const T & QFlags() const;
    void SetField(T aVal, T aMask, T aPos);
    T GetField(T aMask, T aPos) const;
    void SetBit(bool abTF, T aMask);
    bool GetBit(T aMask) const;
private:
    T Flags;
};
