#pragma once
#include "bscore/bstsingleton.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSNavmeshRender;
class NiNode;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BSNavmeshRender : public BSTSingletonSDM<BSNavmeshRender, BSTSingletonSDMOpStaticBuffer> {
public:
    BSNavmeshRender();
    ~BSNavmeshRender();
    NiPointer<NiNode> & QRootDrawNode() { return spRootDrawNode; }
    const NiPointer<NiNode> & QRootDrawNode() const;
private:
    NiPointer<NiNode> spRootDrawNode;  // 0x8
};
