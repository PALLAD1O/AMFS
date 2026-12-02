#include <iostream>
#include "VideoFile.h"
using namespace std;
VideoFile::VideoFile(int Id, string Title, string Author, int FileSize, string UploadDate, int OwnerId, int Duration, int Width, int Height) : MediaFile(Id, Title, Author, UploadDate, OwnerId), fileSize(FileSize), duration(Duration), width(Width), height(Height) {}
VideoFile::VideoFile(string Title, string Author, int FileSize, int OwnerId, int Duration, int Width, int Height) : MediaFile(Title, Author, OwnerId), fileSize(FileSize), duration(Duration), width(Width), height(Height) {}
VideoFile::VideoFile(const VideoFile& other) : MediaFile(other), fileSize(other.fileSize), duration(other.duration), width(other.width), height(other.height) {}
VideoFile::~VideoFile() {}

int VideoFile::getFileSize() const { return fileSize; }
int VideoFile::getDuration() const { return duration; }
int VideoFile::getWidth() const { return width; }
int VideoFile::getHeight() const { return height; }
MediaType VideoFile::getMediaType() const { return MediaType::VIDEO; }
LicenseType VideoFile::getLicenseType() const { return LicenseType::NULLTYPE; }

void VideoFile::setFileSize(int FileSize) { fileSize = FileSize; }
void VideoFile::setDuration(int Duration) { duration = Duration; }
void VideoFile::setWidth(int Width) { width = Width; }
void VideoFile::setHeight(int Height) { height = Height; }

shared_ptr<MediaFile>& VideoFile::createMediaFile(const shared_ptr<User>& user) {
	int duration, width, height;
	string title, author;
	cout << "Введите название видео: ";
	do {
		getline(cin, title);
		if (title == "") {
			cout << "Введите корректное название: ";
		}
	} while (title == "");
	cout << "Введите имя (псевдоним) автора видео: ";
	do {
		getline(cin, author);
		if (author == "") {
			cout << "Введите корректное имя: ";
		}
	} while (author == "");
	cout << "Введите продолжительность видео в секундах: ";
	while (!(cin >> duration) || duration <= 0 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cout << "Введите ширину изображения в пикселях: ";
	while (!(cin >> width) || width <= 0 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cout << "Введите высоту изображения в пикселях: ";
	while (!(cin >> height) || height <= 0 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	int fileSize = width * height * duration;
	shared_ptr<MediaFile> newVideoFile(new VideoFile(title, author, fileSize, user->getUserId(), duration, width, height));
	return newVideoFile;
}