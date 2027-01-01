#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/kernel/sf_array.h"

namespace Scaleform { struct ArrayDefaultPolicy; }
namespace Scaleform { namespace GFx { class MovieDefImpl; class MovieImpl; }}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils { class Timer; }}}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class IntervalTimer : public Scaleform::GFx::ASIntervalTimerIntf {
    unsigned long GetNextInterval(unsigned __int64, unsigned __int64) const;
public:
    IntervalTimer(Scaleform::GFx::AS3::Instances::fl_utils::Timer *, unsigned int, unsigned int, unsigned int);
    IntervalTimer(const Scaleform::GFx::AS3::Value &, unsigned int, bool);
    virtual void Start(Scaleform::GFx::MovieImpl *);
    virtual bool Invoke(Scaleform::GFx::MovieImpl *, float);
    virtual bool IsActive() const { return Active; }
    virtual void Clear();
    virtual bool ClearFor(Scaleform::GFx::MovieImpl *, Scaleform::GFx::MovieDefImpl *);
    virtual unsigned __int64 GetNextInvokeTime() const { return InvokeTime; }
    virtual void SetId(int id) { Id = id; }
    virtual int GetId() const { return Id; }
    void SetArguments(unsigned int, const Scaleform::GFx::AS3::Value *);
    unsigned int GetCurrentCount() const { return CurrentCount; }
private:
    Scaleform::GFx::AS3::Value Function;  // 0x10
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::Timer> TimerObj;  // 0x30
    Scaleform::ArrayLH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> Params;  // 0x38
    unsigned int CurrentCount;  // 0x50
    unsigned int RepeatCount;  // 0x54
    unsigned long Interval;  // 0x58
    unsigned __int64 InvokeTime;  // 0x60
    int Id;  // 0x68
    bool Active;  // 0x6c
    bool Timeout;  // 0x6d
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
