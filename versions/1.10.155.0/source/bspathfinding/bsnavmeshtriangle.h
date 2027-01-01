#pragma once

class BSPathingStreamRead;
class BSPathingStreamWrite;

struct BSNavmeshTriangle {
    void Clear();
    void Write(BSPathingStreamWrite & aStream) const;
    void Read(BSPathingStreamRead & aStream);
    bool HasEdgeExtraInfo() const;
    unsigned char GetTraversalFlags() const;
    void SetTraversalFlags(const unsigned char aucTraversalFlags);
    void SetSingleTraversalFlag(const unsigned int auiTraversalFlag);
    bool GetSingleTraversalFlag(const unsigned int auiTraversalFlag) const;
    void ClearSingleTraversalFlag(const unsigned int auiTraversalFlag);
    void ToggleSingleTraversalFlag(const unsigned int);
    float GetHeight() const;
    void SetHeight(const float afHeight);
    void GetVerts(unsigned short & i0, unsigned short & i1, unsigned short & i2) const;
    void GetTris(unsigned short & i0, unsigned short & i1, unsigned short & i2) const;
    void SetVerts(unsigned short i0, unsigned short i1, unsigned short i2);
    void SetTris(unsigned short i0, unsigned short i1, unsigned short i2);
    bool GetFlag(unsigned int aFlag) const;
    void SetFlag(unsigned int aFlag);
    void ClearFlag(unsigned int aFlag);
    unsigned int GetTriangleFlags() const;
    void SetTriangleFlags(unsigned int aiFlags);
    unsigned short GetVert(unsigned int aiVertIndex) const;
    void SetVert(unsigned int aiVertIndex, unsigned short aiVertex);
    unsigned short GetTri(unsigned int aiEdgeIndex) const;
    void SetTri(unsigned int aiEdgeIndex, unsigned short aiTriangle);
    bool EdgeHasExtraInfo(int aiEdgeIndex) const;
    unsigned short GetEdgeExtraInfo(int aiEdgeIndex) const;
    void SetEdgeExtraInfo(int aiEdgeIndex, unsigned short ausExtraInfoIndex);
    void ClearEdgeExtraInfo(int aiEdgeIndex);
    bool HasDoorPortal() const;
    bool IsEdgeConnected(int aiEdgeIndex) const;
    unsigned short GetTriOrExtraInfo(int aiEdgeIndex) const;
    void SetTriOrExtraInfo(int, unsigned short);
    unsigned short GetObjectCount() const;
    void SetObjectCount(unsigned short aiCount);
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
