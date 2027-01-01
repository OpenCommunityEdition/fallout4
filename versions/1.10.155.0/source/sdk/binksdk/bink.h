#pragma once

struct BINK;
struct BINKFRAMEBUFFERS;
struct BINKIO;
struct BINKSND;

struct BINKIO {
    unsigned int (*ReadHeader)(BINKIO *, int, void *, unsigned int);  // 0x0
    unsigned int (*ReadFrame)(BINKIO *, unsigned int, int, void *, unsigned int);  // 0x8
    unsigned int (*GetBufferSize)(BINKIO *, unsigned int);  // 0x10
    void (*SetInfo)(BINKIO *, void *, unsigned int, unsigned int, unsigned int);  // 0x18
    unsigned int (*Idle)(BINKIO *);  // 0x20
    void (*Close)(BINKIO *);  // 0x28
    int (*BGControl)(BINKIO *, unsigned int);  // 0x30
    BINK * bink;  // 0x38
    void (*suspend_callback)(BINKIO *);  // 0x40
    int (*try_suspend_callback)(BINKIO *);  // 0x48
    void (*resume_callback)(BINKIO *);  // 0x50
    void (*idle_on_callback)(BINKIO *);  // 0x58
    void (*simulate_callback)(BINKIO *, unsigned int, unsigned int);  // 0x60
    unsigned int (*timer_callback)();  // 0x68
    void (*flipendian_callback)(void *, unsigned int);  // 0x70
    unsigned int (*lockedadd_callback)(volatile unsigned int *, int);  // 0x78
    volatile unsigned int ReadError;  // 0x80
    volatile unsigned int DoingARead;  // 0x84
    volatile unsigned int BytesRead;  // 0x88
    volatile unsigned int Working;  // 0x8c
    volatile unsigned int TotalTime;  // 0x90
    volatile unsigned int ForegroundTime;  // 0x94
    volatile unsigned int IdleTime;  // 0x98
    volatile unsigned int ThreadTime;  // 0x9c
    volatile unsigned int BufSize;  // 0xa0
    volatile unsigned int BufHighUsed;  // 0xa4
    volatile unsigned int CurBufSize;  // 0xa8
    volatile unsigned int CurBufUsed;  // 0xac
    volatile unsigned int Suspended;  // 0xb0
    unsigned int align[3];  // 0xb4
    volatile unsigned char iodata[160];  // 0xc0
};

struct BINKSND {
    unsigned char * sndwritepos;  // 0x0
    unsigned int audiodecompsize;  // 0x8
    unsigned int sndbufsize;  // 0xc
    unsigned char * sndbuf;  // 0x10
    unsigned char * sndend;  // 0x18
    unsigned __int64 sndcomp;  // 0x20
    unsigned char * sndreadpos;  // 0x28
    unsigned int orig_freq;  // 0x30
    unsigned int freq;  // 0x34
    int bits;  // 0x38
    int chans;  // 0x3c
    int BestSizeIn16;  // 0x40
    unsigned int BestSizeMask;  // 0x44
    int OnOff;  // 0x48
    unsigned int Latency;  // 0x4c
    unsigned int VideoScale;  // 0x50
    unsigned int sndendframe;  // 0x54
    unsigned int sndpad;  // 0x58
    int sndprime;  // 0x5c
    int ThreadServiceType;  // 0x60
    unsigned int SoundDroppedOut;  // 0x64
    unsigned int sndconvert8;  // 0x68
    unsigned char snddata[256];  // 0x6c
    int (*Ready)(BINKSND *);  // 0x170
    int (*Lock)(BINKSND *, unsigned char **, unsigned int *);  // 0x178
    int (*Unlock)(BINKSND *, unsigned int);  // 0x180
    void (*Volume)(BINKSND *, int);  // 0x188
    void (*Pan)(BINKSND *, int);  // 0x190
    int (*Pause)(BINKSND *, int);  // 0x198
    int (*SetOnOff)(BINKSND *, int);  // 0x1a0
    void (*Close)(BINKSND *);  // 0x1a8
    void (*SpeakerVols)(BINKSND *, float *, unsigned int);  // 0x1b0
    int (*Property)(BINKSND *, int, unsigned __int64 *);  // 0x1b8
};

struct BINKRECT {
    int Left;  // 0x0
    int Top;  // 0x4
    int Width;  // 0x8
    int Height;  // 0xc
};

struct BUNDLEPOINTERS {
    void * typeptr;  // 0x0
    void * type16ptr;  // 0x8
    void * colorptr;  // 0x10
    void * bits2ptr;  // 0x18
    void * motionXptr;  // 0x20
    void * motionYptr;  // 0x28
    void * dctptr;  // 0x30
    void * mdctptr;  // 0x38
    void * patptr;  // 0x40
};

struct BINKPLANE {
    int Allocate;  // 0x0
    void * Buffer;  // 0x8
    unsigned int BufferPitch;  // 0x10
};

struct BINKFRAMEPLANESET {
    BINKPLANE YPlane;  // 0x0
    BINKPLANE cRPlane;  // 0x18
    BINKPLANE cBPlane;  // 0x30
    BINKPLANE APlane;  // 0x48
};

struct BINKFRAMEBUFFERS {
    int TotalFrames;  // 0x0
    unsigned int YABufferWidth;  // 0x4
    unsigned int YABufferHeight;  // 0x8
    unsigned int cRcBBufferWidth;  // 0xc
    unsigned int cRcBBufferHeight;  // 0x10
    unsigned int FrameNum;  // 0x14
    BINKFRAMEPLANESET Frames[2];  // 0x18
};

struct BINK {
    unsigned int Width;  // 0x0
    unsigned int Height;  // 0x4
    unsigned int Frames;  // 0x8
    unsigned int FrameNum;  // 0xc
    unsigned int LastFrameNum;  // 0x10
    unsigned int FrameRate;  // 0x14
    unsigned int FrameRateDiv;  // 0x18
    unsigned int ReadError;  // 0x1c
    unsigned int OpenFlags;  // 0x20
    unsigned int BinkType;  // 0x24
    unsigned int Size;  // 0x28
    unsigned int FrameSize;  // 0x2c
    unsigned int SndSize;  // 0x30
    unsigned int FrameChangePercent;  // 0x34
    int NumTracks;  // 0x38
    int NumRects;  // 0x3c
    unsigned int soundon;  // 0x40
    unsigned int videoon;  // 0x44
    unsigned int needio;  // 0x48
    int closing;  // 0x4c
    BINKRECT FrameRects[8];  // 0x50
    unsigned __int64 FileOffset;  // 0xd0
    unsigned int Highest1SecRate;  // 0xd8
    unsigned int Highest1SecFrame;  // 0xdc
    BINKFRAMEBUFFERS * FrameBuffers;  // 0xe0
    void * MaskPlane;  // 0xe8
    void * AsyncMaskPlane;  // 0xf0
    void * InUseMaskPlane;  // 0xf8
    void * LastMaskPlane;  // 0x100
    BINK * next_bink;  // 0x108
    void * compframe;  // 0x110
    int * trackindexes;  // 0x118
    unsigned int MaskPitch;  // 0x120
    unsigned int MaskLength;  // 0x124
    unsigned int LargestFrameSize;  // 0x128
    unsigned int InternalFrames;  // 0x12c
    int async_in_progress[2];  // 0x130
    int Paused;  // 0x138
    unsigned int skippedlastblit;  // 0x13c
    unsigned int compframesize;  // 0x140
    unsigned int compframekey;  // 0x144
    unsigned int playingtracks;  // 0x148
    unsigned int changepercent;  // 0x14c
    BUNDLEPOINTERS bunp;  // 0x150
    BINKSND * bsnd;  // 0x198
    unsigned int * frameoffsets;  // 0x1a0
    void * binkaudiomem;  // 0x1a8
    unsigned int bink_unique;  // 0x1b0
    int in_bink_list;  // 0x1b4
    unsigned int decompwidth;  // 0x1b8
    unsigned int decompheight;  // 0x1bc
    unsigned int * tracksizes;  // 0x1c0
    unsigned int * tracktypes;  // 0x1c8
    int * trackIDs;  // 0x1d0
    void * preloadptr;  // 0x1d8
    int simulate;  // 0x1e0
    int adjustsim;  // 0x1e4
    unsigned int compframeoffset;  // 0x1e8
    unsigned int compframenum;  // 0x1ec
    BINKIO bio;  // 0x1f0
    unsigned char pri_io_mutex[128];  // 0x350
    unsigned char io_mutex[128];  // 0x3d0
    unsigned char snd_mutex[128];  // 0x450
    unsigned char * ioptr;  // 0x4d0
    unsigned int * rtframetimes;  // 0x4d8
    unsigned int * rtadecomptimes;  // 0x4e0
    unsigned int * rtvdecomptimes;  // 0x4e8
    unsigned int * rtblittimes;  // 0x4f0
    unsigned int * rtreadtimes;  // 0x4f8
    unsigned int * rtidlereadtimes;  // 0x500
    unsigned int * rtthreadreadtimes;  // 0x508
    unsigned int runtimeframes;  // 0x510
    int rtindex;  // 0x514
    unsigned int iosize;  // 0x518
    unsigned int numrects;  // 0x51c
    unsigned int playedframes;  // 0x520
    unsigned int firstframetime;  // 0x524
    unsigned int totalmem;  // 0x528
    unsigned int soundskips;  // 0x52c
    unsigned int startblittime;  // 0x530
    unsigned int startsynctime;  // 0x534
    unsigned int startsyncframe;  // 0x538
    unsigned int twoframestime;  // 0x53c
    unsigned int slowestframetime;  // 0x540
    unsigned int slowestframe;  // 0x544
    unsigned int slowest2frametime;  // 0x548
    unsigned int slowest2frame;  // 0x54c
    unsigned int timevdecomp;  // 0x550
    unsigned int timeadecomp;  // 0x554
    unsigned int timeblit;  // 0x558
    unsigned int timeopen;  // 0x55c
    unsigned int fileframerate;  // 0x560
    unsigned int fileframeratediv;  // 0x564
    unsigned int lastblitflags;  // 0x568
    unsigned int lastdecompframe;  // 0x56c
    unsigned int lastfinisheddoframe;  // 0x570
    unsigned int lastresynctime;  // 0x574
    unsigned int doresync;  // 0x578
    unsigned int skipped_status_this_frame;  // 0x57c
    unsigned int very_delayed;  // 0x580
    unsigned int skippedblits;  // 0x584
    unsigned int skipped_in_a_row;  // 0x588
    unsigned int paused_sync_diff;  // 0x58c
    unsigned int last_time_almost_empty;  // 0x590
    int allkeys;  // 0x594
    unsigned int lastfileread;  // 0x598
    unsigned int marker;  // 0x59c
    void * alloccompframe;  // 0x5a0
    BINKFRAMEBUFFERS * allocatedframebuffers;  // 0x5a8
    void * seam;  // 0x5b0
    unsigned int limit_speakers;  // 0x5b8
};

struct BINKSUMMARY {
    unsigned int Width;  // 0x0
    unsigned int Height;  // 0x4
    unsigned int TotalTime;  // 0x8
    unsigned int FileFrameRate;  // 0xc
    unsigned int FileFrameRateDiv;  // 0x10
    unsigned int FrameRate;  // 0x14
    unsigned int FrameRateDiv;  // 0x18
    unsigned int TotalOpenTime;  // 0x1c
    unsigned int TotalFrames;  // 0x20
    unsigned int TotalPlayedFrames;  // 0x24
    unsigned int SkippedFrames;  // 0x28
    unsigned int SkippedBlits;  // 0x2c
    unsigned int SoundSkips;  // 0x30
    unsigned int TotalBlitTime;  // 0x34
    unsigned int TotalReadTime;  // 0x38
    unsigned int TotalVideoDecompTime;  // 0x3c
    unsigned int TotalAudioDecompTime;  // 0x40
    unsigned int TotalIdleReadTime;  // 0x44
    unsigned int TotalBackReadTime;  // 0x48
    unsigned int TotalReadSpeed;  // 0x4c
    unsigned int SlowestFrameTime;  // 0x50
    unsigned int Slowest2FrameTime;  // 0x54
    unsigned int SlowestFrameNum;  // 0x58
    unsigned int Slowest2FrameNum;  // 0x5c
    unsigned int AverageDataRate;  // 0x60
    unsigned int AverageFrameSize;  // 0x64
    unsigned int HighestMemAmount;  // 0x68
    unsigned int TotalIOMemory;  // 0x6c
    unsigned int HighestIOUsed;  // 0x70
    unsigned int Highest1SecRate;  // 0x74
    unsigned int Highest1SecFrame;  // 0x78
};

struct BINKREALTIME {
    unsigned int FrameNum;  // 0x0
    unsigned int FrameRate;  // 0x4
    unsigned int FrameRateDiv;  // 0x8
    unsigned int Frames;  // 0xc
    unsigned int FramesTime;  // 0x10
    unsigned int FramesVideoDecompTime;  // 0x14
    unsigned int FramesAudioDecompTime;  // 0x18
    unsigned int FramesReadTime;  // 0x1c
    unsigned int FramesIdleReadTime;  // 0x20
    unsigned int FramesThreadReadTime;  // 0x24
    unsigned int FramesBlitTime;  // 0x28
    unsigned int ReadBufferSize;  // 0x2c
    unsigned int ReadBufferUsed;  // 0x30
    unsigned int FramesDataRate;  // 0x34
};

struct BINKHDR {
    unsigned int Marker;  // 0x0
    unsigned int Size;  // 0x4
    unsigned int Frames;  // 0x8
    unsigned int LargestFrameSize;  // 0xc
    unsigned int InternalFrames;  // 0x10
    unsigned int Width;  // 0x14
    unsigned int Height;  // 0x18
    unsigned int FrameRate;  // 0x1c
    unsigned int FrameRateDiv;  // 0x20
    unsigned int Flags;  // 0x24
    unsigned int NumTracks;  // 0x28
};

struct BINK_OPEN_OPTIONS {
    unsigned __int64 FileOffset;  // 0x0
    int ForceRate;  // 0x8
    int ForceRateDiv;  // 0xc
    int IOBufferSize;  // 0x10
    int Simulate;  // 0x14
    unsigned int TotTracks;  // 0x18
    int * TrackNums;  // 0x20
    int (*UserOpen)(BINKIO *, const char *, unsigned int);  // 0x28
};

struct BINKTRACK {
    unsigned int Frequency;  // 0x0
    unsigned int Bits;  // 0x4
    unsigned int Channels;  // 0x8
    unsigned int MaxSize;  // 0xc
    BINK * bink;  // 0x10
    unsigned __int64 sndcomp;  // 0x18
    int trackindex;  // 0x20
};

struct BINKBUFFER {
    unsigned int Width;  // 0x0
    unsigned int Height;  // 0x4
    unsigned int WindowWidth;  // 0x8
    unsigned int WindowHeight;  // 0xc
    unsigned int SurfaceType;  // 0x10
    void * Buffer;  // 0x18
    int BufferPitch;  // 0x20
    int ClientOffsetX;  // 0x24
    int ClientOffsetY;  // 0x28
    unsigned int ScreenWidth;  // 0x2c
    unsigned int ScreenHeight;  // 0x30
    unsigned int ScreenDepth;  // 0x34
    unsigned int ExtraWindowWidth;  // 0x38
    unsigned int ExtraWindowHeight;  // 0x3c
    unsigned int ScaleFlags;  // 0x40
    unsigned int StretchWidth;  // 0x44
    unsigned int StretchHeight;  // 0x48
    int surface;  // 0x4c
    void * ddsurface;  // 0x50
    void * ddclipper;  // 0x58
    int destx;  // 0x60
    int desty;  // 0x64
    int wndx;  // 0x68
    int wndy;  // 0x6c
    void * wnd;  // 0x70
    int minimized;  // 0x78
    int ddoverlay;  // 0x7c
    int ddoffscreen;  // 0x80
    int lastovershow;  // 0x84
    int issoftcur;  // 0x88
    unsigned int cursorcount;  // 0x8c
    void * buffertop;  // 0x90
    unsigned int type;  // 0x98
    int noclipping;  // 0x9c
    int loadeddd;  // 0xa0
    int loadedwin;  // 0xa4
    void * dibh;  // 0xa8
    void * dibbuffer;  // 0xb0
    int dibpitch;  // 0xb8
    void * dibinfo;  // 0xc0
    void * dibdc;  // 0xc8
    void * diboldbitmap;  // 0xd0
};
