#pragma once
#include "ImageFile.h"
class ExclusiveImage : public ImageFile {
	ModerationStatus status;
	int price;
	int buyerId;
public:
	ExclusiveImage(int Id, std::string Title, std::string Author, int Price, int FileSize, std::string UploadDate, ModerationStatus Status, int OwnerId, bool IsAvailableForSale, int Width, int Height, ColorModel ColorModel, int BuyerId);
	ExclusiveImage(std::string Title, std::string Author, int Price, int FileSize, int OwnerId, int Width, int Height, ColorModel ColorModel);
	ExclusiveImage(const ImageFile& baseFile, int Price);
	ExclusiveImage(const ExclusiveImage& other);
	~ExclusiveImage();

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