#pragma once

inline BSNavmeshVertex *BSNavmesh::GetVertex(unsigned short asVertexIndex) { return &Vertices[asVertexIndex]; }
inline const BSNavmeshVertex *BSNavmesh::GetVertex(unsigned short asVertexIndex) const { return &Vertices[asVertexIndex]; }
inline BSNavmeshTriangle *BSNavmesh::GetTriangle(unsigned short ahTriangle) { return &Triangles[ahTriangle]; }
inline const BSNavmeshTriangle *BSNavmesh::GetTriangle(unsigned short ahTriangle) const { return &Triangles[ahTriangle]; }

inline BSNavmeshTriangle *BSNavmesh::GetTriangle_Safe(unsigned short asTriangleIndex) {
    return asTriangleIndex < Triangles.QSize() ? &Triangles[asTriangleIndex] : nullptr;
}
inline const BSNavmeshTriangle *BSNavmesh::GetTriangle_Safe(unsigned short asTriangleIndex) const {
    return asTriangleIndex < Triangles.QSize() ? &Triangles[asTriangleIndex] : nullptr;
}

inline NiPoint3 BSNavmesh::GetCenter(unsigned short ahTriangle) const {
    return GetCenter(Triangles[ahTriangle]);
}

inline NiPoint3 BSNavmesh::GetCenter(const BSNavmeshTriangle &ahTriangle) const {
    const NiPoint3 &rVertex0 = Vertices[ahTriangle.GetVert(0)].Location;
    const NiPoint3 &rVertex1 = Vertices[ahTriangle.GetVert(1)].Location;
    const NiPoint3 &rVertex2 = Vertices[ahTriangle.GetVert(2)].Location;
    const float fThirdC = 0.333333f;
    return NiPoint3((rVertex0.x + rVertex1.x + rVertex2.x) * fThirdC, (rVertex0.y + rVertex1.y + rVertex2.y) * fThirdC,
                    (rVertex0.z + rVertex1.z + rVertex2.z) * fThirdC);
}

inline BSNavmeshTriangle *BSNavmesh::GetTriangle(BSFastNavmeshTriHandle &ahTriangle) {
    return ahTriangle.pNavMesh->GetTriangle(ahTriangle.usTriangle);
}
inline const BSNavmeshTriangle *BSNavmesh::GetTriangle(const BSFastNavmeshTriHandle &ahTriangle) {
    return ahTriangle.pNavMesh->GetTriangle(ahTriangle.usTriangle);
}
inline NiPoint3 BSNavmesh::GetCenter(const BSFastNavmeshTriHandle &ahTriangle) {
    return ahTriangle.pNavMesh->GetCenter(ahTriangle.usTriangle);
}

inline unsigned int BSNavmesh::GetKey(const BSFastNavmeshTriHandle &arhTriangle) {
    return (arhTriangle.pNavMesh->QNavmeshID() << 16) | arhTriangle.usTriangle;
}
