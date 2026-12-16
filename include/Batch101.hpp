#pragma once

/**
 * 第 101 批：0x0048C480，CStreamingSound::Reset（224B，/O2）。
 * 校验缓冲/文件、重置播放状态、内联 DSoundBufferRestore 还原循环、复位 WAV 与缓冲位置。
 */

typedef long HRESULT;
typedef unsigned long DWORD;
typedef int BOOL;

struct DSBuffer101 {
    virtual HRESULT __stdcall m0();
    virtual HRESULT __stdcall m1();
    virtual HRESULT __stdcall m2();
    virtual HRESULT __stdcall m3();
    virtual HRESULT __stdcall m4();
    virtual HRESULT __stdcall m5();
    virtual HRESULT __stdcall m6();
    virtual HRESULT __stdcall m7();
    virtual HRESULT __stdcall m8();
    virtual HRESULT __stdcall GetStatus(DWORD* status);
    virtual HRESULT __stdcall m10();
    virtual HRESULT __stdcall m11();
    virtual HRESULT __stdcall m12();
    virtual HRESULT __stdcall SetCurrentPosition(DWORD pos);
    virtual HRESULT __stdcall m14();
    virtual HRESULT __stdcall m15();
    virtual HRESULT __stdcall m16();
    virtual HRESULT __stdcall m17();
    virtual HRESULT __stdcall m18();
    virtual HRESULT __stdcall m19();
    virtual HRESULT __stdcall Restore();
};

struct CWaveFile101 {
    char unknown_0[0x9c];
    int looped;
    HRESULT ResetFile(bool loop, DWORD offset);
};

extern "C" __declspec(dllimport) void __stdcall Sleep101(DWORD ms);

struct CStreamingSound101 {
    char unknown_0[8];
    DSBuffer101** m_apDSBuffer;
    char unknown_1[4];
    CWaveFile101* m_pWaveFile;
    char unknown_2[0x88 - 0x14];
    int last_pos;
    int play_progress;
    int next_write_offset;
    int unk_94;
    int fill_silence;
    int notify_size;

    HRESULT Reset(DWORD offset);
    HRESULT FillBufferWithSound(DSBuffer101* pDSB, int repeat, DWORD offset);
};
