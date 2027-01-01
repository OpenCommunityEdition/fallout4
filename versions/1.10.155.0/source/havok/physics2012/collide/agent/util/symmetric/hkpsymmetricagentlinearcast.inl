// The agent for two shapes in the other order: it swaps the bodies, and turns around what the agent for the first order finds.
template <class T>
void hkpSymmetricAgentLinearCast<T>::processCollision(const hkpCdBody &bodyA, const hkpCdBody &bodyB, const hkpProcessCollisionInput &input, hkpProcessCollisionOutput &result) {
    hkpProcessCdPoint *startPoint = result.getEnd();
    float oldToi = result.m_toi.m_time;
    T::processCollision(bodyB, bodyA, input, result);

    for (hkpProcessCdPoint *i = startPoint; i < result.getEnd(); i++)
        i->m_contact.flip();

    if (oldToi != result.m_toi.m_time)
        result.m_toi.flip();
}

template <class T>
void hkpSymmetricAgentLinearCast<T>::getClosestPoints(const hkpCdBody &bodyA, const hkpCdBody &bodyB, const hkpCollisionInput &input, hkpCdPointCollector &collector) {
    hkpSymmetricAgentFlipCollector flip(collector);
    T::getClosestPoints(bodyB, bodyA, input, flip);
}

template <class T>
void hkpSymmetricAgentLinearCast<T>::staticGetClosestPoints(const hkpCdBody &bodyA, const hkpCdBody &bodyB, const hkpCollisionInput &input, hkpCdPointCollector &collector) {
    hkpSymmetricAgentFlipCollector flip(collector);
    T::staticGetClosestPoints(bodyB, bodyA, input, flip);
}

template <class T>
void hkpSymmetricAgentLinearCast<T>::getPenetrations(const hkpCdBody &bodyA, const hkpCdBody &bodyB, const hkpCollisionInput &input, hkpCdBodyPairCollector &collector) {
    hkpSymmetricAgentFlipBodyCollector flip(collector);
    T::getPenetrations(bodyB, bodyA, input, flip);
}

template <class T>
void hkpSymmetricAgentLinearCast<T>::staticGetPenetrations(const hkpCdBody &bodyA, const hkpCdBody &bodyB, const hkpCollisionInput &input, hkpCdBodyPairCollector &collector) {
    hkpSymmetricAgentFlipBodyCollector flip(collector);
    T::staticGetPenetrations(bodyB, bodyA, input, flip);
}

template <class T>
inline hkpSymmetricAgentLinearCast<T>::hkpSymmetricAgentLinearCast(const hkpCdBody &bodyA, const hkpCdBody &bodyB, const hkpCollisionInput &input, hkpContactMgr *mgr) : T(bodyB, bodyA, input, mgr) {
}

template <class T>
void hkpSymmetricAgentLinearCast<T>::staticLinearCast(const hkpCdBody &bodyA, const hkpCdBody &bodyB, const hkpLinearCastCollisionInput &input, hkpCdPointCollector &collector, hkpCdPointCollector *startCollector) {
    hkpLinearCastCollisionInput flippedInput = input;
    flippedInput.m_path.setNeg<4>(input.m_path);

    hkpSymmetricAgentFlipCastCollector flip(input.m_path, collector);
    if (startCollector) {
        hkpSymmetricAgentFlipCollector flipStart(*startCollector);
        T::staticLinearCast(bodyB, bodyA, flippedInput, flip, &flipStart);
    } else {
        T::staticLinearCast(bodyB, bodyA, flippedInput, flip, 0);
    }
}

template <class T>
void hkpSymmetricAgentLinearCast<T>::updateShapeCollectionFilter(const hkpCdBody &bodyA, const hkpCdBody &bodyB, const hkpCollisionInput &input, hkpConstraintOwner &owner) {
    T::updateShapeCollectionFilter(bodyB, bodyA, input, owner);
}
