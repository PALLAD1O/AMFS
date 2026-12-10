#pragma once
#include "VideoFile.h"
class ExclusiveVideo : public VideoFile {
	ModerationStatus status;
	int price;
	int buyerId;
public:
	ExclusiveVideo(int Id, std::string Title, std::string Author, int Price, int FileSize, std::string UploadDate, ModerationStatus Status, int OwnerId, bool IsAvailableForSale, int Duration, int Width, int Height, int BuyerId);
	ExclusiveVideo(std::string Title, std::string Author, int Price, int FileSize, int OwnerId, int Duration, int Width, int Height);
	ExclusiveVideo(const VideoFile& baseFile, int Price);
	ExclusiveVideo(const ExclusiveVideo& other);
	~ExclusiveVideo();

	ModerationStatus getModerationStatus() const override;
	float getPrice() const override;
	int getBuyerId() const;
	LicenseType getLicenseType() const override;
	int getSoldMediaFileCount() const override;

	void setPrice(int Price);
	void setBuyerId(int BuyerId);
	void setModerationStatus(ModerationStatus status) override;

	void buyMediaFile(int BuyerId) override;

	void informationToCheck() const override;

	void saveMediaFileToFile(std::ofstream& ffiles) const override;
};