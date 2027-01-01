#include "bscore/bstarray.h"
#include "bscore/bstset.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboyvalue.h"
#include "sdk/jsoncpp/include/json/json.h"

PipboyArray::PipboyArray(PipboyValue *apParent) : PipboyValue(apParent) {
    bNewlyCreated = true;
}

unsigned int PipboyArray::GetSize() const {
    return Elements.QSize();
}

void PipboyArray::Clear() {
    for (unsigned int i = 0; i < Elements.QSize(); ++i) {
        PipboyValue *pelement = (&Elements.GetFirst())[i];
        unsigned int v = pelement->GetId();
        RecordRemovedElement(v);
        delete pelement;
    }
    Elements.Clear();
}

void PipboyArray::Serialize(Json::Value &arJson) const {
    for (unsigned int i = 0; i < Elements.QSize(); ++i) {
        Json::Value jsonElement(Json::nullValue);
        (&Elements.GetFirst())[i]->Serialize(jsonElement);
        arJson[i] = Json::Value(jsonElement);
    }
}
