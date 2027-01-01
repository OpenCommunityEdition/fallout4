#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x14256a5b0
// MovementArbitrationMaxWeight<MovementVector>::DoArbitrate   movementarbitrationmaxweight.h:73
namespace f4m_14256a5c0 {
extern NiPoint3 NiPoint3_ZERO;

class __declspec(align(16)) NiPoint3A {
public:
    float x, y, z, w;
    NiPoint3A() {}
    NiPoint3A& operator=(const NiPoint3A& r) { _mm_store_ps(&x, _mm_load_ps(&r.x)); return *this; }
    NiPoint3A(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};

class MovementVector {
public:
    NiPoint3A EulerAngles;
    float fSpeed;
    MovementVector() : EulerAngles(NiPoint3_ZERO), fSpeed(0.0f) {}
    MovementVector& operator=(const MovementVector& r) { EulerAngles = r.EulerAngles; fSpeed = r.fSpeed; return *this; }
};

template <class T> class WeightedModifierVisitor {
public:
    struct Modifier {
        float fWeight;
        T Value;
        Modifier() : fWeight(0.0f) {}
    };
    virtual ~WeightedModifierVisitor();
    virtual bool GetFirst(Modifier& arModifier) = 0;
    virtual bool GetNext(Modifier& arModifier) = 0;
};

template <class T> class MovementArbitrationScheme {
public:
    virtual ~MovementArbitrationScheme();
    char pad8[8];
};

template <class T> class MovementArbitrationMaxWeight : public MovementArbitrationScheme<T> {
public:
    static bool DoArbitrate(WeightedModifierVisitor<T>& arVisitor, T& arRetValue);
};

// src: PC_PDB_2019 0x14256a5c0
template <class T>
bool MovementArbitrationMaxWeight<T>::DoArbitrate(WeightedModifierVisitor<T>& arVisitor, T& arRetValue)
{
    typename WeightedModifierVisitor<T>::Modifier modifier;
    if (arVisitor.GetFirst(modifier)) {
        arRetValue = modifier.Value;
        float fMax = modifier.fWeight;
        while (arVisitor.GetNext(modifier)) {
            if (modifier.fWeight > fMax) {
                fMax = modifier.fWeight;
                arRetValue = modifier.Value;
            }
        }
        return (fMax > 0.0f) ? true : false;
    }
    return false;
}

template bool MovementArbitrationMaxWeight<MovementVector>::DoArbitrate(WeightedModifierVisitor<MovementVector>&, MovementVector&);
}   // namespace f4m_14256a5c0
