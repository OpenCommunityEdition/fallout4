#pragma once
#include "bscore/bstsingleton.h"

class NavMeshCoverGenerator;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class NavMeshCoverGenerator : public BSTSingletonSDM<NavMeshCoverGenerator, BSTSingletonSDMOpStaticBuffer> {
public:
    void Update();
    bool Generate(const char * apCell) { return false; }
    bool Debug(const char * apInput) { return false; }
};
