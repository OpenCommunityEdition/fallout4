#pragma once

template <class T>
class hkThreadLocalData {
public:
    hkThreadLocalData();
    ~hkThreadLocalData();
    T getData() const;
    void setData(T);
    unsigned long m_slotID;
};
