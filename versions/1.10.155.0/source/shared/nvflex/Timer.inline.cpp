// The inline functions and templates of headers that the original's compiler wrote out for Timer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <list>
#include <map>
#include <utility>
#include <vector>
#include <xmemory0>
#include <xstddef>
#include <xtree>
#include <xutility>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"

template std::pair<char const **, char const **>::pair(char const **&, char const **&, void **);
template std::pair<char const **, char const **>::pair(std::pair<char const **, char const **> &&, void **);
template char const ** std::_Allocate<char const *>(unsigned __int64, char const **);
template void std::_Destroy_range<std::_Wrap_alloc<std::allocator<char const *>>>(char const **, char const **, std::_Wrap_alloc<std::allocator<char const *>> &);
template void std::_Destroy_range<std::_Wrap_alloc<std::allocator<char const *>>>(char const **, char const **, std::_Wrap_alloc<std::allocator<char const *>> &, std::_Scalar_ptr_iterator_tag);
template __int64 * std::_Dist_type<char const **>(char const **);
template char && std::_Move<char &>(char &);
template char const *&& std::_Move<char const *&>(char const *&);
template char const ** std::_Move_backward<char const **, char const **>(char const **, char const **, char const **);
template char const ** std::_Move_backward<char const **, char const **>(char const **, char const **, char const **, std::_Scalar_ptr_iterator_tag);
template std::_Scalar_ptr_iterator_tag std::_Ptr_cat<char const *, char const *>(char const **, char const **);
template char const ** std::vector<char const *, std::allocator<char const *>>::_Umove<char const **>(char const **, char const **, char const **);
template char const ** std::_Uninit_move<char const *, char const *, char const *>(char const **, char const **, char const **, std::_Wrap_alloc<std::allocator<char const *>> &, char const **, std::_Scalar_ptr_iterator_tag);
template char const ** std::_Uninitialized_move<char const **, char const **, std::_Wrap_alloc<std::allocator<char const *>>>(char const **, char const **, char const **, std::_Wrap_alloc<std::allocator<char const *>> &);
template char const ** std::_Val_type<char const **>(char const **);
template char const *const * std::addressof<char const *const>(char const *const &);
template void std::_Wrap_alloc<std::allocator<char const *>>::construct<char const *, char const *&>(char const **, char const *&);
template void std::allocator<char const *>::construct<char const *, char const *&>(char const **, char const *&);
template void std::allocator_traits<std::allocator<char const *>>::construct<char const *, char const *&>(std::allocator<char const *> &, char const **, char const *&);
template void std::_Wrap_alloc<std::allocator<char const *>>::construct<char const *, char const *const &>(char const **, char const *const &);
template void std::allocator_traits<std::allocator<char const *>>::construct<char const *, char const *const &>(std::allocator<char const *> &, char const **, char const *const &);
template char const **& std::forward<char const **&>(char const **&);
template char const *& std::forward<char const *&>(char const *&);
template char const **&& std::forward<char const **>(char const **&);
template void std::iter_swap<char const **, char const **>(char const **, char const **);
template void std::swap<char>(char &, char &);
template void std::swap<char const *>(char const *&, char const *&);
template std::_List_val<std::_List_simple_types<std::pair<double, double>>>::_List_val();
template std::_Tree<std::_Tmap_traits<char const *, double, std::less<char const *>, std::allocator<std::pair<char const *const, double>>, 0>>::_Tree(std::less<char const *> const &, std::allocator<std::pair<char const *const, double>> const &);
template std::_Tree<std::_Tmap_traits<char const *, std::pair<long, double>, std::less<char const *>, std::allocator<std::pair<char const *const, std::pair<long, double>>>, 0>>::_Tree(std::less<char const *> const &, std::allocator<std::pair<char const *const, std::pair<long, double>>> const &);
template std::_Tree_alloc<0, std::_Tree_base_types<std::pair<char const *const, double>, std::allocator<std::pair<char const *const, double>>>>::_Tree_alloc(std::allocator<std::pair<char const *const, double>> const &);
template std::_Tree_alloc<0, std::_Tree_base_types<std::pair<char const *const, std::pair<long, double>>, std::allocator<std::pair<char const *const, std::pair<long, double>>>>>::_Tree_alloc(std::allocator<std::pair<char const *const, std::pair<long, double>>> const &);
template std::_Tree_buy<std::pair<char const *const, double>, std::allocator<std::pair<char const *const, double>>>::_Tree_buy(std::allocator<std::pair<char const *const, double>> const &);
template std::_Tree_buy<std::pair<char const *const, std::pair<long, double>>, std::allocator<std::pair<char const *const, std::pair<long, double>>>>::_Tree_buy(std::allocator<std::pair<char const *const, std::pair<long, double>>> const &);
template std::_Tree_comp<0, std::_Tmap_traits<char const *, double, std::less<char const *>, std::allocator<std::pair<char const *const, double>>, 0>>::_Tree_comp(std::less<char const *> const &, std::allocator<std::pair<char const *const, double>> const &);
template std::_Tree_comp<0, std::_Tmap_traits<char const *, std::pair<long, double>, std::less<char const *>, std::allocator<std::pair<char const *const, std::pair<long, double>>>, 0>>::_Tree_comp(std::less<char const *> const &, std::allocator<std::pair<char const *const, std::pair<long, double>>> const &);
template std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, double>>>::_Tree_val();
template std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, std::pair<long, double>>>>::_Tree_val();
template std::_Vector_alloc<0, std::_Vec_base_types<char const *, std::allocator<char const *>>>::_Vector_alloc(std::allocator<char const *> const &);
template std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<char const *>>>::_Vector_const_iterator(char const **, std::_Container_base0 const *);
template std::_Vector_iterator<std::_Vector_val<std::_Simple_types<char const *>>>::_Vector_iterator(char const **, std::_Container_base0 const *);
template std::_Vector_val<std::_Simple_types<char const *>>::_Vector_val();
template std::_Wrap_alloc<std::allocator<char const *>>::_Wrap_alloc();
template std::allocator<char const *>::allocator();
template std::allocator<std::pair<double, double>>::allocator();
template std::allocator<std::pair<char const *const, double>>::allocator();
template std::allocator<std::pair<char const *const, std::pair<long, double>>>::allocator();
template std::map<char const *, double, std::less<char const *>, std::allocator<std::pair<char const *const, double>>>::map();
template std::map<char const *, std::pair<long, double>, std::less<char const *>, std::allocator<std::pair<char const *const, std::pair<long, double>>>>::map();
template std::vector<char const *, std::allocator<char const *>>::vector();
template std::_List_alloc<0, std::_List_base_types<std::pair<double, double>, std::allocator<std::pair<double, double>>>>::~_List_alloc();
template std::_List_buy<std::pair<double, double>, std::allocator<std::pair<double, double>>>::~_List_buy();
template std::_Tree<std::_Tmap_traits<char const *, double, std::less<char const *>, std::allocator<std::pair<char const *const, double>>, 0>>::~_Tree();
template std::_Tree<std::_Tmap_traits<char const *, std::pair<long, double>, std::less<char const *>, std::allocator<std::pair<char const *const, std::pair<long, double>>>, 0>>::~_Tree();
template std::_Tree_alloc<0, std::_Tree_base_types<std::pair<char const *const, double>, std::allocator<std::pair<char const *const, double>>>>::~_Tree_alloc();
template std::_Tree_alloc<0, std::_Tree_base_types<std::pair<char const *const, std::pair<long, double>>, std::allocator<std::pair<char const *const, std::pair<long, double>>>>>::~_Tree_alloc();
template std::_Tree_buy<std::pair<char const *const, double>, std::allocator<std::pair<char const *const, double>>>::~_Tree_buy();
template std::_Tree_buy<std::pair<char const *const, std::pair<long, double>>, std::allocator<std::pair<char const *const, std::pair<long, double>>>>::~_Tree_buy();
template std::_Tree_comp<0, std::_Tmap_traits<char const *, double, std::less<char const *>, std::allocator<std::pair<char const *const, double>>, 0>>::~_Tree_comp();
template std::_Tree_comp<0, std::_Tmap_traits<char const *, std::pair<long, double>, std::less<char const *>, std::allocator<std::pair<char const *const, std::pair<long, double>>>, 0>>::~_Tree_comp();
template std::list<std::pair<double, double>, std::allocator<std::pair<double, double>>>::~list();
template bool std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, double>>>>::operator!=(std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, double>>>> const &) const;
template bool std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, std::pair<long, double>>>>>::operator!=(std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, std::pair<long, double>>>>> const &) const;
template char const *& std::vector<char const *, std::allocator<char const *>>::operator[](unsigned __int64);
template std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, double>>>> std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, double>>>>::operator++(int);
template std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, std::pair<long, double>>>>> std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, std::pair<long, double>>>>>::operator++(int);
template std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, double>>>> std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, double>>>>::operator++(int);
template std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, double>>>> & std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, double>>>>::operator++();
template std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, std::pair<long, double>>>>> std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, std::pair<long, double>>>>>::operator++(int);
template std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, std::pair<long, double>>>>> & std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, std::pair<long, double>>>>>::operator++();
template __int64 std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<char const *>>>::operator-(std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<char const *>>> const &) const;
template __int64 std::_Vector_iterator<std::_Vector_val<std::_Simple_types<char const *>>>::operator-(std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<char const *>>> const &) const;
template void std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<char const *>>>::_Compat(std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<char const *>>> const &) const;
template void std::vector<char const *, std::allocator<char const *>>::_Destroy(char const **, char const **);
template void std::_Tree<std::_Tmap_traits<char const *, double, std::less<char const *>, std::allocator<std::pair<char const *const, double>>, 0>>::_Erase(std::_Tree_node<std::pair<char const *const, double>, void *> *);
template void std::_Tree<std::_Tmap_traits<char const *, std::pair<long, double>, std::less<char const *>, std::allocator<std::pair<char const *const, std::pair<long, double>>>, 0>>::_Erase(std::_Tree_node<std::pair<char const *const, std::pair<long, double>>, void *> *);
template void std::_List_alloc<0, std::_List_base_types<std::pair<double, double>, std::allocator<std::pair<double, double>>>>::_Freeheadnode(std::_List_node<std::pair<double, double>, void *> *);
template void std::_Tree_alloc<0, std::_Tree_base_types<std::pair<char const *const, double>, std::allocator<std::pair<char const *const, double>>>>::_Freeheadnode(std::_Tree_node<std::pair<char const *const, double>, void *> *);
template void std::_Tree_alloc<0, std::_Tree_base_types<std::pair<char const *const, std::pair<long, double>>, std::allocator<std::pair<char const *const, std::pair<long, double>>>>>::_Freeheadnode(std::_Tree_node<std::pair<char const *const, std::pair<long, double>>, void *> *);
template std::_Wrap_alloc<std::allocator<char const *>> std::_Vector_alloc<0, std::_Vec_base_types<char const *, std::allocator<char const *>>>::_Getal() const;
template unsigned __int64 std::vector<char const *, std::allocator<char const *>>::_Grow_to(unsigned __int64) const;
template bool std::vector<char const *, std::allocator<char const *>>::_Inside(char const *const *) const;
template void std::vector<char const *, std::allocator<char const *>>::_Orphan_range(char const **, char const **) const;
template void std::vector<char const *, std::allocator<char const *>>::_Reserve(unsigned __int64);
template void std::_Tree<std::_Tmap_traits<char const *, double, std::less<char const *>, std::allocator<std::pair<char const *const, double>>, 0>>::_Tidy();
template void std::_Tree<std::_Tmap_traits<char const *, std::pair<long, double>, std::less<char const *>, std::allocator<std::pair<char const *const, std::pair<long, double>>>, 0>>::_Tidy();
template void std::list<std::pair<double, double>, std::allocator<std::pair<double, double>>>::_Tidy();
template char const ** std::_Vector_iterator<std::_Vector_val<std::_Simple_types<char const *>>>::_Unchecked() const;
template unsigned __int64 std::vector<char const *, std::allocator<char const *>>::_Unused_capacity() const;
template void std::vector<char const *, std::allocator<char const *>>::_Xlen() const;
template char const ** std::_Wrap_alloc<std::allocator<char const *>>::allocate(unsigned __int64);
template char const ** std::allocator<char const *>::allocate(unsigned __int64);
template std::_Vector_iterator<std::_Vector_val<std::_Simple_types<char const *>>> std::vector<char const *, std::allocator<char const *>>::begin();
template unsigned __int64 std::vector<char const *, std::allocator<char const *>>::capacity() const;
template void std::_Tree<std::_Tmap_traits<char const *, double, std::less<char const *>, std::allocator<std::pair<char const *const, double>>, 0>>::clear();
template void std::_Tree<std::_Tmap_traits<char const *, std::pair<long, double>, std::less<char const *>, std::allocator<std::pair<char const *const, std::pair<long, double>>>, 0>>::clear();
template void std::list<std::pair<double, double>, std::allocator<std::pair<double, double>>>::clear();
template void std::allocator<char const *>::construct(char const **, char const *const &);
template void std::_Wrap_alloc<std::allocator<char const *>>::deallocate(char const **, unsigned __int64);
template void std::allocator<char const *>::deallocate(char const **, unsigned __int64);
template std::_Vector_iterator<std::_Vector_val<std::_Simple_types<char const *>>> std::vector<char const *, std::allocator<char const *>>::end();
template std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, double>>>> std::_Tree<std::_Tmap_traits<char const *, double, std::less<char const *>, std::allocator<std::pair<char const *const, double>>, 0>>::erase(std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, double>>>>, std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, double>>>>);
template std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, double>>>> std::_Tree<std::_Tmap_traits<char const *, double, std::less<char const *>, std::allocator<std::pair<char const *const, double>>, 0>>::erase(std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, double>>>>);
template std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, std::pair<long, double>>>>> std::_Tree<std::_Tmap_traits<char const *, std::pair<long, double>, std::less<char const *>, std::allocator<std::pair<char const *const, std::pair<long, double>>>, 0>>::erase(std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, std::pair<long, double>>>>>, std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, std::pair<long, double>>>>>);
template std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, std::pair<long, double>>>>> std::_Tree<std::_Tmap_traits<char const *, std::pair<long, double>, std::less<char const *>, std::allocator<std::pair<char const *const, std::pair<long, double>>>, 0>>::erase(std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const *const, std::pair<long, double>>>>>);
template unsigned __int64 std::_Wrap_alloc<std::allocator<char const *>>::max_size() const;
template unsigned __int64 std::allocator<char const *>::max_size() const;
template unsigned __int64 std::allocator_traits<std::allocator<char const *>>::max_size(std::allocator<char const *> const &);
template unsigned __int64 std::vector<char const *, std::allocator<char const *>>::max_size() const;
template void std::vector<char const *, std::allocator<char const *>>::push_back(char const *const &);
template unsigned __int64 std::vector<char const *, std::allocator<char const *>>::size() const;
