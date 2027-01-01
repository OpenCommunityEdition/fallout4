#pragma once
#include "bscore/bstsmallarray.h"
#include "bssystem/bsfixedstring.h"

class BSFixedString;

struct MovementControllerLoadedSetDescription {
    BSTSmallArray<BSFixedString, 8> Arbiters;  // 0x0
    BSTSmallArray<BSFixedString, 32> Agents;  // 0x50
};

struct MovementControllerActiveSetDescription {
    struct Description {
        Description(const MovementControllerActiveSetDescription::Description & arArbiterDesc) :
            Identifier(arArbiterDesc.Identifier),
            MovementState(arArbiterDesc.MovementState),
            pInitBuffer(arArbiterDesc.pInitBuffer),
            uiInitBufferSize(arArbiterDesc.uiInitBufferSize) {
        }
        Description(const BSFixedString &, const BSFixedString &, const char *, unsigned int);
    private:
        const MovementControllerActiveSetDescription::Description & operator=(const MovementControllerActiveSetDescription::Description &);
    public:
        BSFixedString Identifier;  // 0x0
        BSFixedString MovementState;  // 0x8
        const char * pInitBuffer;  // 0x10
        unsigned int uiInitBufferSize;  // 0x18
    };
    BSTSmallArray<MovementControllerActiveSetDescription::Description, 8> Arbiters;  // 0x0
    BSTSmallArray<MovementControllerActiveSetDescription::Description, 32> Agents;  // 0x110
};
