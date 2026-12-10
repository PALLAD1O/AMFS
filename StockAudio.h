#pragma once
#include "AudioFile.h"
class StockAudio : public AudioFile {
	ModerationStatus status;
	int price;
	int downloadCount;
	bool isRoyaltyFree;
public:
	StockAudio(int Id, std::string Title, std::string Author, int Price, int FileSize, std::string UploadDate, ModerationStatus Status, int OwnerId, bool IsAvailableForSale, int Duration, int Bitrate, std::string Genre, int DownloadCount, bool IsRoyaltyFree);
	StockAudio(std::string Title, std::string Author, int Price, int FileSize, int OwnerId, int Duration, int Bitrate, std::string Genre, bool IsRoyaltyFree);
	StockAudio(const AudioFile& baseFile, int Price, bool IsRoyaltyFree);
	StockAudio(const StockAudio& other);
	~StockAudio();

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