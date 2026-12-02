#pragma once
#include <string>
#include <vector>
#include <memory>
#include "Enums.h"
#include "User.h"
class MediaFile {
protected:
	inline static int mediaFileCount = 0;
	int id;
	std::string title;
	std::string author;
	std::string uploadDate;
	int ownerId;
public:
	MediaFile();
	MediaFile(int Id, std::string Title, std::string Author, std::string UploadDate, int OwnerId);
	MediaFile(std::string Title, std::string Author, int OwnerId);
	MediaFile(const MediaFile& other);
	virtual ~MediaFile();

	static int getMediaFileCount();
	int getId() const;
	std::string getTitle() const;
	std::string getAuthor() const;
	std::string getUploadDate() const;
	int getOwnerId() const;
	virtual MediaType getMediaType() const = 0;
	virtual LicenseType getLicenseType() const = 0;

	void setMediaFileCount(int MediaFileCount);
	void setTitle(std::string Title);
	void setAuthor(std::string Author);
	void setUploadDate(std::string UploadDate);
	void setOwnerId(int OwnerId);

	/* Может быть тут это не нужно */static int mediaFilesTable(const std::vector<std::shared_ptr<MediaFile>>& mediaFiles);
	virtual std::shared_ptr<MediaFile>& createMediaFile(const std::shared_ptr<User>& user) = 0;
};