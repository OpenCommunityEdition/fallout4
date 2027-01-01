#pragma once
#include <directxmath.h>
#include <xmmintrin.h>

namespace BSCurrent { class Action; class Point; class Velocities; }

namespace BSCurrent {

class Velocities {
public:
    Velocities(const __m128 &arLinear, const __m128 &arAngular) : Linear(arLinear), Angular(arAngular) {}
    Velocities();
    void Set3(const __m128 &, const __m128 &);
    void Set4(const __m128 &arLinear, const __m128 &arAngular) {
        Linear = arLinear;
        Angular = arAngular;
    }
    void SetLinear3(const __m128 & arVel) { SetVel(arVel, Linear); }
    void SetAngular3(const __m128 & arVel) { SetVel(arVel, Angular); }
    void SetAngularWFloat(float);
    void SetLinearWFloat(float);
    const __m128 & QLinear() const { return Linear; }
    const __m128 & QAngular() const { return Angular; }
    void operator+=(const BSCurrent::Velocities & arSource) {
        Linear = _mm_add_ps(Linear, arSource.Linear);
        Angular = _mm_add_ps(Angular, arSource.Angular);
    }
protected:
    static void SetVel(const __m128 &arVel, __m128 &arDest);
    static void SetWAsFloat(__m128 &arDest, float afFloat);
    __m128 Linear;
    __m128 Angular;
};

class Point {
public:
    enum FLAGS {
        ACTOR = 0x400000,
        READY = 0x800000,
        HASVEL = -16777216,
    };
    Point(const __m128 &arPoint, const __m128 &arInitialLinear, const __m128 &arInitialAngular);
    void Finalize(bool abApplied, const BSCurrent::Velocities &arVels);
    const __m128 & QFinalForce() const { return FinalLinear; }
    const __m128 & QFinalTorque() const { return FinalAngular; }
protected:
    __m128 Position;
    __m128 FinalLinear;
    __m128 FinalAngular;
};

class Action : public BSCurrent::Velocities {
public:
    enum TYPE {
        NONE,
        SPHERE,
        CAPSULE,
        PLANE,
        TYPE_COUNT,
        TERMINATOR = 4,
    };
    enum DATAINDEX {
        NONE_DATA,
        NONE_ELEMENTS = 0,
        SPHERE_PNT = 0,
        SPHERE_ELEMENTS = 0,
        CAPSULE_PNT0 = 0,
        PLANE_POS = 0,
        CAPSULE_PNT1,
        CAPSULE_ELEMENTS = 1,
        PLANE_NORMAL = 1,
        PLANE_ELEMENTS = 1,
    };
    Action(const BSCurrent::Velocities &arVelocities, const __m128 &arValue0, const __m128 &arValue1, BSCurrent::Action::TYPE aeType);
    Action(const BSCurrent::Velocities &arVelocities, const __m128 &arSphere);
    Action(const BSCurrent::Velocities &arVelocities);
    static unsigned int QSize(BSCurrent::Action::TYPE aeType) { return Size[aeType]; }
    unsigned int GetSize() const { return QSize(GetType()); }
    void SetUseNormal(bool);
    void SetFalloff(float);
    // The type is in the last element of the first parameter.
    BSCurrent::Action::TYPE GetType() const {
        BSCurrent::Action::TYPE etype;
        DirectX::XMStoreInt(reinterpret_cast<unsigned int *>(&etype), DirectX::XMVectorSplatW(ParamA[0]));
        return etype;
    }
    const BSCurrent::Action *GetNext() const;
    bool TestAndApply(const BSCurrent::Point &arPoint, BSCurrent::Velocities &arAccum) const;
    void Clear();
    const __m128 &Get(unsigned int auiIndex) const { return ParamA[auiIndex]; }
private:
    void Set(unsigned int auiIndex, const __m128 &arValue) { ParamA[auiIndex] = arValue; }
    void SetType(BSCurrent::Action::TYPE aeType);
    void ApplySimple(BSCurrent::Velocities &arDest) const { arDest += *this; }
    void Apply(BSCurrent::Velocities &arDest, const __m128 &arRes) const;
    bool SphereVsPoint(const BSCurrent::Point &arPoint, __m128 &arResult) const;
    bool CapsuleVsPoint(const BSCurrent::Point &arPoint, __m128 &arResult) const;
    bool PlaneVsPoint(const BSCurrent::Point &arPoint, __m128 &arResult) const;
    static unsigned int Size[4];
    __m128 ParamA[1];
};

class ActionArray {
    ActionArray();
public:
    ActionArray(__m128 *apBuffer, unsigned int auiSize);
    ActionArray(__m128 *apBuffer, unsigned int auiEffectiveSize, unsigned int auiSize);
    ActionArray(unsigned int auiSize);
    ~ActionArray();
    void Clear();
    BSCurrent::Action *QFirst() const { return reinterpret_cast<BSCurrent::Action *>(pBuffer); }
    const BSCurrent::Action *GetNext(const BSCurrent::Action *apAction) const;
    BSCurrent::Action *GetAt(unsigned int auiSize) const { return reinterpret_cast<BSCurrent::Action *>(pBuffer + auiSize); }
    unsigned int QCount() const { return uiCount; }
    const __m128 *QBase() const { return pBuffer; }
    unsigned int QEffectiveSize() const { return uiEffectiveSize; }
private:
    BSCurrent::Action *Add(unsigned int auiSize);
public:
    BSCurrent::Action *Add(const __m128 &arLinear, const __m128 &arAngular, const __m128 &arValue0, const __m128 &arValue1, BSCurrent::Action::TYPE aeType);
    BSCurrent::Action *Add(const __m128 &arLinear, const __m128 &arAngular, const __m128 &arSphere);
    BSCurrent::Action *Add(const __m128 &arLinear, const __m128 &arAngular);
    unsigned int GetIndex(BSCurrent::Action *apAction) const;
    BSCurrent::Action *GetFirstActionOfType(BSCurrent::Action::TYPE aeType, BSCurrent::Action *apStartAt) const;
    void Remove(BSCurrent::Action *apAction);
    bool Do(BSCurrent::Point &arPoint) const;
    static void SetDeltaTime(float);
private:
    bool OnlyGlobalAction() const;
    void CalcCount();
    __m128 *pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiEffectiveSize;
    unsigned int uiCount;
};

}  // namespace BSCurrent
