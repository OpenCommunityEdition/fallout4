// The inline functions and templates of headers that the original's compiler wrote out for Render_MatrixPool.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { namespace MatrixPoolImpl { class __declspec(dllexport) MatrixPool; } } }

#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_matrixpool.h"
#include "scaleform/render/render_matrixpool.local.h"

template Scaleform::List<Scaleform::Render::MatrixPoolImpl::DataPage, Scaleform::Render::MatrixPoolImpl::DataPage>::List<Scaleform::Render::MatrixPoolImpl::DataPage, Scaleform::Render::MatrixPoolImpl::DataPage>();
template Scaleform::List<Scaleform::Render::MatrixPoolImpl::HandlePage, Scaleform::Render::MatrixPoolImpl::HandlePageBase>::List<Scaleform::Render::MatrixPoolImpl::HandlePage, Scaleform::Render::MatrixPoolImpl::HandlePageBase>();
template Scaleform::RefCountBase<Scaleform::Render::MatrixPoolImpl::MatrixPool, 73>::RefCountBase<Scaleform::Render::MatrixPoolImpl::MatrixPool, 73>();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 73>::RefCountBaseStatImpl<Scaleform::RefCountImpl, 73>();
template Scaleform::RefCountBase<Scaleform::Render::MatrixPoolImpl::MatrixPool, 73>::~RefCountBase<Scaleform::Render::MatrixPoolImpl::MatrixPool, 73>();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 73>::~RefCountBaseStatImpl<Scaleform::RefCountImpl, 73>();
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 73>::operator delete(void *);
template Scaleform::Render::MatrixPoolImpl::DataPage * Scaleform::List<Scaleform::Render::MatrixPoolImpl::DataPage, Scaleform::Render::MatrixPoolImpl::DataPage>::GetFirst();
template Scaleform::Render::MatrixPoolImpl::HandlePage * Scaleform::List<Scaleform::Render::MatrixPoolImpl::HandlePage, Scaleform::Render::MatrixPoolImpl::HandlePageBase>::GetFirst();
template Scaleform::Render::MatrixPoolImpl::DataPage * Scaleform::List<Scaleform::Render::MatrixPoolImpl::DataPage, Scaleform::Render::MatrixPoolImpl::DataPage>::GetLast();
template bool Scaleform::List<Scaleform::Render::MatrixPoolImpl::DataPage, Scaleform::Render::MatrixPoolImpl::DataPage>::IsEmpty() const;
template bool Scaleform::List<Scaleform::Render::MatrixPoolImpl::HandlePage, Scaleform::Render::MatrixPoolImpl::HandlePageBase>::IsEmpty() const;
template bool Scaleform::List<Scaleform::Render::MatrixPoolImpl::DataPage, Scaleform::Render::MatrixPoolImpl::DataPage>::IsNull(Scaleform::Render::MatrixPoolImpl::DataPage const *) const;
template void Scaleform::List<Scaleform::Render::MatrixPoolImpl::DataPage, Scaleform::Render::MatrixPoolImpl::DataPage>::PushBack(Scaleform::Render::MatrixPoolImpl::DataPage *);
template void Scaleform::List<Scaleform::Render::MatrixPoolImpl::HandlePage, Scaleform::Render::MatrixPoolImpl::HandlePageBase>::PushBack(Scaleform::Render::MatrixPoolImpl::HandlePage *);
template void Scaleform::List<Scaleform::Render::MatrixPoolImpl::HandlePage, Scaleform::Render::MatrixPoolImpl::HandlePageBase>::PushFront(Scaleform::Render::MatrixPoolImpl::HandlePage *);
template void Scaleform::ListNode<Scaleform::Render::MatrixPoolImpl::DataPage>::RemoveNode();
template void Scaleform::ListNode<Scaleform::Render::MatrixPoolImpl::HandlePageBase>::RemoveNode();
