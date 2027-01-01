#pragma once
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { namespace GFx { class FileOpenerBase; }}
namespace Scaleform { namespace GFx { namespace XML { class Parser; class ParserHandler; }}}

namespace Scaleform {

namespace GFx {

namespace XML {

class Parser : public Scaleform::RefCountBaseNTS<Scaleform::GFx::XML::Parser, 2> {
public:
    virtual bool ParseFile(const char *, Scaleform::GFx::FileOpenerBase *, Scaleform::GFx::XML::ParserHandler *) = 0;
    virtual bool ParseString(const char *, unsigned __int64, Scaleform::GFx::XML::ParserHandler *) = 0;
    virtual ~Parser();
};

class SupportBase : public Scaleform::GFx::State {
public:
    virtual bool ParseFile(const char *, Scaleform::GFx::FileOpenerBase *, Scaleform::GFx::XML::ParserHandler *) = 0;
    virtual bool ParseString(const char *, unsigned __int64, Scaleform::GFx::XML::ParserHandler *) = 0;
    SupportBase();
    virtual ~SupportBase();
};

class Support : public Scaleform::GFx::XML::SupportBase {
public:
    Support(Scaleform::Ptr<Scaleform::GFx::XML::Parser>);
    virtual ~Support();
    virtual bool ParseFile(const char *, Scaleform::GFx::FileOpenerBase *, Scaleform::GFx::XML::ParserHandler *);
    virtual bool ParseString(const char *, unsigned __int64, Scaleform::GFx::XML::ParserHandler *);
private:
    Scaleform::Ptr<Scaleform::GFx::XML::Parser> pParser;  // 0x18
};

}  // namespace XML

}  // namespace GFx

}  // namespace Scaleform
