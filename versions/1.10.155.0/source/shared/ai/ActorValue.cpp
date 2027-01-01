#include "shared/ai/actorvalue.h"

namespace {

unsigned int GetActorValueFormID(int aeActorValue) {
    return aeActorValue + 700;
}

}  // namespace

const char *ActorValueInfo::GetDefaultPath() const {
    return "Textures\\";
}
