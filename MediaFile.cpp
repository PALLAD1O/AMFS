#include <iostream>
#include <iomanip>
#include "User.h"
#include "MediaFile.h"
using namespace std;
string getCurrentDate();
MediaFile::MediaFile(int Id, string Title, string Author, string UploadDate, int OwnerId, bool IsAvailableForSale) : id(Id), title(Title), author(Author), uploadDate(UploadDate), ownerId(OwnerId), isAvailableForSale(IsAvailableForSale) {
	mediaFileCount++;
}
MediaFile::MediaFile(string Title, string Author, int OwnerId) : id(++mediaFileCount), title(Title), author(Author), uploadDate(getCurrentDate()), ownerId(OwnerId), isAvailableForSale(false) {}
MediaFile::MediaFile(const MediaFile& other) : id(other.id), title(other.title), author(other.author), uploadDate(other.uploadDate), ownerId(other.ownerId), isAvailableForSale(other.isAvailableForSale) {}
MediaFile::~MediaFile() {}

int MediaFile::getMediaFileCount() { return mediaFileCount; }
int MediaFile::getId() const { return id; }
string MediaFile::getTitle() const { return title; }
string MediaFile::getAuthor() const { return author; }
string MediaFile::getUploadDate() const { return uploadDate; }
int MediaFile::getOwnerId() const { return ownerId; }
bool MediaFile::getIsAvailableForSale() const { return isAvailableForSale; }
int MediaFile::getSoldMediaFileCount() const { return 0; }
ModerationStatus MediaFile::getModerationStatus() const { return ModerationStatus::NULLSTATUS; }

void MediaFile::setMediaFileCount(int MediaFileCount) { mediaFileCount = MediaFileCount; }
void MediaFile::setTitle(string Title) { title = Title; }
void MediaFile::setAuthor(string Author) { author = Author; }
void MediaFile::setUploadDate(string UploadDate) { uploadDate = UploadDate; }
void MediaFile::setOwnerId(int OwnerId) { ownerId = OwnerId; }
void MediaFile::setIsAvailableForSale(bool IsAvailableForSale) { isAvailableForSale = IsAvailableForSale; }

ostream& operator<<(ostream& os, const MediaFile& file) {
	os << "ID: " << file.id << " " << file.title << " (Автор: " << file.author << ", Дата: " << file.uploadDate << ", Владелец ID: " << file.ownerId << ")";
	return os;
}