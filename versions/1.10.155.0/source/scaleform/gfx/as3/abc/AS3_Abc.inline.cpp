// The inline functions and templates of headers that the original's compiler wrote out for AS3_Abc.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class __declspec(dllexport) Code; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class __declspec(dllexport) HasTraits; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class __declspec(dllexport) NamespaceInfo; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class __declspec(dllexport) StringView; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class __declspec(dllexport) ClassTable; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class __declspec(dllexport) ConstPool; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class __declspec(dllexport) MetadataTable; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class __declspec(dllexport) MethodBodyTable; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class __declspec(dllexport) MethodTable; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class __declspec(dllexport) ScriptTable; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class __declspec(dllexport) TraitTable; } } } }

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

template struct Emit<int (*)(const unsigned char *&), &Scaleform::GFx::AS3::Abc::Read8<unsigned char>>;
template Scaleform::ArrayBase<Scaleform::ArrayData<long, Scaleform::AllocatorLH_POD<long, 338>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayData<long, Scaleform::AllocatorLH_POD<long, 338>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<long, Scaleform::AllocatorLH_POD<long, 338>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayLH_POD<long, 338, Scaleform::ArrayDefaultPolicy>::ArrayLH_POD();
template Scaleform::GFx::AS3::Abc::MethodBodyInfo *& Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template void * Scaleform::AllocatorBaseLH<339>::Alloc(void const *, unsigned __int64, char const *, unsigned int);
template void Scaleform::ArrayBase<Scaleform::ArrayData<long, Scaleform::AllocatorLH_POD<long, 339>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ArrayBase<Scaleform::ArrayData<unsigned long, Scaleform::AllocatorLH_POD<unsigned long, 339>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ClassInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ClassInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MetadataInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MetadataInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MethodInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ScriptInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ScriptInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::TraitInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::TraitInfo *, 338>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::Multiname, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::Multiname, 339>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::NamespaceInfo, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::NamespaceInfo, 339>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, 339>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::StringView, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::StringView, 339>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ConstructorMov<Scaleform::GFx::AS3::Abc::Multiname>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::GFx::AS3::Abc::Multiname>::Construct(void *, Scaleform::GFx::AS3::Abc::Multiname const &);
template void Scaleform::ConstructorMov<Scaleform::GFx::AS3::Abc::NamespaceInfo>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::GFx::AS3::Abc::NamespaceInfo>::Construct(void *, Scaleform::GFx::AS3::Abc::NamespaceInfo const &);
template void Scaleform::ConstructorMov<Scaleform::GFx::AS3::Abc::StringView>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::GFx::AS3::Abc::StringView>::Construct(void *, Scaleform::GFx::AS3::Abc::StringView const &);
template void Scaleform::ConstructorPOD<long>::Construct(void *, long const &);
template void Scaleform::ConstructorPOD<unsigned long>::Construct(void *, unsigned long const &);
template void Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::ClassInfo *>::Construct(void *, Scaleform::GFx::AS3::Abc::ClassInfo *const &);
template void Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::MetadataInfo *>::Construct(void *, Scaleform::GFx::AS3::Abc::MetadataInfo *const &);
template void Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::MethodBodyInfo *>::Construct(void *, Scaleform::GFx::AS3::Abc::MethodBodyInfo *const &);
template void Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::MethodInfo *>::Construct(void *, Scaleform::GFx::AS3::Abc::MethodInfo *const &);
template void Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::ScriptInfo *>::Construct(void *, Scaleform::GFx::AS3::Abc::ScriptInfo *const &);
template void Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::TraitInfo *>::Construct(void *, Scaleform::GFx::AS3::Abc::TraitInfo *const &);
template void Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::NamespaceSetInfo>::Construct(void *, Scaleform::GFx::AS3::Abc::NamespaceSetInfo const &);
template void Scaleform::ConstructorMov<Scaleform::GFx::AS3::Abc::Multiname>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::AS3::Abc::NamespaceInfo>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::AS3::Abc::StringView>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorPOD<long>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorPOD<unsigned long>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::ClassInfo *>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::MetadataInfo *>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::MethodBodyInfo *>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::MethodInfo *>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::ScriptInfo *>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::TraitInfo *>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::NamespaceSetInfo>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::AS3::Abc::Multiname>::Destruct(Scaleform::GFx::AS3::Abc::Multiname *);
template void Scaleform::ConstructorMov<Scaleform::GFx::AS3::Abc::NamespaceInfo>::Destruct(Scaleform::GFx::AS3::Abc::NamespaceInfo *);
template void Scaleform::ConstructorMov<Scaleform::GFx::AS3::Abc::StringView>::Destruct(Scaleform::GFx::AS3::Abc::StringView *);
template void Scaleform::ConstructorPOD<long>::Destruct(long *);
template void Scaleform::ConstructorPOD<unsigned long>::Destruct(unsigned long *);
template void Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::ClassInfo *>::Destruct(Scaleform::GFx::AS3::Abc::ClassInfo **);
template void Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::MetadataInfo *>::Destruct(Scaleform::GFx::AS3::Abc::MetadataInfo **);
template void Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::MethodBodyInfo *>::Destruct(Scaleform::GFx::AS3::Abc::MethodBodyInfo **);
template void Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::MethodInfo *>::Destruct(Scaleform::GFx::AS3::Abc::MethodInfo **);
template void Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::ScriptInfo *>::Destruct(Scaleform::GFx::AS3::Abc::ScriptInfo **);
template void Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::TraitInfo *>::Destruct(Scaleform::GFx::AS3::Abc::TraitInfo **);
template void Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::NamespaceSetInfo>::Destruct(Scaleform::GFx::AS3::Abc::NamespaceSetInfo *);
template unsigned __int64 Scaleform::ArrayDataBase<long, Scaleform::AllocatorLH_POD<long, 339>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<unsigned long, Scaleform::AllocatorLH_POD<unsigned long, 339>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::ClassInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ClassInfo *, 338>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::MetadataInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MetadataInfo *, 338>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, 338>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::MethodInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodInfo *, 338>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::ScriptInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ScriptInfo *, 338>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::TraitInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::TraitInfo *, 338>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::Multiname, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::Multiname, 339>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::NamespaceInfo, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::NamespaceInfo, 339>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, 339>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::StringView, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::StringView, 339>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template bool Scaleform::ConstructorMov<Scaleform::GFx::AS3::Abc::Multiname>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::GFx::AS3::Abc::NamespaceInfo>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::GFx::AS3::Abc::StringView>::IsMovable();
template bool Scaleform::ConstructorPOD<long>::IsMovable();
template bool Scaleform::ConstructorPOD<unsigned long>::IsMovable();
template bool Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::ClassInfo *>::IsMovable();
template bool Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::MetadataInfo *>::IsMovable();
template bool Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::MethodBodyInfo *>::IsMovable();
template bool Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::MethodInfo *>::IsMovable();
template bool Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::ScriptInfo *>::IsMovable();
template bool Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::TraitInfo *>::IsMovable();
template bool Scaleform::ConstructorPOD<Scaleform::GFx::AS3::Abc::NamespaceSetInfo>::IsMovable();
template void * Scaleform::AllocatorBaseLH<339>::Realloc(void *, unsigned __int64, char const *, unsigned int);
template void Scaleform::ArrayDataBase<long, Scaleform::AllocatorLH_POD<long, 339>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<unsigned long, Scaleform::AllocatorLH_POD<unsigned long, 339>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::ClassInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ClassInfo *, 338>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::MetadataInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MetadataInfo *, 338>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, 338>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::MethodInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodInfo *, 338>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::ScriptInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ScriptInfo *, 338>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::TraitInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::TraitInfo *, 338>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::Multiname, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::Multiname, 339>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::NamespaceInfo, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::NamespaceInfo, 339>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, 339>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::StringView, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::StringView, 339>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayData<long, Scaleform::AllocatorLH_POD<long, 339>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayData<unsigned long, Scaleform::AllocatorLH_POD<unsigned long, 339>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ClassInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ClassInfo *, 338>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MetadataInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MetadataInfo *, 338>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, 338>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MethodInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodInfo *, 338>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ScriptInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ScriptInfo *, 338>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::TraitInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::TraitInfo *, 338>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::Multiname, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::Multiname, 339>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::NamespaceInfo, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::NamespaceInfo, 339>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, 339>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::StringView, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::StringView, 339>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<long, Scaleform::AllocatorLH_POD<long, 339>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<unsigned long, Scaleform::AllocatorLH_POD<unsigned long, 339>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::ClassInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ClassInfo *, 338>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::MetadataInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MetadataInfo *, 338>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, 338>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::MethodInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodInfo *, 338>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::ScriptInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ScriptInfo *, 338>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::TraitInfo *, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::TraitInfo *, 338>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::Multiname, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::Multiname, 339>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::NamespaceInfo, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::NamespaceInfo, 339>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, 339>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::StringView, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::StringView, 339>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
