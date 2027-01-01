#pragma once
#include "bssystem/bstsmartpointer.h"

class BGSNavmeshableObject;
class NavMesh;
class TESBoundObject;
class TESFile;

class BGSNavmeshableObject {
public:
    static BGSNavmeshableObject *GetAsNavmeshableObject(TESBoundObject *apBoundObject);
    void SetEmbeddedNavmesh(BSTSmartPointer<NavMesh> &arspNavmesh);
    void GetEmbeddedNavmesh(BSTSmartPointer<NavMesh> &arspOutNavmesh) const;
    bool HasEmbeddedNavmesh() const;
    void LoadEmbeddedNavmesh(TESFile *apFile);
private:
    BSTSmartPointer<NavMesh> spEmbeddedNavmesh;
};
