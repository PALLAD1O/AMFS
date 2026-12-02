#include <iostream>
#include "StockVideo.h"
using namespace std;
StockVideo::StockVideo(int Id, std::string Title, std::string Author, int Price, int FileSize, std::string UploadDate, ModerationStatus Status, int OwnerId, int Duration, int Width, int Height, int DownloadCount, bool IsRoyaltyFree) : VideoFile(Id, Title, Author, FileSize, UploadDate, OwnerId, Duration, Width, Height), status(Status), price(Price), downloadCount(DownloadCount), isRoyaltyFree(IsRoyaltyFree) {}
StockVideo::StockVideo(std::string Title, std::string Author, int Price, int FileSize, int OwnerId, int Duration, int Width, int Height, bool IsRoyaltyFree) : VideoFile(Title, Author, FileSize, OwnerId, Duration, Width, Height), status(ModerationStatus::PENDING), price(Price), downloadCount(0), isRoyaltyFree(IsRoyaltyFree) {}
StockVideo::StockVideo(const StockVideo& other) : VideoFile(other), status(other.status), price(other.price), downloadCount(other.downloadCount), isRoyaltyFree(other.isRoyaltyFree) {}
StockVideo::~StockVideo() {}

ModerationStatus StockVideo::getModerationStatus() const { return status; }
float StockVideo::getPrice() const { return price / 100.0; }
int StockVideo::getDownloadCount() const { return downloadCount; }
bool StockVideo::getIsRoyaltyFree() const { return isRoyaltyFree; }
LicenseType StockVideo::getLicenseType() const { return LicenseType::STOCK; }

void StockVideo::setModerationStatus(ModerationStatus Status) { status = Status; }
void StockVideo::setPrice(int Price) { price = Price; }
void StockVideo::setDownloadCount(int DownloadCount) { downloadCount = DownloadCount; }
void StockVideo::setIsRoyaltyFree(bool IsRoyaltyFree) { isRoyaltyFree = IsRoyaltyFree; }