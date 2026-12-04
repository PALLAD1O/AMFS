#pragma once
#include "AudioFile.h"
class ExclusiveAudio : public AudioFile {
	ModerationStatus status;
	int price;
	int buyerId;
public:
	ExclusiveAudio(int Id, std::string Title, std::string Author, int Price, int FileSize, std::string UploadDate, ModerationStatus Status, int OwnerId, int Duration, int Bitrate, std::string Genre, int BuyerId);
	ExclusiveAudio(std::string Title, std::string Author, int Price, int FileSize, int OwnerId, int Duration, int Bitrate, std::string Genre);
	ExclusiveAudio(const AudioFile& baseFile, int Price);
	ExclusiveAudio(const ExclusiveAudio& other);
	~ExclusiveAudio();

	ModerationStatus getModerationStatus() const;
	float getPrice() const;
	int getBuyerId() const;
	LicenseType getLicenseType() const override;

	void setModerationStatus(ModerationStatus Status);
	void setPrice(int Price);
	void setBuyerId(int BuyerId);

	void saveMediaFileToFile(std::ofstream& ffiles) const override;
};