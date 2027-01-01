#pragma once

// The same for both directions.
inline int hkgpMesh::SingleEdge::hash() const {
    int a = static_cast<int>(reinterpret_cast<__int64>(m_a));
    int b = static_cast<int>(reinterpret_cast<__int64>(m_b));
    if (a > b) {
        hkAlgorithm::swap(a, b);
    }
    return ((a * 45564901) ^ (b * 95564881)) % 5564887;
}

inline bool hkgpMesh::SingleEdge::operator==(const SingleEdge &other) const {
    return (other.m_a == m_a && other.m_b == m_b) || (other.m_a == m_b && other.m_b == m_a);
}

inline bool hkgpMesh::CollapseEdgePolicy::operator()(const hkgpMeshBase::Edge &e) const {
    e.start() = m_newVertex;
    if (m_updatePlanes) {
        m_mesh->updatePlane(e.triangle());
    }
    return true;
}

inline bool hkgpMesh::FanEdgeCollector::operator()(const hkgpMeshBase::Edge &e) {
    m_edges.pushBack(e);
    return true;
}

inline bool hkgpMesh::FanEdgeCollector::hasNakedEdges() const {
    for (int i = 0; i < m_edges.getSize(); ++i) {
        if (m_edges[i].isNaked() || m_edges[i].next().isNaked()) {
            return true;
        }
    }
    return false;
}

inline bool hkgpMesh::FanEdgeCollector::hasHeterogeneousPlaneIds() const {
    for (int i = 1; i < m_edges.getSize(); ++i) {
        if (m_edges[i].triangle()->m_planeId != m_edges[0].triangle()->m_planeId) {
            return true;
        }
    }
    return false;
}

inline int hkgpMesh::FanEdgeCollector::countPlanes() const {
    hkPointerMap<int, int> planes;
    planes.reserve(16);
    for (int i = 0; i < m_edges.getSize(); ++i) {
        if (!planes.getWithDefault(m_edges[i].triangle()->m_planeId, 0)) {
            planes.insert(m_edges[i].triangle()->m_planeId, 1);
        }
    }
    return planes.getSize();
}

inline void hkgpMesh::FanEdgeCollector::setVerticesTag(int tag) const {
    for (int i = 0; i < m_edges.getSize(); ++i) {
        m_edges[i].end()->m_tag = tag;
    }
}

inline void hkgpMesh::FanEdgeCollector::incVerticesTag(int value) const {
    for (int i = 0; i < m_edges.getSize(); ++i) {
        m_edges[i].end()->m_tag += value;
    }
}

inline int hkgpMesh::FanEdgeCollector::countVerticesTag(int tag) const {
    int count = 0;
    for (int i = 0; i < m_edges.getSize(); ++i) {
        if (m_edges[i].end()->m_tag == tag) {
            count++;
        }
    }
    return count;
}

inline hkgpMesh::CollapseMetric::CollapseMetric(hkgpMesh *mesh, const hkVector4f &position) : m_mesh(mesh), m_position(position) {
    m_minDot = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    m_srcArea = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
    m_dstArea = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
}

// How much the triangle turns, and its area, if the start of the edge moves to the new position.
inline bool hkgpMesh::CollapseMetric::operator()(hkgpMeshBase::Edge e) {
    hkVector4f srcPlane;
    hkVector4f dstPlane;
    m_srcArea.add(getTwiceArea(e.triangle()));
    m_mesh->setPlane(e.triangle(), srcPlane, true);

    const hkVector4f oldPosition = e.start()->m_position;
    e.start()->m_position = m_position;
    const hkSimdFloat32 area = getTwiceArea(e.triangle());
    m_mesh->setPlane(e.triangle(), dstPlane, true);
    e.start()->m_position = oldPosition;

    if (area > hkSimdFloat32::getConstant<HK_QUADREAL_0>()) {
        m_minDot.setMin(m_minDot, srcPlane.dot<3>(dstPlane));
        m_dstArea.add(area);
    }
    return true;
}

__forceinline hkSimdFloat32 hkgpMesh::getTwiceArea(const hkgpMeshBase::Triangle *t) {
    hkVector4f ab;
    hkVector4f ac;
    ab.setSub(t->position(1), t->position(0));
    ac.setSub(t->position(2), t->position(0));
    hkVector4f n;
    n.setCross(ab, ac);
    return n.length<3>();
}

// Numbers the parts that the policy lets the flood go through, in m_partId. Returns how many there are.
template <class POLICY>
inline int hkgpMesh::floodFill(POLICY &policy) {
    int numParts = 0;
    for (hkgpMeshBase::Triangle *t = m_triangles.getFirst(); t; t = t->next()) {
        t->m_partId = -1;
    }
    hkArray<hkgpMeshBase::Edge> stack;
    for (hkgpMeshBase::Triangle *t = m_triangles.getFirst(); t; t = t->next()) {
        if (t->m_partId == -1) {
            stack.clear();
            stack.pushBack(hkgpMeshBase::Edge(t, 0));
            stack.pushBack(hkgpMeshBase::Edge(t, 1));
            stack.pushBack(hkgpMeshBase::Edge(t, 2));
            t->m_partId = numParts++;
            do {
                const hkgpMeshBase::Edge e = stack.back();
                const hkgpMeshBase::Edge l = e.link();
                stack.popBack();
                if (l.isValid() && l.triangle()->m_partId == -1 && policy.canCrossEdge(this, e)) {
                    l.triangle()->m_partId = numParts - 1;
                    stack.pushBack(l.next());
                    stack.pushBack(l.prev());
                }
            } while (stack.getSize());
        }
    }
    return numParts;
}

// The index of the vertex goes into w.
inline void hkgpMesh::TriangleShape::getSupportingVertex(const hkVector4f &direction, hkVector4f &vertex) const {
    const hkVector4f vertices[3] = {m_triangle->position(0), m_triangle->position(1), m_triangle->position(2)};
    hkVector4f dots;
    hkVector4Util::dot3_1vs3(direction, vertices[0], vertices[1], vertices[2], dots);
    const int index = dots.getIndexOfMaxComponent<3>();
    vertex = vertices[index];
    vertex.setInt24W(index);
}

inline hkAabb hkgpMesh::TriangleShape::getBoundingBox() const {
    const hkVector4f vertices[3] = {m_triangle->position(0), m_triangle->position(1), m_triangle->position(2)};
    hkAabb aabb;
    hkAabbUtil::calcAabb(vertices, 3, aabb);
    return aabb;
}

inline hkAabb hkgpMesh::ExternShape::getBoundingBox() const {
    hkAabb aabb;
    hkAabbUtil::calcAabb(m_vertices, m_numVertices, aabb);
    return aabb;
}

inline void hkgpMesh::ExternShape::getSupportingVertex(const hkVector4f &direction, hkVector4f &vertex) const {
    int best = 0;
    hkSimdFloat32 bestDot = m_vertices[0].dot<3>(direction);
    for (int i = 1; i < m_numVertices; ++i) {
        const hkSimdFloat32 dot = m_vertices[i].dot<3>(direction);
        if (dot > bestDot) {
            bestDot = dot;
            best = i;
        }
    }
    vertex = m_vertices[best];
    vertex.setInt24W(best);
}
