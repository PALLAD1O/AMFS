#pragma once
#include "MediaFile.h"
class ImageFile : public MediaFile {
protected:
	int fileSize;
	int width;
	int height;
	ColorModel colorModel;
public:
	ImageFile(int Id, std::string Title, std::string Author, int FileSize, std::string UploadDate, int OwnerId, int Width, int Height, ColorModel ColorModel);
	ImageFile(std::string Title, std::string Author, int FileSize, int OwnerId, int Width, int Height, ColorModel ColorModel);
	ImageFile(const ImageFile& other);
	~ImageFile();

	int getFileSize() const;
	int getWidth() const;
	int getHeight() const;
	ColorModel getColorModel() const;
	MediaType getMediaType() const override;
	LicenseType getLicenseType() const override;

	void setFileSize(int FileSize);
	void setDuration(int Width);
	void setBitrate(int Height);
	void setColorModel(ColorModel ColorModel);

	shared_ptr<MediaFile>& createMediaFile(const shared_ptr<User>& user) override;
};