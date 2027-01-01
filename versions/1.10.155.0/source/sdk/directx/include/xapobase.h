#pragma once
#include <windows.h>
#include "sdk/directx/include/xapo.h"

struct XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS;
struct XAPO_REGISTRATION_PROPERTIES;
struct tWAVEFORMATEX;

class CXAPOBase : public IXAPO {
protected:
    virtual long ValidateFormatDefault(tWAVEFORMATEX *, int);
public:
    virtual ~CXAPOBase();
protected:
    long ValidateFormatPair(const tWAVEFORMATEX *, tWAVEFORMATEX *, int);
    void ProcessThru(void *, float *, unsigned int, unsigned short, unsigned short, int);
    const XAPO_REGISTRATION_PROPERTIES * GetRegistrationPropertiesInternal();
    int IsLocked();
public:
    CXAPOBase(const XAPO_REGISTRATION_PROPERTIES *);

    virtual long QueryInterface(const _GUID &riid, void **ppInterface) {
        HRESULT hr = S_OK;
        if (riid == __uuidof(IXAPO)) {
            *ppInterface = static_cast<IXAPO *>(this);
            AddRef();
        } else if (riid == __uuidof(IUnknown)) {
            *ppInterface = static_cast<IUnknown *>(this);
            AddRef();
        } else {
            *ppInterface = NULL;
            hr = E_NOINTERFACE;
        }
        return hr;
    }

    virtual unsigned long AddRef() {
        return (unsigned long)InterlockedIncrement(&m_lReferenceCount);
    }

    virtual unsigned long Release() {
        unsigned long uTmpReferenceCount = (unsigned long)InterlockedDecrement(&m_lReferenceCount);
        if (uTmpReferenceCount == 0)
            delete this;
        return uTmpReferenceCount;
    }

    virtual long GetRegistrationProperties(XAPO_REGISTRATION_PROPERTIES **);
    virtual long IsInputFormatSupported(const tWAVEFORMATEX *, const tWAVEFORMATEX *, tWAVEFORMATEX **);
    virtual long IsOutputFormatSupported(const tWAVEFORMATEX *, const tWAVEFORMATEX *, tWAVEFORMATEX **);
    virtual long Initialize(const void *, unsigned int DataByteSize) { return S_OK; }
    virtual void Reset() {}
    virtual long LockForProcess(unsigned int, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS *, unsigned int, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS *);
    virtual void UnlockForProcess();
    virtual unsigned int CalcInputFrames(unsigned int OutputFrameCount) { return OutputFrameCount; }
    virtual unsigned int CalcOutputFrames(unsigned int InputFrameCount) { return InputFrameCount; }
private:
    const XAPO_REGISTRATION_PROPERTIES * m_pRegistrationProperties;  // 0x8
    void * m_pfnMatrixMixFunction;  // 0x10
    float * m_pfl32MatrixCoefficients;  // 0x18
    unsigned int m_nSrcFormatType;  // 0x20
    int m_fIsScalarMatrix;  // 0x24
    int m_fIsLocked;  // 0x28
protected:
    long m_lReferenceCount;  // 0x2c
};

class CXAPOParametersBase : public CXAPOBase, public IXAPOParameters {
public:
    virtual void OnSetParameters(const void *, unsigned int);
    CXAPOParametersBase(const XAPO_REGISTRATION_PROPERTIES *, unsigned char *, unsigned int, int);
    virtual ~CXAPOParametersBase();
    virtual long QueryInterface(const _GUID &, void **);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual void SetParameters(const void *, unsigned int);
    virtual void GetParameters(void *, unsigned int);
    int ParametersChanged();
    unsigned char * BeginProcess();
    void EndProcess();
private:
    unsigned char * m_pParameterBlocks;  // 0x38
    unsigned char * m_pCurrentParameters;  // 0x40
    unsigned char * m_pCurrentParametersInternal;  // 0x48
    unsigned int m_uCurrentParametersIndex;  // 0x50
    unsigned int m_uParameterBlockByteSize;  // 0x54
    int m_fNewerResultsReady;  // 0x58
    int m_fProducer;  // 0x5c
};
