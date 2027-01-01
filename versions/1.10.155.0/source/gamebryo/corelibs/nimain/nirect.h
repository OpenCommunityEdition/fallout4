#pragma once

class NiStream;

template <class T>
class NiRect {
public:
    NiRect(T left, T right, T top, T bottom) : m_left(left), m_right(right), m_top(top), m_bottom(bottom) {}
    void LoadBinary(NiStream &);
    void SaveBinary(NiStream &);
    T m_left;
    T m_right;
    T m_top;
    T m_bottom;
};
