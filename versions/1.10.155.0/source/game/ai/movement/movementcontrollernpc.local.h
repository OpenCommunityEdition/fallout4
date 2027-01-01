#pragma once
#include "bscore/bscoretypes.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
class MovementAgent;
class MovementArbiter;
class MovementControllerAI;

namespace {

struct LoadAgent {
private:
    LoadAgent(const LoadAgent &);
public:
    LoadAgent(MovementControllerAI &);
    BSContainer::ForEachResult operator()(BSPathingStreamRead &);
private:
    LoadAgent & operator=(const LoadAgent &);
    MovementControllerAI & rController;  // 0x0
};

struct SaveAgent {
private:
    SaveAgent(const SaveAgent &);
public:
    SaveAgent(BSPathingStreamWrite &);
    BSContainer::ForEachResult operator()(const MovementAgent *) const;
private:
    SaveAgent & operator=(const SaveAgent &);
    BSPathingStreamWrite & rWriteBuffer;  // 0x0
};

struct LoadArbiter {
private:
    LoadArbiter(const LoadArbiter &);
public:
    LoadArbiter(MovementControllerAI &);
    BSContainer::ForEachResult operator()(BSPathingStreamRead &);
private:
    LoadArbiter & operator=(const LoadArbiter &);
    MovementControllerAI & rController;  // 0x0
};

struct SaveArbiter {
private:
    SaveArbiter(const SaveArbiter &);
public:
    SaveArbiter(BSPathingStreamWrite &);
    BSContainer::ForEachResult operator()(const MovementArbiter *);
private:
    SaveArbiter & operator=(const SaveArbiter &);
    BSPathingStreamWrite & rWriteBuffer;  // 0x0
};

}  // namespace

struct OptWarpToMessage {
    OptWarpToMessage(const BSPathingLocation & arLocation, const NiPoint3 & arAngle, unsigned int auiMessageCount);
    OptWarpToMessage();
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    BSPathingLocation Location;  // 0x0
    NiPoint3 Angle;  // 0x30
    unsigned int uiMessageCount;  // 0x3c
};
