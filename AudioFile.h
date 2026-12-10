#pragma once
#include "MediaFile.h"
class User;
class AudioFile : public MediaFile {
protected:
	int fileSize;
	int duration;
	int bitrate;
	std::string genre;
public:
	AudioFile(int Id, std::string Title, std::string Author, int FileSize, std::string UploadDate, int OwnerId, bool IsAvailableForSale, int Duration, int Bitrate, std::string Genre);
	AudioFile(std::string Title, std::string Author, int FileSize, int OwnerId, int Duration, int Bitrate, std::string Genre);
	AudioFile(const AudioFile& other);
	~AudioFile();

	float getPrice() const override;
	float getFileSize() const override;
	int getDuration() const;
	int getBitrate() const;
	std::string getGenre() const;
	MediaType getMediaType() const override;
	LicenseType getLicenseType() const override;

	void setFileSize(int FileSize);
	void setDuration(int Duration);
	void setBitrate(int Bitrate);
	void setGenre(std::string Genre);
	void setModerationStatus(ModerationStatus status) override;

	void buyMediaFile(int BuyerId) override;

	void informationToCheck() const override;

	void saveMediaFileToFile(std::ofstream& ffiles) const override;
};