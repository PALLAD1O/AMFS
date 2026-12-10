#pragma once
#include "VideoFile.h"
class StockVideo : public VideoFile {
	ModerationStatus status;
	int price;
	int downloadCount;
	bool isRoyaltyFree;
public:
	StockVideo(int Id, std::string Title, std::string Author, int Price, int FileSize, std::string UploadDate, ModerationStatus Status, int OwnerId, bool IsAvailableForSale, int Duration, int Width, int Height, int DownloadCount, bool IsRoyaltyFree);
	StockVideo(std::string Title, std::string Author, int Price, int FileSize, int OwnerId, int Duration, int Width, int Height, bool IsRoyaltyFree);
	StockVideo(const VideoFile& baseFile, int Price, bool IsRoyaltyFree);
	StockVideo(const StockVideo& other);
	~StockVideo();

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