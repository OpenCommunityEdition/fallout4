#pragma once

// (i + 1) % 3, out of a table in the bits of an integer.
template <class EDGE, class VERTEX, class TRIANGLE, class MVERTEX>
__forceinline unsigned int hkgpTopology::Edge<EDGE, VERTEX, TRIANGLE, MVERTEX>::ip1mod3(unsigned int i) {
    return (9 >> (i << 1)) & 3;
}

template <class EDGE, class VERTEX, class TRIANGLE, class MVERTEX>
__forceinline unsigned int hkgpTopology::Edge<EDGE, VERTEX, TRIANGLE, MVERTEX>::ip2mod3(unsigned int i) {
    return (18 >> (i << 1)) & 3;
}

// Of two edges that are bound to each other one is the master.
template <class EDGE, class VERTEX, class TRIANGLE, class MVERTEX>
__forceinline bool hkgpTopology::Edge<EDGE, VERTEX, TRIANGLE, MVERTEX>::isMaster() const {
    return VERTEX::isOrdered(start(), end()) || isNaked();
}

template <class EDGE, class VERTEX, class TRIANGLE, class MVERTEX>
__forceinline void hkgpTopology::Edge<EDGE, VERTEX, TRIANGLE, MVERTEX>::bind(const Edge<EDGE, VERTEX, TRIANGLE, MVERTEX> & e) const {
    m_triangle->link(m_index) = e.uid();
    if (e.m_triangle) {
        e.m_triangle->link(e.m_index) = uid();
    }
}

template <class EDGE, class VERTEX, class TRIANGLE, class MVERTEX>
__forceinline void hkgpTopology::Edge<EDGE, VERTEX, TRIANGLE, MVERTEX>::bindSides() const {
    EDGE a = next().link();
    EDGE b = prev().link();
    if (b.isValid()) {
        hkAlgorithm::swap(a, b);
    }
    if (a.isValid()) {
        a.bind(b);
        next().bind(null());
        prev().bind(null());
    }
}

template <class EDGE, class VERTEX, class TRIANGLE, class MVERTEX>
__forceinline void hkgpTopology::Edge<EDGE, VERTEX, TRIANGLE, MVERTEX>::unbind() const {
    if (isBound()) {
        TRIANGLE *triangle;
        unsigned int index;
        unpackUid(m_triangle->link(m_index), triangle, index);
        triangle->link(static_cast<int>(index)) = nullUid();
    }
    m_triangle->link(m_index) = nullUid();
}

// Turns the edge in the square that the two triangles make.
template <class EDGE, class VERTEX, class TRIANGLE, class MVERTEX>
__forceinline EDGE hkgpTopology::Edge<EDGE, VERTEX, TRIANGLE, MVERTEX>::flip() const {
    const EDGE e = link();
    const EDGE p = prev();
    const EDGE q = e.prev();
    start() = q.start();
    e.start() = p.start();
    e.bind(p.link());
    bind(q.link());
    p.bind(q);
    return next();
}

// Visits the edges around the start vertex: clockwise from this one, and the other way if there is a border. Stops if the visitor
// returns false.
template <class EDGE, class VERTEX, class TRIANGLE, class MVERTEX>
template <class VISITOR>
__forceinline bool hkgpTopology::Edge<EDGE, VERTEX, TRIANGLE, MVERTEX>::applyFan(VISITOR &visitor) const {
    const EDGE begin = self();
    EDGE e = begin;
    do {
        if (!visitor(e)) {
            return false;
        }
        e = e.turnCw();
    } while (e.isValid() && e != begin);
    if (!e.isValid()) {
        for (e = begin.turnCcw(); e.isValid(); e = e.turnCcw()) {
            if (!visitor(e)) {
                return false;
            }
        }
    }
    return true;
}
