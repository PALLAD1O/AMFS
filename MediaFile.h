#pragma once
#include <fstream>
#include <string>
#include <vector>
#include <memory>
#include "Enums.h"
class User;
class MediaFile {
protected:
	inline static int mediaFileCount = 0;
	int id;
	std::string title;
	std::string author;
	std::string uploadDate;
	int ownerId;
	bool IsAvailableForSale;
public:
	MediaFile();
	MediaFile(int Id, std::string Title, std::string Author, std::string UploadDate, int OwnerId, bool IsAvailableForSale);
	MediaFile(std::string Title, std::string Author, int OwnerId);
	MediaFile(const MediaFile& other);
	virtual ~MediaFile();

	static int getMediaFileCount();
	int getId() const;
	std::string getTitle() const;
	std::string getAuthor() const;
	std::string getUploadDate() const;
	int getOwnerId() const;
	bool getIsAvailableForSale() const;
	virtual float getPrice() const = 0;
	virtual float getFileSize() const = 0;
	virtual MediaType getMediaType() const = 0;
	virtual LicenseType getLicenseType() const = 0;
	virtual ModerationStatus getModerationStatus() const;
	virtual int getSoldMediaFileCount() const;

	void setMediaFileCount(int MediaFileCount);
	void setTitle(std::string Title);
	void setAuthor(std::string Author);
	void setUploadDate(std::string UploadDate);
	void setOwnerId(int OwnerId);
	void setIsAvailableForSale(bool IsAvailableForSale);
	virtual void setModerationStatus(ModerationStatus status) = 0;

	virtual void buyMediaFile(int BuyerId) = 0;

	static int mediaFilesTable(const std::vector<std::shared_ptr<MediaFile>>& mediaFiles);
	virtual void informationToCheck() const = 0;

	virtual void saveMediaFileToFile(std::ofstream& ffiles) const = 0;
	static std::shared_ptr<MediaFile> loadMediaFileFromFile(std::ifstream& ffiles);
};