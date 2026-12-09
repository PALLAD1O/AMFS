#include <filesystem>
#include <fstream>
#include <sstream>
#include "Purchase.h"
#include "User.h"
using namespace std;
string getCurrentDate();
Purchase::Purchase(int PurchaseId, int UserId, int MediaId, LicenseType Type, string Date, int Price) : purchaseId(PurchaseId), userId(UserId), mediaId(MediaId), type(Type), date(Date), price(Price) {
	purchaseCount++;
}
Purchase::Purchase(int UserId, int MediaId, LicenseType Type, int Price) : purchaseId(++purchaseCount), userId(UserId), mediaId(MediaId), type(Type), date(getCurrentDate()), price(Price) {}
Purchase::Purchase(const Purchase& other) : purchaseId(other.purchaseId), userId(other.userId), mediaId(other.mediaId), type(other.type), date(other.date), price(other.price) {}
Purchase::~Purchase() {}

int Purchase::getPurchaseCount() { return purchaseCount; }
int Purchase::getPurchaseId() { return purchaseId; }
int Purchase::getUserId() { return userId; }
int Purchase::getMediaId() { return mediaId; }
LicenseType Purchase::getType() { return type; }
string Purchase::getDate() { return date; }
float Purchase::getPrice() { return price / 100.0; }

void Purchase::setPurchaseCount(int PurchaseCount) { purchaseCount = PurchaseCount; }
void Purchase::setPurchaseId(int PurchaseId) { purchaseId = PurchaseId; }
void Purchase::setUserId(int UserId) { userId = UserId; }
void Purchase::setMediaId(int MediaId) { mediaId = MediaId; }
void Purchase::setType(LicenseType Type) { type = Type; }
void Purchase::setDate(string Date) { date = Date; }
void Purchase::setPrice(int Price) { price = Price; }

void Purchase::savePurchasesToFile(const vector<shared_ptr<Purchase>>& purchases, const filesystem::path fpurchasesname) {
	ofstream fpurchases;
	fpurchases.open(fpurchasesname, ios::out);
	for (const shared_ptr<Purchase>& purchase : purchases) {
		fpurchases << purchase->getPurchaseId() << "\t";
		fpurchases << purchase->getUserId() << "\t";
		fpurchases << purchase->getMediaId() << "\t";
		fpurchases << static_cast<int>(purchase->getType()) << "\t";
		fpurchases << purchase->getDate() << "\t";
		fpurchases << purchase->getPrice() << "\n";
	}
	fpurchases.close();
}
void Purchase::loadPurchasesFromFile(vector<shared_ptr<Purchase>>& purchases, vector<shared_ptr<User>>& users, vector<shared_ptr<MediaFile>>& files, const filesystem::path fpurchasesname) {
	ifstream fpurchases;
	int purchaseId, userId, mediaId, typeInt, price;
	string date;
	purchases.clear();
	fpurchases.open(fpurchasesname, ios::out);
	while (fpurchases >> purchaseId) {
		fpurchases >> userId;
		fpurchases >> mediaId;
		fpurchases >> typeInt;
		fpurchases.ignore();
		getline(fpurchases, date, '\t');
		fpurchases >> price;
		purchases.push_back(make_shared<Purchase>(purchaseId, userId, mediaId, static_cast<LicenseType>(typeInt), date, price));
		users[userId - 1]->getPurchasedFiles_ref().push_back(files[mediaId - 1]);
	}
	fpurchases.close();
}