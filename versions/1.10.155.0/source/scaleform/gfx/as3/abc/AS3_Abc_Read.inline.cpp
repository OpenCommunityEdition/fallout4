// The inline functions and templates of headers that the original's compiler wrote out for AS3_Abc_Read.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class __declspec(dllexport) HasCode; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class __declspec(dllexport) Instance; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class __declspec(dllexport) MethodInfo; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class __declspec(dllexport) StringView; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class __declspec(dllexport) TraitInfo; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class __declspec(dllexport) ValueDetail; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class __declspec(dllexport) Multiname; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class __declspec(dllexport) ClassInfo; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class __declspec(dllexport) MethodBodyInfo; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class __declspec(dllexport) Reader; } } } }

#include <new>
#include "scaleform/gfx/as3/abc/as3_abc.h"
#include "scaleform/gfx/as3/abc/as3_abc_constpool.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template long Scaleform::GFx::AS3::Abc::ReadS32<unsigned char>(unsigned char const *&);
template unsigned long Scaleform::GFx::AS3::Abc::ReadU32<unsigned char>(unsigned char const *&);
template Scaleform::ArrayBase<Scaleform::ArrayData<int, Scaleform::AllocatorLH_POD<int, 338>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<unsigned int, Scaleform::AllocatorLH_POD<unsigned int, 338>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, 338>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ValueDetail, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail, 338>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayData<int, Scaleform::AllocatorLH_POD<int, 338>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<unsigned int, Scaleform::AllocatorLH_POD<unsigned int, 338>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, 338>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ValueDetail, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail, 338>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<int, Scaleform::AllocatorLH_POD<int, 338>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<unsigned int, Scaleform::AllocatorLH_POD<unsigned int, 338>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, 338>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::ValueDetail, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail, 338>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, 338, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::ArrayLH<Scaleform::GFx::AS3::Abc::ValueDetail, 338, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::ArrayLH_POD<int, 338, Scaleform::ArrayDefaultPolicy>::ArrayLH_POD();
template Scaleform::ArrayLH_POD<unsigned int, 338, Scaleform::ArrayDefaultPolicy>::ArrayLH_POD();
template Scaleform::GFx::AS3::Abc::MetadataInfo::Item & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, 338>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::GFx::AS3::Abc::ClassInfo *& Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ClassInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ClassInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::At(unsigned __int64);
template Scaleform::GFx::AS3::Abc::MetadataInfo *& Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MetadataInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MetadataInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::At(unsigned __int64);
template Scaleform::GFx::AS3::Abc::MethodBodyInfo *& Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::At(unsigned __int64);
template Scaleform::GFx::AS3::Abc::MethodInfo *& Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MethodInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::At(unsigned __int64);
template Scaleform::GFx::AS3::Abc::ScriptInfo *& Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ScriptInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ScriptInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::At(unsigned __int64);
template Scaleform::GFx::AS3::Abc::TraitInfo *& Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::TraitInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::TraitInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::At(unsigned __int64);
template Scaleform::GFx::AS3::Abc::MetadataInfo::Item & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, 338>, Scaleform::ArrayDefaultPolicy>>::At(unsigned __int64);
template Scaleform::GFx::AS3::Abc::NamespaceSetInfo & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, 339>, Scaleform::ArrayDefaultPolicy>>::At(unsigned __int64);
template Scaleform::GFx::AS3::Abc::ClassInfo *& Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ClassInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ClassInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::Back();
template Scaleform::GFx::AS3::Abc::MetadataInfo *& Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MetadataInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MetadataInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::Back();
template Scaleform::GFx::AS3::Abc::MethodBodyInfo *& Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::Back();
template Scaleform::GFx::AS3::Abc::MethodInfo *& Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MethodInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::Back();
template Scaleform::GFx::AS3::Abc::ScriptInfo *& Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ScriptInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ScriptInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::Back();
template Scaleform::GFx::AS3::Abc::TraitInfo *& Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::TraitInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::TraitInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::Back();
template Scaleform::GFx::AS3::Abc::MetadataInfo::Item & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, 338>, Scaleform::ArrayDefaultPolicy>>::Back();
template Scaleform::GFx::AS3::Abc::NamespaceSetInfo & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, 339>, Scaleform::ArrayDefaultPolicy>>::Back();
template void Scaleform::ConstructorMov<Scaleform::GFx::AS3::Abc::MetadataInfo::Item>::Construct(void *, Scaleform::GFx::AS3::Abc::MetadataInfo::Item const &);
template void Scaleform::ConstructorMov<Scaleform::GFx::AS3::Abc::ValueDetail>::Construct(void *, Scaleform::GFx::AS3::Abc::ValueDetail const &);
template void Scaleform::ConstructorPOD<int>::Construct(void *, int const &);
template void Scaleform::ConstructorPOD<unsigned int>::Construct(void *, unsigned int const &);
template void Scaleform::ConstructorMov<Scaleform::GFx::AS3::Abc::MetadataInfo::Item>::Destruct(Scaleform::GFx::AS3::Abc::MetadataInfo::Item *);
template void Scaleform::ConstructorMov<Scaleform::GFx::AS3::Abc::ValueDetail>::Destruct(Scaleform::GFx::AS3::Abc::ValueDetail *);
template void Scaleform::ConstructorPOD<int>::Destruct(int *);
template void Scaleform::ConstructorPOD<unsigned int>::Destruct(unsigned int *);
template unsigned __int64 Scaleform::ArrayDataBase<int, Scaleform::AllocatorLH_POD<int, 338>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<unsigned int, Scaleform::AllocatorLH_POD<unsigned int, 338>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<long, Scaleform::AllocatorLH_POD<long, 338>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, 338>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::ValueDetail, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail, 338>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template struct Emit<Scaleform::ArrayLH_POD<long, 338, Scaleform::ArrayDefaultPolicy> & (Scaleform::GFx::AS3::Abc::HasTraits::*)(), &Scaleform::GFx::AS3::Abc::HasTraits::GetObjectTraits>;
template bool Scaleform::ConstructorMov<Scaleform::GFx::AS3::Abc::MetadataInfo::Item>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::GFx::AS3::Abc::ValueDetail>::IsMovable();
template bool Scaleform::ConstructorPOD<int>::IsMovable();
template bool Scaleform::ConstructorPOD<unsigned int>::IsMovable();
template void Scaleform::ArrayBase<Scaleform::ArrayData<long, Scaleform::AllocatorLH_POD<long, 338>, Scaleform::ArrayDefaultPolicy>>::PopBack(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ClassInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ClassInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::PopBack(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MetadataInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MetadataInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::PopBack(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::PopBack(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MethodInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::PopBack(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ScriptInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ScriptInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::PopBack(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::TraitInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::TraitInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::PopBack(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<int, Scaleform::AllocatorLH_POD<int, 338>, Scaleform::ArrayDefaultPolicy>>::PushBack(int const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<unsigned int, Scaleform::AllocatorLH_POD<unsigned int, 338>, Scaleform::ArrayDefaultPolicy>>::PushBack(unsigned int const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<long, Scaleform::AllocatorLH_POD<long, 338>, Scaleform::ArrayDefaultPolicy>>::PushBack(long const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<long, Scaleform::AllocatorLH_POD<long, 339>, Scaleform::ArrayDefaultPolicy>>::PushBack(long const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<unsigned long, Scaleform::AllocatorLH_POD<unsigned long, 339>, Scaleform::ArrayDefaultPolicy>>::PushBack(unsigned long const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ClassInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ClassInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::GFx::AS3::Abc::ClassInfo *const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MetadataInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MetadataInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::GFx::AS3::Abc::MetadataInfo *const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::GFx::AS3::Abc::MethodBodyInfo *const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MethodInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::GFx::AS3::Abc::MethodInfo *const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ScriptInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ScriptInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::GFx::AS3::Abc::ScriptInfo *const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::TraitInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::TraitInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::GFx::AS3::Abc::TraitInfo *const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::Multiname, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::Multiname, 339>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::GFx::AS3::Abc::Multiname const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::NamespaceInfo, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::NamespaceInfo, 339>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::GFx::AS3::Abc::NamespaceInfo const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, 339>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::GFx::AS3::Abc::NamespaceSetInfo const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::StringView, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::StringView, 339>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::GFx::AS3::Abc::StringView const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ValueDetail, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail, 338>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::GFx::AS3::Abc::ValueDetail const &);
template void Scaleform::ArrayData<int, Scaleform::AllocatorLH_POD<int, 338>, Scaleform::ArrayDefaultPolicy>::PushBack(int const &);
template void Scaleform::ArrayData<unsigned int, Scaleform::AllocatorLH_POD<unsigned int, 338>, Scaleform::ArrayDefaultPolicy>::PushBack(unsigned int const &);
template void Scaleform::ArrayData<long, Scaleform::AllocatorLH_POD<long, 338>, Scaleform::ArrayDefaultPolicy>::PushBack(long const &);
template void Scaleform::ArrayData<long, Scaleform::AllocatorLH_POD<long, 339>, Scaleform::ArrayDefaultPolicy>::PushBack(long const &);
template void Scaleform::ArrayData<unsigned long, Scaleform::AllocatorLH_POD<unsigned long, 339>, Scaleform::ArrayDefaultPolicy>::PushBack(unsigned long const &);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ClassInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ClassInfo *, 338>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::GFx::AS3::Abc::ClassInfo *const &);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MetadataInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MetadataInfo *, 338>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::GFx::AS3::Abc::MetadataInfo *const &);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, 338>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::GFx::AS3::Abc::MethodBodyInfo *const &);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MethodInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodInfo *, 338>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::GFx::AS3::Abc::MethodInfo *const &);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ScriptInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ScriptInfo *, 338>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::GFx::AS3::Abc::ScriptInfo *const &);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::TraitInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::TraitInfo *, 338>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::GFx::AS3::Abc::TraitInfo *const &);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, 338>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::GFx::AS3::Abc::MetadataInfo::Item const &);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::Multiname, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::Multiname, 339>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::GFx::AS3::Abc::Multiname const &);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::NamespaceInfo, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::NamespaceInfo, 339>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::GFx::AS3::Abc::NamespaceInfo const &);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, 339>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::GFx::AS3::Abc::NamespaceSetInfo const &);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::StringView, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::StringView, 339>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::GFx::AS3::Abc::StringView const &);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ValueDetail, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail, 338>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::GFx::AS3::Abc::ValueDetail const &);
template Scaleform::GFx::AS3::Abc::MetadataInfo::Item & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, 338>, Scaleform::ArrayDefaultPolicy>>::PushDefault();
template void Scaleform::ArrayBase<Scaleform::ArrayData<int, Scaleform::AllocatorLH_POD<int, 338>, Scaleform::ArrayDefaultPolicy>>::Reserve(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<unsigned int, Scaleform::AllocatorLH_POD<unsigned int, 338>, Scaleform::ArrayDefaultPolicy>>::Reserve(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<long, Scaleform::AllocatorLH_POD<long, 338>, Scaleform::ArrayDefaultPolicy>>::Reserve(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<long, Scaleform::AllocatorLH_POD<long, 339>, Scaleform::ArrayDefaultPolicy>>::Reserve(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<unsigned long, Scaleform::AllocatorLH_POD<unsigned long, 339>, Scaleform::ArrayDefaultPolicy>>::Reserve(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ClassInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ClassInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::Reserve(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MetadataInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MetadataInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::Reserve(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::Reserve(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MethodInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::Reserve(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ScriptInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ScriptInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::Reserve(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::TraitInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::TraitInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::Reserve(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo, 338>, Scaleform::ArrayDefaultPolicy>>::Reserve(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, 338>, Scaleform::ArrayDefaultPolicy>>::Reserve(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::Multiname, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::Multiname, 339>, Scaleform::ArrayDefaultPolicy>>::Reserve(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::NamespaceInfo, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::NamespaceInfo, 339>, Scaleform::ArrayDefaultPolicy>>::Reserve(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, 339>, Scaleform::ArrayDefaultPolicy>>::Reserve(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::StringView, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::StringView, 339>, Scaleform::ArrayDefaultPolicy>>::Reserve(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ValueDetail, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail, 338>, Scaleform::ArrayDefaultPolicy>>::Reserve(unsigned __int64);
template void Scaleform::ArrayData<int, Scaleform::AllocatorLH_POD<int, 338>, Scaleform::ArrayDefaultPolicy>::Reserve(unsigned __int64);
template void Scaleform::ArrayData<unsigned int, Scaleform::AllocatorLH_POD<unsigned int, 338>, Scaleform::ArrayDefaultPolicy>::Reserve(unsigned __int64);
template void Scaleform::ArrayData<long, Scaleform::AllocatorLH_POD<long, 338>, Scaleform::ArrayDefaultPolicy>::Reserve(unsigned __int64);
template void Scaleform::ArrayData<long, Scaleform::AllocatorLH_POD<long, 339>, Scaleform::ArrayDefaultPolicy>::Reserve(unsigned __int64);
template void Scaleform::ArrayData<unsigned long, Scaleform::AllocatorLH_POD<unsigned long, 339>, Scaleform::ArrayDefaultPolicy>::Reserve(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ClassInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ClassInfo *, 338>, Scaleform::ArrayDefaultPolicy>::Reserve(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MetadataInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MetadataInfo *, 338>, Scaleform::ArrayDefaultPolicy>::Reserve(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, 338>, Scaleform::ArrayDefaultPolicy>::Reserve(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MethodInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodInfo *, 338>, Scaleform::ArrayDefaultPolicy>::Reserve(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ScriptInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ScriptInfo *, 338>, Scaleform::ArrayDefaultPolicy>::Reserve(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::TraitInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::TraitInfo *, 338>, Scaleform::ArrayDefaultPolicy>::Reserve(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo, 338>, Scaleform::ArrayDefaultPolicy>::Reserve(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, 338>, Scaleform::ArrayDefaultPolicy>::Reserve(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::Multiname, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::Multiname, 339>, Scaleform::ArrayDefaultPolicy>::Reserve(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::NamespaceInfo, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::NamespaceInfo, 339>, Scaleform::ArrayDefaultPolicy>::Reserve(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, 339>, Scaleform::ArrayDefaultPolicy>::Reserve(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::StringView, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::StringView, 339>, Scaleform::ArrayDefaultPolicy>::Reserve(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ValueDetail, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail, 338>, Scaleform::ArrayDefaultPolicy>::Reserve(unsigned __int64);
template void Scaleform::ArrayDataBase<int, Scaleform::AllocatorLH_POD<int, 338>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<unsigned int, Scaleform::AllocatorLH_POD<unsigned int, 338>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<long, Scaleform::AllocatorLH_POD<long, 338>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, 338>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::ValueDetail, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail, 338>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayData<long, Scaleform::AllocatorLH_POD<long, 338>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<int, Scaleform::AllocatorLH_POD<int, 338>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<unsigned int, Scaleform::AllocatorLH_POD<unsigned int, 338>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<long, Scaleform::AllocatorLH_POD<long, 338>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, 338>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::ValueDetail, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail, 338>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) Scaleform::GFx::AS3::Abc::MetadataInfo::Item(); }
void EmitCall2(void *p) { ::new (p) Scaleform::GFx::AS3::Abc::TraitInfo::MetaInfo(); }
#pragma inline_depth()
