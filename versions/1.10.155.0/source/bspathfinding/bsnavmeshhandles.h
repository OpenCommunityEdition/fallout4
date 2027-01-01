#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSNavmeshInfo;
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshEdgeLocation;
struct BSFastNavmeshTriHandle;
struct BSFastNavmeshTriLocation;
struct BSFastNavmeshVertHandle;
struct BSNavmeshEdgeHandle;
struct BSNavmeshEdgeLocation;
struct BSNavmeshTriHandle;
struct BSNavmeshTriLocation;
struct BSNavmeshVertHandle;

struct BSNavmeshVertHandle {
    BSNavmeshVertHandle(const BSFastNavmeshVertHandle & aFastVertHandle);
    BSNavmeshVertHandle(const BSNavmeshVertHandle & aFastVertHandle);
    BSNavmeshVertHandle(BSNavmeshInfo *, unsigned short);
    BSNavmeshVertHandle();
    BSNavmeshVertHandle & operator=(const BSNavmeshVertHandle &);
    bool operator==(const BSNavmeshVertHandle &) const;
    bool operator!=(const BSNavmeshVertHandle &) const;
    operator unsigned __int64() const;
    void Print(char * apBuffer, unsigned int aiSize) const;
    BSNavmeshInfo * pNavMeshInfo;  // 0x0
    unsigned short usVertex;  // 0x8
};

struct BSNavmeshTriHandle {
    BSNavmeshTriHandle(const BSFastNavmeshTriHandle & aTriHandle);
    BSNavmeshTriHandle(const BSNavmeshTriHandle & aTriHandle);
    BSNavmeshTriHandle(BSNavmeshInfo * apInfo, unsigned short ausTriangle);
    BSNavmeshTriHandle();
    BSNavmeshTriHandle & operator=(const BSNavmeshTriHandle & aTriHandle);
    bool operator==(const BSNavmeshTriHandle & aNavMeshEdgeHandle) const;
    bool operator!=(const BSNavmeshTriHandle &) const;
    operator unsigned __int64() const;
    void Print(char * apBuffer, unsigned int aiSize) const;
    BSNavmeshInfo * pNavMeshInfo;  // 0x0
    unsigned short usTriangle;  // 0x8
};

struct BSNavmeshEdgeHandle : public BSNavmeshTriHandle {
    BSNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle & aNavMeshEdgeHandle);
    BSNavmeshEdgeHandle(const BSNavmeshEdgeHandle & aNavMeshEdgeHandle);
    BSNavmeshEdgeHandle(BSNavmeshInfo * apInfo, unsigned short ausTriangle, int aiEdgeIndex);
    BSNavmeshEdgeHandle();
    BSNavmeshEdgeHandle & operator=(const BSNavmeshEdgeHandle & aNavMeshEdgeHandle);
    bool operator==(const BSNavmeshEdgeHandle & aNavMeshEdgeHandle) const;
    bool operator!=(const BSNavmeshEdgeHandle &) const;
    operator unsigned __int64() const;
    void Print(char * apBuffer, unsigned int aiSize) const;
    int iEdgeIndex;  // 0x10
};

struct BSNavmeshTriLocation : public BSNavmeshTriHandle {
    BSNavmeshTriLocation(const BSFastNavmeshTriLocation & aTriHandle);
    BSNavmeshTriLocation(const BSNavmeshTriLocation & aTriHandle);
    BSNavmeshTriLocation(BSNavmeshInfo * apInfo, unsigned short ausTriangle, const NiPoint3 & aLocation);
    BSNavmeshTriLocation();
    BSNavmeshTriLocation & operator=(const BSNavmeshTriLocation & aTriHandle);
    bool operator==(const BSNavmeshTriLocation & aNavMeshEdgeHandle) const;
    bool operator!=(const BSNavmeshTriLocation &) const;
    void Print(char * apBuffer, unsigned int aiSize) const;
    NiPoint3 Location;  // 0x10
};

struct BSNavmeshEdgeLocation : public BSNavmeshEdgeHandle {
    BSNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation & aTriHandle);
    BSNavmeshEdgeLocation(const BSNavmeshEdgeLocation & aTriHandle);
    BSNavmeshEdgeLocation(BSNavmeshInfo *, unsigned short, int, const NiPoint3 &);
    BSNavmeshEdgeLocation();
    BSNavmeshEdgeLocation & operator=(const BSNavmeshEdgeLocation & aTriHandle);
    bool operator==(const BSNavmeshEdgeLocation &) const;
    bool operator!=(const BSNavmeshEdgeLocation &) const;
    void Print(char * apBuffer, unsigned int aiSize) const;
    NiPoint3 Location;  // 0x18
};
