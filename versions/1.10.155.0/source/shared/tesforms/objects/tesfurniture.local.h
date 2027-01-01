#pragma once
#include "game/interface/uimessagedata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

struct OLD_WorkbenchData {
    OLD_WorkbenchData();
    void Endian();
    char cType;
    char cSkill;
};

namespace {

struct BSFurnitureMarkerSaveStruct_BeforeVersion125 {
    NiPoint3 Position;
    float Heading;
    unsigned int ActorMustHaveKeywordID;
};

class ServeJailTimeCallback : public IMessageBoxCallback {
public:
    virtual void operator()(char);
};

class SitOrWaitCallback : public IMessageBoxCallback {
public:
    virtual void operator()(char);
};

}
