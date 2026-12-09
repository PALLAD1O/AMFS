#pragma once
#include <string>
#include "Enums.h"
class User;
class MediaFile;
class Purchase {
	inline static int purchaseCount = 0;
	int purchaseId;
	int userId;
	int mediaId;
	LicenseType type;
	std::string date;
	int price;
public:
	Purchase(int PurchaseId, int UserId, int MediaId, LicenseType Type, std::string Date, int Price);
	Purchase(int UserId, int MediaId, LicenseType Type, int Price);
	Purchase(const Purchase& other);
	~Purchase();

	static int getPurchaseCount();
	int getPurchaseId();
	int getUserId();
	int getMediaId();
	LicenseType getType();
	std::string getDate();
	float getPrice();

	void setPurchaseCount(int PurchaseCount);
	void setPurchaseId(int PurchaseId);
	void setUserId(int UserId);
	void setMediaId(int MediaId);
	void setType(LicenseType Type);
	void setDate(std::string Date);
	void setPrice(int Price);

	static void savePurchasesToFile(const std::vector<std::shared_ptr<Purchase>>& purchases, const std::filesystem::path fpurchasesname);
	static void loadPurchasesFromFile(std::vector<std::shared_ptr<Purchase>>& purchases, std::vector<std::shared_ptr<User>>& users, std::vector<std::shared_ptr<MediaFile>>& files, const std::filesystem::path fpurchasesname);
};