#pragma once

/**
 * 第 102 批：0x0048C560，CWaveFile::open_file（281B，/O2）。
 * 打开 BGM 文件、失败时 FormatMessage 输出、成功时内联 ResetFile(false,0) 并写入 dwSize/looped。
 */

typedef long HRESULT;
typedef unsigned long DWORD;
typedef void* HANDLE;
typedef const char* LPCSTR;
typedef char* LPSTR;

struct ThBgmFormat102 {
    char unknown_0[0x10];
    unsigned int start_offset;
    char unknown_1[4];
    int intro_size;
    int total_size;
};

extern "C" int g_bgm_file_offset102;
extern "C" __declspec(dllimport) HANDLE __stdcall CreateFileA(LPCSTR name, DWORD access, DWORD share, void* sec, DWORD disp, DWORD flags, HANDLE tmpl);
extern "C" __declspec(dllimport) DWORD __stdcall FormatMessageA(DWORD flags, const void* src, DWORD msgid, DWORD lang, LPSTR buffer, DWORD size, void* args);
extern "C" __declspec(dllimport) DWORD __stdcall GetLastError();
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* mem);
extern "C" __declspec(dllimport) DWORD __stdcall SetFilePointer102(HANDLE file, long distance, long* high, DWORD method);
extern "C" void __cdecl dsutil_debug_log102(const char* fmt, ...);

struct CWaveFile102 {
    char unknown_0[8];
    int ck_size;
    char unknown_1[0x2c - 0xc];
    int dwSize;
    char unknown_2[0x78 - 0x30];
    int flags;
    int reading_from_memory;
    char* pbData;
    char* pbDataCur;
    unsigned int ulDataSize;
    void* file;
    ThBgmFormat102* track;
    const char* filename;
    unsigned int paused_position;
    int looped;
    HRESULT ResetFile(bool loop, DWORD offset) {
        if (reading_from_memory) {
            pbDataCur = pbData;
            if (track->total_size > 0) ulDataSize = track->total_size;
            if (loop && track->intro_size > 0) pbDataCur = pbData + track->intro_size;
        } else {
            if (file == (HANDLE)-1 || file == 0) return (HRESULT)0x800401f0;
            if (loop && track->intro_size > 0) {
                SetFilePointer102(file, track->start_offset + track->intro_size + g_bgm_file_offset102, 0, 0);
                ck_size = track->total_size - track->intro_size;
                return 0;
            }
            if (offset >= (DWORD)track->total_size) offset += track->intro_size - track->total_size;
            SetFilePointer102(file, track->start_offset + g_bgm_file_offset102 + offset, 0, 0);
            ck_size = track->total_size - offset;
        }
        return 0;
    }
    HRESULT open_file(const char* name, ThBgmFormat102* track, int extra);
};
