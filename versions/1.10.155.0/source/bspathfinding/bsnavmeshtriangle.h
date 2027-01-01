#pragma once

class BSPathingStreamRead;
class BSPathingStreamWrite;

struct BSNavmeshTriangle {
    void Clear() {
        Vertices[0] = 0xFFFF;
        Vertices[1] = 0xFFFF;
        Vertices[2] = 0xFFFF;
        Triangles[0] = 0xFFFF;
        Triangles[1] = 0xFFFF;
        Triangles[2] = 0xFFFF;
        float fMinHeight = fMinHeightS;
        TriangleFlags = 0;
        ucTraversalFlags = 0;
        fHeight = fMinHeight;
    }
    void Write(BSPathingStreamWrite & aStream) const;
    void Read(BSPathingStreamRead & aStream);
    bool HasEdgeExtraInfo() const { return (TriangleFlags & 7) != 0; }
    unsigned char GetTraversalFlags() const { return ucTraversalFlags; }
    void SetTraversalFlags(const unsigned char aucTraversalFlags) { ucTraversalFlags = aucTraversalFlags; }
    void SetSingleTraversalFlag(const unsigned int auiTraversalFlag) { ucTraversalFlags |= auiTraversalFlag; }
    bool GetSingleTraversalFlag(const unsigned int auiTraversalFlag) const { return (ucTraversalFlags & auiTraversalFlag) != 0; }
    void ClearSingleTraversalFlag(const unsigned int auiTraversalFlag) { ucTraversalFlags &= ~auiTraversalFlag; }
    void ToggleSingleTraversalFlag(const unsigned int);
    float GetHeight() const { return fHeight; }
    void SetHeight(const float afHeight) { fHeight = afHeight; }
    void GetVerts(unsigned short & i0, unsigned short & i1, unsigned short & i2) const {
        i0 = Vertices[0];
        i1 = Vertices[1];
        i2 = Vertices[2];
    }
    void GetTris(unsigned short & i0, unsigned short & i1, unsigned short & i2) const {
        i0 = Triangles[0];
        i1 = Triangles[1];
        i2 = Triangles[2];
    }
    void SetVerts(unsigned short i0, unsigned short i1, unsigned short i2) {
        Vertices[0] = i0;
        Vertices[1] = i1;
        Vertices[2] = i2;
    }
    void SetTris(unsigned short i0, unsigned short i1, unsigned short i2) {
        Triangles[0] = i0;
        Triangles[1] = i1;
        Triangles[2] = i2;
    }
    bool GetFlag(unsigned int aFlag) const { return (TriangleFlags & aFlag) != 0; }
    void SetFlag(unsigned int aFlag) { TriangleFlags |= aFlag; }
    void ClearFlag(unsigned int aFlag) { TriangleFlags &= ~aFlag; }
    unsigned int GetTriangleFlags() const { return TriangleFlags; }
    void SetTriangleFlags(unsigned int aiFlags) { TriangleFlags = aiFlags; }
    unsigned short GetVert(unsigned int aiVertIndex) const { return Vertices[aiVertIndex]; }
    void SetVert(unsigned int aiVertIndex, unsigned short aiVertex) { Vertices[aiVertIndex] = aiVertex; }
    unsigned short GetTri(unsigned int aiEdgeIndex) const { return Triangles[aiEdgeIndex]; }
    void SetTri(unsigned int aiEdgeIndex, unsigned short aiTriangle) {
        TriangleFlags &= ~(1 << aiEdgeIndex);
        Triangles[static_cast<int>(aiEdgeIndex)] = 0xFFFF;
        Triangles[aiEdgeIndex] = aiTriangle;
    }
    bool EdgeHasExtraInfo(int aiEdgeIndex) const { return (TriangleFlags & (1 << aiEdgeIndex)) != 0; }
    unsigned short GetEdgeExtraInfo(int aiEdgeIndex) const { return Triangles[aiEdgeIndex]; }
    void SetEdgeExtraInfo(int aiEdgeIndex, unsigned short ausExtraInfoIndex) {
        TriangleFlags |= 1 << aiEdgeIndex;
        Triangles[aiEdgeIndex] = ausExtraInfoIndex;
    }
    void ClearEdgeExtraInfo(int aiEdgeIndex) {
        TriangleFlags &= ~(1 << aiEdgeIndex);
        Triangles[aiEdgeIndex] = 0xFFFF;
    }
    bool HasDoorPortal() const { return (TriangleFlags & 0x400) > 0; }
    bool IsEdgeConnected(int aiEdgeIndex) const { return Triangles[aiEdgeIndex] != 0xFFFF; }
    unsigned short GetTriOrExtraInfo(int aiEdgeIndex) const { return Triangles[aiEdgeIndex]; }
    void SetTriOrExtraInfo(int, unsigned short);
    unsigned short GetObjectCount() const { return (TriangleFlags >> 13) & 7; }
    void SetObjectCount(unsigned short aiCount) {
        if (aiCount > 7)
            aiCount = 7;
        TriangleFlags &= ~0xE000;
        TriangleFlags |= aiCount << 13;
    }
    void ClearObjectCount();
    bool HasCover(unsigned int auiIndex) const;
    bool HasCover() const;
    unsigned char GetPrecutCount();
    void SetPrecutCount(const unsigned char aPrecutCount);
    int Rotate(int aiManualDir);
    static float fMinHeightS;
protected:
    unsigned short Vertices[3];  // 0x0
    unsigned short Triangles[3];  // 0x6
    float fHeight;  // 0xc
    unsigned int TriangleFlags;  // 0x10
    unsigned char ucTraversalFlags;  // 0x14
};
