#pragma once
#include "MediaFile.h"
class User;
class ImageFile : public MediaFile {
protected:
	int fileSize;
	int width;
	int height;
	ColorModel colorModel;
public:
	ImageFile(int Id, std::string Title, std::string Author, int FileSize, std::string UploadDate, int OwnerId, bool IsAvailableForSale, int Width, int Height, ColorModel ColorModel);
	ImageFile(std::string Title, std::string Author, int FileSize, int OwnerId, int Width, int Height, ColorModel ColorModel);
	ImageFile(const ImageFile& other);
	~ImageFile();

	float getPrice() const override;
	float getFileSize() const override;
	int getWidth() const;
	int getHeight() const;
	ColorModel getColorModel() const;
	MediaType getMediaType() const override;
	LicenseType getLicenseType() const override;

	void setFileSize(int FileSize);
	void setWidth(int Width);
	void setHeight(int Height);
	void setColorModel(ColorModel ColorModel);
	void setModerationStatus(ModerationStatus status) override;

	void buyMediaFile(int BuyerId) override;

	void informationToCheck() const override;

	void saveMediaFileToFile(std::ofstream& ffiles) const override;
};