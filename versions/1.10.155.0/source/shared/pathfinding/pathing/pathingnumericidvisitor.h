#pragma once
#include "bspathfinding/bspathingnumericidvisitor.h"

class PathingNumericIDVisitor;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;

class PathingNumericIDVisitor : public BSPathingNumericIDVisitor {
    PathingNumericIDVisitor(const PathingNumericIDVisitor & arCheckinIDRemap);
public:
    PathingNumericIDVisitor(const BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> & arCheckinIDRemap);
    virtual ~PathingNumericIDVisitor();
    virtual void FixupNumericID(unsigned int & arInOutID);
private:
    const PathingNumericIDVisitor & operator=(const PathingNumericIDVisitor &);
    const BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> & CheckinIDRemap;  // 0x8
};
