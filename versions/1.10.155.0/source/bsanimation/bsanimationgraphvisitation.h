#pragma once
#include "shared/sharedenums.h"

class hkbBehaviorGraph;
class hkbCharacter;
class hkbNode;
namespace BSAnimGraphVisit { class BShkbVisitor; }

namespace BSAnimGraphVisit {

class BShkbVisitor {
public:
    virtual ~BShkbVisitor();
    virtual BSAnimGraphVisit::BSVisitControl TraverseAnimationGraphNodes(hkbNode * apNode);
private:
    virtual BSAnimGraphVisit::BSVisitControl Visit(hkbNode *) = 0;
    BShkbVisitor(const BSAnimGraphVisit::BShkbVisitor & aFlags);
public:
    BShkbVisitor(int aFlags) : pCharacter(0), ChildFlags(aFlags) {}
    BSAnimGraphVisit::BSVisitControl operator()(hkbNode * apNode) { return Visit(apNode); }
    int QChildFlags() const { return ChildFlags; }
    const hkbBehaviorGraph * GetRootBehaviorGraph() const;
    void SetCharacter(hkbCharacter * apCharacter);
private:
    BSAnimGraphVisit::BShkbVisitor & operator=(const BSAnimGraphVisit::BShkbVisitor &);
protected:
    hkbCharacter * pCharacter;  // 0x8
private:
    int ChildFlags;  // 0x10
};

}  // namespace BSAnimGraphVisit
