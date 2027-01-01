#pragma once
#include "shared/formcomponents/bgsmod_template.h"

namespace BGSMod { namespace Attachment { class Mod; }}

namespace BGSMod {

namespace Template {

namespace Utility {

class LogOutputModsFunctor : public BGSMod::Template::Utility::OutputModsFunctor {
    virtual void OutputTemplateItem(const char *apBuffer);
    virtual void OutputMod(const BGSMod::Attachment::Mod &arMod, unsigned char acRank);
    virtual void OutputPropertyMod(const char *apBuffer);
};

}  // namespace Utility

}  // namespace Template

}  // namespace BGSMod
