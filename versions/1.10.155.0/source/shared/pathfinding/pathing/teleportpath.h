#pragma once
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSTArrayHeapAllocator;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
class TeleportPath;
struct ParentSpaceNode;
struct TeleportLink;

struct ParentSpaceNode {
    bool bWorldSpace;  // 0x0
    TESWorldSpace * pWorldSpace;  // 0x8
    TESObjectCELL * pInteriorCell;  // 0x10
};

struct TeleportLink {
    TESObjectREFR * pDoor;  // 0x0
    NiPoint3 DoorTeleportLocation;  // 0x8
};

class TeleportPath {
public:
    TeleportPath(const TeleportPath & aPath);
    TeleportPath();
    ~TeleportPath();
    TeleportPath & operator=(const TeleportPath & aPath);
    void Clear();
    float ComputeLength();
    BSTArray<ParentSpaceNode, BSTArrayHeapAllocator> Spaces;  // 0x0
    BSTArray<TeleportLink, BSTArrayHeapAllocator> Doors;  // 0x18
    NiPoint3 Start;  // 0x30
    NiPoint3 End;  // 0x3c
    bool bWorldMapOnly;  // 0x48
};
