#pragma once

class MagicItem;
namespace BSStreamer { class ScrapStreamer; }

struct OLD_Data {
    OLD_Data();
    void Initialize();
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
    int eResistance;
    MagicItem *pSpell;
};
