#pragma once
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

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
        void LoadBinary(NiStream & kStream);
        void SaveBinary(NiStream & kStream);
        void RegisterStreamables(NiStream & kStream);
        bool IsEqual(NiBlendInterpolator::InterpArrayItem & kDest);
        NiPointer<NiInterpolator> m_spInterpolator;  // 0x0
        float m_fWeight;  // 0x8
        float m_fNormalizedWeight;  // 0xc
        char m_cPriority;  // 0x10
        float m_fEaseSpinner;  // 0x14
        float m_fUpdateTime;  // 0x18
    };
    virtual unsigned char AddInterpInfo(NiInterpolator * pkInterpolator, float fWeight, char cPriority, float fEaseSpinner);
    virtual void RemoveInterpInfo(unsigned char ucIndex);
protected:
    virtual bool InterpolatorIsCorrectType(NiInterpolator *) const = 0;
    virtual bool ReallocateArrays();
public:
    virtual const NiRTTI * GetRTTI() const;
    void CopyMembers(NiBlendInterpolator * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
protected:
    void SetField(unsigned char, unsigned char, unsigned char);
    unsigned char GetField(unsigned char, unsigned char) const;
    void SetBit(bool bVal, unsigned char uMask);
    bool GetBit(unsigned char uMask) const;
public:
    virtual ~NiBlendInterpolator();
    unsigned char GetArraySize() const;
    static unsigned char GetArrayGrowBy();
    static void SetArrayGrowBy(unsigned char);
    NiInterpolator * GetInterpolator(unsigned char ucIndex) const;
    void SetInterpolator(NiInterpolator *, unsigned char);
    float GetWeight(unsigned char) const;
    void SetWeight(float, unsigned char);
    char GetPriority(unsigned char) const;
    void SetPriority(char cPriority, unsigned char ucIndex);
    int GetHighestPriority();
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
    virtual void ProcessClone(NiCloningProcess & kCloning);
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
protected:
    NiBlendInterpolator();
    NiBlendInterpolator(bool bManagerControlled, float fWeightThreshold, unsigned char ucArraySize);
    void ComputeNormalizedWeightsFor2();
    void ClearWeightSums();
    bool GetComputeNormalizedWeights() const;
    void SetComputeNormalizedWeights(bool bComputeNormalizedWeights);
    bool GetSingleUpdateTime(float & fTime);
    bool GetUpdateTimeForItem(float & fTime, NiBlendInterpolator::InterpArrayItem & kItem);
private:
    virtual void GetActiveTimeRangeImpl(float & arBegin, float & arEnd) const;
public:
    static const NiRTTI ms_RTTI;
    static const unsigned char INVALID_INDEX;
    static const float INVALID_TIME;
protected:
    static unsigned char ms_ucArrayGrowBy;
    NiTFlags<unsigned char, NiBlendInterpolator> m_uFlags;  // 0x18
    unsigned char m_ucArraySize;  // 0x19
    unsigned char m_ucInterpCount;  // 0x1a
    unsigned char m_ucSingleIdx;  // 0x1b
    char m_cHighPriority;  // 0x1c
    char m_cNextHighPriority;  // 0x1d
    NiBlendInterpolator::InterpArrayItem * m_pkInterpArray;  // 0x20
    NiInterpolator * m_pkSingleInterpolator;  // 0x28
    float m_fWeightThreshold;  // 0x30
    float m_fSingleTime;  // 0x34
    float m_fHighSumOfWeights;  // 0x38
    float m_fNextHighSumOfWeights;  // 0x3c
    float m_fHighEaseSpinner;  // 0x40
};
