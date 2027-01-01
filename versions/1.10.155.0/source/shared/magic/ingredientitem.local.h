#pragma once
#include "bscore/bscoretypes.h"

class BGSSaveGameBuffer;

namespace `anonymous-namespace' {

struct ItemPairSaver {
private:
    ItemPairSaver(const `anonymous-namespace'::ItemPairSaver &);
    ItemPairSaver();
public:
    ItemPairSaver(BGSSaveGameBuffer *);
    BSContainer::ForEachResult operator()(unsigned __int64);
private:
    `anonymous-namespace'::ItemPairSaver & operator=(const `anonymous-namespace'::ItemPairSaver &);
    BGSSaveGameBuffer * apSaveGameBuffer;  // 0x0
};

}  // namespace `anonymous-namespace'
