#pragma once
#include "bscore/bstsingleton.h"

class BGSLOSGenerator;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BGSLOSGenerator : public BSTSingletonSDM<BGSLOSGenerator, BSTSingletonSDMOpStaticBuffer> {
public:
    void Update();
    bool Generate(const char * apInput);
    bool Debug(const char * apInput);
};
