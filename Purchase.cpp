//#include <chrono>
//#include <ctime>
#include <filesystem>
#include <fstream>
#include <sstream>
#include "Purchase.h"
using namespace std;
//string getCurrentDate() {
//	auto now = chrono::system_clock::now();
//	time_t now_time = chrono::system_clock::to_time_t(now);
//	stringstream ss;
//	ss << put_time(localtime(&now_time), "%d.%m.%Y");
//	return ss.str();
//}
Purchase::Purchase(int PurchaseId, int UserId, int MediaId, LicenseType Type, string Date, double Price) : purchaseId(PurchaseId), userId(UserId), mediaId(MediaId), type(Type), date(Date), price(Price) {
	purchaseCount++;
}
Purchase::Purchase(int UserId, int MediaId, LicenseType Type, double Price) : purchaseId(++purchaseCount), userId(UserId), mediaId(MediaId), type(Type), date("Сегодня"), price(Price) {}
Purchase::Purchase(const Purchase& other) {}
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