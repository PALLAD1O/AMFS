#include <iostream>
#include "ExclusiveImage.h"
using namespace std;
ExclusiveImage::ExclusiveImage(int Id, string Title, string Author, int Price, int FileSize, string UploadDate, ModerationStatus Status, int OwnerId, int Width, int Height, ColorModel ColorModel, int BuyerId) : ImageFile(Id, Title, Author, FileSize, UploadDate, OwnerId, Width, Height, ColorModel), status(Status), price(Price), buyerId(BuyerId) {}
ExclusiveImage::ExclusiveImage(std::string Title, string Author, int Price, int FileSize, int OwnerId, int Width, int Height, ColorModel ColorModel) : ImageFile(Title, Author, FileSize, OwnerId, Width, Height, ColorModel), status(ModerationStatus::PENDING), price(Price), buyerId(0) {}
ExclusiveImage::ExclusiveImage(const ExclusiveImage& other) : ImageFile(other), status(other.status), price(other.price), buyerId(other.buyerId) {}
ExclusiveImage::~ExclusiveImage() {}

ModerationStatus ExclusiveImage::getModerationStatus() const { return status; }
float ExclusiveImage::getPrice() const { return price / 100.0; }
int ExclusiveImage::getBuyerId() const { return buyerId; }
LicenseType ExclusiveImage::getLicenseType() const { return LicenseType::EXCLUSIVE; }

void ExclusiveImage::setModerationStatus(ModerationStatus Status) { status = Status; }
void ExclusiveImage::setPrice(int Price) { price = Price; }
void ExclusiveImage::setBuyerId(int BuyerId) { buyerId = BuyerId; }