#pragma once
#include "AudioFile.h"
class ExclusiveAudio : public AudioFile {
	ModerationStatus status;
	int price;
	int buyerId;
public:
	ExclusiveAudio(int Id, std::string Title, std::string Author, int Price, int FileSize, std::string UploadDate, ModerationStatus Status, int OwnerId, bool IsAvailableForSale, int Duration, int Bitrate, std::string Genre, int BuyerId);
	ExclusiveAudio(std::string Title, std::string Author, int Price, int FileSize, int OwnerId, int Duration, int Bitrate, std::string Genre);
	ExclusiveAudio(const AudioFile& baseFile, int Price);
	ExclusiveAudio(const ExclusiveAudio& other);
	~ExclusiveAudio();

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