#pragma once

class hkVector4f;
template <class T> class hkArrayBase;

struct hkStridedVertices {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkStridedVertices(const hkVector4f *, int);
    hkStridedVertices(const hkArrayBase<hkVector4f> &);
    hkStridedVertices();
    int getSize() const;
    void getVertex(int, hkVector4f &) const;
    void set(const hkArrayBase<hkVector4f> &);
    const float * m_vertices;  // 0x0
    int m_numVertices;  // 0x8
    int m_striding;  // 0xc
};
