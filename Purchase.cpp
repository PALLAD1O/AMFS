#include <ctime>
#include <filesystem>
#include <fstream>
#include <sstream>
#include "Purchase.h"
using namespace std;
string getCurrentDate();
Purchase::Purchase(int PurchaseId, int UserId, int MediaId, LicenseType Type, string Date, double Price) : purchaseId(PurchaseId), userId(UserId), mediaId(MediaId), type(Type), date(Date), price(Price) {
	purchaseCount++;
}
Purchase::Purchase(int UserId, int MediaId, LicenseType Type, double Price) : purchaseId(++purchaseCount), userId(UserId), mediaId(MediaId), type(Type), date(getCurrentDate()), price(Price) {}
Purchase::Purchase(const Purchase& other) : purchaseId(other.purchaseId), userId(other.userId), mediaId(other.mediaId), type(other.type), date(other.date), price(other.price) {}
Purchase::~Purchase() {}

int Purchase::getPurchaseCount() { return purchaseCount; }
int Purchase::getPurchaseId() { return purchaseId; }
int Purchase::getUserId() { return userId; }
int Purchase::getMediaId() { return mediaId; }
LicenseType Purchase::getType() { return type; }
string Purchase::getDate() { return date; }
double Purchase::getPrice() { return price; }

void Purchase::setPurchaseCount(int PurchaseCount) { purchaseCount = PurchaseCount; }
void Purchase::setPurchaseId(int PurchaseId) { purchaseId = PurchaseId; }
void Purchase::setUserId(int UserId) { userId = UserId; }
void Purchase::setMediaId(int MediaId) { mediaId = MediaId; }
void Purchase::setType(LicenseType Type) { type = Type; }
void Purchase::setDate(string Date) { date = Date; }
void Purchase::setPrice(double Price) { price = Price; }