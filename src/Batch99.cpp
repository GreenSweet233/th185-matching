#include "Batch99.hpp"

// ===========================================================================
// CSound::Stop（0x0048BFE0，128 字节，/O2）
// ===========================================================================
//@witness func=0x0048BFE0 kind=thiscall
HRESULT CSound96::Stop(int close_file) {
    if (m_apDSBuffer == 0) return (HRESULT)0x800401f0;
    HRESULT hr = 0;
    m_playing = 0;
    m_paused = 0;
    for (unsigned int i = 0; i < m_dwNumBuffers; i++) {
        hr |= m_apDSBuffer[i]->Stop();
        hr |= m_apDSBuffer[i]->SetCurrentPosition(0);
    }
    m_fade_mode = 0;
    if (close_file) {
        m_pWaveFile->Close();
    }
    return hr;
}
