#include "Batch101.hpp"

// ===========================================================================
// CStreamingSound::Reset（0x0048C480，224 字节，/O2）
// ===========================================================================
//@witness func=0x0048C480 kind=thiscall
HRESULT CStreamingSound101::Reset(DWORD offset) {
    HRESULT hr;
    if (m_apDSBuffer[0] == 0 || m_pWaveFile == 0) return (HRESULT)0x800401f0;
    last_pos = 0;
    play_progress = 0;
    next_write_offset = 0;
    unk_94 = 0;
    fill_silence = 0;
    BOOL bRestored = 0;
    DWORD dwStatus;
    DSBuffer101* p = m_apDSBuffer[0];
    if (p == 0) return (HRESULT)0x800401f0;
    hr = p->GetStatus(&dwStatus);
    if (hr < 0) return hr;
    if (dwStatus & 2) {
        for (;;) {
            hr = p->Restore();
            if (hr == (HRESULT)0x88780096) Sleep101(10);
            hr = p->Restore();
            if (hr == 0) break;
        }
        bRestored = 1;
    }
    if (bRestored) {
        hr = FillBufferWithSound(m_apDSBuffer[0], 0, offset);
        if (hr < 0) return hr;
    }
    m_pWaveFile->ResetFile(m_pWaveFile->looped == 1, offset);
    return m_apDSBuffer[0]->SetCurrentPosition(0);
}
