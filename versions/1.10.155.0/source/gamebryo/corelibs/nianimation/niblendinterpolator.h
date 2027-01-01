#pragma once
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include <float.h>

class NiBlendInterpolator;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class NiBlendInterpolator : public NiInterpolator {
public:
    struct InterpArrayItem {
        InterpArrayItem();
        void ClearValues();
        void LoadBinary(NiStream &kStream);
        void SaveBinary(NiStream &kStream);
        void RegisterStreamables(NiStream &kStream);
        bool IsEqual(InterpArrayItem &kDest);
        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };
    virtual unsigned char AddInterpInfo(NiInterpolator *pkInterpolator, float fWeight, char cPriority, float fEaseSpinner);
    virtual void RemoveInterpInfo(unsigned char ucIndex);
protected:
    virtual bool InterpolatorIsCorrectType(NiInterpolator *) const = 0;
    virtual bool ReallocateArrays();
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiBlendInterpolator *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
protected:
    void SetField(unsigned char uVal, unsigned char uMask, unsigned char uPos) { m_uFlags.SetField(uVal, uMask, uPos); }
    unsigned char GetField(unsigned char uMask, unsigned char uPos) const { return m_uFlags.GetField(uMask, uPos); }
    void SetBit(bool bVal, unsigned char uMask) { m_uFlags.SetBit(bVal, uMask); }
    bool GetBit(unsigned char uMask) const { return m_uFlags.GetBit(uMask); }
public:
    virtual ~NiBlendInterpolator();
    unsigned char GetArraySize() const { return m_ucArraySize; }
    static unsigned char GetArrayGrowBy();
    static void SetArrayGrowBy(unsigned char);
    NiInterpolator *GetInterpolator(unsigned char ucIndex) const;
    void SetInterpolator(NiInterpolator *, unsigned char);
    float GetWeight(unsigned char) const;
    void SetWeight(float, unsigned char);
    char GetPriority(unsigned char) const;
    void SetPriority(char cPriority, unsigned char ucIndex);
    int GetHighestPriority() { return m_cHighPriority; }
    float GetEaseSpinner(unsigned char) const;
    void SetEaseSpinner(float fEaseSpinner, float fWeight, float fTime, unsigned char ucIndex);
    float GetTime(unsigned char ucIndex) const;
    void SetTime(float, unsigned char);
    bool GetOnlyUseHighestWeight() const;
    void SetOnlyUseHighestWeight(bool);
    float GetWeightThreshold() const;
    void SetWeightThreshold(float);
    virtual void Collapse();
    bool GetManagerControlled() const;
    void SetManagerControlled(bool bManagerControlled);
    void ComputeNormalizedWeights();
    float GetNormalizedWeight(unsigned char) const;
    unsigned char GetHighestWeightedIndex() const;
    virtual void ProcessClone(NiCloningProcess &kCloning);
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
protected:
    NiBlendInterpolator();
    NiBlendInterpolator(bool bManagerControlled, float fWeightThreshold, unsigned char ucArraySize);
    void ComputeNormalizedWeightsFor2();
    void ClearWeightSums();
    bool GetComputeNormalizedWeights() const;
    void SetComputeNormalizedWeights(bool bComputeNormalizedWeights);
    bool GetSingleUpdateTime(float &fTime);
    bool GetUpdateTimeForItem(float &fTime, InterpArrayItem &kItem);
private:
    virtual void GetActiveTimeRangeImpl(float &arBegin, float &arEnd) const;
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
private:
#endif
public:
    static const NiRTTI ms_RTTI;
    static const unsigned char INVALID_INDEX;
    static const float INVALID_TIME;
protected:
    static unsigned char ms_ucArrayGrowBy;
    NiTFlags<unsigned char, NiBlendInterpolator> m_uFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    char m_cHighPriority;
    char m_cNextHighPriority;
    InterpArrayItem *m_pkInterpArray;
    NiInterpolator *m_pkSingleInterpolator;
    float m_fWeightThreshold;
    float m_fSingleTime;
    float m_fHighSumOfWeights;
    float m_fNextHighSumOfWeights;
    float m_fHighEaseSpinner;

protected:
    enum {
        MANAGER_CONTROLLED_MASK = 0x1,
        ONLY_USE_HIGHEST_WEIGHT_MASK = 0x2,
        COMPUTE_NORMALIZED_WEIGHTS_MASK = 0x4,
    };
};

#include "gamebryo/corelibs/nianimation/niblendinterpolator.inl"
