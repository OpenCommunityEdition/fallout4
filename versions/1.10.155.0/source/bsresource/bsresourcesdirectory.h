#pragma once

namespace BSResource { namespace SDirectory2 { class Cursor; }}

namespace BSResource {

namespace SDirectory2 {

struct HandlePolicy {
    HandlePolicy();
    ~HandlePolicy();
    static BSResource::SDirectory2::Cursor * Acquire(BSResource::SDirectory2::Cursor *& arpPtr);
    static void ReleaseReader(BSResource::SDirectory2::Cursor * apPtr);
    static void ReleaseWriter(BSResource::SDirectory2::Cursor * apPtr);
};

template <class T>
struct ReaderHandlePolicy : public BSResource::SDirectory2::HandlePolicy {
    // TODO ReaderHandlePolicy: DEPENDENT ReaderHandlePolicy()
    // TODO ~ReaderHandlePolicy: DEPENDENT ~ReaderHandlePolicy()
    static T * Acquire(T *& arpPtr);
    // TODO Release: DEPENDENT Release(T *)
};

template <class T>
struct WriterHandlePolicy : public BSResource::SDirectory2::HandlePolicy {
    // TODO WriterHandlePolicy: DEPENDENT WriterHandlePolicy()
    // TODO ~WriterHandlePolicy: DEPENDENT ~WriterHandlePolicy()
    static T * Acquire(T *& arpPtr);
    // TODO Release: DEPENDENT Release(T *)
};

}  // namespace SDirectory2

}  // namespace BSResource
