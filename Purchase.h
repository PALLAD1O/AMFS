#pragma once
#include <string>
#include "Enums.h"
class Purchase {
	inline static int purchaseCount = 0;
	int purchaseId;
	int userId;
	int mediaId;
	LicenseType type;
	std::string date;
	double price;
public:
	Purchase(int PurchaseId, int UserId, int MediaId, LicenseType Type, std::string Date, double Price);
	Purchase(int UserId, int MediaId, LicenseType Type, double Price);
	Purchase(const Purchase& other);
	~Purchase();

	static int getPurchaseCount();
	int getPurchaseId();
	int getUserId();
	int getMediaId();
	LicenseType getType();
	std::string getDate();
	double getPrice();

	void setPurchaseCount(int PurchaseCount);
	void setPurchaseId(int PurchaseId);
	void setUserId(int UserId);
	void setMediaId(int MediaId);
	void setType(LicenseType Type);
	void setDate(std::string Date);
	void setPrice(double Price);
};