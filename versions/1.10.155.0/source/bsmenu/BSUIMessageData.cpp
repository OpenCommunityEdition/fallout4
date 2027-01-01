#include <memory>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/bsuimessagedata.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"

void BSUIMessageData::SendUIStringFloatMessage(const BSFixedString &arMenuName, UI_MESSAGE_TYPE aeType,
    const BSFixedString &arFixedString, float afData) {
    AutoMemContext tempMemContext(MC_UI_SYSTEM, false, __FILE__, __LINE__);
    if (&UIMessageQueue::QInstance()) {
        BSUIMessageData *data = new BSUIMessageData;
        std::unique_ptr<BSUIMessageData, std::default_delete<BSUIMessageData> > pdata(data);
        data->FixedString = arFixedString;
        data->fData = afData;
        UIMessageQueue::QInstance().AddMessage(arMenuName, aeType, pdata);
    }
}
