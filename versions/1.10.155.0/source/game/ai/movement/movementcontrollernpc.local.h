#pragma once
#include "bscore/bscoretypes.h"
#include "bspathfinding/bspathinglocation.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
class MovementAgent;
class MovementArbiter;
class MovementControllerAI;

namespace `anonymous-namespace' {

struct LoadAgent {
private:
    LoadAgent(const `anonymous-namespace'::LoadAgent &);
public:
    LoadAgent(MovementControllerAI &);
    BSContainer::ForEachResult operator()(BSPathingStreamRead &);
private:
    `anonymous-namespace'::LoadAgent & operator=(const `anonymous-namespace'::LoadAgent &);
    MovementControllerAI & rController;  // 0x0
};

struct SaveAgent {
private:
    SaveAgent(const `anonymous-namespace'::SaveAgent &);
public:
    SaveAgent(BSPathingStreamWrite &);
    BSContainer::ForEachResult operator()(const MovementAgent *) const;
private:
    `anonymous-namespace'::SaveAgent & operator=(const `anonymous-namespace'::SaveAgent &);
    BSPathingStreamWrite & rWriteBuffer;  // 0x0
};

struct LoadArbiter {
private:
    LoadArbiter(const `anonymous-namespace'::LoadArbiter &);
public:
    LoadArbiter(MovementControllerAI &);
    BSContainer::ForEachResult operator()(BSPathingStreamRead &);
private:
    `anonymous-namespace'::LoadArbiter & operator=(const `anonymous-namespace'::LoadArbiter &);
    MovementControllerAI & rController;  // 0x0
};

struct SaveArbiter {
private:
    SaveArbiter(const `anonymous-namespace'::SaveArbiter &);
public:
    SaveArbiter(BSPathingStreamWrite &);
    BSContainer::ForEachResult operator()(const MovementArbiter *);
private:
    `anonymous-namespace'::SaveArbiter & operator=(const `anonymous-namespace'::SaveArbiter &);
    BSPathingStreamWrite & rWriteBuffer;  // 0x0
};

}  // namespace `anonymous-namespace'

struct OptWarpToMessage {
    OptWarpToMessage(const BSPathingLocation & arLocation, const NiPoint3 & arAngle, unsigned int auiMessageCount);
    OptWarpToMessage();
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    BSPathingLocation Location;  // 0x0
    NiPoint3 Angle;  // 0x30
    unsigned int uiMessageCount;  // 0x3c
};
