#include "Movie.h"
#include <GL/gl.h>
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

    m_videoWidth = 0;
    m_videoHeight = 0;
    m_textureID = 0;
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

// MP4読み込み
bool Movie::Load(const wchar_t* path)
{
    if (!m_mfStarted)
        return false;

    if (m_reader)
    {
        m_reader->Release();
        m_reader = nullptr;
    }

    m_isFinished = false;
    m_isPlaying = false;

    HRESULT hr = MFCreateSourceReaderFromURL(
        path, nullptr, &m_reader
    );

    if (FAILED(hr))
    {
        wchar_t message[128];

        swprintf_s(
            message,
            L"SourceReader Error: 0x%08X",
            (unsigned int)hr
        );

        MessageBoxW(nullptr, message, L"Movie Error", MB_OK);

        return false;
    } 
    // 動画の出力形式をRGB32に設定
    IMFMediaType* mediaType = nullptr;

    hr = MFCreateMediaType(&mediaType);
    if (FAILED(hr))
        return false;

    mediaType->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video);
    mediaType->SetGUID(MF_MT_SUBTYPE, MFVideoFormat_RGB32);

    hr = m_reader->SetCurrentMediaType(
        MF_SOURCE_READER_FIRST_VIDEO_STREAM,
        nullptr,
        mediaType
    );

    mediaType->Release();

    if (FAILED(hr))
        return false;

    // 動画サイズを取得
    IMFMediaType* currentType = nullptr;

    hr = m_reader->GetCurrentMediaType(
        MF_SOURCE_READER_FIRST_VIDEO_STREAM,
        &currentType
    );

    if (FAILED(hr))
        return false;

    hr = MFGetAttributeSize(
        currentType,
        MF_MT_FRAME_SIZE,
        &m_videoWidth,
        &m_videoHeight
    );

    currentType->Release();

    if (FAILED(hr))
        return false;

    // OpenGLテクスチャを作成
    if (!CreateTexture())
        return false;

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
    if (!m_isPlaying || !m_reader)
        return;

    DWORD streamIndex = 0;
    DWORD flags = 0;
    LONGLONG timestamp = 0;

    IMFSample* sample = nullptr;

    HRESULT hr = m_reader->ReadSample(
        MF_SOURCE_READER_FIRST_VIDEO_STREAM,
        0,
        &streamIndex,
        &flags,
        &timestamp,
        &sample
    );

    if (FAILED(hr))
    {
        m_isFinished = true;
        m_isPlaying = false;
        return;
    }

    // 動画の最後まで到達したか確認
    if (flags & MF_SOURCE_READERF_ENDOFSTREAM)
    {
        m_isFinished = true;
        m_isPlaying = false;
    }

    // 映像データがある場合
    if (sample)
    {
        IMFMediaBuffer* buffer = nullptr;

        hr = sample->ConvertToContiguousBuffer(&buffer);

        if (SUCCEEDED(hr))
        {
            BYTE* data = nullptr;
            DWORD maxLength = 0;
            DWORD currentLength = 0;

            hr = buffer->Lock(
                &data,
                &maxLength,
                &currentLength
            );

            if (SUCCEEDED(hr))
            {
                m_frameData.assign(
                    data,
                    data + currentLength
                );

                buffer->Unlock();
            }

            buffer->Release();
        }

        sample->Release();
    }
    UpdateTexture();
}

void Movie::Stop()
{
    m_isPlaying = false;
}

bool Movie::CreateTexture()
{
    if (m_videoWidth == 0 || m_videoHeight == 0)
        return false;

    glGenTextures(1, &m_textureID);
    glBindTexture(GL_TEXTURE_2D, m_textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGBA,
        m_videoWidth,
        m_videoHeight,
        0,
        GL_BGRA,
        GL_UNSIGNED_BYTE,
        nullptr
    );

    glBindTexture(GL_TEXTURE_2D, 0);

    return true;
}
void Movie::UpdateTexture()
{
    if (m_textureID == 0 || m_frameData.empty())
        return;

    glBindTexture(GL_TEXTURE_2D, m_textureID);

    glTexSubImage2D(
        GL_TEXTURE_2D,
        0,
        0,
        0,
        m_videoWidth,
        m_videoHeight,
        GL_BGRA,
        GL_UNSIGNED_BYTE,
        m_frameData.data()
    );

    glBindTexture(GL_TEXTURE_2D, 0);
}

void Movie::Draw()
{
    if (m_textureID == 0)
        return;

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, m_textureID);

    glColor4f(1, 1, 1, 1);

    glBegin(GL_QUADS);

    glTexCoord2f(0, 0);
    glVertex2f(0, 0);

    glTexCoord2f(1, 0);
    glVertex2f(1920, 0);

    glTexCoord2f(1, 1);
    glVertex2f(1920, 1080);

    glTexCoord2f(0, 1);
    glVertex2f(0, 1080);

    glEnd();

    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);
}