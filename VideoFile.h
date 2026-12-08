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
	VideoFile(int Id, std::string Title, std::string Author, int FileSize, std::string UploadDate, int OwnerId, int Duration, int Width, int Height);
	VideoFile(std::string Title, std::string Author, int FileSize, int OwnerId, int Duration, int Width, int Height);
	VideoFile(const VideoFile& other);
	~VideoFile();

	int getFileSize() const;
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

	void informationToCheck() const override;

	void saveMediaFileToFile(std::ofstream& ffiles) const override;
};