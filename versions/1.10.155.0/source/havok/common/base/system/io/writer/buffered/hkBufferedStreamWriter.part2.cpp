#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141897160
// hkBufferedStreamWriter::hkBufferedStreamWriter   hkbufferedstreamwriter.cpp:32
namespace f4m_141897170 {

// Havok 2014.1 hkBufferedStreamWriter.h
class hkBufferedStreamWriter : public hkStreamWriter
{
	public:
		hkBufferedStreamWriter(hkStreamWriter* s, int bufSize);
		~hkBufferedStreamWriter();
		virtual int write(const void* buf, int nbytes);
		virtual void flush();
		virtual hkBool isOk() const;
		virtual hkBool seekTellSupported() const;
		virtual hkResult seek(int offset, SeekWhence whence);
		virtual int tell() const;
		virtual hkBool isBuffered() const;
		virtual const hkClass* getClassType() const;

	protected:
		hkStreamWriter* m_stream;
		char* m_buf;
		int m_bufSize;
		int m_bufCapacity;
		hkBool m_ownBuffer;
};

// src: PC_PDB_2019 0x141897170
hkBufferedStreamWriter::hkBufferedStreamWriter(hkStreamWriter* s, int bufSize)
	: m_stream(s), m_ownBuffer(true)
{
	if( m_stream )
	{
		m_stream->addReference();
	}
	m_buf = hkAlignedAllocate<char>( 64, bufSize, HK_MEMORY_CLASS_STREAM );
	m_bufSize = 0;
	m_bufCapacity = bufSize;
}
}   // namespace f4m_141897170
