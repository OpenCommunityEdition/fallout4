#pragma once

class MagicItem;
namespace BSStreamer { class ScrapStreamer; }

struct OLD_Data {
    OLD_Data();
    void Initialize();
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    int eResistance;  // 0x0
    MagicItem * pSpell;  // 0x8
};
