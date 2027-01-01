#pragma once

class NiStream;
class hkpLimitedForceConstraintMotor;

class bhkLimitedForceConstraintMotor {
public:
    static void LoadBinary(NiStream &arStream, hkpLimitedForceConstraintMotor &arMotor);
    static void SaveBinary(NiStream &arStream, hkpLimitedForceConstraintMotor &arMotor);
};
