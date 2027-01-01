// The inline functions and templates of headers that the original's compiler wrote out for AS3_Obj_Media_All.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_media { class __declspec(dllexport) SoundLoaderContext; } } } } }

#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_stringmanager.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/media/as3_obj_media_id3info.h"
#include "scaleform/gfx/as3/obj/media/as3_obj_media_sound.h"
#include "scaleform/gfx/as3/obj/media/as3_obj_media_soundchannel.h"
#include "scaleform/gfx/as3/obj/media/as3_obj_media_soundloadercontext.h"
#include "scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_refcount.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_media::ID3Info>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_media::ID3Info>);
template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_media::Sound>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_media::Sound>);
template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel>);
template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext>);
template Scaleform::GFx::AS3::Value & Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform>);
template void Scaleform::GFx::AS3::Value::AssignUnsafe<Scaleform::GFx::AS3::Instances::fl_media::ID3Info>(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info> const &);
template void Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext *, Scaleform::GFx::AS3::Value>(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext *&, Scaleform::GFx::AS3::Value const &);
template void Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info>>(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info> const &);
template Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext * Scaleform::GFx::AS3::DefaultValue<Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext *>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info> Scaleform::GFx::AS3::DefaultValue<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info>>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext * Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_media::Sound, 7, 1, Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext *>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Instances::fl_net::URLRequest * Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_media::Sound, 7, 0, Scaleform::GFx::AS3::Instances::fl_net::URLRequest *>(Scaleform::GFx::AS3::StringManager &);
template long Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_media::Sound, 8, 1, long>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Instances::fl_media::SoundTransform * Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_media::Sound, 8, 2, Scaleform::GFx::AS3::Instances::fl_media::SoundTransform *>(Scaleform::GFx::AS3::StringManager &);
template Scaleform::GFx::AS3::Instances::fl_media::SoundTransform * Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel, 4, 0, Scaleform::GFx::AS3::Instances::fl_media::SoundTransform *>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform, 1, 0, double>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform, 3, 0, double>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform, 5, 0, double>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform, 7, 0, double>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform, 9, 0, double>(Scaleform::GFx::AS3::StringManager &);
template double Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform, 11, 0, double>(Scaleform::GFx::AS3::StringManager &);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_media::ID3Info>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_media::ID3Info>);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_media::Sound>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_media::Sound>);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel>);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext>);
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform>);
template void Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext *>(Scaleform::GFx::AS3::VM &, unsigned int, Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext *&, unsigned int, Scaleform::GFx::AS3::Value const *);
template Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext *>::Coerce(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext *&, Scaleform::GFx::AS3::Value const &);
template Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info>, Scaleform::GFx::AS3::Value>::ConvertUnsafe(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info>);
template Scaleform::GFx::AS3::DefArgs2<Scaleform::GFx::AS3::Instances::fl_net::URLRequest *, Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext *>::DefArgs2(Scaleform::GFx::AS3::Instances::fl_net::URLRequest *, Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext *);
template Scaleform::GFx::AS3::DefArgs3<double, long, Scaleform::GFx::AS3::Instances::fl_media::SoundTransform *>::DefArgs3(double, long, Scaleform::GFx::AS3::Instances::fl_media::SoundTransform *);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_media::ID3Info>::Pickable(Scaleform::GFx::AS3::Instances::fl_media::ID3Info *);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_media::Sound>::Pickable(Scaleform::GFx::AS3::Instances::fl_media::Sound *);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel>::Pickable(Scaleform::GFx::AS3::Instances::fl_media::SoundChannel *);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext>::Pickable(Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext *);
template Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform>::Pickable(Scaleform::GFx::AS3::Instances::fl_media::SoundTransform *);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info>::SPtr(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info> const &);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info>::SPtr(Scaleform::GFx::AS3::Instances::fl_media::ID3Info *);
template Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info>>::UnboxArgV0(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &);
template Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value, double>::UnboxArgV1(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs1<double> const &);
template Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Instances::fl_net::URLRequest *, Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext *>::UnboxArgV2(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs2<Scaleform::GFx::AS3::Instances::fl_net::URLRequest *, Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext *> const &);
template Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value, double, long>::UnboxArgV2(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs2<double, long> const &);
template Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value, double, long, Scaleform::GFx::AS3::Instances::fl_media::SoundTransform *>::UnboxArgV3(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *, Scaleform::GFx::AS3::DefArgs3<double, long, Scaleform::GFx::AS3::Instances::fl_media::SoundTransform *> const &);
template Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info>::~SPtr();
template Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info>>::~UnboxArgV0();
template Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value, double>::~UnboxArgV1();
template Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Instances::fl_net::URLRequest *, Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext *>::~UnboxArgV2();
template Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value, double, long>::~UnboxArgV2();
template Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value, double, long, Scaleform::GFx::AS3::Instances::fl_media::SoundTransform *>::~UnboxArgV3();
template void Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info>::AddRef() const;
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::Sound, 1, long>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::Sound, 2, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info>>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::Sound, 3, bool>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::Sound, 4, double>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::Sound, 5, Scaleform::GFx::ASString>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::Sound, 6, Scaleform::GFx::AS3::Value const>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::Sound, 0, unsigned long>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel, 1, double>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel, 2, double>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel, 3, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform>>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel, 5, Scaleform::GFx::AS3::Value const>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel, 0, double>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform, 2, double>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform, 4, double>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform, 6, double>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform, 8, double>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform, 10, double>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform, 0, double>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel, 4, Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Instances::fl_media::SoundTransform *>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform, 1, Scaleform::GFx::AS3::Value const, double>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform, 3, Scaleform::GFx::AS3::Value const, double>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform, 5, Scaleform::GFx::AS3::Value const, double>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform, 7, Scaleform::GFx::AS3::Value const, double>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform, 9, Scaleform::GFx::AS3::Value const, double>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform, 11, Scaleform::GFx::AS3::Value const, double>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template void Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_media::Sound, 7, Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Instances::fl_net::URLRequest *, Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext *>::Func(Scaleform::GFx::AS3::ThunkInfo const &, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value const &, Scaleform::GFx::AS3::Value &, unsigned int, Scaleform::GFx::AS3::Value const *);
template Scaleform::GFx::AS3::Instances::fl_media::ID3Info * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_media::ID3Info>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_media::Sound * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_media::Sound>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_media::SoundChannel * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_media::SoundTransform * Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform>::GetPtr() const;
template Scaleform::GFx::AS3::Instances::fl_media::ID3Info * Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info>::GetPtr() const;
template Scaleform::GFx::AS3::StringManager & Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info>>::GetStringManager() const;
template Scaleform::GFx::AS3::VM & Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info>>::GetVM() const;
template struct Emit<Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_media::ID3Info> (*)(Scaleform::GFx::AS3::InstanceTraits::fl_media::ID3Info &), &Scaleform::GFx::AS3::InstanceTraits::fl_media::ID3Info::MakeInstance>;
template void Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info>::Release();
