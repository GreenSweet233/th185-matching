#pragma once

/**
 * 第 100 批：0x0048C680，CWaveFile::ResetFile（244B，/O2）。
 * 内存模式复位数据指针；文件模式按 loop/offset 设置文件指针并更新 ck_size。
 */

typedef long HRESULT;
typedef unsigned long DWORD;

struct ThBgmFormat100 {
    char unknown_0[0x10];
    unsigned int start_offset;
    char unknown_1[4];
    int intro_size;
    int total_size;
};

extern "C" int g_bgm_file_offset100;
extern "C" __declspec(dllimport) unsigned long __stdcall SetFilePointer100(void* file, long distance, long* high, unsigned long method);

struct CWaveFile100 {
    char unknown_0[8];
    int ck_size;
    char unknown_1[0x7c - 0xc];
    int reading_from_memory;
    char* pbData;
    char* pbDataCur;
    unsigned int ulDataSize;
    void* file;
    ThBgmFormat100* track;
    HRESULT ResetFile(bool loop, DWORD offset);
};
