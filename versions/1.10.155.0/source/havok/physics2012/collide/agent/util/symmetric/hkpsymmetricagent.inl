template <class T>
hkpSymmetricAgent<T>::hkpSymmetricAgent(const hkpCdBody &bodyA, const hkpCdBody &bodyB, const hkpCollisionInput &input, hkpContactMgr *mgr) : hkpSymmetricAgentLinearCast<T>(bodyA, bodyB, input, mgr) {
}

template <class T>
void hkpSymmetricAgent<T>::linearCast(const hkpCdBody &bodyA, const hkpCdBody &bodyB, const hkpLinearCastCollisionInput &input, hkpCdPointCollector &collector, hkpCdPointCollector *startCollector) {
    hkpLinearCastCollisionInput flippedInput = input;
    flippedInput.m_path.setNeg<4>(input.m_path);

    hkpSymmetricAgentFlipCastCollector flip(input.m_path, collector);
    if (startCollector) {
        hkpSymmetricAgentFlipCastCollector flipStart(input.m_path, *startCollector);
        T::linearCast(bodyB, bodyA, flippedInput, flip, &flipStart);
    } else {
        T::linearCast(bodyB, bodyA, flippedInput, flip, 0);
    }
}
