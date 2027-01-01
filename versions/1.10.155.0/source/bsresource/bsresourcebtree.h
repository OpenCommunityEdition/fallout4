#pragma once
#include "bscore/bsautolock.h"
#include "bssystem/bstbtreefile.h"

class BSReadWriteLock;
template <class T> struct BSAutoLockReadLockPolicy;
template <class T> struct BSAutoLockWriteLockPolicy;
namespace BSResource { namespace BTree { class BTReader; class BTWriter; }}

namespace BSResource {

namespace BTree {

class Pager : public BSBTreeFile::MemoryPager {
public:
    Pager(unsigned int);
    ~Pager();
};

class BTReader {
    BTReader(const BSResource::BTree::BTReader &);
public:
    BTReader(BSReadWriteLock &);
protected:
    ~BTReader();
private:
    const BSResource::BTree::BTReader & operator=(const BSResource::BTree::BTReader &);
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> Lock;  // 0x0
};

class BTWriter {
    BTWriter(const BSResource::BTree::BTWriter &);
public:
    BTWriter(BSReadWriteLock &);
protected:
    ~BTWriter();
private:
    const BSResource::BTree::BTWriter & operator=(const BSResource::BTree::BTWriter);
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> Lock;  // 0x0
};

}  // namespace BTree

}  // namespace BSResource
