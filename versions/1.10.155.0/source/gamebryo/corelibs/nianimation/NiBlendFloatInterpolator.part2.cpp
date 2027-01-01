#include "f4_common.h"
#include <stdint.h>
#include <emmintrin.h>
#include <stddef.h>
#include <intrin.h>
#include <float.h>

// @f4 0x141c25550
// NiBlendFloatInterpolator::BlendValues   niblendfloatinterpolator.cpp:68
namespace f4m_141c25560 {
// NiBlendInterpolator::INVALID_TIME and the float interpolator's INVALID_FLOAT (both -FLT_MAX, unnamed data)
extern const float NiBlendInterpolator_INVALID_TIME;
extern const float NiInterpolator_INVALID_FLOAT;

// src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// Intrusive reference-counted pointer.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* pkObject)
    {
        T* pkOld = m_pObject;
        if (pkOld != pkObject) {
            if (pkObject) {
                pkObject->IncRefCount();
            }
            m_pObject = pkObject;
            if (pkOld) {
                pkOld->DecRefCount();
            }
        }
        return *this;
    }

    bool operator==(T* pkObject) const { return m_pObject == pkObject; }
    bool operator!=(T* pkObject) const { return m_pObject != pkObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class name)
class NiObject : public NiRefObject {
public:
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
};

class NiObjectNET;

// src: PC_PDB_2019 (class and member names)
class NiInterpolator : public NiObject {
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, float& fValue);   // slot 44

    float m_fLastTime;
};

// src: PC_PDB_2019 (class name)
template <class T, class OWNER>
class NiTFlags {
public:
    void SetBit(bool bVal, T uMask)
    {
        if (bVal) {
            m_uFlags |= uMask;
        } else {
            m_uFlags &= ~uMask;
        }
    }

    T m_uFlags;
};

// src: PC_PDB_2019 (class and member names)
class NiBlendInterpolator : public NiInterpolator {
public:
    enum {
        INVALID_INDEX = 0xff,
        INVALID_PRIORITY = -128
    };

    // src: PC_PDB_2019 (class name).  Reasoned member names (Gamebryo).
    class InterpArrayItem {
    public:
        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };

    bool GetManagerControlled() const { return (m_uFlags.m_uFlags & 1) != 0; }
    bool GetUpdateTimeForItem(float& fTime, InterpArrayItem& kItem)
    {
        NiInterpolator* pkInterpolator = kItem.m_spInterpolator;
        if (pkInterpolator && kItem.m_fNormalizedWeight != 0.0f) {
            if (GetManagerControlled()) {
                fTime = kItem.m_fUpdateTime;
            }
            if (fTime == NiBlendInterpolator_INVALID_TIME) {
                return false;
            }
            return true;
        }
        return false;
    }

    void ClearWeightSums()
    {
        m_fHighSumOfWeights = -FLT_MAX;
        m_fNextHighSumOfWeights = -FLT_MAX;
        m_fHighEaseSpinner = -FLT_MAX;
    }
    void SetComputeNormalizedWeights(bool bCompute)
    {
        m_uFlags.SetBit(bCompute, 4);
    }
    void ComputeHighPriorities();

    NiTFlags<unsigned char, NiBlendInterpolator> m_uFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    char m_cHighPriority;
    char m_cNextHighPriority;
    InterpArrayItem* m_pkInterpArray;
    NiInterpolator* m_pkSingleInterpolator;
    float m_fWeightThreshold;
    float m_fSingleTime;
    float m_fHighSumOfWeights;
    float m_fNextHighSumOfWeights;
    float m_fHighEaseSpinner;
};

// src: PC_PDB_2019 (class and member names)
class NiBlendFloatInterpolator : public NiBlendInterpolator {
public:
    bool BlendValues(float fTime, NiObjectNET* pkInterpTarget, float& fValue);

    float m_fFloatValue;
};

// src: PC_PDB_2019 0x141c25560
bool NiBlendFloatInterpolator::BlendValues(float fTime, NiObjectNET* pkInterpTarget, float& fValue)
{
    float fTotalNormalizedWeight = 1.0f;
    bool bModified = false;
    m_fFloatValue = 0.0f;

    for (unsigned char uc = 0; uc < m_ucArraySize; uc++) {
        if (m_pkInterpArray[uc].m_spInterpolator && m_pkInterpArray[uc].m_fNormalizedWeight > 0.0f) {
            float fUpdateTime = fTime;
            if (!GetUpdateTimeForItem(fUpdateTime, m_pkInterpArray[uc])) {
                fTotalNormalizedWeight -= m_pkInterpArray[uc].m_fNormalizedWeight;
                continue;
            }

            float fInterpValue;
            if (m_pkInterpArray[uc].m_spInterpolator->Update(fUpdateTime, pkInterpTarget, fInterpValue)) {
                bModified = true;
                m_fFloatValue += fInterpValue * m_pkInterpArray[uc].m_fNormalizedWeight;
            } else {
                fTotalNormalizedWeight -= m_pkInterpArray[uc].m_fNormalizedWeight;
            }
        }
    }

    m_fFloatValue /= fTotalNormalizedWeight;
    if (!bModified) {
        fValue = NiInterpolator_INVALID_FLOAT;
        m_fFloatValue = NiInterpolator_INVALID_FLOAT;
        return false;
    }
    fValue = m_fFloatValue;
    return true;
}
}   // namespace f4m_141c25560
