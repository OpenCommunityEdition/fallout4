inline const NiPoint3 *NiCollisionData::GetWorldVertices() const {
    return m_pkWorldVertex;
}

inline int (*NiCollisionData::GetCollideCallback())(NiCollisionGroup::Intersect &) {
    return m_pfnCollideCallback;
}
