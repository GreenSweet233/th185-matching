#include "Batch102.hpp"

// ===========================================================================
// CWaveFile::open_file（0x0048C560，281 字节，/O2）
// ===========================================================================
//@witness func=0x0048C560 kind=thiscall
HRESULT CWaveFile102::open_file(const char* name, ThBgmFormat102* track, int extra) {
    flags = 1;
    reading_from_memory = 0;
    if (name == 0) return (HRESULT)0x80070057;
    dsutil_debug_log102("Streaming File Open %s\r\n", name);
    file = CreateFileA(name, 0x80000000, 1, 0, 3, 0x08000080, 0);
    if (file == (HANDLE)-1) {
        LPSTR message;
        FormatMessageA(0x1300, 0, GetLastError(), 0x400, (LPSTR)&message, 0, 0);
        dsutil_debug_log102(message);
        LocalFree(message);
        return (HRESULT)0x80004005;
    }
    this->track = track;
    filename = name;
    ResetFile(false, 0);
    dwSize = ck_size;
    looped = 0;
    return 0;
}
