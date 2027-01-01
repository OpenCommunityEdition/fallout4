#pragma once

inline void hknpPairCollisionFilter::calcKey(hknpBodyId bodyIdA, hknpBodyId bodyIdB, Key &keyOut) const {
    if (bodyIdA.value() < bodyIdB.value()) {
        keyOut.m_bodyIdA = bodyIdA;
        keyOut.m_bodyIdB = bodyIdB;
    } else {
        keyOut.m_bodyIdA = bodyIdB;
        keyOut.m_bodyIdB = bodyIdA;
    }
}
