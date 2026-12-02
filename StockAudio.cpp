#include <iostream>
#include "StockAudio.h"
using namespace std;
StockAudio::StockAudio(int Id, std::string Title, std::string Author, int Price, int FileSize, std::string UploadDate, ModerationStatus Status, int OwnerId, int Duration, int Bitrate, std::string Genre, int DownloadCount, bool IsRoyaltyFree) : AudioFile(Id, Title, Author, FileSize, UploadDate, OwnerId, Duration, Bitrate, Genre), status(Status), price(Price), downloadCount(DownloadCount), isRoyaltyFree(IsRoyaltyFree) {}
StockAudio::StockAudio(std::string Title, std::string Author, int Price, int FileSize, int OwnerId, int Duration, int Bitrate, std::string Genre, bool IsRoyaltyFree) : AudioFile(Title, Author, FileSize, OwnerId, Duration, Bitrate, Genre), status(ModerationStatus::PENDING), price(Price), downloadCount(0), isRoyaltyFree(IsRoyaltyFree) {}
StockAudio::StockAudio(const StockAudio& other) : AudioFile(other), status(other.status), price(other.price), downloadCount(other.downloadCount), isRoyaltyFree(other.isRoyaltyFree) {}
StockAudio::~StockAudio() {}

ModerationStatus StockAudio::getModerationStatus() const { return status; }
float StockAudio::getPrice() const { return price / 100.0; }
int StockAudio::getDownloadCount() const { return downloadCount; }
bool StockAudio::getIsRoyaltyFree() const { return isRoyaltyFree; }
LicenseType StockAudio::getLicenseType() const { return LicenseType::STOCK; }

void StockAudio::setModerationStatus(ModerationStatus Status) { status = Status; }
void StockAudio::setPrice(int Price) { price = Price; }
void StockAudio::setDownloadCount(int DownloadCount) { downloadCount = DownloadCount; }
void StockAudio::setIsRoyaltyFree(bool IsRoyaltyFree) { isRoyaltyFree = IsRoyaltyFree; }