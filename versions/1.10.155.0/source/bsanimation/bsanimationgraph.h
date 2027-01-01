#pragma once

class IAnimationStreamRead;

class BSAnimationGraphLoadScrapper {
public:
    virtual ~BSAnimationGraphLoadScrapper() {}
private:
    virtual void ScrapLoadDataImpl(IAnimationStreamRead &) const = 0;
public:
    void ScrapLoadData(IAnimationStreamRead & arReadFrom) const { ScrapLoadDataImpl(arReadFrom); }
};
