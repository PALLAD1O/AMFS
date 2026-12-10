#pragma once
#include "MediaFile.h"
class User;
class VideoFile : public MediaFile {
protected:
	int fileSize;
	int duration;
	int width;
	int height;
public:
	VideoFile(int Id, std::string Title, std::string Author, int FileSize, std::string UploadDate, int OwnerId, bool IsAvailableForSale, int Duration, int Width, int Height);
	VideoFile(std::string Title, std::string Author, int FileSize, int OwnerId, int Duration, int Width, int Height);
	VideoFile(const VideoFile& other);
	~VideoFile();

	float getPrice() const override;
	float getFileSize() const override;
	int getDuration() const;
	int getWidth() const;
	int getHeight() const;
	MediaType getMediaType() const override;
	LicenseType getLicenseType() const override;

	void setFileSize(int FileSize);
	void setDuration(int Duration);
	void setWidth(int Width);
	void setHeight(int Height);
	void setModerationStatus(ModerationStatus status) override;

	void buyMediaFile(int BuyerId) override;

	void informationToCheck() const override;

	void saveMediaFileToFile(std::ofstream& ffiles) const override;
};