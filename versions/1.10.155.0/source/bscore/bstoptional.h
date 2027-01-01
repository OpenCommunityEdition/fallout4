#pragma once

template <class T> class BSTOptional;

enum SetValueCondition {
    SET_VALUE,
    SET_VALUE_IF_DIFFERENT,
};

enum ClearValueCondition {
    CLEAR_VALUE,
    CLEAR_VALUE_IF_HAS_VALUE,
};

template <class T>
class BSTOptional {
public:
    typedef T ValueType;
    // TODO typedef std::_Align_type<DEPENDENT, DEPENDENT> AlignedBufferType
    BSTOptional(T && arRHS);
    BSTOptional(const T & arRHS);
    BSTOptional(const BSTOptional<T> & arRHS);
    BSTOptional();
    ~BSTOptional();
    void ClearValue();
    BSTOptional<T> & operator=(const BSTOptional<T> & arRHS);
    bool operator==(const BSTOptional<T> &) const;
    bool operator!=(const BSTOptional<T> &) const;
    void SetValue(T && arValue);
    void SetValue(const T & arValue);
    bool SetValueIfDifferent(T && arValue);
    bool SetValueIfDifferent(const T & arValue);
    bool IsEqualValue(const T & arValue) const;
    T & QValue();
    const T & QValue() const;
    bool QHasValue() const;
private:
    void Create(T && arValue);
    void Create(const T & arValue);
    void DestructValue();
    const void * QBuffer() const;
    void * QBuffer();
    void OnCreated();
    void OnDestructed();
    // TODO AlignedBuffer: its type differs between instantiations, such as ?
    bool hasValue;
};
