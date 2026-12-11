#include <iostream>
#include "StockVideo.h"
using namespace std;
StockVideo::StockVideo(int Id, string Title, string Author, int Price, int FileSize, string UploadDate, ModerationStatus Status, int OwnerId, bool IsAvailableForSale, int Duration, int Width, int Height, int DownloadCount, bool IsRoyaltyFree) : VideoFile(Id, Title, Author, FileSize, UploadDate, OwnerId, IsAvailableForSale, Duration, Width, Height), status(Status), price(Price), downloadCount(DownloadCount), isRoyaltyFree(IsRoyaltyFree) {}
StockVideo::StockVideo(string Title, string Author, int Price, int FileSize, int OwnerId, int Duration, int Width, int Height, bool IsRoyaltyFree) : VideoFile(Title, Author, FileSize, OwnerId, Duration, Width, Height), status(ModerationStatus::PENDING), price(Price), downloadCount(0), isRoyaltyFree(IsRoyaltyFree) {}
StockVideo::StockVideo(const VideoFile& baseFile, int Price, bool IsRoyaltyFree) : VideoFile(baseFile), status(ModerationStatus::PENDING), price(Price), downloadCount(0), isRoyaltyFree(IsRoyaltyFree) {
	isAvailableForSale = true;
}
StockVideo::StockVideo(const StockVideo& other) : VideoFile(other), status(other.status), price(other.price), downloadCount(other.downloadCount), isRoyaltyFree(other.isRoyaltyFree) {}
StockVideo::~StockVideo() {}

ModerationStatus StockVideo::getModerationStatus() const { return status; }
float StockVideo::getPrice() const { return price / 100.0; }
int StockVideo::getDownloadCount() const { return downloadCount; }
bool StockVideo::getIsRoyaltyFree() const { return isRoyaltyFree; }
LicenseType StockVideo::getLicenseType() const { return LicenseType::STOCK; }
int StockVideo::getSoldMediaFileCount() const { return downloadCount; }

void StockVideo::setModerationStatus(ModerationStatus Status) { status = Status; }
void StockVideo::setPrice(int Price) { price = Price; }
void StockVideo::setDownloadCount(int DownloadCount) { downloadCount = DownloadCount; }
void StockVideo::setIsRoyaltyFree(bool IsRoyaltyFree) { isRoyaltyFree = IsRoyaltyFree; }

void StockVideo::buyMediaFile(int BuyerId) {
	downloadCount++;
}

void StockVideo::informationToCheck() const {
	cout << "Тип:              Видео" << "\n";
	cout << "Название:         " << getTitle() << "\n";
	cout << "Автор:            " << getAuthor() << "\n";
	cout << "Дата загрузки:    " << getUploadDate() << "\n";
	cout << "ID владельца:     " << getOwnerId() << "\n";
	cout << "Ширина (px):      " << getWidth() << "\n";
	cout << "Высота (px):      " << getHeight() << "\n";
	cout << "Длительность (с): " << getDuration() << "\n";
	cout << "Размер (Мб):      " << getFileSize() << "\n";
	cout << "Тип лицензии:     Стоковая" << "\n";
	cout << "Цена (руб):       " << getPrice() << "\n";
}

void StockVideo::saveMediaFileToFile(ofstream& ffiles) const {
	ffiles << "STOCK_VIDEO\t";
	ffiles << id << "\t";
	ffiles << title << "\t";
	ffiles << author << "\t";
	ffiles << uploadDate << "\t";
	ffiles << ownerId << "\t";
	ffiles << isAvailableForSale << "\t";
	ffiles << duration << "\t";
	ffiles << width << "\t";
	ffiles << height << "\t";
	ffiles << static_cast<int>(status) << "\t";
	ffiles << price << "\t";
	ffiles << downloadCount << "\t";
	ffiles << isRoyaltyFree << "\n";
}