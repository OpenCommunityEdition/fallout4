
namespace MovementUtils {

float ComputeNormalizedRotationSpeedForCurrentSpeed(float afForwardSpeed) {
    if (afForwardSpeed <= 2.0f) {
        if (afForwardSpeed < 1.0f)
            return 1.0f;
        return afForwardSpeed;
    }
    return 2.0f;
}

}  // namespace MovementUtils
