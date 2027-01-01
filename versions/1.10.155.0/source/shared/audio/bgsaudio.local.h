#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"

class BGSKeyword;
class BGSSoundKeywordMapping;
class BSTArrayHeapAllocator;
template <class T> class BSScrapArray;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace BSResource { struct NameFoundEvent; }

namespace {

class LooseAudioRegistrar : public BSTEventSink<BSResource::NameFoundEvent>, public BSTSingletonSDM<LooseAudioRegistrar, BSTSingletonSDMOpStaticBuffer> {
public:
    LooseAudioRegistrar();
    virtual ~LooseAudioRegistrar();
    virtual BSEventNotifyControl ProcessEvent(const BSResource::NameFoundEvent &, BSTEventSource<BSResource::NameFoundEvent> *);
};

struct KeywordStringSearchNode {
private:
    KeywordStringSearchNode(const KeywordStringSearchNode &);
public:
    KeywordStringSearchNode(const BGSKeyword *);
    unsigned int FindChild(const BGSKeyword *) const;
    unsigned int AddChild(const BGSKeyword *);
    void ClearAllChildren();
private:
    KeywordStringSearchNode & operator=(const KeywordStringSearchNode &);
public:
    BSTArray<KeywordStringSearchNode *, BSTArrayHeapAllocator> ChildrenA;  // 0x0
    const BGSKeyword * pKey;  // 0x18
    const BGSSoundKeywordMapping * pValue;  // 0x20
};

class KeywordStringSearchTree {
    KeywordStringSearchTree(const KeywordStringSearchTree &);
public:
    KeywordStringSearchTree();
    ~KeywordStringSearchTree();
    void Insert(const BGSSoundKeywordMapping &);
    void ClearAllData();
    const BGSSoundKeywordMapping * GetClosestMapping(const BSScrapArray<const BGSKeyword *> &) const;
private:
    KeywordStringSearchTree & operator=(const KeywordStringSearchTree &);
    KeywordStringSearchNode Root;  // 0x0
};

}  // namespace
