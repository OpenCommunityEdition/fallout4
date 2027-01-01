#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; struct ClassInfo; struct ThunkInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_system { class Capabilities; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_system { class Capabilities; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_system {

extern const Scaleform::GFx::AS3::TypeInfo CapabilitiesTI;
extern const Scaleform::GFx::AS3::ClassInfo CapabilitiesCI;

}  // namespace fl_system

namespace ClassTraits {

namespace fl_system {

class Capabilities : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_system::Capabilities ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    Capabilities(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[27];
    static const Scaleform::GFx::AS3::TypeInfo * tit[27];
};

}  // namespace fl_system

}  // namespace ClassTraits

namespace Classes {

namespace fl_system {

class Capabilities : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_avHardwareDisableGet,
        mid_hasAccessibilityGet,
        mid_hasAudioGet,
        mid_hasAudioEncoderGet,
        mid_hasEmbeddedVideoGet,
        mid_hasIMEGet,
        mid_hasMP3Get,
        mid_hasPrintingGet,
        mid_hasScreenBroadcastGet,
        mid_hasScreenPlaybackGet,
        mid_hasStreamingAudioGet,
        mid_hasStreamingVideoGet,
        mid_hasTLSGet,
        mid_hasVideoEncoderGet,
        mid_isDebuggerGet,
        mid_languageGet,
        mid_localFileReadDisableGet,
        mid_manufacturerGet,
        mid_osGet,
        mid_pixelAspectRatioGet,
        mid_playerTypeGet,
        mid_screenColorGet,
        mid_screenDPIGet,
        mid_screenResolutionXGet,
        mid_screenResolutionYGet,
        mid_serverStringGet,
        mid_versionGet,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_system::Capabilities SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_system::Capabilities ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_system::Capabilities;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_system::CapabilitiesTI; }
    Capabilities(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_system::Capabilities & GetSelf();
    void getOSName(Scaleform::GFx::ASString &);
public:
    bool avHardwareDisableGet();
    void avHardwareDisableGet(bool &);
    bool hasAccessibilityGet();
    void hasAccessibilityGet(bool &);
    bool hasAudioGet();
    void hasAudioGet(bool &);
    bool hasAudioEncoderGet();
    void hasAudioEncoderGet(bool &);
    bool hasEmbeddedVideoGet();
    void hasEmbeddedVideoGet(bool &);
    bool hasIMEGet();
    void hasIMEGet(bool &);
    bool hasMP3Get();
    void hasMP3Get(bool &);
    bool hasPrintingGet();
    void hasPrintingGet(bool &);
    bool hasScreenBroadcastGet();
    void hasScreenBroadcastGet(bool &);
    bool hasScreenPlaybackGet();
    void hasScreenPlaybackGet(bool &);
    bool hasStreamingAudioGet();
    void hasStreamingAudioGet(bool &);
    bool hasStreamingVideoGet();
    void hasStreamingVideoGet(bool &);
    bool hasTLSGet();
    void hasTLSGet(bool &);
    bool hasVideoEncoderGet();
    void hasVideoEncoderGet(bool &);
    bool isDebuggerGet();
    void isDebuggerGet(bool &);
    Scaleform::GFx::ASString languageGet();
    void languageGet(Scaleform::GFx::ASString &);
    bool localFileReadDisableGet();
    void localFileReadDisableGet(bool &);
    Scaleform::GFx::ASString manufacturerGet();
    void manufacturerGet(Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString osGet();
    void osGet(Scaleform::GFx::ASString &);
    double pixelAspectRatioGet();
    void pixelAspectRatioGet(double &);
    Scaleform::GFx::ASString playerTypeGet();
    void playerTypeGet(Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString screenColorGet();
    void screenColorGet(Scaleform::GFx::ASString &);
    double screenDPIGet();
    void screenDPIGet(double &);
    double screenResolutionXGet();
    void screenResolutionXGet(double &);
    double screenResolutionYGet();
    void screenResolutionYGet(double &);
    Scaleform::GFx::ASString serverStringGet();
    void serverStringGet(Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString versionGet();
    void versionGet(Scaleform::GFx::ASString &);
};

}  // namespace fl_system

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
