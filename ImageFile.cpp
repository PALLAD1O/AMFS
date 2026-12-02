#include "ImageFile.h"
using namespace std;
ImageFile::ImageFile(int Id, std::string Title, std::string Author, int FileSize, std::string UploadDate, int OwnerId, int Width, int Height, ColorModel ColorModel) : MediaFile(Id, Title, Author, UploadDate, OwnerId), fileSize(FileSize), width(Width), height(Height), colorModel(ColorModel) {}
ImageFile::ImageFile(std::string Title, std::string Author, int FileSize, int OwnerId, int Width, int Height, ColorModel ColorModel) : MediaFile(Title, Author, OwnerId), fileSize(FileSize), width(Width), height(Height), colorModel(ColorModel) {}
ImageFile::ImageFile(const ImageFile& other) : MediaFile(other), fileSize(other.fileSize), width(other.width), height(other.height), colorModel(other.colorModel) {}
ImageFile::~ImageFile() {}

int ImageFile::getFileSize() const { return fileSize; }
int ImageFile::getWidth() const { return width; }
int ImageFile::getHeight() const { return height; }
ColorModel ImageFile::getColorModel() const { return colorModel; }
MediaType ImageFile::getMediaType() const { return MediaType::IMAGE; }
LicenseType ImageFile::getLicenseType() const { return LicenseType::NULLTYPE; }

void ImageFile::setFileSize(int FileSize) { fileSize = FileSize; }
void ImageFile::setDuration(int Width) { width = Width; }
void ImageFile::setBitrate(int Height) { height = Height; }
void ImageFile::setColorModel(ColorModel ColorModel) { colorModel = ColorModel; }

shared_ptr<MediaFile>& ImageFile::createMediaFile(const shared_ptr<User>& user) {
	int width, height, colorModelInt;
	string title, author;
	cout << "Введите название изображения: ";
	do {
		getline(cin, title);
		if (title == "") {
			cout << "Введите корректное название: ";
		}
	} while (title == "");
	cout << "Введите имя (псевдоним) автора изображения: ";
	do {
		getline(cin, author);
		if (author == "") {
			cout << "Введите корректное имя: ";
		}
	} while (author == "");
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
	cout << "Выберите цветовую модель: ";
	cout << "\t1. RGB.\n";
	cout << "\t2. CMYK.\n";
	cout << "\t3. HSB/HSV.\n";
	while (!(cin >> colorModelInt) || colorModelInt < 1 || colorModelInt > 3 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	ColorModel colorModel;
	switch (colorModelInt) {
	case 1: colorModel = ColorModel::RGB;
		break;
	case 2: colorModel = ColorModel::CMYK;
		break;
	case 3: colorModel = ColorModel::HSBHSV;
		break;
	}
	int fileSize = width * height * colorModelInt;
	shared_ptr<MediaFile> newImageFile(new ImageFile(title, author, fileSize, user->getUserId(), width, height, colorModel));
	return newImageFile;
}