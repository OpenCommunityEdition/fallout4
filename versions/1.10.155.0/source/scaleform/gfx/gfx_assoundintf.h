#pragma once

namespace Scaleform {

namespace GFx {

class ASSoundIntf {
public:
    virtual ~ASSoundIntf();
    virtual void ReleaseTarget() = 0;
    virtual void ExecuteOnSoundComplete() = 0;
    virtual void * GetOwner();
    virtual bool HasPrivateOverride();
    virtual int PrivateVolume();
    virtual int PrivatePan();
};

}  // namespace GFx

}  // namespace Scaleform
