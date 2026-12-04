#include <iostream>
#include <iomanip>
#include <chrono>
#include <ctime>
#include "User.h"
#include "MediaFile.h"
using namespace std;
string getCurrentDate() {
	/* Да, это ИИ подсказал */
	time_t now = time(nullptr);
	tm localTime;
	localtime_s(&localTime, &now);
	char buffer[11];
	strftime(buffer, sizeof(buffer), "%d.%m.%Y", &localTime);
	return string(buffer);
}
MediaFile::MediaFile(int Id, string Title, string Author, string UploadDate, int OwnerId) : id(Id), title(Title), author(Author), uploadDate(UploadDate), ownerId(OwnerId) {
	mediaFileCount++;
}
MediaFile::MediaFile(string Title, string Author, int OwnerId) : id(++mediaFileCount), title(Title), author(Author), uploadDate(getCurrentDate()), ownerId(OwnerId) {}
MediaFile::MediaFile(const MediaFile& other) : id(other.id), title(other.title), author(other.author), uploadDate(other.uploadDate), ownerId(other.ownerId) {}
MediaFile::~MediaFile() {}

int MediaFile::getMediaFileCount() { return mediaFileCount; }
int MediaFile::getId() const { return id; }
string MediaFile::getTitle() const { return title; }
string MediaFile::getAuthor() const { return author; }
string MediaFile::getUploadDate() const { return uploadDate; }
int MediaFile::getOwnerId() const { return ownerId; }
int MediaFile::getSoldMediaFileCount() const { return 0; }

void MediaFile::setMediaFileCount(int MediaFileCount) { mediaFileCount = MediaFileCount; }
void MediaFile::setTitle(string Title) { title = Title; }
void MediaFile::setAuthor(string Author) { author = Author; }
void MediaFile::setUploadDate(string UploadDate) { uploadDate = UploadDate; }
void MediaFile::setOwnerId(int OwnerId) { ownerId = OwnerId; }

int MediaFile::mediaFilesTable(const vector<shared_ptr<MediaFile>>& mediaFiles) {
	cout << setfill('-') << "+" << setw(116) << "+" << "\n" << setfill(' ');
	cout << left << "|" << setw(115) << /* 38 пробелов */ "                                      Все медиафайлы" << "|" << "\n" << right;
	cout << setfill('-') << "+" << setw(5) << "+" << setw(33) << "+" << setw(33) << "+" << setw(13) << "+" << setw(7) << "+" << setw(11) << "+" << setw(14) << "+" << "\n" << setfill(' ');
	cout << left << "|" << setw(4) << /* по 1 пробелу */ " ID " << "|" << setw(32) << /* 12 пробелов */ "            Название" << "|" << setw(32) << /* 13 пробелов */ "             Автор" << "|" << setw(12) << "ID владельца" << "|" << setw(6) << /* по 1 пробелу */ " Цена " << "|" << setw(10) << "Размер, МБ" << "|" << setw(13) << "Дата загрузки" << "|" << "\n" << right;
	cout << setfill('-') << "+" << setw(5) << "+" << setw(33) << "+" << setw(33) << "+" << setw(13) << "+" << setw(7) << "+" << setw(11) << "+" << setw(14) << "+" << "\n" << setfill(' ');
	for (shared_ptr<MediaFile> mediaFile : mediaFiles) cout << left << "|" /* ... */ << "|" << "\n" << right;
	if (getMediaFileCount() == 0) {
		cout << left << "|" << setw(115) << "Нет ни одного медиафайла" << "|" << "\n" << right;
		cout << setfill('-') << "+" << setw(116) << "+" << "\n" << setfill(' ');
	} else cout << setfill('-') << "+" << setw(5) << "+" << setw(33) << "+" << setw(33) << "+" << setw(13) << "+" << setw(7) << "+" << setw(11) << "+" << setw(14) << "+" << "\n" << setfill(' ');
	return getMediaFileCount();
}