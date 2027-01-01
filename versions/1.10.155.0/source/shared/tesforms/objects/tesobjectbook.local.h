#pragma once
#include "shared/tesforms/objects/tesobjectbook.h"

class SpellItem;
namespace BSStreamer { class ScrapStreamer; }

struct OLD_DATA {
    union Teaches {
        union {
            int eActorValueToAdvance;  // 0x0
            SpellItem * pSpell;  // 0x0
        };
    };
    bool IsFlagSet(OBJ_BOOK::Flag aeFlag) const;
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    unsigned char cFlags;  // 0x0
    OLD_DATA::Teaches uTeaches;  // 0x8
};
