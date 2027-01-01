#pragma once

class NiStream;
template <class T, int U> class NiBSplineBasis;

template <class T, int U>
class NiBSplineBasis {
public:
    NiBSplineBasis();
    NiBSplineBasis(int);
    ~NiBSplineBasis();
    int GetQuantity() const;
    void Compute(T fTime, int & iMin, int & iMax) const;
    T GetValue(int i) const;
    bool IsEqual(const NiBSplineBasis<T, 3> * pkOther) const;
    void SaveBinary(NiStream & kStream);
    void LoadBinary(NiStream & kStream);
private:
    int m_iQuantity;
    T m_afValue[4];
    T m_fLastTime;
    int m_iMin;
    int m_iMax;
};
