#pragma once

class BSTArrayHeapAllocator;
class NiAVObject;
class bhkRagdollTemplateData;
template <class T, class U> class BSTArray;
template <class T> class NiPointer;

namespace {

class ExtractRagdollTemplateFunctor {
    ExtractRagdollTemplateFunctor(const ExtractRagdollTemplateFunctor &);
public:
    ExtractRagdollTemplateFunctor(BSTArray<NiPointer<bhkRagdollTemplateData>, BSTArrayHeapAllocator> &);
    bool operator()(NiAVObject *);
    bool QWasRagdollDataFound() const;
private:
    ExtractRagdollTemplateFunctor &operator=(const ExtractRagdollTemplateFunctor &);
    BSTArray<NiPointer<bhkRagdollTemplateData>, BSTArrayHeapAllocator> &rRagdollTemplateA;
    bool bRagdollFound;
};

}  // namespace `anonymous-namespace'
