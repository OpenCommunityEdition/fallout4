#pragma once
#include <stddef.h>

class CCallbackBase;

extern "C" {
__declspec(dllimport) void __cdecl SteamAPI_RegisterCallback(CCallbackBase *pCallback, int iCallback);
__declspec(dllimport) void __cdecl SteamAPI_UnregisterCallback(CCallbackBase *pCallback);
__declspec(dllimport) void __cdecl SteamAPI_RegisterCallResult(CCallbackBase *pCallback, unsigned __int64 hAPICall);
__declspec(dllimport) void __cdecl SteamAPI_UnregisterCallResult(CCallbackBase *pCallback, unsigned __int64 hAPICall);
}

class CCallbackBase {
public:
    CCallbackBase() {
        m_nCallbackFlags = 0;
        m_iCallback = 0;
    }

    virtual void Run(void *pvParam) = 0;
    virtual void Run(void *pvParam, bool bIOFailure, unsigned __int64 hSteamAPICall) = 0;
    int GetICallback() { return m_iCallback; }
    virtual int GetCallbackSizeBytes() = 0;

protected:
    enum {
        k_ECallbackFlagsRegistered = 0x01,
        k_ECallbackFlagsGameServer = 0x02,
    };

    unsigned char m_nCallbackFlags;
    int m_iCallback;

private:
    CCallbackBase(const CCallbackBase &);
    CCallbackBase &operator=(const CCallbackBase &);
};

// Calls a method of T with the result of one call to Steam.
template <class T, class P>
class CCallResult : private CCallbackBase {
public:
    typedef void (T::*func_t)(P *, bool);

    CCallResult() {
        m_hAPICall = 0;
        m_pObj = NULL;
        m_Func = NULL;
        m_iCallback = P::k_iCallback;
    }

    void Set(unsigned __int64 hAPICall, T *p, func_t func) {
        if (m_hAPICall)
            SteamAPI_UnregisterCallResult(this, m_hAPICall);

        m_hAPICall = hAPICall;
        m_pObj = p;
        m_Func = func;

        if (hAPICall)
            SteamAPI_RegisterCallResult(this, hAPICall);
    }

    bool IsActive() const { return m_hAPICall != 0; }

    void Cancel() {
        if (m_hAPICall != 0) {
            SteamAPI_UnregisterCallResult(this, m_hAPICall);
            m_hAPICall = 0;
        }
    }

    ~CCallResult() {
        Cancel();
    }

    void SetGameserverFlag() { m_nCallbackFlags |= k_ECallbackFlagsGameServer; }

private:
    virtual void Run(void *pvParam) {
        m_hAPICall = 0;
        (m_pObj->*m_Func)((P *)pvParam, false);
    }

    virtual void Run(void *pvParam, bool bIOFailure, unsigned __int64 hSteamAPICall) {
        if (hSteamAPICall == m_hAPICall) {
            m_hAPICall = 0;
            (m_pObj->*m_Func)((P *)pvParam, bIOFailure);
        }
    }

    virtual int GetCallbackSizeBytes() { return sizeof(P); }

    unsigned __int64 m_hAPICall;
    T *m_pObj;
    func_t m_Func;
};

// Calls a method of T whenever Steam has news of the kind P.
template <class T, class P, int bGameServer>
class CCallback : protected CCallbackBase {
public:
    typedef void (T::*func_t)(P *);

    CCallback(T *pObj, func_t func) : m_pObj(pObj), m_Func(func) {
        if (pObj && func)
            Register(pObj, func);
    }

    ~CCallback() {
        if (m_nCallbackFlags & k_ECallbackFlagsRegistered)
            Unregister();
    }

    void Register(T *pObj, func_t func) {
        if (!pObj || !func)
            return;

        if (m_nCallbackFlags & k_ECallbackFlagsRegistered)
            Unregister();

        if (bGameServer)
            m_nCallbackFlags |= k_ECallbackFlagsGameServer;
        m_pObj = pObj;
        m_Func = func;
        SteamAPI_RegisterCallback(this, P::k_iCallback);
    }

    void Unregister() {
        SteamAPI_UnregisterCallback(this);
    }

    void SetGameserverFlag() { m_nCallbackFlags |= k_ECallbackFlagsGameServer; }

protected:
    virtual void Run(void *pvParam) {
        (m_pObj->*m_Func)((P *)pvParam);
    }

    virtual void Run(void *pvParam, bool, unsigned __int64) {
        (m_pObj->*m_Func)((P *)pvParam);
    }

    virtual int GetCallbackSizeBytes() { return sizeof(P); }

    T *m_pObj;
    func_t m_Func;
};
