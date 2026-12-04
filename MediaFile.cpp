#include <iostream>
#include <iomanip>
//#include <chrono>
//#include <ctime>
#include "User.h"
#include "MediaFile.h"
using namespace std;
//string getCurrentDate() {
//	auto now = chrono::system_clock::now();
//	time_t now_time = chrono::system_clock::to_time_t(now);
//	stringstream ss;
//	ss << put_time(localtime(&now_time), "%d.%m.%Y");
//	return ss.str();
//}
MediaFile::MediaFile() {}
MediaFile::MediaFile(int Id, string Title, string Author, string UploadDate, int OwnerId) : id(Id), title(Title), author(Author), uploadDate(UploadDate), ownerId(OwnerId) {
	mediaFileCount++;
}
MediaFile::MediaFile(string Title, string Author, int OwnerId) : id(++mediaFileCount), title(Title), author(Author), uploadDate("Сегодня"), ownerId(OwnerId) {}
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

/* Может быть тут это не нужно */int MediaFile::mediaFilesTable(const vector<shared_ptr<MediaFile>>& mediaFiles) {
	cout << setfill('-') << "+" << setw(237) << "+" << "\n" << setfill(' ');
	cout << left << "|" << setw(236) << /* 38 пробелов */ "                                      Все медиафайлы" << "|" << "\n" << right;
	cout << setfill('-') << "+" << setw(5) << "+" << setw(49) << "+" << setw(49) << "+" << setw(7) << "+" << setw(11) << "+" << setw(13) << "+" << "\n" << setfill(' ');
	cout << left << "|" << setw(4) << /* по 1 пробелу */ " ID " << "|" << setw(48) << /* 20 пробелов */ "                    Название" << "|" << setw(48) << /* 21 пробел */ "                     Автор" << "|" << setw(6) << /* по 1 пробелу */ " Цена " << "|" << setw(10) << "Размер, МБ" << "|" << setw(13) << "Дата загрузки" << "|" << "\n" << right;
	cout << setfill('-') << "+" << setw(5) << "+" << setw(49) << "+" << setw(49) << "+" << setw(7) << "+" << setw(11) << "+" << setw(13) << "+" << "\n" << setfill(' ');
	for (int i = 0; i < mediaFiles.size(); i++) cout << left << "|" << "\n" << right;
	if (getMediaFileCount() == 0) {
		cout << left << "+" << setw(236) << "Нет ни одного медиафайла" << "+" << "\n" << right;
		cout << setfill('-') << " + " << setw(237) << " + " << "\n" << setfill(' ');
	} else cout << setfill('-') << "+" << setw(5) << "+" << setw(49) << "+" << setw(49) << "+" << setw(7) << "+" << setw(11) << "+" << setw(13) << "+" << "\n" << setfill(' ');
	return getMediaFileCount();
}