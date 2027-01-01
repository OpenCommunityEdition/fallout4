#pragma once
#include "bscore/bscoretypes.h"

class BSFile;
class BSFixedStringWCS;

namespace `anonymous-namespace' {

struct WriteMapEntry {
    WriteMapEntry(BSFile *);
    BSContainer::ForEachResult operator()(const BSFixedStringWCS &, const BSFixedStringWCS &);
protected:
    BSFile * pFile;  // 0x0
};

}  // namespace `anonymous-namespace'
