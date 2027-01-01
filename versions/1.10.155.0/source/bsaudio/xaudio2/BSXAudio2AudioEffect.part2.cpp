#include "f4_common.h"
#include <math.h>
#include <string.h>
#include "MemoryManager.h"
#include <windows.h>
#include <xapobase.h>

// @f4 0x141b03d40
// `anonymous namespace'::BSCXAPOCache<`anonymous namespace'::BSStateVariableFilter_XAPO,16>::BSCXAPOCache<`anonymous namespace'::BSStateVariableFilter_XAPO,16>   bsxaudio2audioeffect.cpp:386
namespace f4m_141b03d50 {
struct XAPO_REGISTRATION_PROPERTIES;

class CXAPOBase
{
public:
    CXAPOBase(const XAPO_REGISTRATION_PROPERTIES* pRegistrationProperties);
    virtual ~CXAPOBase();
    virtual void Process();

private:
    char m_Data[0x28];
};

extern XAPO_REGISTRATION_PROPERTIES BSStateVariableFilter_XAPO_RegPropC;

const float PI = 3.14159274f; // Q14: a named constant keeps pi out of a hoisted register

namespace {

class BSStateVariableFilter_XAPO : public CXAPOBase
{
public:
    BSStateVariableFilter_XAPO() :
        CXAPOBase(&BSStateVariableFilter_XAPO_RegPropC),
        fFrequency(0.0f),
        fQ(1.0f),
        fGain(0.0f),
        uiFilterType(0)
    {
        memset(fState, 0, sizeof(fState));
        fF = sinf(fFrequency * PI * (1.0f / 48000.0f)) * 2.0f;
    }

    virtual void Process();

    double fState[8]; // Q14: 8-byte elements make the 64-byte clear expand inline
    float fFrequency;
    float fF;
    float fQ;
    float fGain;
    unsigned int uiFilterType;
};

template <class T, int N>
class BSCXAPOCache
{
public:
    BSCXAPOCache();

    T Entries[N];
};

// src: PC_PDB_2019 0x141b03d50
template <>
BSCXAPOCache<BSStateVariableFilter_XAPO, 16>::BSCXAPOCache()
{
}

}
}   // namespace f4m_141b03d50

// @f4 0x141b05170
// `anonymous namespace'::BSCXAPOCache<`anonymous namespace'::BSDelayEffect_XAPO,8>::QFreeObject   bsxaudio2audioeffect.cpp:390
namespace f4m_141b05180 {
inline void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }

class BSFixedString;
class BSIAudioEffectParameters;

// src: PC_PDB_2019 (the effect's XAPO registration properties)
extern XAPO_REGISTRATION_PROPERTIES BSDelayEffect_XAPO_RegPropC;

// src: PC_PDB_2019 RTTI (BSCXAPOWrapper : CXAPOBase; its vtable 0x142e0a208 has four pure slots after the destructor,
// filled in BSDelayEffect_XAPO's vtable by GetKey, GetName, ResetState and DoApplyParams)
class BSCXAPOWrapper : public CXAPOBase
{
public:
    BSCXAPOWrapper(const XAPO_REGISTRATION_PROPERTIES* apRegistrationProperties) : CXAPOBase(apRegistrationProperties) {}
    virtual ~BSCXAPOWrapper() {}

    virtual unsigned int GetKey() const = 0;
    virtual const BSFixedString& GetName() const = 0;
    virtual void ResetState() = 0;

protected:
    virtual void DoApplyParams(const BSIAudioEffectParameters& arParams) = 0;
};

namespace
{
    template <class T, unsigned int N> class BSCXAPOCache;

    // src: PC_PDB_2019 (BSDelayEffect_XAPO : BSCXAPOWrapper, 0x9650 bytes); field names reasoned from Process,
    // LockForProcess, DoApplyParams and ResetState
    class BSDelayEffect_XAPO : public BSCXAPOWrapper
    {
    public:
        BSDelayEffect_XAPO();

        STDMETHOD(LockForProcess) (UINT32 InputLockedParameterCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pInputLockedParameters,
                                   UINT32 OutputLockedParameterCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pOutputLockedParameters);
        STDMETHOD_(void, Process) (UINT32 InputProcessParameterCount, const XAPO_PROCESS_BUFFER_PARAMETERS* pInputProcessParameters,
                                   UINT32 OutputProcessParameterCount, XAPO_PROCESS_BUFFER_PARAMETERS* pOutputProcessParameters,
                                   BOOL IsEnabled);
        virtual unsigned int GetKey() const;
        virtual const BSFixedString& GetName() const;
        virtual void ResetState();

    protected:
        virtual void DoApplyParams(const BSIAudioEffectParameters& arParams);

        // the cache hands an object out only while its own reference is the only one
        template <class T, unsigned int N> friend class BSCXAPOCache;

        float fDelayBufferA[0x2580];    // 0030
        float* pDelayEnd;               // 9630
        float* pDelayPos;               // 9638
        float fGainA;                   // 9640 (set by DoApplyParams, used by Process)
        float fGainB;                   // 9644 (set by DoApplyParams, used by Process)
        unsigned int uiDelayParam;      // 9648 (set by DoApplyParams, read by LockForProcess)
        unsigned int uiSampleCount;     // 964C (cleared by ResetState)
    };

    // src: PC_PDB_2019 0x141b04020 (inlined here)
    inline BSDelayEffect_XAPO::BSDelayEffect_XAPO() :
        BSCXAPOWrapper(&BSDelayEffect_XAPO_RegPropC),
        pDelayEnd(fDelayBufferA),
        pDelayPos(fDelayBufferA),
        fGainA(0),
        fGainB(0),
        uiDelayParam(0),
        uiSampleCount(0)
    {
        memset(fDelayBufferA, 0, sizeof(fDelayBufferA));
    }

    // src: PC_PDB_2019 (a fixed set of N effect objects owned by the cache)
    template <class T, unsigned int N>
    class BSCXAPOCache
    {
    public:
        T* QFreeObject();

        T ObjectA[N];
    };

    // Hands out a cached effect that nobody else holds (reset for reuse), or a new one when all are in use.
    // src: PC_PDB_2019 0x141b05180
    template <class T, unsigned int N>
    T* BSCXAPOCache<T, N>::QFreeObject()
    {
        T* pFree = nullptr;
        for (unsigned int i = 0; !pFree && i < N; ++i)
        {
            T& kObject = ObjectA[i];
            if (kObject.m_lReferenceCount == 1)
            {
                if (kObject.AddRef() == 2)
                {
                    pFree = &kObject;
                    kObject.ResetState();
                }
                else
                {
                    kObject.Release();
                }
            }
        }
        if (!pFree)
            pFree = new T;
        return pFree;
    }

    template class BSCXAPOCache<BSDelayEffect_XAPO, 8>;
}
}   // namespace f4m_141b05180
