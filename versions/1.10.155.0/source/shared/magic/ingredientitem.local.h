#pragma once
#include "bscore/bscoretypes.h"

class BGSSaveGameBuffer;

namespace {

struct ItemPairSaver {
private:
    ItemPairSaver(const ItemPairSaver &);
    ItemPairSaver();
public:
    ItemPairSaver(BGSSaveGameBuffer *);
    BSContainer::ForEachResult operator()(unsigned __int64);
private:
    ItemPairSaver & operator=(const ItemPairSaver &);
    BGSSaveGameBuffer * apSaveGameBuffer;  // 0x0
};

}  // namespace
