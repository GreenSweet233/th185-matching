#include "Batch84.hpp"

namespace {
struct Section84 {
    int unknown[6];
};
struct CriticalSections84 {
    Section84 cs[14];
    unsigned char depth[14];
    bool enabled;
};
}

extern "C" CriticalSections84 g_CriticalSections84;
extern "C" void* g_file;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(Section84* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(Section84* section);
extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char* name, unsigned long access, unsigned long share, void* security, unsigned long disposition, unsigned long flags, void* templateFile);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" __declspec(dllimport) int __stdcall WriteFile(void* handle, const void* buffer, unsigned long size, unsigned long* written, void* overlapped);
extern "C" __declspec(dllimport) int __stdcall ReadFile(void* handle, void* buffer, unsigned long size, unsigned long* read, void* overlapped);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);
extern "C" __declspec(dllimport) unsigned long __stdcall FormatMessageA(unsigned long flags, void* source, unsigned long messageId, unsigned long languageId, char* buffer, unsigned long size, void* arguments);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* memory);
extern "C" void* malloc(unsigned int size);

// ===========================================================================
// 文件写入（0x004022F0，310 字节，/O2）
// ===========================================================================
//@witness func=0x004022F0 kind=free
int __fastcall file_write_4022f0(const char* path, const void* data, int size) {
    unsigned long written;
    if (g_CriticalSections84.enabled) {
        EnterCriticalSection(&g_CriticalSections84.cs[2]);
        g_CriticalSections84.depth[2]++;
    }
    void* h = CreateFileA(path, 0x40000000ul, 1ul, 0, 2ul, 0x80ul, 0);
    if (h == (void*)-1) {
        char* msg;
        FormatMessageA(0x1300ul, 0, GetLastError(), 0x400ul, (char*)&msg, 0, 0);
        zun_log("error : %s write error %s\r\n", path, msg);
        LocalFree(msg);
        if (g_CriticalSections84.enabled) {
            LeaveCriticalSection(&g_CriticalSections84.cs[2]);
            g_CriticalSections84.depth[2]--;
        }
        return -1;
    }
    WriteFile(h, data, (unsigned long)size, &written, 0);
    if ((unsigned long)size != written) {
        CloseHandle(h);
        zun_log("error : %s write error\r\n", path);
        if (g_CriticalSections84.enabled) {
            LeaveCriticalSection(&g_CriticalSections84.cs[2]);
            g_CriticalSections84.depth[2]--;
        }
        return -2;
    }
    CloseHandle(h);
    zun_log("%s write ...\r\n", path);
    if (g_CriticalSections84.enabled) {
        LeaveCriticalSection(&g_CriticalSections84.cs[2]);
        g_CriticalSections84.depth[2]--;
    }
    return 0;
}

// ===========================================================================
// 创建文件（0x00402430，182 字节，/O2）
// ===========================================================================
//@witness func=0x00402430 kind=free
int __fastcall file_create_402430(const char* path) {
    if (g_CriticalSections84.enabled) {
        EnterCriticalSection(&g_CriticalSections84.cs[2]);
        g_CriticalSections84.depth[2]++;
    }
    g_file = CreateFileA(path, 0x40000000ul, 1ul, 0, 2ul, 0x80ul, 0);
    if (g_file == (void*)-1) {
        char* msg;
        FormatMessageA(0x1300ul, 0, GetLastError(), 0x400ul, (char*)&msg, 0, 0);
        zun_log("error : %s write error %s\r\n", path, msg);
        LocalFree(msg);
        if (g_CriticalSections84.enabled) {
            LeaveCriticalSection(&g_CriticalSections84.cs[2]);
            g_CriticalSections84.depth[2]--;
        }
        return -1;
    }
    zun_log("%s open ...\r\n", path);
    return 0;
}

// ===========================================================================
// 向 g_file 写缓冲（0x004024F0，99 字节，/O2）
// ===========================================================================
//@witness func=0x004024F0 kind=free
int __fastcall file_write_buffered_4024f0(const void* data, int size) {
    if (g_file == (void*)-1) return -1;
    unsigned long written;
    WriteFile(g_file, data, (unsigned long)size, &written, 0);
    if ((unsigned long)size != written) {
        CloseHandle(g_file);
        if (g_CriticalSections84.enabled) {
            LeaveCriticalSection(&g_CriticalSections84.cs[2]);
            g_CriticalSections84.depth[2]--;
        }
        return -2;
    }
    return 0;
}

// ===========================================================================
// 读取文件（0x00402560，87 字节，/O2）
// ===========================================================================
//@witness func=0x00402560 kind=free
unsigned char* __fastcall file_read_402560(int size) {
    unsigned long read;
    if (g_file == (void*)-1) return 0;
    unsigned char* buf = (unsigned char*)malloc((unsigned int)size);
    if (buf == 0) {
        CloseHandle(g_file);
        return 0;
    }
    ReadFile(g_file, buf, (unsigned long)size, &read, 0);
    return buf;
}
