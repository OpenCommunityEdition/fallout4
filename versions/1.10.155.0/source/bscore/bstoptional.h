#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsassert.h"
#include <new>
#include <type_traits>

#undef BS_FILE
#ifdef BS_ALT_BSTOPTIONAL   // some objects found this header by another path
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSCore/BSTOptional.h"
#else
#define BS_FILE "g:\\_f4\\code\\gamesln\\bscore\\BSTOptional.h"
#endif

enum SetValueCondition {
    SET_VALUE,
    SET_VALUE_IF_DIFFERENT,
};

template <class T>
bool ConditionalSetValue(T &arTarget, const typename T::ValueType &arValue, SetValueCondition aeCondition) {
    if (aeCondition == SET_VALUE) {
        arTarget.SetValue(arValue);
        return true;
    }
    return arTarget.SetValueIfDifferent(arValue);
}

enum ClearValueCondition {
    CLEAR_VALUE,
    CLEAR_VALUE_IF_HAS_VALUE,
};

template <class T>
bool ConditionalClearValue(T &arTarget, ClearValueCondition aeCondition) {
    const bool bClear = aeCondition == CLEAR_VALUE || arTarget.QHasValue();
    if (bClear)
        arTarget.ClearValue();
    return bClear;
}

// A value that may not be there. Its type needs no default constructor.
template <class T>
class BSTOptional {
public:
    typedef T ValueType;
    typedef typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type AlignedBufferType;

    BSTOptional() : hasValue(false) {}

    BSTOptional(const BSTOptional<T> &arRHS) : hasValue(false) {
        if (arRHS.QHasValue())
            Create(arRHS.QValue());
    }

    BSTOptional(const T &arRHS) : hasValue(false) { Create(arRHS); }
    BSTOptional(T &&arRHS) : hasValue(false) { Create(std::move(arRHS)); }
    ~BSTOptional() { ClearValue(); }

    void ClearValue() {
        if (QHasValue())
            DestructValue();
    }

    BSTOptional<T> &operator=(const BSTOptional<T> &arRHS) {
        if (&arRHS != this) {
            if (arRHS.QHasValue())
                SetValue(arRHS.QValue());
            else
                ClearValue();
        }
        return *this;
    }

    bool operator==(const BSTOptional<T> &arRHS) const {
        return QHasValue() == arRHS.QHasValue() && (!QHasValue() || QValue() == arRHS.QValue());
    }

    bool operator!=(const BSTOptional<T> &arRHS) const { return !(*this == arRHS); }

    void SetValue(const T &arValue) {
        if (QHasValue())
            QValue() = arValue;
        else
            Create(arValue);
    }

    void SetValue(T &&arValue) {
        if (QHasValue())
            QValue() = std::move(arValue);
        else
            Create(std::move(arValue));
    }

    // Returns whether the value was different.
    bool SetValueIfDifferent(const T &arValue) {
        bool bDifferent = !IsEqualValue(arValue);
        if (bDifferent)
            SetValue(arValue);
        return bDifferent;
    }

    bool SetValueIfDifferent(T &&arValue) {
        bool bDifferent = !IsEqualValue(arValue);
        if (bDifferent)
            SetValue(std::move(arValue));
        return bDifferent;
    }

    bool IsEqualValue(const T &arValue) const { return QHasValue() && QValue() == arValue; }

    const T &QValue() const {
        BSASSERT(317, QHasValue(), "QHasValue()");
        return *static_cast<const T *>(QBuffer());
    }

    T &QValue() {
        BSASSERT(328, QHasValue(), "QHasValue()");
        return *static_cast<T *>(QBuffer());
    }

    bool QHasValue() const { return hasValue; }

private:
    void Create(const T &arValue) {
        new (QBuffer()) T(arValue);
        OnCreated();
    }

    void Create(T &&arValue) {
        new (QBuffer()) T(std::move(arValue));
        OnCreated();
    }

    void DestructValue() {
        QValue().~T();
        OnDestructed();
    }

    void *QBuffer() { return &AlignedBuffer; }
    const void *QBuffer() const { return &AlignedBuffer; }

    void OnCreated() {
        BSASSERT(398, !hasValue, "!hasValue");
        hasValue = true;
    }

    void OnDestructed() {
        BSASSERT(408, hasValue, "hasValue");
        hasValue = false;
    }

    AlignedBufferType AlignedBuffer;
    bool hasValue;
};
