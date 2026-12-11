#include <iostream>
#include "StockAudio.h"
using namespace std;
StockAudio::StockAudio(int Id, string Title, string Author, int Price, int FileSize, string UploadDate, ModerationStatus Status, int OwnerId, bool IsAvailableForSale, int Duration, int Bitrate, string Genre, int DownloadCount, bool IsRoyaltyFree) : AudioFile(Id, Title, Author, FileSize, UploadDate, OwnerId, IsAvailableForSale, Duration, Bitrate, Genre), status(Status), price(Price), downloadCount(DownloadCount), isRoyaltyFree(IsRoyaltyFree) {}
StockAudio::StockAudio(string Title, string Author, int Price, int FileSize, int OwnerId, int Duration, int Bitrate, string Genre, bool IsRoyaltyFree) : AudioFile(Title, Author, FileSize, OwnerId, Duration, Bitrate, Genre), status(ModerationStatus::PENDING), price(Price), downloadCount(0), isRoyaltyFree(IsRoyaltyFree) {}
StockAudio::StockAudio(const AudioFile& baseFile, int Price, bool IsRoyaltyFree) : AudioFile(baseFile), status(ModerationStatus::PENDING), price(Price), downloadCount(0), isRoyaltyFree(IsRoyaltyFree) {
	isAvailableForSale = true;
}
StockAudio::StockAudio(const StockAudio& other) : AudioFile(other), status(other.status), price(other.price), downloadCount(other.downloadCount), isRoyaltyFree(other.isRoyaltyFree) {}
StockAudio::~StockAudio() {}

ModerationStatus StockAudio::getModerationStatus() const { return status; }
float StockAudio::getPrice() const { return price / 100.0; }
int StockAudio::getDownloadCount() const { return downloadCount; }
bool StockAudio::getIsRoyaltyFree() const { return isRoyaltyFree; }
LicenseType StockAudio::getLicenseType() const { return LicenseType::STOCK; }
int StockAudio::getSoldMediaFileCount() const { return downloadCount; }

void StockAudio::setModerationStatus(ModerationStatus Status) { status = Status; }
void StockAudio::setPrice(int Price) { price = Price; }
void StockAudio::setDownloadCount(int DownloadCount) { downloadCount = DownloadCount; }
void StockAudio::setIsRoyaltyFree(bool IsRoyaltyFree) { isRoyaltyFree = IsRoyaltyFree; }

void StockAudio::buyMediaFile(int BuyerId) {
	downloadCount++;
}

void StockAudio::informationToCheck() const {
	cout << "Тип:              Аудио" << "\n";
	cout << "Название:         " << getTitle() << "\n";
	cout << "Автор:            " << getAuthor() << "\n";
	cout << "Дата загрузки:    " << getUploadDate() << "\n";
	cout << "ID владельца:     " << getOwnerId() << "\n";
	cout << "Длительность (с): " << getDuration() << "\n";
	cout << "Битрейт (Кбит/с): " << getBitrate() << "\n";
	cout << "Размер (Мб):      " << getFileSize() << "\n";
	cout << "Жанр:             " << getGenre() << "\n";
	cout << "Тип лицензии:     Стоковая" << "\n";
	cout << "Цена (руб):       " << getPrice() << "\n";
}

void StockAudio::saveMediaFileToFile(ofstream& ffiles) const {
	ffiles << "STOCK_AUDIO\t";
	ffiles << id << "\t";
	ffiles << title << "\t";
	ffiles << author << "\t";
	ffiles << uploadDate << "\t";
	ffiles << ownerId << "\t";
	ffiles << isAvailableForSale << "\t";
	ffiles << duration << "\t";
	ffiles << bitrate << "\t";
	ffiles << genre << "\t";
	ffiles << static_cast<int>(status) << "\t";
	ffiles << price << "\t";
	ffiles << downloadCount << "\t";
	ffiles << isRoyaltyFree << "\n";
}