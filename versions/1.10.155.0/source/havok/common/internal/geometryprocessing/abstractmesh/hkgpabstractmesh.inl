#pragma once

template <class T, class U, class V>
__forceinline hkgpAbstractMeshDefinitions::List<T, U, V>::~List() {
    reset();
}

template <class T, class U, class V>
void hkgpAbstractMeshDefinitions::List<T, U, V>::reset() {
    if (m_allocator.needRelease()) {
        while (m_used) {
            release(m_used);
        }
    } else {
        m_allocator.clear();
    }
    m_used = 0;
    m_numUsed = 0;
}

template <class T, class U, class V>
T *hkgpAbstractMeshDefinitions::List<T, U, V>::allocate(const T &t0) {
    T *t = m_allocator.allocate(t0);
    if (t) {
        t->prev() = 0;
        t->next() = m_used;
        if (m_used) {
            m_used->prev() = t;
        }
        m_numUsed++;
        m_used = t;
    }
    return t;
}

template <class T, class U, class V>
T *hkgpAbstractMeshDefinitions::List<T, U, V>::allocate() {
    T *t = m_allocator.allocate();
    if (t) {
        t->prev() = 0;
        t->next() = m_used;
        if (m_used) {
            m_used->prev() = t;
        }
        m_numUsed++;
        m_used = t;
    }
    return t;
}

template <class T, class U, class V>
void hkgpAbstractMeshDefinitions::List<T, U, V>::release(T *t) {
    T *next = t->next();
    T *prev = t->prev();
    if (next) {
        next->prev() = prev;
    }
    if (prev) {
        prev->next() = next;
    } else {
        m_used = next;
    }
    m_numUsed--;
    m_allocator.release(t);
}

// Changes places with the element before it.
template <class T, class U, class V>
void hkgpAbstractMeshDefinitions::List<T, U, V>::moveUp(T *t) {
    if (T *prev = t->prev()) {
        T *next = t->next();
        T *prevPrev = prev->prev();
        if (next) {
            next->prev() = prev;
            prev->next() = next;
        } else {
            prev->next() = 0;
        }
        if (prevPrev) {
            prevPrev->next() = t;
            t->prev() = prevPrev;
        } else {
            m_used = t;
            t->prev() = 0;
        }
        prev->prev() = t;
        t->next() = prev;
    }
}

template <class T, class U, class V>
void hkgpAbstractMeshDefinitions::List<T, U, V>::moveDown(T *t) {
    if (t->next()) {
        moveUp(t->next());
    }
}

// Goes on to the next master edge, so that an edge between two triangles comes only once.
template <class T, class U, class V, class W>
void hkgpAbstractMesh<T, U, V, W>::EdgeIterator::next() {
    if (m_edge.isValid()) {
        do {
            do {
                m_edge = m_edge.next();
            } while (m_edge.index() != 0 && !m_edge.isMaster());
            if (m_edge.index() != 0 && m_edge.isMaster()) {
                return;
            }
            m_edge = T(m_edge.triangle()->next(), 0);
        } while (m_edge.isValid() && !m_edge.isMaster());
    }
}

template <class T, class U, class V, class W>
hkgpAbstractMesh<T, U, V, W>::~hkgpAbstractMesh() {}

template <class T, class U, class V, class W>
void hkgpAbstractMesh<T, U, V, W>::reset() {
    m_vertices.reset();
    m_triangles.reset();
}
