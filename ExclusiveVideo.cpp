#include <iostream>
#include "ExclusiveVideo.h"
using namespace std;
ExclusiveVideo::ExclusiveVideo(int Id, string Title, string Author, int Price, int FileSize, string UploadDate, ModerationStatus Status, int OwnerId, bool IsAvailableForSale, int Duration, int Width, int Height, int BuyerId) : VideoFile(Id, Title, Author, FileSize, UploadDate, OwnerId, IsAvailableForSale, Duration, Width, Height), status(Status), price(Price), buyerId(BuyerId) {}
ExclusiveVideo::ExclusiveVideo(string Title, string Author, int Price, int FileSize, int OwnerId, int Duration, int Width, int Height) : VideoFile(Title, Author, FileSize, OwnerId, Duration, Width, Height), status(ModerationStatus::PENDING), price(Price), buyerId(0) {}
ExclusiveVideo::ExclusiveVideo(const VideoFile& baseFile, int Price) : VideoFile(baseFile), status(ModerationStatus::PENDING), price(Price), buyerId(0) {
	isAvailableForSale = true;
}
ExclusiveVideo::ExclusiveVideo(const ExclusiveVideo& other) : VideoFile(other), status(other.status), price(other.price), buyerId(other.buyerId) {}
ExclusiveVideo::~ExclusiveVideo() {}

ModerationStatus ExclusiveVideo::getModerationStatus() const { return status; }
float ExclusiveVideo::getPrice() const { return price / 100.0; }
int ExclusiveVideo::getBuyerId() const { return buyerId; }
LicenseType ExclusiveVideo::getLicenseType() const { return LicenseType::EXCLUSIVE; }
int ExclusiveVideo::getSoldMediaFileCount() const {
	if (buyerId == 0) return 0;
	else return 1;
}

void ExclusiveVideo::setModerationStatus(ModerationStatus Status) { status = Status; }
void ExclusiveVideo::setPrice(int Price) { price = Price; }
void ExclusiveVideo::setBuyerId(int BuyerId) { buyerId = BuyerId; }

void ExclusiveVideo::buyMediaFile(int BuyerId) {
	setBuyerId(BuyerId);
	isAvailableForSale = false;
}

void ExclusiveVideo::informationToCheck() const {
	cout << "Тип:              Видео" << "\n";
	cout << "Название:         " << getTitle() << "\n";
	cout << "Автор:            " << getAuthor() << "\n";
	cout << "Дата загрузки:    " << getUploadDate() << "\n";
	cout << "ID владельца:     " << getOwnerId() << "\n";
	cout << "Ширина (px):      " << getWidth() << "\n";
	cout << "Высота (px):      " << getHeight() << "\n";
	cout << "Длительность (с): " << getDuration() << "\n";
	cout << "Размер (Мб):      " << getFileSize() << "\n";
	cout << "Тип лицензии:     Эксклюзивная" << "\n";
	cout << "Цена (руб):       " << getPrice() << "\n";
}

void ExclusiveVideo::saveMediaFileToFile(ofstream& ffiles) const {
	ffiles << "EXCLUSIVE_VIDEO\t";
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
	ffiles << buyerId << "\n";
}