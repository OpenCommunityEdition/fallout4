#pragma once
#include "game/debug/overlay/basicoverlay.h"

namespace CustomOverlay {

class ICustomOverlay : public BasicOverlay {
public:
    virtual unsigned int GetOverlayID() const = 0;
private:
    ICustomOverlay(const ICustomOverlay &arInfo);
protected:
    ICustomOverlay(const BasicOverlay::CInfo &arInfo);
private:
    ICustomOverlay &operator=(const ICustomOverlay &);
};

}  // namespace CustomOverlay
