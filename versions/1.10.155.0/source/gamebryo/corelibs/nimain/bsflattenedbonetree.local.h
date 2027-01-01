#pragma once

class NiNode;

namespace `anonymous-namespace' {

struct ChildBoneAccum {
    void AddChild(int);
    short iParent;  // 0x0
    short iFirstChild;  // 0x2
    unsigned short uiChildCount;  // 0x4
    short iNextSibling;  // 0x6
    NiNode * pBone;  // 0x8
    bool bMustBeRealNode;  // 0x10
    bool bChildMustBeRealNode;  // 0x11
    bool bDeepDescendantMustBeRealNode;  // 0x12
};

}  // namespace `anonymous-namespace'
