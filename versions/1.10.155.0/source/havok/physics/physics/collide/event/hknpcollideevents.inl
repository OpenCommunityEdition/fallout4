#pragma once

inline hknpManifoldStatusEvent::hknpManifoldStatusEvent(hknpBodyId bodyIdA, unsigned int shapeKeyA, hknpBodyId bodyIdB, unsigned int shapeKeyB, hknpManifoldCollisionCache *manifoldCache, Status status) : hknpBinaryBodyEvent(hknpEventType::MANIFOLD_STATUS, sizeof(hknpManifoldStatusEvent), bodyIdA, bodyIdB), m_status(status), m_manifoldCache(manifoldCache) {
    m_shapeKeys[0] = shapeKeyA;
    m_shapeKeys[1] = shapeKeyB;
}

inline hknpManifoldProcessedEvent::hknpManifoldProcessedEvent(hknpBodyId bodyIdA, unsigned int shapeKeyA, hknpBodyId bodyIdB, unsigned int shapeKeyB) : hknpBinaryBodyEvent(hknpEventType::MANIFOLD_PROCESSED, sizeof(hknpManifoldProcessedEvent), bodyIdA, bodyIdB) {
    m_shapeKeys[0] = shapeKeyA;
    m_shapeKeys[1] = shapeKeyB;
    m_flipped = false;
}
