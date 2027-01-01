// The inline functions and templates of headers that the original's compiler wrote out for DirectXTexWIC.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <ocidl.h>
#include <windows.h>
#include "bsgraphics/win32/directxtex/scoped.h"

template ScopedObject<IPropertyBag2>::ScopedObject(IPropertyBag2 *);
template ScopedObject<IStream>::ScopedObject(IStream *);
template ScopedObject<IPropertyBag2>::~ScopedObject<IPropertyBag2>();
template ScopedObject<IStream>::~ScopedObject<IStream>();
template IPropertyBag2 * ScopedObject<IPropertyBag2>::operator->();
template IStream * ScopedObject<IStream>::operator->();
template IPropertyBag2 ** ScopedObject<IPropertyBag2>::operator&();
template IStream ** ScopedObject<IStream>::operator&();
template IPropertyBag2 * ScopedObject<IPropertyBag2>::Get() const;
template IStream * ScopedObject<IStream>::Get() const;
template void ScopedObject<IPropertyBag2>::Reset(IPropertyBag2 *);
