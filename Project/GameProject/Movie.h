#pragma once

#include<Windows.h>
#include<mfapi.h>
#include<mfidl.h>
#include<mfreadwrite.h>
#include<string>

class Movie
{
private:
	IMFSourceReader* m_reader;
	bool m_isPlaying;
	bool m_isFinished;
	bool m_mfStarted;
public:
	Movie();
	~Movie();

	bool Load(const wchar_t* path);
	void Play();
	void Update();
	void Stop();

	bool IsFinished()const { return m_isFinished; }
};