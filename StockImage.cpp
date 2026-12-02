#include "StockImage.h"
StockImage::StockImage(int Id, std::string Title, std::string Author, int Price, int FileSize, std::string UploadDate, ModerationStatus Status, int OwnerId, int Width, int Height, ColorModel ColorModel, int DownloadCount, bool IsRoyaltyFree) : ImageFile(Id, Title, Author, FileSize, UploadDate, OwnerId, Width, Height, ColorModel), status(Status), price(Price), downloadCount(DownloadCount), isRoyaltyFree(IsRoyaltyFree) {}
StockImage::StockImage(std::string Title, std::string Author, int Price, int FileSize, int OwnerId, int Width, int Height, ColorModel ColorModel, bool IsRoyaltyFree) : ImageFile(Title, Author, FileSize, OwnerId, Width, Height, ColorModel), status(ModerationStatus::PENDING), price(Price), downloadCount(0), isRoyaltyFree(IsRoyaltyFree) {}
StockImage::StockImage(const StockImage& other) : ImageFile(other), status(other.status), price(other.price), downloadCount(other.downloadCount), isRoyaltyFree(other.isRoyaltyFree) {}
StockImage::~StockImage() {}

ModerationStatus StockImage::getModerationStatus() const { return status; }
float StockImage::getPrice() const { return price / 100.0; }
int StockImage::getDownloadCount() const { return downloadCount; }
bool StockImage::getIsRoyaltyFree() const { return isRoyaltyFree; }
LicenseType StockImage::getLicenseType() const { return LicenseType::STOCK; }

void StockImage::setModerationStatus(ModerationStatus Status) { status = Status; }
void StockImage::setPrice(int Price) { price = Price; }
void StockImage::setDownloadCount(int DownloadCount) { downloadCount = DownloadCount; }
void StockImage::setIsRoyaltyFree(bool IsRoyaltyFree) { isRoyaltyFree = IsRoyaltyFree; }