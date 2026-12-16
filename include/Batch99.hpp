#pragma once

/**
 * 第 99 批：0x0048BFE0，CSound::Stop（128B，/O2）。
 * DirectSound 缓冲接口按目标 vtable 槽位声明：+0x34 SetCurrentPosition、+0x48 Stop。
 */

typedef long HRESULT;

struct DSBuffer96 {
    virtual HRESULT __stdcall m0();
    virtual HRESULT __stdcall m1();
    virtual HRESULT __stdcall m2();
    virtual HRESULT __stdcall m3();
    virtual HRESULT __stdcall m4();
    virtual HRESULT __stdcall m5();
    virtual HRESULT __stdcall m6();
    virtual HRESULT __stdcall m7();
    virtual HRESULT __stdcall m8();
    virtual HRESULT __stdcall m9();
    virtual HRESULT __stdcall m10();
    virtual HRESULT __stdcall m11();
    virtual HRESULT __stdcall m12();
    virtual HRESULT __stdcall SetCurrentPosition(unsigned int pos);
    virtual HRESULT __stdcall m14();
    virtual HRESULT __stdcall m15();
    virtual HRESULT __stdcall m16();
    virtual HRESULT __stdcall m17();
    virtual HRESULT __stdcall Stop();
};

extern "C" __declspec(dllimport) void __stdcall ReleaseHandle96(int handle);

struct WaveFile96 {
    char unknown_0[0x78];
    int unknown_1;
    char unknown_2[0x8c - 0x7c];
    int handle;
    void Close() {
        if (unknown_1 == 1) {
            ReleaseHandle96(handle);
            handle = -1;
        }
    }
};

struct CSound96 {
    char unknown_0[8];
    DSBuffer96** m_apDSBuffer;
    char unknown_1[4];
    WaveFile96* m_pWaveFile;
    unsigned int m_dwNumBuffers;
    char unknown_2[0x20 - 0x18];
    int m_fade_mode;
    char unknown_3[0x58 - 0x24];
    int m_playing;
    int m_paused;
    HRESULT Stop(int close_file);
};
