#pragma once

class BSSteamSystemUtility;

class CCallbackBase {
public:
    virtual void Run(void *) = 0;
    virtual void Run(void *, bool, unsigned __int64) = 0;
    virtual int GetCallbackSizeBytes() = 0;
    CCallbackBase();
    int GetICallback();
protected:
    unsigned char m_nCallbackFlags;  // 0x8
    int m_iCallback;  // 0xc
};

template <class T, class U>
class CCallResult : private CCallbackBase {
    // TODO typedef DEPENDENT (T::*func_t)(U *, DEPENDENT)
    // TODO CCallResult: DEPENDENT CCallResult()
    // TODO Set: DEPENDENT Set(DEPENDENT, T *, DEPENDENT (T::*)(U *, DEPENDENT))
    // TODO IsActive: DEPENDENT IsActive()
    // TODO Cancel: DEPENDENT Cancel()
    // TODO ~CCallResult: DEPENDENT ~CCallResult()
    // TODO SetGameserverFlag: DEPENDENT SetGameserverFlag()
    // TODO Run: DEPENDENT Run(DEPENDENT *, DEPENDENT, DEPENDENT)
    // TODO Run: DEPENDENT Run(DEPENDENT *)
    // TODO GetCallbackSizeBytes: DEPENDENT GetCallbackSizeBytes()
    // TODO m_hAPICall: its type differs between instantiations, such as unsigned __int64
    // TODO m_Func: its type differs between instantiations, such as ?
    T * m_pObj;
};

template <class T, class U, int V>
class CCallback : protected CCallbackBase {
public:
    typedef void (BSSteamSystemUtility::*func_t)(U *);
    CCallback(BSSteamSystemUtility * pObj, void (BSSteamSystemUtility::*func)(U *));
    ~CCallback();
    void Register(BSSteamSystemUtility * pObj, void (BSSteamSystemUtility::*func)(U *));
    void Unregister();
    void SetGameserverFlag();
protected:
    virtual void Run(void *, bool, unsigned __int64);
    virtual void Run(void * pvParam);
    virtual int GetCallbackSizeBytes();
    BSSteamSystemUtility * m_pObj;
    void (BSSteamSystemUtility::*m_Func)(U *);
};
