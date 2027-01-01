#pragma once
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSGeometryConstructor;
class BSNavmesh;
class BSTArrayHeapAllocator;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class BSPathingLOSMap {
public:
    BSPathingLOSMap(NiPoint3 aCenter, float afRadius);
    ~BSPathingLOSMap();
    bool Setup(const BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> & aNavMeshes);
    char GetAt(unsigned int aNavMeshID, unsigned short ausTriangle) const { return pTriangleScores[aNavMeshID]; }
    char GetAt(unsigned int aiOffset) const;
    void SetAt(unsigned int, unsigned short, char);
    void SetAt(unsigned int aiOffset, char acValue) { pTriangleScores[aiOffset] = acValue; }
    unsigned int GetNavMeshCount() const { return NavMeshes.QSize(); }
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> & GetNavMeshByIndex(unsigned int aiNavMeshIndex) {
        return NavMeshes[aiNavMeshIndex];
    }
    bool GetNavMeshAndTriangleForIndex(unsigned int aiIndex, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> & aRetNavMesh, unsigned short & aRetTriangle) const;
    bool GetUnseenNavMeshAndTriangle(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> & aRetNavMesh, unsigned short & aRetTriangle) const;
    char * GetArrayForNavMesh(unsigned int aNavMeshID);
    bool GetOffsetForNavMesh(unsigned int aNavMeshID, unsigned int & aRetOffset);
    unsigned int GetTriangleCount() const { return iTotalTriangleCount; }
    float GetSeenPercent() const {
        unsigned int iTotal = iTotalTrianglesSeen + iTotalTrianglesUnseen;
        if (iTotal == 0)
            return 1.0f;
        return static_cast<float>(iTotalTrianglesSeen) / static_cast<float>(iTotal);
    }
    void SetTrianglesSeen(unsigned int aiTrianglesSeen) { iTotalTrianglesSeen = aiTrianglesSeen; }
    void SetTrianglesUnseen(unsigned int aiTrianglesUnseen) { iTotalTrianglesUnseen = aiTrianglesUnseen; }
    char GetMaxScore() const { return iMaxScore; }
    char GetMinScore() const { return iMinScore; }
    void SetMaxScore(char aiMaxScore) { iMaxScore = aiMaxScore; }
    void SetMinScore(char aiMinScore) { iMinScore = aiMinScore; }
    void ClearUnseenTriangles();
    void CreateDebugGeometry(BSGeometryConstructor & arConstructor);
    NiPoint3 GetCenter() { return Center; }
    float GetRadius() { return fRadius; }
    bool IsNavMeshInMap(unsigned int aiNavMeshID) const;
    void IncRef() { BSAtomicIncrement(iRefCount); }
    unsigned int DecRef() { return BSAtomicDecrement(iRefCount); }
private:
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> NavMeshToOffsetMap;  // 0x0
    char * pTriangleScores;  // 0x30
    BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> NavMeshes;  // 0x38
    unsigned int iTotalTriangleCount;  // 0x50
    unsigned int iTotalTrianglesSeen;  // 0x54
    unsigned int iTotalTrianglesUnseen;  // 0x58
    char iMaxScore;  // 0x5c
    char iMinScore;  // 0x5d
    NiPoint3 Center;  // 0x60
    float fRadius;  // 0x6c
    unsigned int iRefCount;  // 0x70
};
