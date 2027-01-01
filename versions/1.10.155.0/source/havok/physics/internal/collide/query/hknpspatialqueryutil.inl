#pragma once

inline void hknpSpatialQueryUtil::setTransformWithScale(const hkTransformf &transform, const hkVector4f &scale, const hkVector4f &scaleOffset, hkTransformf *__restrict transformOut) {
    transformOut->getColumn(0).setMul(scale.getComponent<0>(), transform.getColumn<0>());
    transformOut->getColumn(1).setMul(scale.getComponent<1>(), transform.getColumn<1>());
    transformOut->getColumn(2).setMul(scale.getComponent<2>(), transform.getColumn<2>());
    transformOut->getColumn(3).setAdd(transform.getColumn<3>(), scaleOffset);
}
