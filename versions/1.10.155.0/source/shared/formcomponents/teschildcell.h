#pragma once

class TESObjectCELL;

class TESChildCell {
public:
    virtual ~TESChildCell() {}
    virtual TESObjectCELL *GetSaveParentCell() const = 0;
};
