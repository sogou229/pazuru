#pragma once

#include<Windows.h>
#include<mfapi.h>
#include<mfidl.h>
#include<mfreadwrite.h>
#include<string>
#include <vector>


class Movie
{
private:
	IMFSourceReader* m_reader;
	bool m_isPlaying;
	bool m_isFinished;
	bool m_mfStarted;
	bool CreateTexture();

	void UpdateTexture();

	UINT32 m_videoWidth;
	UINT32 m_videoHeight;

	std::vector<BYTE> m_frameData;

	GLuint m_textureID;
public:
	Movie();
	~Movie();

	bool Load(const wchar_t* path);
	void Play();
	void Update();
	void Stop();
	void Draw();

	bool IsFinished()const { return m_isFinished; }
};