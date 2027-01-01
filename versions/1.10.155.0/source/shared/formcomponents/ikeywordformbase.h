#pragma once

class BGSKeyword;
class IKeywordFormBase;
class TBO_InstanceData;
template <class T> class BSScrapArray;

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword *, const TBO_InstanceData *) const = 0;
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword *> &, const TBO_InstanceData *) const = 0;
protected:
    IKeywordFormBase(const IKeywordFormBase &);
public:
    IKeywordFormBase() {}
protected:
    IKeywordFormBase &operator=(const IKeywordFormBase &);
};
