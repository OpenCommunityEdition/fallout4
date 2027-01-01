#pragma once

template <class T> class BSTInterpolatorData;
template <class T> class DefaultPlusAndMultiplyCalculationPolicy;

template <class T>
class BSTInterpolatorData {
    BSTInterpolatorData(const BSTInterpolatorData<T> &);
public:
    ~BSTInterpolatorData();
    float StartTime() const;
    float EndTime() const;
    unsigned int QSize() const;
    bool IsValid() const;
    bool IsZeroBased() const;
    const T & GetStart() const;
    const T & GetEnd() const;
    const unsigned short * GetTimeData() const;
    const T * GetItemData() const;
    const T & GetZeroItem() const;
private:
    char * QPtr() const;
    unsigned short * GetTimeDataRW() const;
    T * GetItemDataRW() const;
    void SetZeroBased();
    BSTInterpolatorData<T> & operator=(const BSTInterpolatorData<T> &);
    static const unsigned __int64 uiZeroBasedMaskSC;
    static const unsigned __int64 uiPtrMaskC;
    char * InterpolatorDataA;
    unsigned int uiSize;
};

template <class T>
class DefaultPlusAndMultiplyCalculationPolicy {
    // TODO DefaultPlusAndMultiplyCalculationPolicy: DEPENDENT DefaultPlusAndMultiplyCalculationPolicy(const DefaultPlusAndMultiplyCalculationPolicy<T> &)
    // TODO DefaultPlusAndMultiplyCalculationPolicy: DEPENDENT DefaultPlusAndMultiplyCalculationPolicy()
    // TODO ~DefaultPlusAndMultiplyCalculationPolicy: DEPENDENT ~DefaultPlusAndMultiplyCalculationPolicy()
    // TODO operator(): DEPENDENT operator()(const T &, const T &, DEPENDENT, T &)
    DefaultPlusAndMultiplyCalculationPolicy<T> & operator=(const DefaultPlusAndMultiplyCalculationPolicy<T> &);
};
