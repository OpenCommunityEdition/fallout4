#include "bsmain/bspointerhandle.h"
#include "shared/ai/bgspackagedataobjectlist.h"

ObjectListItem &ObjectListItem::operator=(const ObjectListItem &arThat) {
    if (this != &arThat) {
        hRef = arThat.hRef;
        pObject = arThat.pObject;
        uiAcquireType = arThat.uiAcquireType;
        iAmount = arThat.iAmount;
        fRadius = arThat.fRadius;
    }
    return *this;
}
