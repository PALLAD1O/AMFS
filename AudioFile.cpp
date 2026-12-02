#include <iostream>
#include "AudioFile.h"
using namespace std;
AudioFile::AudioFile(int Id, string Title, string Author, int FileSize, string UploadDate, int OwnerId, int Duration, int Bitrate, string Genre) : MediaFile(Id, Title, Author, UploadDate, OwnerId), fileSize(FileSize), duration(Duration), bitrate(Bitrate), genre(Genre) {}
AudioFile::AudioFile(string Title, string Author, int FileSize, int OwnerId, int Duration, int Bitrate, string Genre) : MediaFile(Title, Author, OwnerId), fileSize(FileSize), duration(Duration), bitrate(Bitrate), genre(Genre) {}
AudioFile::AudioFile(const AudioFile& other) : MediaFile(other), fileSize(other.fileSize), duration(other.duration), bitrate(other.bitrate), genre(other.genre) {}
AudioFile::~AudioFile() {}

int AudioFile::getFileSize() const { return fileSize; }
int AudioFile::getDuration() const { return duration; }
int AudioFile::getBitrate() const { return bitrate; }
string AudioFile::getGenre() const { return genre; }
MediaType AudioFile::getMediaType() const { return MediaType::AUDIO; }
LicenseType AudioFile::getLicenseType() const { return LicenseType::NULLTYPE; }

void AudioFile::setFileSize(int FileSize) { fileSize = FileSize; }
void AudioFile::setDuration(int Duration) { duration = Duration; }
void AudioFile::setBitrate(int Bitrate) { bitrate = Bitrate; }
void AudioFile::setGenre(string Genre) { genre = Genre; }

shared_ptr<MediaFile>& AudioFile::createMediaFile(const shared_ptr<User>& user) {
	int duration, bitrate;
	string title, author, genre;
	cout << "Введите название аудио: ";
	do {
		getline(cin, title);
		if (title == "") {
			cout << "Введите корректное название: ";
		}
	} while (title == "");
	cout << "Введите имя (псевдоним) автора аудио: ";
	do {
		getline(cin, author);
		if (author == "") {
			cout << "Введите корректное имя: ";
		}
	} while (author == "");
	cout << "Введите продолжительность аудио в секундах: ";
	while (!(cin >> duration) || duration <= 0 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cout << "Введите битрейт в кбит/с: ";
	while (!(cin >> bitrate) || bitrate <= 0 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();
	cout << "Введите жанр: ";
	do {
		getline(cin, genre);
		if (genre == "") {
			cout << "Введите корректное название: ";
		}
	} while (genre == "");
	int fileSize = duration * bitrate;
	shared_ptr<MediaFile> newAudioFile(new AudioFile(title, author, fileSize, user->getUserId(), duration, bitrate, genre));
	return newAudioFile;
}