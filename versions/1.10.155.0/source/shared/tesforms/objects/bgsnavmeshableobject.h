#pragma once
#include "bssystem/bstsmartpointer.h"

class BGSNavmeshableObject;
class NavMesh;
class TESBoundObject;
class TESFile;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class BGSNavmeshableObject {
public:
    static BGSNavmeshableObject * GetAsNavmeshableObject(TESBoundObject * apBoundObject);
    void SetEmbeddedNavmesh(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> & arspNavmesh);
    void GetEmbeddedNavmesh(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> & arspOutNavmesh) const;
    bool HasEmbeddedNavmesh() const;
    void LoadEmbeddedNavmesh(TESFile * apFile);
private:
    BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spEmbeddedNavmesh;  // 0x0
};
