#include <cmath>
#include "User.h"
#include "AudioFile.h"
using namespace std;
AudioFile::AudioFile(int Id, string Title, string Author, int FileSize, string UploadDate, int OwnerId, bool IsAvailableForSale, int Duration, int Bitrate, string Genre) : MediaFile(Id, Title, Author, UploadDate, OwnerId, IsAvailableForSale), fileSize(FileSize), duration(Duration), bitrate(Bitrate), genre(Genre) {}
AudioFile::AudioFile(string Title, string Author, int FileSize, int OwnerId, int Duration, int Bitrate, string Genre) : MediaFile(Title, Author, OwnerId), fileSize(FileSize), duration(Duration), bitrate(Bitrate), genre(Genre) {}
AudioFile::AudioFile(const AudioFile& other) : MediaFile(other), fileSize(other.fileSize), duration(other.duration), bitrate(other.bitrate), genre(other.genre) {}
AudioFile::~AudioFile() {}

float AudioFile::getPrice() const { return -1; }
float AudioFile::getFileSize() const { return round(fileSize / 10485.76) / 100.0; }
int AudioFile::getDuration() const { return duration; }
int AudioFile::getBitrate() const { return bitrate; }
string AudioFile::getGenre() const { return genre; }
MediaType AudioFile::getMediaType() const { return MediaType::AUDIO; }
LicenseType AudioFile::getLicenseType() const { return LicenseType::NULLTYPE; }

void AudioFile::setFileSize(int FileSize) { fileSize = FileSize; }
void AudioFile::setDuration(int Duration) { duration = Duration; }
void AudioFile::setBitrate(int Bitrate) { bitrate = Bitrate; }
void AudioFile::setGenre(string Genre) { genre = Genre; }
void AudioFile::setModerationStatus(ModerationStatus status) {
	cout << "Это нельзя было вызывать!\n";
}

void AudioFile::buyMediaFile(int BuyerId) {
	cout << "Это нельзя было вызывать!\n";
}

void AudioFile::informationToCheck() const {
	cout << "Это нельзя было вызывать!\n";
}

void AudioFile::saveMediaFileToFile(ofstream& ffiles) const {
	ffiles << "AUDIO_FILE\t";
	ffiles << id << "\t";
	ffiles << title << "\t";
	ffiles << author << "\t";
	ffiles << uploadDate << "\t";
	ffiles << ownerId << "\t";
	ffiles << duration << "\t";
	ffiles << bitrate << "\t";
	ffiles << genre << "\n";
}