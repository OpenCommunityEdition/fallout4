#pragma once
#include "game/interface/uimessagedata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

struct OLD_WorkbenchData {
    OLD_WorkbenchData();
    void Endian();
    char cType;  // 0x0
    char cSkill;  // 0x1
};

namespace `anonymous-namespace' {

struct BSFurnitureMarkerSaveStruct_BeforeVersion125 {
    NiPoint3 Position;  // 0x0
    float Heading;  // 0xc
    unsigned int ActorMustHaveKeywordID;  // 0x10
};

class ServeJailTimeCallback : public IMessageBoxCallback {
public:
    virtual void operator()(char);
};

class SitOrWaitCallback : public IMessageBoxCallback {
public:
    virtual void operator()(char);
};

}  // namespace `anonymous-namespace'
