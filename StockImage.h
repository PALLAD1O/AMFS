#pragma once
#include "ImageFile.h"
class StockImage : public ImageFile {
	ModerationStatus status;
	int price;
	int downloadCount;
	bool isRoyaltyFree;
public:
	StockImage(int Id, std::string Title, std::string Author, int Price, int FileSize, std::string UploadDate, ModerationStatus Status, int OwnerId, bool IsAvailableForSale, int Width, int Height, ColorModel ColorModel, int DownloadCount, bool IsRoyaltyFree);
	StockImage(std::string Title, std::string Author, int Price, int FileSize, int OwnerId, int Width, int Height, ColorModel ColorModel, bool IsRoyaltyFree);
	StockImage(const ImageFile& baseFile, int Price, bool IsRoyaltyFree);
	StockImage(const StockImage& other);
	~StockImage();

	ModerationStatus getModerationStatus() const override;
	float getPrice() const override;
	int getDownloadCount() const;
	bool getIsRoyaltyFree() const;
	LicenseType getLicenseType() const override;
	int getSoldMediaFileCount() const override;

	void setPrice(int Price);
	void setDownloadCount(int DownloadCount);
	void setIsRoyaltyFree(bool IsRoyaltyFree);
	void setModerationStatus(ModerationStatus status) override;

	void buyMediaFile(int BuyerId) override;

	void informationToCheck() const override;

	void saveMediaFileToFile(std::ofstream& ffiles) const override;
};