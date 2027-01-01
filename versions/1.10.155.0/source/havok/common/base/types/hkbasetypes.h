#pragma once

class hkBool;
class hkClass;
class hkFloat16;
class hkHalf;
struct hkInternalClassMember;

namespace hkTrait {

template <int T>
struct UnsignedFor {
    // TODO typedef DEPENDENT Type
};

}  // namespace hkTrait

class hkFinishLoadedObjectFlag {
public:
    hkFinishLoadedObjectFlag();
    int m_finishing;  // 0x0
};

struct hkVariant {
    void * m_object;  // 0x0
    const hkClass * m_class;  // 0x8
};

class hkHalf {
public:
    typedef short Storage;
    hkHalf & operator=(const hkHalf & other);
    void store(float * f) const;
    void store(double * f) const;
    bool operator==(const hkHalf &) const;
    bool isZero() const;
    bool isOne() const;
    bool isMax() const;
    void setZero();
    void setOne();
    void setMax();
    void setNegativeOne();
    operator float() const;
    float getFloat32() const;
    double getDouble() const;
    float getReal() const;
    short getStorage() const;
    void setStorage(short);
private:
    short m_value;  // 0x0
};

class hkFloat16 {
public:
    static const hkClass & staticClass();
    hkFloat16 & operator=(const hkFloat16 &);
    void setZero();
    void setOne();
    float getFloat32() const;
    float getReal() const;
    unsigned short getBits() const;
    void setBits(unsigned short);
    static const hkInternalClassMember Members[0];
private:
    unsigned short m_value;  // 0x0
};

enum hkBool32FalseType {
    hkFalse32,
};

class hkBool {
public:
    typedef char CompileTimeTrueType;
    typedef int CompileTimeFalseType;
    hkBool(bool b);
    hkBool();
    operator bool() const;
    hkBool operator==(bool) const;
    hkBool operator!=(bool e) const;
private:
    char m_bool;  // 0x0
};

enum hkResultEnum {
    HK_SUCCESS,
    HK_FAILURE,
};

struct hkResult {
    hkResult(hkResultEnum b);
    hkResult();
    bool operator==(hkResultEnum e) const;
    bool operator!=(hkResultEnum e) const;
    unsigned int isSuccess() const;
    hkResultEnum m_enum;  // 0x0
};

namespace hkCompileError {

template <int T>
struct VAR_UNROLL_X_OUT_OF_RANGE {
};

}  // namespace hkCompileError

namespace hkStructPackingCheck {

struct PackTester {
    unsigned int m_a;  // 0x0
    unsigned __int64 m_b;  // 0x8
};

template <int T>
struct STRUCT_PACKING_IS_NOT_DEFAULT {
};

}  // namespace hkStructPackingCheck

struct hkCountOfBadArgCheck {
    static int isArrayType(const void *, const void *);
};
