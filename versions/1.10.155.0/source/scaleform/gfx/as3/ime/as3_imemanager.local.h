#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { namespace GFx { namespace AS3 { class IMEManager; class MovieRoot; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class Loader; }}}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class NotifyLoadInitCandidateList : public Scaleform::GFx::AS3::NotifyLoadInitC {
public:
    NotifyLoadInitCandidateList(Scaleform::GFx::AS3::MovieRoot *, Scaleform::GFx::AS3::Instances::fl_display::Loader *, Scaleform::GFx::AS3::IMEManager *);
    virtual void OpenEventCallback();
    virtual void LoadEventCallback();
    virtual void InitEventCallback();
    virtual void ErrorEventCallback();
    Scaleform::GFx::AS3::MovieRoot * pMovieRoot;  // 0x10
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Loader> pLoader;  // 0x18
    Scaleform::Ptr<Scaleform::GFx::AS3::IMEManager> pASIMEManager;  // 0x20
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
