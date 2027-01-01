// The inline functions and templates of headers that the original's compiler wrote out for BSFaceGenDB.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <vector>
#include <xmemory0>
#include <xutility>
#include "bscore/bstarray.h"
#include "facegen/fanfgfile.hpp"
#include "facegen/trifileio.hpp"
#include "facegen/vect3.hpp"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/facegen/bsfacegenmorphdata.h"

template void std::_Destroy_range<std::_Wrap_alloc<std::allocator<unsigned char>>>(unsigned char *, unsigned char *, std::_Wrap_alloc<std::allocator<unsigned char>> &);
template void std::_Destroy_range<std::_Wrap_alloc<std::allocator<unsigned char>>>(unsigned char *, unsigned char *, std::_Wrap_alloc<std::allocator<unsigned char>> &, std::_Scalar_ptr_iterator_tag);
template void std::_Destroy_range<std::_Wrap_alloc<std::allocator<float>>>(float *, float *, std::_Wrap_alloc<std::allocator<float>> &);
template void std::_Destroy_range<std::_Wrap_alloc<std::allocator<float>>>(float *, float *, std::_Wrap_alloc<std::allocator<float>> &, std::_Scalar_ptr_iterator_tag);
template std::_Scalar_ptr_iterator_tag std::_Ptr_cat<unsigned char, unsigned char>(unsigned char *, unsigned char *);
template std::_Scalar_ptr_iterator_tag std::_Ptr_cat<float, float>(float *, float *);
template std::_Nonscalar_ptr_iterator_tag std::_Ptr_cat<FanFgResidualS, FanFgResidualS>(FanFgResidualS *, FanFgResidualS *);
template void std::_Wrap_alloc<std::allocator<FanFgResidualS>>::destroy<FanFgResidualS>(FanFgResidualS *);
template void std::allocator<FanFgResidualS>::destroy<FanFgResidualS>(FanFgResidualS *);
template void std::allocator_traits<std::allocator<FanFgResidualS>>::destroy<FanFgResidualS>(std::allocator<FanFgResidualS> &, FanFgResidualS *);
template BSTArray<FffTriDiffMorphS, BSTArrayHeapAllocator>::BSTArray<FffTriDiffMorphS, BSTArrayHeapAllocator>();
template BSTArray<FffTriStatMorphS, BSTArrayHeapAllocator>::BSTArray<FffTriStatMorphS, BSTArrayHeapAllocator>();
template BSTArray<FR2Vect3TC<float>, BSTArrayHeapAllocator>::BSTArray<FR2Vect3TC<float>, BSTArrayHeapAllocator>();
template NiPointer<BSFaceGenMorphData>::NiPointer<BSFaceGenMorphData>();
template std::_Vector_alloc<0, std::_Vec_base_types<unsigned char, std::allocator<unsigned char>>>::_Vector_alloc(std::allocator<unsigned char> const &);
template std::_Vector_alloc<0, std::_Vec_base_types<float, std::allocator<float>>>::_Vector_alloc(std::allocator<float> const &);
template std::_Vector_alloc<0, std::_Vec_base_types<FanFgResidualS, std::allocator<FanFgResidualS>>>::_Vector_alloc(std::allocator<FanFgResidualS> const &);
template std::_Vector_val<std::_Simple_types<unsigned char>>::_Vector_val<std::_Simple_types<unsigned char>>();
template std::_Vector_val<std::_Simple_types<float>>::_Vector_val<std::_Simple_types<float>>();
template std::_Vector_val<std::_Simple_types<FanFgResidualS>>::_Vector_val<std::_Simple_types<FanFgResidualS>>();
template std::_Wrap_alloc<std::allocator<unsigned char>>::_Wrap_alloc<std::allocator<unsigned char>>();
template std::_Wrap_alloc<std::allocator<float>>::_Wrap_alloc<std::allocator<float>>();
template std::_Wrap_alloc<std::allocator<FanFgResidualS>>::_Wrap_alloc<std::allocator<FanFgResidualS>>();
template std::allocator<unsigned char>::allocator<unsigned char>();
template std::allocator<float>::allocator<float>();
template std::allocator<FanFgResidualS>::allocator<FanFgResidualS>();
template std::vector<unsigned char, std::allocator<unsigned char>>::vector<unsigned char, std::allocator<unsigned char>>();
template std::vector<float, std::allocator<float>>::vector<float, std::allocator<float>>();
template std::vector<FanFgResidualS, std::allocator<FanFgResidualS>>::vector<FanFgResidualS, std::allocator<FanFgResidualS>>();
template BSTArray<short, BSTArrayHeapAllocator>::~BSTArray<short, BSTArrayHeapAllocator>();
template BSTArray<FffTriDiffMorphS, BSTArrayHeapAllocator>::~BSTArray<FffTriDiffMorphS, BSTArrayHeapAllocator>();
template BSTArray<FffTriStatMorphS, BSTArrayHeapAllocator>::~BSTArray<FffTriStatMorphS, BSTArrayHeapAllocator>();
template BSTArray<FR2Vect3TC<float>, BSTArrayHeapAllocator>::~BSTArray<FR2Vect3TC<float>, BSTArrayHeapAllocator>();
template CSArray<short>::~CSArray<short>();
template CSArray<unsigned int>::~CSArray<unsigned int>();
template CSArray<FffTriDiffMorphS>::~CSArray<FffTriDiffMorphS>();
template CSArray<FffTriStatMorphS>::~CSArray<FffTriStatMorphS>();
template CSArray<FR2Vect3TC<float>>::~CSArray<FR2Vect3TC<float>>();
template NiPointer<BSFaceGenMorphData>::~NiPointer<BSFaceGenMorphData>();
template std::vector<FanFgResidualS, std::allocator<FanFgResidualS>>::~vector<FanFgResidualS, std::allocator<FanFgResidualS>>();
template NiPointer<BSFaceGenMorphData> & NiPointer<BSFaceGenMorphData>::operator=(BSFaceGenMorphData *);
template BSFaceGenMorphData * NiPointer<BSFaceGenMorphData>::Acquire(BSFaceGenMorphData *);
template void BSTArray<short, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<FffTriDiffMorphS, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<FffTriStatMorphS, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<FR2Vect3TC<float>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<short, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<FffTriDiffMorphS, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<FffTriStatMorphS, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<FR2Vect3TC<float>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void NiPointer<BSFaceGenMorphData>::Release(BSFaceGenMorphData *);
template void std::vector<unsigned char, std::allocator<unsigned char>>::_Destroy(unsigned char *, unsigned char *);
template void std::vector<float, std::allocator<float>>::_Destroy(float *, float *);
template std::_Wrap_alloc<std::allocator<unsigned char>> std::_Vector_alloc<0, std::_Vec_base_types<unsigned char, std::allocator<unsigned char>>>::_Getal() const;
template std::_Wrap_alloc<std::allocator<float>> std::_Vector_alloc<0, std::_Vec_base_types<float, std::allocator<float>>>::_Getal() const;
template std::_Wrap_alloc<std::allocator<FanFgResidualS>> std::_Vector_alloc<0, std::_Vec_base_types<FanFgResidualS, std::allocator<FanFgResidualS>>>::_Getal() const;
template void std::_Wrap_alloc<std::allocator<unsigned char>>::deallocate(unsigned char *, unsigned __int64);
template void std::_Wrap_alloc<std::allocator<float>>::deallocate(float *, unsigned __int64);
template void std::_Wrap_alloc<std::allocator<FanFgResidualS>>::deallocate(FanFgResidualS *, unsigned __int64);
template void std::allocator<unsigned char>::deallocate(unsigned char *, unsigned __int64);
template void std::allocator<float>::deallocate(float *, unsigned __int64);
template void std::allocator<FanFgResidualS>::deallocate(FanFgResidualS *, unsigned __int64);
template BSFaceGenMorphData * NiPointer<BSFaceGenMorphData>::getPtr() const;
