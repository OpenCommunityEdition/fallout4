#include "havok/animation/internal/compression/signedquaternion/hkasignedquaternion.h"

void hkaSignedQuaternion::handleEndianSignedQuaternion24(unsigned char *apValue) {}

void hkaSignedQuaternion::handleEndianSignedQuaternion16(unsigned char *apValue) {}

void hkaSignedQuaternion::handleEndianSignedQuaternion40(unsigned char *apValue) {}

float hkaSignedQuaternion::getApproximateAccuracySignedQuaternion16() {
    return 0.25f;
}

float hkaSignedQuaternion::getApproximateAccuracySignedQuaternion24() {
    return 0.03125f;
}

float hkaSignedQuaternion::getApproximateAccuracySignedQuaternion32() {
    return 0.0078125f;
}

float hkaSignedQuaternion::getApproximateAccuracySignedQuaternion40() {
    return 0.0009765625f;
}

float hkaSignedQuaternion::getApproximateAccuracySignedQuaternion48() {
    return 0.00012207031f;
}

float hkaSignedQuaternion::getApproximateAccuracySignedQuaternion128() {
    return 2.3841858e-07f;
}
