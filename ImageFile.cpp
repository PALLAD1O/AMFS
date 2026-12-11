#include <cmath>
#include "User.h"
#include "ImageFile.h"
using namespace std;
ImageFile::ImageFile(int Id, std::string Title, std::string Author, int FileSize, std::string UploadDate, int OwnerId, bool IsAvailableForSale, int Width, int Height, ColorModel ColorModel) : MediaFile(Id, Title, Author, UploadDate, OwnerId, IsAvailableForSale), fileSize(FileSize), width(Width), height(Height), colorModel(ColorModel) {}
ImageFile::ImageFile(std::string Title, std::string Author, int FileSize, int OwnerId, int Width, int Height, ColorModel ColorModel) : MediaFile(Title, Author, OwnerId), fileSize(FileSize), width(Width), height(Height), colorModel(ColorModel) {}
ImageFile::ImageFile(const ImageFile& other) : MediaFile(other), fileSize(other.fileSize), width(other.width), height(other.height), colorModel(other.colorModel) {}
ImageFile::~ImageFile() {}

float ImageFile::getPrice() const { return -1; }
float ImageFile::getFileSize() const { return round(fileSize / 10485.76) / 100.0; }
int ImageFile::getWidth() const { return width; }
int ImageFile::getHeight() const { return height; }
ColorModel ImageFile::getColorModel() const { return colorModel; }
MediaType ImageFile::getMediaType() const { return MediaType::IMAGE; }
LicenseType ImageFile::getLicenseType() const { return LicenseType::NULLTYPE; }

void ImageFile::setFileSize(int FileSize) { fileSize = FileSize; }
void ImageFile::setWidth(int Width) { width = Width; }
void ImageFile::setHeight(int Height) { height = Height; }
void ImageFile::setColorModel(ColorModel ColorModel) { colorModel = ColorModel; }
void ImageFile::setModerationStatus(ModerationStatus status) {
	cout << "Это нельзя было вызывать!\n";
}

void ImageFile::buyMediaFile(int BuyerId) {
	cout << "Это нельзя было вызывать!\n";
}

void ImageFile::informationToCheck() const {
	cout << "Это нельзя было вызывать!\n";
}

void ImageFile::saveMediaFileToFile(ofstream& ffiles) const {
	ffiles << "IMAGE_FILE\t";
	ffiles << id << "\t";
	ffiles << title << "\t";
	ffiles << author << "\t";
	ffiles << uploadDate << "\t";
	ffiles << ownerId << "\t";
	ffiles << width << "\t";
	ffiles << height << "\t";
	ffiles << static_cast<int>(colorModel) << "\n";
}