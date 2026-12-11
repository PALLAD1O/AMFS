#include <iostream>
#include "ExclusiveAudio.h"
using namespace std;
ExclusiveAudio::ExclusiveAudio(int Id, string Title, string Author, int Price, int FileSize, string UploadDate, ModerationStatus Status, int OwnerId, bool IsAvailableForSale, int Duration, int Bitrate, string Genre, int BuyerId) : AudioFile(Id, Title, Author, FileSize, UploadDate, OwnerId, IsAvailableForSale, Duration, Bitrate, Genre), status(Status), price(Price), buyerId(BuyerId) {}
ExclusiveAudio::ExclusiveAudio(string Title, string Author, int Price, int FileSize, int OwnerId, int Duration, int Bitrate, string Genre) : AudioFile(Title, Author, FileSize, OwnerId, Duration, Bitrate, Genre), status(ModerationStatus::PENDING), price(Price), buyerId(0) {}
ExclusiveAudio::ExclusiveAudio(const AudioFile& baseFile, int Price) : AudioFile(baseFile), status(ModerationStatus::PENDING), price(Price), buyerId(0) {
	isAvailableForSale = true;
}
ExclusiveAudio::ExclusiveAudio(const ExclusiveAudio& other) : AudioFile(other), status(other.status), price(other.price), buyerId(other.buyerId) {}
ExclusiveAudio::~ExclusiveAudio() {}

ModerationStatus ExclusiveAudio::getModerationStatus() const { return status; }
float ExclusiveAudio::getPrice() const { return price / 100.0; }
int ExclusiveAudio::getBuyerId() const { return buyerId; }
LicenseType ExclusiveAudio::getLicenseType() const { return LicenseType::EXCLUSIVE; }
int ExclusiveAudio::getSoldMediaFileCount() const {
	if (buyerId == 0) return 0;
	else return 1;
}

void ExclusiveAudio::setModerationStatus(ModerationStatus Status) { status = Status; }
void ExclusiveAudio::setPrice(int Price) { price = Price; }
void ExclusiveAudio::setBuyerId(int BuyerId) { buyerId = BuyerId; }

void ExclusiveAudio::buyMediaFile(int BuyerId) {
	setBuyerId(BuyerId);
	isAvailableForSale = false;
}

void ExclusiveAudio::informationToCheck() const {
	cout << "Тип:              Аудио" << "\n";
	cout << "Название:         " << getTitle() << "\n";
	cout << "Автор:            " << getAuthor() << "\n";
	cout << "Дата загрузки:    " << getUploadDate() << "\n";
	cout << "ID владельца:     " << getOwnerId() << "\n";
	cout << "Длительность (с): " << getDuration() << "\n";
	cout << "Битрейт (Кбит/с): " << getBitrate() << "\n";
	cout << "Размер (Мб):      " << getFileSize() << "\n";
	cout << "Жанр:             " << getGenre() << "\n";
	cout << "Тип лицензии:     Эксклюзивная" << "\n";
	cout << "Цена (руб):       " << getPrice() << "\n";
}

void ExclusiveAudio::saveMediaFileToFile(ofstream& ffiles) const {
	ffiles << "EXCLUSIVE_AUDIO\t";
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
	ffiles << buyerId << "\n";
}