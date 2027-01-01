#pragma once
#include "scaleform/kernel/sf_msgformat.h"

namespace Scaleform { class MsgFormat; }
namespace Scaleform { namespace GFx { class ASString; struct ASStringNode; }}

namespace Scaleform {

class ASStrFormatter : public Scaleform::StrFormatter {
public:
    ASStrFormatter(Scaleform::MsgFormat &, const Scaleform::GFx::ASString &);
    ASStrFormatter(Scaleform::MsgFormat &, const Scaleform::GFx::ASStringNode *);
};

}  // namespace Scaleform
