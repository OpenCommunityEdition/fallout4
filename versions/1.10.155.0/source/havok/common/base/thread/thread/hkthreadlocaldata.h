#pragma once

extern "C" {
__declspec(dllimport) unsigned long __stdcall TlsAlloc();
__declspec(dllimport) int __stdcall TlsFree(unsigned long dwTlsIndex);
__declspec(dllimport) void *__stdcall TlsGetValue(unsigned long dwTlsIndex);
__declspec(dllimport) int __stdcall TlsSetValue(unsigned long dwTlsIndex, void *lpTlsValue);
}

template <class T>
class hkThreadLocalData {
public:
    hkThreadLocalData() { m_slotID = TlsAlloc(); }
    ~hkThreadLocalData() { TlsFree(m_slotID); }
    T getData() const { return (T)TlsGetValue(m_slotID); }
    void setData(T p) { TlsSetValue(m_slotID, (void *)p); }
    unsigned long m_slotID;
};
