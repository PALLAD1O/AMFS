#include <iostream>
#include "StockImage.h"
using namespace std;
StockImage::StockImage(int Id, string Title, string Author, int Price, int FileSize, string UploadDate, ModerationStatus Status, int OwnerId, bool IsAvailableForSale, int Width, int Height, ColorModel ColorModel, int DownloadCount, bool IsRoyaltyFree) : ImageFile(Id, Title, Author, FileSize, UploadDate, OwnerId, IsAvailableForSale, Width, Height, ColorModel), status(Status), price(Price), downloadCount(DownloadCount), isRoyaltyFree(IsRoyaltyFree) {}
StockImage::StockImage(string Title, string Author, int Price, int FileSize, int OwnerId, int Width, int Height, ColorModel ColorModel, bool IsRoyaltyFree) : ImageFile(Title, Author, FileSize, OwnerId, Width, Height, ColorModel), status(ModerationStatus::PENDING), price(Price), downloadCount(0), isRoyaltyFree(IsRoyaltyFree) {}
StockImage::StockImage(const ImageFile& baseFile, int Price, bool IsRoyaltyFree) : ImageFile(baseFile), status(ModerationStatus::PENDING), price(Price), downloadCount(0), isRoyaltyFree(IsRoyaltyFree) {
	isAvailableForSale = true;
}
StockImage::StockImage(const StockImage& other) : ImageFile(other), status(other.status), price(other.price), downloadCount(other.downloadCount), isRoyaltyFree(other.isRoyaltyFree) {}
StockImage::~StockImage() {}

ModerationStatus StockImage::getModerationStatus() const { return status; }
float StockImage::getPrice() const { return price / 100.0; }
int StockImage::getDownloadCount() const { return downloadCount; }
bool StockImage::getIsRoyaltyFree() const { return isRoyaltyFree; }
LicenseType StockImage::getLicenseType() const { return LicenseType::STOCK; }
int StockImage::getSoldMediaFileCount() const { return downloadCount; }

void StockImage::setModerationStatus(ModerationStatus Status) { status = Status; }
void StockImage::setPrice(int Price) { price = Price; }
void StockImage::setDownloadCount(int DownloadCount) { downloadCount = DownloadCount; }
void StockImage::setIsRoyaltyFree(bool IsRoyaltyFree) { isRoyaltyFree = IsRoyaltyFree; }

void StockImage::buyMediaFile(int BuyerId) {
	downloadCount++;
}

void StockImage::informationToCheck() const {
	cout << "Тип:              Изображение" << "\n";
	cout << "Название:         " << getTitle() << "\n";
	cout << "Автор:            " << getAuthor() << "\n";
	cout << "Дата загрузки:    " << getUploadDate() << "\n";
	cout << "ID владельца:     " << getOwnerId() << "\n";
	cout << "Ширина (px):      " << getWidth() << "\n";
	cout << "Высота (px):      " << getHeight() << "\n";
	cout << "Цветовая модель:  ";
	if (getColorModel() == ColorModel::RGB) cout << "RGB\n";
	else if (getColorModel() == ColorModel::CMYK) cout << "CMYK\n";
	else if (getColorModel() == ColorModel::HSBHSV) cout << "HSB/HSV\n";
	cout << "Размер (Мб):      " << getFileSize() << "\n";
	cout << "Тип лицензии:     Стоковая" << "\n";
	cout << "Цена (руб):       " << getPrice() << "\n";
}

void StockImage::saveMediaFileToFile(ofstream& ffiles) const {
	ffiles << "STOCK_IMAGE\t";
	ffiles << id << "\t";
	ffiles << title << "\t";
	ffiles << author << "\t";
	ffiles << uploadDate << "\t";
	ffiles << ownerId << "\t";
	ffiles << isAvailableForSale << "\t";
	ffiles << width << "\t";
	ffiles << height << "\t";
	ffiles << static_cast<int>(colorModel) << "\t";
	ffiles << static_cast<int>(status) << "\t";
	ffiles << price << "\t";
	ffiles << downloadCount << "\t";
	ffiles << isRoyaltyFree << "\n";
}