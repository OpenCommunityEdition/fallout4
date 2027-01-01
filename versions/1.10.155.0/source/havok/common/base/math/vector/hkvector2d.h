#pragma once

class hkSimdDouble64;
class hkVector2d;
class hkVector4d;
namespace hkTrait { template <int T> struct TraitBool; }

class hkVector2d {
public:
    char operator==(const hkTrait::TraitBool<1> &) const;
    double signedDistanceToLineTimesLength(const hkVector2d &, const hkVector2d &) const;
    unsigned int rightOfLine(const hkVector2d &, const hkVector2d &) const;
    unsigned int leftOfLine(const hkVector2d &, const hkVector2d &) const;
    unsigned int inCircumcircle(const hkVector2d &, const hkVector2d &, const hkVector2d &, double) const;
    unsigned int equals(const hkVector2d &) const;
    double dot(const hkVector2d &) const;
    void setMax(const hkVector2d &, const hkVector2d &);
    void setMin(const hkVector2d &, const hkVector2d &);
    void setAll(double);
    void load(const double *);
    void convertFromVector4(const hkVector4d &);
    void convertToVector4(hkVector4d &) const;
    void set(const hkSimdDouble64 &, const hkSimdDouble64 &);
    void set(double, double);
    void setPerp(const hkVector2d &);
    void setAdd(const hkVector2d &, const hkVector2d &);
    void add(const hkVector2d &);
    void sub(const hkVector2d &);
    void setMul(const hkVector2d &, const hkVector2d &);
    void setMul(const hkVector2d &, double);
    void mul(double);
    void setAddMul(const hkVector2d &, const hkVector2d &, double);
    void addMul(double, const hkVector2d &);
    void addMul(const hkVector2d &, double);
    void addMul(const hkVector2d &, const hkVector2d &);
    void setSub(const hkVector2d &, const hkVector2d &);
    void setInterpolate(const hkVector2d &, const hkVector2d &, double);
    double distanceTo(const hkVector2d &) const;
    void setClosestPointOnSegmentToPoint(const hkVector2d &, const hkVector2d &, const hkVector2d &);
    void setProject(const hkVector4d &, const hkVector4d &, const hkVector4d &);
    void normalize();
    double normalizeWithLength();
    double length() const;
    void setZero();
    unsigned int lexLess(const hkVector2d &);
    void setNeg(const hkVector2d &);
    static double cross(const hkVector2d &, const hkVector2d &);
    static void cross(const hkVector2d &, const hkVector2d &, hkVector4d &);
    double x;  // 0x0
    double y;  // 0x8
};
