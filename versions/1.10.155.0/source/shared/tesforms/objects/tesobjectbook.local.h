#pragma once
#include "shared/tesforms/objects/tesobjectbook.h"

class SpellItem;
namespace BSStreamer { class ScrapStreamer; }

struct OLD_DATA {
    union Teaches {
        union {
            int eActorValueToAdvance;
            SpellItem *pSpell;
        };
    };
    bool IsFlagSet(OBJ_BOOK::Flag aeFlag) const;
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
    unsigned char cFlags;
    OLD_DATA::Teaches uTeaches;
};
