#include "bsresource/bsresourcestream.h"
#include "bsresource/bsresourcestreambase.h"
#include "game/script/bgsgamescriptstore.h"

namespace GameScript {

bool Store::GetIsEOS() const {
    return !GetIsOpen() || !GetIsGood() || ulCurPos == spStream->QTotalSize();
}

unsigned __int64 Store::GetSize() const {
    if (GetIsOpen() && GetIsGood())
        return spStream->QTotalSize();
    return 0;
}

unsigned __int64 Store::GetPosition() const {
    if (GetIsOpen() && GetIsGood())
        return ulCurPos;
    return 0xFFFFFFFFFFFFFFFF;
}

}  // namespace GameScript
