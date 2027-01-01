#pragma once

class CameraCollisionRigImpl;
class NiPoint2;
class NiPoint3;

class CameraCollisionRig {
public:
    CameraCollisionRig();
    ~CameraCollisionRig();
    void Init();
    void Destroy();
    void SamplePoints(const NiPoint3 & arFrom, const NiPoint3 & arTo);
    NiPoint2 CalculateAdjustment();
    void SetCollisionGroup(unsigned int auiGroup);
    void Reset();
private:
    CameraCollisionRigImpl * pImpl;  // 0x0
};
