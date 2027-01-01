#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "shared/pathfinding/pathing/pathingnumericidvisitor.h"

PathingNumericIDVisitor::PathingNumericIDVisitor(const BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> &arCheckinIDRemap) :
                                                 CheckinIDRemap(arCheckinIDRemap) {}

PathingNumericIDVisitor::~PathingNumericIDVisitor() {}
