#include <cmath>
#include "User.h"
#include "VideoFile.h"
using namespace std;
VideoFile::VideoFile(int Id, string Title, string Author, int FileSize, string UploadDate, int OwnerId, bool IsAvailableForSale, int Duration, int Width, int Height) : MediaFile(Id, Title, Author, UploadDate, OwnerId, IsAvailableForSale), fileSize(FileSize), duration(Duration), width(Width), height(Height) {}
VideoFile::VideoFile(string Title, string Author, int FileSize, int OwnerId, int Duration, int Width, int Height) : MediaFile(Title, Author, OwnerId), fileSize(FileSize), duration(Duration), width(Width), height(Height) {}
VideoFile::VideoFile(const VideoFile& other) : MediaFile(other), fileSize(other.fileSize), duration(other.duration), width(other.width), height(other.height) {}
VideoFile::~VideoFile() {}

float VideoFile::getPrice() const { return -1; }
float VideoFile::getFileSize() const { return round(fileSize / 10485.76) / 100.0; }
int VideoFile::getDuration() const { return duration; }
int VideoFile::getWidth() const { return width; }
int VideoFile::getHeight() const { return height; }
MediaType VideoFile::getMediaType() const { return MediaType::VIDEO; }
LicenseType VideoFile::getLicenseType() const { return LicenseType::NULLTYPE; }

void VideoFile::setFileSize(int FileSize) { fileSize = FileSize; }
void VideoFile::setDuration(int Duration) { duration = Duration; }
void VideoFile::setWidth(int Width) { width = Width; }
void VideoFile::setHeight(int Height) { height = Height; }
void VideoFile::setModerationStatus(ModerationStatus status) {
	cout << "Это нельзя было вызывать!\n";
}

void VideoFile::buyMediaFile(int BuyerId) {
	cout << "Это нельзя было вызывать!\n";
}

void VideoFile::informationToCheck() const {
	cout << "Это нельзя было вызывать!\n";
}

void VideoFile::saveMediaFileToFile(ofstream& ffiles) const {
	ffiles << "VIDEO_FILE\t";
	ffiles << id << "\t";
	ffiles << title << "\t";
	ffiles << author << "\t";
	ffiles << uploadDate << "\t";
	ffiles << ownerId << "\t";
	ffiles << duration << "\t";
	ffiles << width << "\t";
	ffiles << height << "\n";
}