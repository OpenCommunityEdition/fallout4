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
        template <unsigned int uiSize>
        Description(const BSFixedString &arIdentifier, const BSFixedString &arMovementState, const char (&arInitBuffer)[uiSize]) :
            Identifier(arIdentifier), MovementState(arMovementState), pInitBuffer(arInitBuffer), uiInitBufferSize(uiSize) {}
    private:
        const MovementControllerActiveSetDescription::Description & operator=(const MovementControllerActiveSetDescription::Description &);
    public:
        BSFixedString Identifier;  // 0x0
        BSFixedString MovementState;  // 0x8
        const char * pInitBuffer;  // 0x10
        unsigned int uiInitBufferSize;  // 0x18
    };

    template <unsigned int uiSize>
    void AddArbiter(const BSFixedString &arIdentifier, const BSFixedString &arMovementState, const char (&arInitBuffer)[uiSize]) {
        Arbiters.Add(Description(arIdentifier, arMovementState, arInitBuffer));
    }

    template <unsigned int uiSize>
    void AddAgent(const BSFixedString &arIdentifier, const BSFixedString &arMovementState, const char (&arInitBuffer)[uiSize]) {
        Agents.Add(Description(arIdentifier, arMovementState, arInitBuffer));
    }

    BSTSmallArray<MovementControllerActiveSetDescription::Description, 8> Arbiters;  // 0x0
    BSTSmallArray<MovementControllerActiveSetDescription::Description, 32> Agents;  // 0x110
};
