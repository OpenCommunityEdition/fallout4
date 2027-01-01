#pragma once
#include "bssystem/bsfixedstring.h"
#include "shared/ai/iproceduretreeitem.h"

class IProcedure;

namespace CustomUtils {

class HasForceGreetVisitor : public IProcedureTreeVisitor {
public:
    HasForceGreetVisitor();
    bool QResult();
    virtual void VisitProcedure(const IProcedure * apProcedure);
    virtual bool IsDone();
private:
    bool bHasForceGreet;  // 0x8
};

}  // namespace CustomUtils
