#include <string.h>
#include "bscore/bsstring.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

static REFREventCallbacks::IEventCallbackFactory *pHead = 0;

namespace REFREventCallbacks {

IEventCallback::~IEventCallback() {}

}  // namespace REFREventCallbacks

bool REFREventCallbacks::IEventCallback::LoadAndCreate(const BSStorage &akStorage,
    BSTSmartPointer<REFREventCallbacks::IEventCallback> &arpNewCallback) {
    arpNewCallback = 0;
    BSFixedString stype;
    bool bretVal = !akStorage.ReadString(stype, false);
    if (bretVal) {
        IEventCallbackFactory *pfactory = IEventCallbackFactory::GetFactory(stype.QString());
        bretVal = pfactory ? true : false;
        if (bretVal) {
            pfactory->Create(arpNewCallback);
            if (arpNewCallback.GetPtr())
                bretVal = arpNewCallback->Load(akStorage);
        }
    }
    return bretVal && arpNewCallback.GetPtr();
}

namespace REFREventCallbacks {

bool IEventCallback::Load(const BSStorage &arStorage) {
    return true;
}

IEventCallbackFactory::~IEventCallbackFactory() {}

}  // namespace REFREventCallbacks

REFREventCallbacks::IEventCallbackFactory *REFREventCallbacks::IEventCallbackFactory::GetFactory(const char *apType) {
    IEventCallbackFactory *pcurrFactory = 0;
    IEventCallbackFactory *presult = pHead;
    while (presult) {
        if (!BSstrnicmp(presult->GetCallbackType(), apType, 80)) {
            pcurrFactory = presult;
            break;
        }
        presult = presult->GetNext();
    }
    return pcurrFactory;
}

void REFREventCallbacks::IEventCallbackFactory::RegisterFactory(REFREventCallbacks::IEventCallbackFactory *apFactory) {
    for (IEventCallbackFactory *pcurrFactory = pHead; pcurrFactory; pcurrFactory = pcurrFactory->GetNext()) {
        if (!BSstrnicmp(pcurrFactory->GetCallbackType(), apFactory->GetCallbackType(), 80))
            return;
    }
    apFactory->SetNext(pHead);
    pHead = apFactory;
}
