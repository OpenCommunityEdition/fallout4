#pragma once

class NiNode;

namespace {

struct ChildBoneAccum {
    void AddChild(int);
    short iParent;
    short iFirstChild;
    unsigned short uiChildCount;
    short iNextSibling;
    NiNode *pBone;
    bool bMustBeRealNode;
    bool bChildMustBeRealNode;
    bool bDeepDescendantMustBeRealNode;
};

}
