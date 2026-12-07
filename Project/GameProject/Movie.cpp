#include "Movie.h"
#include <mferror.h>

Movie::Movie()
{
    m_reader = nullptr;
    m_isPlaying = false;
    m_isFinished = false;
    m_mfStarted = false;

    HRESULT hr = MFStartup(MF_VERSION);

    if (SUCCEEDED(hr))
    {
        m_mfStarted = true;
    }
}

Movie::~Movie()
{
    Stop();

    if (m_reader)
    {
        m_reader->Release();
        m_reader = nullptr;
    }
    if (m_mfStarted)
    {
        MFShutdown();
    }
}

// MP4“Ç‚İ‚İ
bool Movie::Load(const wchar_t* path)
{
    HRESULT hr;

    hr = MFCreateSourceReaderFromURL(
        path,
        nullptr,
        &m_reader
    );

    if (FAILED(hr))
    {
        return false;
    }

    return true;
}

void Movie::Play()
{
    if (!m_reader) return;

    m_isPlaying = true;
    m_isFinished = false;
}

void Movie::Update()
{
    // Ÿ‚Ì’iŠK‚Å“®‰æƒtƒŒ[ƒ€‚Ìæ“¾ˆ—‚ğ’Ç‰Á‚·‚é
}

void Movie::Stop()
{
    m_isPlaying = false;
}