#include "ExclusiveImage.h"
using namespace std;
ExclusiveImage::ExclusiveImage(int Id, string Title, string Author, int Price, int FileSize, string UploadDate, ModerationStatus Status, int OwnerId, int Width, int Height, ColorModel ColorModel, int BuyerId) : ImageFile(Id, Title, Author, FileSize, UploadDate, OwnerId, Width, Height, ColorModel), status(Status), price(Price), buyerId(BuyerId) {}
ExclusiveImage::ExclusiveImage(string Title, string Author, int Price, int FileSize, int OwnerId, int Width, int Height, ColorModel ColorModel) : ImageFile(Title, Author, FileSize, OwnerId, Width, Height, ColorModel), status(ModerationStatus::PENDING), price(Price), buyerId(0) {}
ExclusiveImage::ExclusiveImage(const ImageFile& baseFile, int Price) : ImageFile(baseFile), status(ModerationStatus::PENDING), price(Price), buyerId(0) {}
ExclusiveImage::ExclusiveImage(const ExclusiveImage& other) : ImageFile(other), status(other.status), price(other.price), buyerId(other.buyerId) {}
ExclusiveImage::~ExclusiveImage() {}

ModerationStatus ExclusiveImage::getModerationStatus() const { return status; }
float ExclusiveImage::getPrice() const { return price / 100.0; }
int ExclusiveImage::getBuyerId() const { return buyerId; }
LicenseType ExclusiveImage::getLicenseType() const { return LicenseType::EXCLUSIVE; }

void ExclusiveImage::setModerationStatus(ModerationStatus Status) { status = Status; }
void ExclusiveImage::setPrice(int Price) { price = Price; }
void ExclusiveImage::setBuyerId(int BuyerId) { buyerId = BuyerId; }

void ExclusiveImage::saveMediaFileToFile(ofstream& ffiles) const {
	ffiles << "STOCK_IMAGE\t";
	ffiles << id << "\t";
	ffiles << title << "\t";
	ffiles << author << "\t";
	ffiles << uploadDate << "\t";
	ffiles << ownerId << "\t";
	ffiles << fileSize << "\t";
	ffiles << width << "\t";
	ffiles << height << "\t";
	ffiles << static_cast<int>(colorModel) << "\t";
	ffiles << static_cast<int>(status) << "\t";
	ffiles << price << "\t";
	ffiles << buyerId << "\n";
}